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

    if (desc.SwapEffect != DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL && desc.SwapEffect != DXGI_SWAP_EFFECT_FLIP_DISCARD)
    {
        desc.BufferCount = presentationParameters.BackBufferCount = 3;
        desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    }

    ComPtr<IDXGISwapChain> swapChain;
    device->d3d9->dxgiFactory->CreateSwapChain(device->d3d12CommandQueue, &desc, &swapChain.ref());
    device->d3d9->dxgiFactory->MakeWindowAssociation(presentationParameters.hDeviceWindow, DXGI_MWA_NO_ALT_ENTER);
    if (swapChain == nullptr)
        return;
    swapChain->QueryInterface(IID_PPV_ARGS(&dxgiSwapChain.ref()));
    if (dxgiSwapChain == nullptr)
        return;

    Reset(&presentationParameters);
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
        d3d12VertexConstants[i] = nullptr;
        d3d12PixelConstants[i] = nullptr;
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
    device->d3d12VertexConstantOffset = 0;
    device->d3d12PixelConstantOffset = 0;

    ID3D12CommandList* pCommandLists[Direct3D9::COMMANDLIST_MAX] = {};
    UINT count = 0;

    for (UINT i = 0; i < Direct3D9::COMMANDLIST_MAX; ++i)
    {
        if (d3d12CommandListOpens[i])
        {
            d3d12CommandListOpens[i] = FALSE;

            if (i == Direct3D9::COMMANDLIST)
            {
                backBuffer->Barrier(d3d12CommandLists[i], D3D12_RESOURCE_STATE_PRESENT);
            }
            d3d12CommandLists[i]->Close();
            pCommandLists[count++] = d3d12CommandLists[i];
        }
    }
    if (count)
    {
        device->d3d12CommandQueue->ExecuteCommandLists(count, pCommandLists);
    }

    UINT index = d3d12CurrentBackBufferIndex;
    device->Fence(FALSE, &d3d12Fences[index]);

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
    for (auto& commandAllocators : d3d12CommandAllocators)
        for (auto& commandAllocator : commandAllocators)
            commandAllocator = nullptr;
    for (auto& commandList : d3d12CommandLists)
        commandList = nullptr;

    device->Recycle(TRUE);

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
    }
    d3d12CurrentBackBufferIndex = dxgiSwapChain->GetCurrentBackBufferIndex();

    for (UINT i = 0; i < Direct3D9::COMMANDLIST_MAX; ++i)
    {
        for (UINT j = 0; j < bufferCount && j < 4; ++j)
        {
            device->d3d12Device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&d3d12CommandAllocators[j][i].ref()));
        }
        device->d3d12Device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, d3d12CommandAllocators[0][i], nullptr, IID_PPV_ARGS(&d3d12CommandLists[i].ref()));
        d3d12CommandLists[i]->Close();
        d3d12CommandListOpens[i] = FALSE;
    }

    Push();
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetCommandList(ID3D12GraphicsCommandList** pCommandList, UINT iPriority, UINT64* pFenceValue)
{
    UINT index = d3d12CurrentBackBufferIndex;
    if (d3d12CommandListOpens[iPriority] == FALSE)
    {
        d3d12CommandListOpens[iPriority] = TRUE;

        if (device->d3d12Fence->GetCompletedValue() < d3d12Fences[index])
        {
            device->d3d12Fence->SetEventOnCompletion(d3d12Fences[index], device->d3d12FenceEvent);
            WaitForSingleObject(device->d3d12FenceEvent, INFINITE);
        }

        d3d12CommandAllocators[index][iPriority]->Reset();
        d3d12CommandLists[iPriority]->Reset(d3d12CommandAllocators[index][iPriority], nullptr);
    }

    d3d12CommandLists[iPriority]->AddRef();
    (*pCommandList) = d3d12CommandLists[iPriority];
    (*pFenceValue) = d3d12Fences[index];
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetVertexConstantBuffer(ID3D12Resource** pConstantBuffer, UINT* pSize, BOOL Expand)
{
    if (pConstantBuffer == nullptr || pSize == nullptr)
        return D3DERR_INVALIDCALL;

    if (d3d12VertexConstantSize == 0 || Expand)
    {
        d3d12VertexConstantSize = d3d12VertexConstantSize ? d3d12VertexConstantSize * 2 : 256;

        D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_UPLOAD };
        D3D12_RESOURCE_DESC desc =
        {
            .Dimension = D3D12_RESOURCE_DIMENSION_BUFFER,
            .Width = (sizeof(__m128) * d3d12VertexConstantSize + D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT - 1) & ~(D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT - 1),
            .Height = 1,
            .DepthOrArraySize = 1,
            .MipLevels = 1,
            .SampleDesc = { .Count = 1 },
            .Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR,
        };

        for (UINT i = 0; i < 4; ++i)
        {
            device->Destroy(D3D12_DESCRIPTOR_HEAP_TYPE(0), {}, d3d12VertexConstants[i]);
            d3d12VertexConstants[i] = nullptr;
            if (backBuffers[i] == nullptr)
                break;
            device->d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&d3d12VertexConstants[i].ref()));
        }
    }

    UINT index = d3d12CurrentBackBufferIndex;
    d3d12VertexConstants[index]->AddRef();
    (*pConstantBuffer) = d3d12VertexConstants[index];
    (*pSize) = d3d12VertexConstantSize;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetPixelConstantBuffer(ID3D12Resource** pConstantBuffer, UINT* pSize, BOOL Expand)
{
    if (pConstantBuffer == nullptr || pSize == nullptr)
        return D3DERR_INVALIDCALL;

    if (d3d12PixelConstantSize == 0 || Expand)
    {
        d3d12PixelConstantSize = d3d12PixelConstantSize ? d3d12PixelConstantSize * 2 : 256;

        D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_UPLOAD };
        D3D12_RESOURCE_DESC desc =
        {
            .Dimension = D3D12_RESOURCE_DIMENSION_BUFFER,
            .Width = (sizeof(__m128) * d3d12PixelConstantSize + D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT - 1) & ~(D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT - 1),
            .Height = 1,
            .DepthOrArraySize = 1,
            .MipLevels = 1,
            .SampleDesc = { .Count = 1 },
            .Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR,
        };

        for (UINT i = 0; i < 4; ++i)
        {
            device->Destroy(D3D12_DESCRIPTOR_HEAP_TYPE(0), {}, d3d12PixelConstants[i]);
            d3d12PixelConstants[i] = nullptr;
            if (backBuffers[i] == nullptr)
                break;
            device->d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&d3d12PixelConstants[i].ref()));
        }
    }

    UINT index = d3d12CurrentBackBufferIndex;
    d3d12PixelConstants[index]->AddRef();
    (*pConstantBuffer) = d3d12PixelConstants[index];
    (*pSize) = d3d12PixelConstantSize;
    return D3D_OK;
}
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
