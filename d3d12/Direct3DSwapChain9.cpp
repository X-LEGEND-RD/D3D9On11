//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <stdio.h>
#include <d3d12.h>
#include <dxgi1_4.h>
#include "Direct3D9.h"
#include "Direct3DDevice9.h"
#include "Direct3DSurface9.h"
#include "Direct3DSwapChain9.h"
#include "D3D12ConstantBuffer.h"

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
Direct3DSwapChain9::Direct3DSwapChain9(Direct3DDevice9* pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters)
{
    device = pDevice;

    backBuffer = new Direct3DSurface9(device);
    backBuffer->swapChain = this;

    presentationParameters = (*pPresentationParameters);

    DXGI_SWAP_CHAIN_DESC desc =
    {
        .BufferDesc =
        {
            .Width = presentationParameters.BackBufferWidth,
            .Height = presentationParameters.BackBufferHeight,
            .RefreshRate = { .Denominator = 1 },
            .Format = DXGI_FORMAT_B8G8R8A8_UNORM,
            .ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_PROGRESSIVE,
            .Scaling = DXGI_MODE_SCALING_STRETCHED,
        },
        .SampleDesc = { .Count = 1 },
        .BufferUsage = DXGI_USAGE_SHADER_INPUT | DXGI_USAGE_RENDER_TARGET_OUTPUT,
        .BufferCount = presentationParameters.BackBufferCount,
        .OutputWindow = presentationParameters.hDeviceWindow,
        .Windowed = presentationParameters.Windowed,
        .SwapEffect = to<DXGI_SWAP_EFFECT>(presentationParameters.SwapEffect),
        .Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH,
    };

    ComPtr<IDXGISwapChain> swapChain;
    device->d3d9->dxgiFactory->CreateSwapChain(device->d3d12CommandQueue, &desc, &swapChain.ref());
    device->d3d9->dxgiFactory->MakeWindowAssociation(presentationParameters.hDeviceWindow, DXGI_MWA_NO_ALT_ENTER);
    if (swapChain == nullptr)
        return;
    swapChain->QueryInterface(IID_PPV_ARGS(&dxgiSwapChain.ref()));
    if (dxgiSwapChain == nullptr)
        return;

    Reset(pPresentationParameters);
}
//------------------------------------------------------------------------------
Direct3DSwapChain9::~Direct3DSwapChain9()
{
    Pop();

    for (auto& backBuffer : backBuffers)
        backBuffer = nullptr;
    depthStencil = nullptr;

    for (UINT i = 0; i < 4; ++i)
    {
#if DIRECT
        if (d3d12VertexConstants[i].handles)
        {
            for (UINT offset = 0; offset < d3d12VertexConstantSize; offset += 65536)
            {
                device->Destroy(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, d3d12VertexConstants[i].handles[offset / 65536], d3d12VertexConstants[i].resource);
            }
            delete[] d3d12VertexConstants[i].handles;
        }
        if (d3d12PixelConstants[i].handles)
        {
            for (UINT offset = 0; offset < d3d12PixelConstantSize; offset += 65536)
            {
                device->Destroy(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, d3d12PixelConstants[i].handles[offset / 65536], d3d12PixelConstants[i].resource);
            }
            delete[] d3d12PixelConstants[i].handles;
        }
        d3d12VertexConstants[i] = {};
        d3d12PixelConstants[i] = {};
#else
        d3d12VertexConstants[i] = nullptr;
        d3d12PixelConstants[i] = nullptr;
#endif
    }

    device->Recycle(TRUE);
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DSwapChain9Ex) ||
        riid == __uuidof(IDirect3DSwapChain9) ||
        riid == __uuidof(IUnknown))
    {
        this->AddRef();
        (*ppvObj) = this;
        return S_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::Present(CONST RECT* pSourceRect, CONST RECT* pDestRect, HWND hDestWindowOverride, CONST RGNDATA* pDirtyRegion, DWORD dwFlags)
{
    if (d3d12CommandListOpen == FALSE)
        return D3DERR_INVALIDCALL;
    d3d12CommandListOpen = FALSE;

    backBuffer->Barrier(d3d12CommandList, D3D12_RESOURCE_STATE_PRESENT);
    d3d12CommandList->Close();
    device->d3d12CommandQueue->ExecuteCommandLists(1, (ID3D12CommandList**)&d3d12CommandList.ref());

    UINT index = d3d12CurrentBackBufferIndex;
    d3d12Fences[index] = device->d3d12FenceCurrent;
    device->Fence(FALSE);

#if DIRECT
#else
    d3d12VertexConstants[index]->Present();
    d3d12PixelConstants[index]->Present();
#endif

    Pop();
    HRESULT result = dxgiSwapChain->Present(0, 0);
    if (result == DXGI_ERROR_DEVICE_REMOVED)
    {
        if (device->presentDeviceRemoved == false)
        {
            device->presentDeviceRemoved = true;

            const char* text;
            HRESULT reason = device->d3d12Device->GetDeviceRemovedReason();
            switch (reason)
            {
            case S_OK:
                text = "S_OK";
                break;
            case DXGI_ERROR_INVALID_CALL:
                text = "DXGI_ERROR_INVALID_CALL";
                break;
            case DXGI_ERROR_DEVICE_REMOVED:
                text = "DXGI_ERROR_DEVICE_REMOVED";
                break;
            case DXGI_ERROR_DEVICE_HUNG:
                text = "DXGI_ERROR_DEVICE_HUNG";
                break;
            case DXGI_ERROR_DEVICE_RESET:
                text = "DXGI_ERROR_DEVICE_RESET";
                break;
            case DXGI_ERROR_DRIVER_INTERNAL_ERROR:
                text = "DXGI_ERROR_DRIVER_INTERNAL_ERROR";
                break;
            case DXGI_ERROR_ACCESS_DENIED:
                text = "DXGI_ERROR_ACCESS_DENIED";
                break;
            default:
                text = "Unknown";
                break;
            }

            D3DADAPTER_IDENTIFIER9 identifier = {};
            device->d3d9->GetAdapterIdentifier(0, 0, &identifier);

            char* message = new char[1024];
            snprintf(message, 1024,
                "Reason : %s (%08X)\n"
                "\n"
                "Description : %s\n"
                "Driver Version : %d.%d.%d.%d\n"
                "\n"
                "[Yes] is continue, [No] is quit",
                text,
                reason,
                identifier.Description,
                HIWORD(identifier.DriverVersion.HighPart),
                LOWORD(identifier.DriverVersion.HighPart),
                HIWORD(identifier.DriverVersion.LowPart),
                LOWORD(identifier.DriverVersion.LowPart));
            if (MessageBoxExA(nullptr, message, "D3D9On12", MB_YESNO, 0x0409) == IDNO)
            {
                PostQuitMessage(0);
            }
            delete[] message;
        }
    }
    d3d12CurrentBackBufferIndex = dxgiSwapChain->GetCurrentBackBufferIndex();
    Push();
    return result;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetFrontBufferData(IDirect3DSurface9* pDestSurface)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetBackBuffer(UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface9** ppBackBuffer)
{
    backBuffer->AddRef();
    (*ppBackBuffer) = backBuffer;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetRasterStatus(D3DRASTER_STATUS* pRasterStatus)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetDisplayMode(D3DDISPLAYMODE* pMode)
{
    pMode->Width = presentationParameters.BackBufferWidth;
    pMode->Height = presentationParameters.BackBufferHeight;
    pMode->RefreshRate = presentationParameters.FullScreen_RefreshRateInHz;
    pMode->Format = presentationParameters.BackBufferFormat;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetDevice(IDirect3DDevice9** ppDevice)
{
    device->AddRef();
    (*ppDevice) = device;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetPresentParameters(D3DPRESENT_PARAMETERS* pPresentationParameters)
{
    (*pPresentationParameters) = presentationParameters;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetLastPresentCount(UINT* pLastPresentCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetPresentStats(D3DPRESENTSTATS* pPresentationStatistics)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetDisplayModeEx(D3DDISPLAYMODEEX* pMode, D3DDISPLAYROTATION* pRotation)
{
    pMode->Size = sizeof(D3DDISPLAYMODEEX);
    pMode->Width = presentationParameters.BackBufferWidth;
    pMode->Height = presentationParameters.BackBufferHeight;
    pMode->RefreshRate = presentationParameters.FullScreen_RefreshRateInHz;
    pMode->Format = presentationParameters.BackBufferFormat;
    pMode->ScanLineOrdering = D3DSCANLINEORDERING_PROGRESSIVE;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::Reset(D3DPRESENT_PARAMETERS* pPresentationParameters)
{
    Pop();
    presentationParameters = (*pPresentationParameters);

    for (auto& backBuffer : backBuffers)
        backBuffer = nullptr;
    depthStencil = nullptr;
    for (auto& commandAllocator : d3d12CommandAllocators)
        commandAllocator = nullptr;
    d3d12CommandList = nullptr;

    UINT bufferCount = presentationParameters.BackBufferCount;
    UINT width = presentationParameters.BackBufferWidth;
    UINT height = presentationParameters.BackBufferHeight;
    DXGI_FORMAT format = DXGI_FORMAT_B8G8R8A8_UNORM;
    UINT flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    if (dxgiSwapChain->ResizeBuffers(bufferCount, width, height, format, flags) != S_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    for (UINT i = 0; i < bufferCount && i < 4; ++i)
    {
        ComPtr<ID3D12Resource> resource;
        dxgiSwapChain->GetBuffer(i, IID_PPV_ARGS(&resource.ref()));
        if (resource == nullptr)
            continue;

        backBuffers[i] = new Direct3DSurface9(device, resource, D3D12_RESOURCE_STATE_PRESENT);
        if (backBuffers[i] == nullptr)
            continue;
        backBuffers[i]->swapChain = this;

#if DIRECT
#else
        if (d3d12VertexConstants[i] == nullptr)
            d3d12VertexConstants[i] = new D3D12ConstantBuffer(device);
        if (d3d12PixelConstants[i] == nullptr)
            d3d12PixelConstants[i] = new D3D12ConstantBuffer(device);
#endif

        device->d3d12Device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&d3d12CommandAllocators[i].ref()));
        if (d3d12CommandAllocators[i] == nullptr)
            continue;
        if (d3d12CommandList)
            continue;
        device->d3d12Device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, d3d12CommandAllocators[i], nullptr, IID_PPV_ARGS(&d3d12CommandList.ref()));
        if (d3d12CommandList)
            d3d12CommandList->Close();
    }
    d3d12CurrentBackBufferIndex = dxgiSwapChain->GetCurrentBackBufferIndex();
    d3d12CommandListOpen = FALSE;

    Push();
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetCommandList(ID3D12GraphicsCommandList** pCommandList, UINT64* pFenceValue)
{
    UINT index = d3d12CurrentBackBufferIndex;
    if (d3d12CommandListOpen == FALSE)
    {
        d3d12CommandListOpen = TRUE;

        if (device->d3d12Fence->GetCompletedValue() < d3d12Fences[index])
        {
            device->d3d12Fence->SetEventOnCompletion(d3d12Fences[index], device->d3d12FenceEvent);
            WaitForSingleObject(device->d3d12FenceEvent, INFINITE);
        }

        d3d12CommandAllocators[index]->Reset();
        d3d12CommandList->Reset(d3d12CommandAllocators[index], nullptr);
    }
    d3d12CommandList->AddRef();
    (*pCommandList) = d3d12CommandList;
    (*pFenceValue) = d3d12Fences[index];
    return D3D_OK;
}
//------------------------------------------------------------------------------
#if DIRECT
HRESULT Direct3DSwapChain9::GetVertexConstantBuffer(Direct3DDevice9::D3D12ConstantBuffer* pConstantBuffer, UINT* pSize, BOOL Expand)
{
    if (pConstantBuffer == nullptr || pSize == nullptr)
        return D3DERR_INVALIDCALL;

    if (d3d12VertexConstantSize == 0 || Expand)
    {
        d3d12VertexConstantSize = d3d12VertexConstantSize ? d3d12VertexConstantSize * 2 : 256;

        D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_UPLOAD };
        D3D12_RESOURCE_DESC resourceDesc =
        {
            .Dimension = D3D12_RESOURCE_DIMENSION_BUFFER,
            .Width = (sizeof(__m128) * d3d12VertexConstantSize + D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT - 1) & ~(D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT - 1),
            .Height = 1,
            .DepthOrArraySize = 1,
            .MipLevels = 1,
            .SampleDesc = {.Count = 1 },
            .Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR,
        };

        for (UINT i = 0; i < 4; ++i)
        {
            if (d3d12VertexConstants[i].handles)
            {
                for (UINT offset = 0; offset < d3d12VertexConstantSize; offset += 65536)
                {
                    device->Destroy(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, d3d12VertexConstants[i].handles[offset / 65536], d3d12VertexConstants[i].resource);
                }
                delete[] d3d12VertexConstants[i].handles;
            }
            d3d12VertexConstants[i] = {};
        }

        for (UINT i = 0; i < 4; ++i)
        {
            if (backBuffers[i] == nullptr)
                continue;

            device->d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &resourceDesc, D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER, nullptr, IID_PPV_ARGS(&d3d12VertexConstants[i].resource.ref()));
            if (d3d12VertexConstants[i].resource == nullptr)
                continue;
            d3d12VertexConstants[i].resourceAddress = d3d12VertexConstants[i].resource->GetGPUVirtualAddress();

            UINT count = d3d12VertexConstantSize / 65536 + 1;
            d3d12VertexConstants[i].handles = new Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE>[count]{};

            D3D12_CONSTANT_BUFFER_VIEW_DESC desc = {};
            for (UINT offset = 0; offset < d3d12VertexConstantSize; offset += 65536)
            {
                desc.BufferLocation = d3d12VertexConstants[i].resource->GetGPUVirtualAddress() + offset;
                desc.SizeInBytes = d3d12VertexConstantSize < 65536 ? d3d12VertexConstantSize : 65536;

                device->HeapAlloc(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, &d3d12VertexConstants[i].handles[offset / 65536]);
                device->d3d12Device->CreateConstantBufferView(&desc, d3d12VertexConstants[i].handles[offset / 65536].left);
            }
        }
    }

    UINT index = d3d12CurrentBackBufferIndex;
    (*pConstantBuffer) = d3d12VertexConstants[index];
    (*pSize) = d3d12VertexConstantSize;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetPixelConstantBuffer(Direct3DDevice9::D3D12ConstantBuffer* pConstantBuffer, UINT* pSize, BOOL Expand)
{
    if (pConstantBuffer == nullptr || pSize == nullptr)
        return D3DERR_INVALIDCALL;

    if (d3d12PixelConstantSize == 0 || Expand)
    {
        d3d12PixelConstantSize = d3d12PixelConstantSize ? d3d12PixelConstantSize * 2 : 256;

        D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_UPLOAD };
        D3D12_RESOURCE_DESC resourceDesc =
        {
            .Dimension = D3D12_RESOURCE_DIMENSION_BUFFER,
            .Width = (sizeof(__m128) * d3d12PixelConstantSize + D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT - 1) & ~(D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT - 1),
            .Height = 1,
            .DepthOrArraySize = 1,
            .MipLevels = 1,
            .SampleDesc = {.Count = 1 },
            .Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR,
        };

        for (UINT i = 0; i < 4; ++i)
        {
            if (d3d12PixelConstants[i].handles)
            {
                for (UINT offset = 0; offset < d3d12PixelConstantSize; offset += 65536)
                {
                    device->Destroy(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, d3d12PixelConstants[i].handles[offset / 65536], d3d12PixelConstants[i].resource);
                }
            }
            delete[] d3d12PixelConstants[i].handles;
            d3d12PixelConstants[i] = {};
        }

        for (UINT i = 0; i < 4; ++i)
        {
            if (backBuffers[i] == nullptr)
                continue;

            device->d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &resourceDesc, D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER, nullptr, IID_PPV_ARGS(&d3d12PixelConstants[i].resource.ref()));
            if (d3d12PixelConstants[i].resource == nullptr)
                continue;
            d3d12PixelConstants[i].resourceAddress = d3d12PixelConstants[i].resource->GetGPUVirtualAddress();

            UINT count = d3d12PixelConstantSize / 65536 + 1;
            d3d12PixelConstants[i].handles = new Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE>[count] {};

            D3D12_CONSTANT_BUFFER_VIEW_DESC desc = {};
            for (UINT offset = 0; offset < d3d12PixelConstantSize; offset += 65536)
            {
                desc.BufferLocation = d3d12PixelConstants[i].resource->GetGPUVirtualAddress() + offset;
                desc.SizeInBytes = d3d12PixelConstantSize < 65536 ? d3d12PixelConstantSize : 65536;

                device->HeapAlloc(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, &d3d12PixelConstants[i].handles[offset / 65536]);
                device->d3d12Device->CreateConstantBufferView(&desc, d3d12PixelConstants[i].handles[offset / 65536].left);
            }
        }
    }

    UINT index = d3d12CurrentBackBufferIndex;
    (*pConstantBuffer) = d3d12PixelConstants[index];
    (*pSize) = d3d12PixelConstantSize;
    return D3D_OK;
}
#else
HRESULT Direct3DSwapChain9::GetVertexConstantBuffer(D3D12ConstantBuffer** pConstantBuffer, UINT* pSize)
{
    UINT index = d3d12CurrentBackBufferIndex;
    d3d12VertexConstants[index]->AddRef();
    (*pConstantBuffer) = d3d12VertexConstants[index].ref();
    d3d12VertexConstants[index]->GetSize(pSize, FALSE);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetPixelConstantBuffer(D3D12ConstantBuffer** pConstantBuffer, UINT* pSize)
{
    UINT index = d3d12CurrentBackBufferIndex;
    d3d12PixelConstants[index]->AddRef();
    (*pConstantBuffer) = d3d12PixelConstants[index].ref();
    d3d12PixelConstants[index]->GetSize(pSize, FALSE);
    return D3D_OK;
}
#endif
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::Push()
{
    UINT index = d3d12CurrentBackBufferIndex;
    if (backBuffers[index] == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;
    backBuffer->d3d12Resource = backBuffers[index]->d3d12Resource;
    backBuffer->d3d12ResourceDesc = backBuffers[index]->d3d12ResourceDesc;
    backBuffer->d3d12ResourceBarrier = backBuffers[index]->d3d12ResourceBarrier;
    backBuffer->d3d12RenderTargetView = backBuffers[index]->d3d12RenderTargetView;
    backBuffer->d3d12ShaderResourceView = backBuffers[index]->d3d12ShaderResourceView;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::Pop()
{
    UINT index = d3d12CurrentBackBufferIndex;
    if (backBuffers[index])
        backBuffers[index]->d3d12ResourceBarrier = backBuffer->d3d12ResourceBarrier;
    backBuffer->d3d12Resource = nullptr;
    backBuffer->d3d12ResourceDesc = {};
    backBuffer->d3d12ResourceBarrier = {};
    backBuffer->d3d12RenderTargetView = {};
    backBuffer->d3d12ShaderResourceView = {};
    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
