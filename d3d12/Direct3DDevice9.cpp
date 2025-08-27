//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <d3d12.h>
#include <dxgi1_4.h>
#include "Direct3D9.h"
#include "Direct3DDevice9.h"
#include "Direct3DCubeTexture9.h"
#include "Direct3DIndexBuffer9.h"
#include "Direct3DQuery9.h"
#include "Direct3DSurface9.h"
#include "Direct3DSwapChain9.h"
#include "Direct3DTexture9.h"
#include "Direct3DVertexBuffer9.h"
#include "Direct3DVertexDeclaration9.h"
#include "Direct3DVolume9.h"
#include "Direct3DVolumeTexture9.h"
#include "D3D12Shader.h"
#include "Shader/FullScreenVS.h"
#include "Shader/FullScreenPS.h"

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
Direct3DDevice9::Direct3DDevice9(Direct3D9* pD3D9, UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow, DWORD BehaviorFlags, D3DPRESENT_PARAMETERS* pPresentationParameters, D3DDISPLAYMODEEX* pFullscreenDisplayMode) : base::Direct3DDevice9(Adapter, DeviceType, hFocusWindow, BehaviorFlags, pPresentationParameters, pFullscreenDisplayMode)
{
    d3d9 = pD3D9;
    d3d12Device = d3d9->d3d12Device;
    d3d12RootSignature = d3d9->d3d12RootSignature;

    d3d12ThreadID = GetCurrentThreadId();
    InitializeCriticalSection(&d3d12CriticalSection);

    D3D12_COMMAND_QUEUE_DESC desc = { .Type = D3D12_COMMAND_LIST_TYPE_DIRECT };
    d3d12Device->CreateCommandQueue(&desc, IID_PPV_ARGS(&d3d12CommandQueue.ref()));
    d3d12Device->CreateFence(d3d12FenceCurrent, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&d3d12Fence.ref()));
    d3d12FenceEvent = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    d3d12FenceCurrent++;

    for (int i = 0; i < D3D12_DESCRIPTOR_HEAP_TYPE_NUM_TYPES; ++i)
    {
        D3D12_DESCRIPTOR_HEAP_DESC desc =
        {
            .Type = D3D12_DESCRIPTOR_HEAP_TYPE(i),
            .NodeMask = 1,
        };

        switch (desc.Type)
        {
        case D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV:
            desc.NumDescriptors = 65536;
            desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
            break;
        case D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER:
            desc.NumDescriptors = 256;
            desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
            break;
        case D3D12_DESCRIPTOR_HEAP_TYPE_RTV:
            desc.NumDescriptors = 1024;
            break;
        case D3D12_DESCRIPTOR_HEAP_TYPE_DSV:
            desc.NumDescriptors = 64;
            break;
        default:
            break;
        }

        d3d12Device->CreateDescriptorHeap(&desc, IID_PPV_ARGS(&d3d12Heaps[i].ref()));
        d3d12HeapHandles[i] = new Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE>[desc.NumDescriptors]{};
        d3d12HeapAvailables[i] = desc.NumDescriptors;

        UINT size = d3d12Device->GetDescriptorHandleIncrementSize(desc.Type);
        D3D12_CPU_DESCRIPTOR_HANDLE cpuHandle = d3d12Heaps[i]->GetCPUDescriptorHandleForHeapStart();
        cpuHandle.ptr += size * desc.NumDescriptors;
        for (UINT i = 0; i < desc.NumDescriptors; ++i)
        {
            cpuHandle.ptr -= size;
            d3d12HeapHandles[desc.Type][i].left = cpuHandle;
        }
        if (desc.Flags == D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE)
        {
            D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle = d3d12Heaps[i]->GetGPUDescriptorHandleForHeapStart();
            gpuHandle.ptr += size * desc.NumDescriptors;
            for (UINT i = 0; i < desc.NumDescriptors; ++i)
            {
                gpuHandle.ptr -= size;
                d3d12HeapHandles[desc.Type][i].right = gpuHandle;
            }
        }
    }

    Reset(&presentationParameters);

    d3d12SamplerPool = new DWORD[256];
    for (UINT i = 0; i < 256; ++i)
        d3d12SamplerPool[i] = DWORD(-1);

    d3d12QueryTotal = 4096;
    D3D12_QUERY_HEAP_DESC descQuery =
    {
        .Type = D3D12_QUERY_HEAP_TYPE_OCCLUSION,
        .Count = d3d12QueryTotal,
    };
    d3d12Device->CreateQueryHeap(&descQuery, IID_PPV_ARGS(&d3d12Query.ref()));
    D3D12_RESOURCE_DESC descBuffer =
    {
        .Dimension = D3D12_RESOURCE_DIMENSION_BUFFER,
        .Width = sizeof(UINT64) * d3d12QueryTotal,
        .Height = 1,
        .DepthOrArraySize = 1,
        .MipLevels = 1,
        .SampleDesc = { .Count = 1 },
        .Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR,
    };
    D3D12_HEAP_PROPERTIES propDefault = { .Type = D3D12_HEAP_TYPE_DEFAULT };
    D3D12_HEAP_PROPERTIES propReadback = { .Type = D3D12_HEAP_TYPE_READBACK };
    d3d12Device->CreateCommittedResource(&propDefault, D3D12_HEAP_FLAG_NONE, &descBuffer, D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&d3d12QueryDefault.ref()));
    d3d12Device->CreateCommittedResource(&propReadback, D3D12_HEAP_FLAG_NONE, &descBuffer, D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&d3d12QueryReadback.ref()));
    d3d12QueryDefaultBarrier =
    {
        .Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION,
        .Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE,
        .Transition =
        {
            .pResource = d3d12QueryDefault,
            .StateBefore = D3D12_RESOURCE_STATE_COMMON,
            .StateAfter = D3D12_RESOURCE_STATE_COMMON,
        },
    };

    copyBlendStateKey = blendStateKey;
    copyDepthStencilStateKey = depthStencilStateKey;
    copyRasterizerStateKey = rasterizerStateKey;
    d3d12CopyVertexShader = new D3D12Shader(this, D3DVS_VERSION(4, 0), (DWORD*)g_FullScreenVS);
    d3d12CopyPixelShader = new D3D12Shader(this, D3DPS_VERSION(4, 0), (DWORD*)g_FullScreenPS);
}
//------------------------------------------------------------------------------
Direct3DDevice9::~Direct3DDevice9()
{
    swapChain = nullptr;
    for (auto& texture : pixelTextures)
        texture = nullptr;
    for (auto& renderTarget : renderTargets)
        renderTarget = nullptr;
    depthStencil = nullptr;

    Recycle(TRUE);

    for (auto handles : d3d12HeapHandles)
        delete[] handles;
    delete[] d3d12SamplerPool;

    CloseHandle(d3d12FenceEvent);
    DeleteCriticalSection(&d3d12CriticalSection);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DDevice9On11) ||
        riid == __uuidof(IDirect3DDevice9Ex) ||
        riid == __uuidof(IDirect3DDevice9) ||
        riid == __uuidof(IUnknown))
    {
        this->AddRef();
        (*ppvObj) = this;
        return S_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
UINT Direct3DDevice9::GetAvailableTextureMem()
{
    DXGI_ADAPTER_DESC desc = {};
    d3d9->dxgiAdapter->GetDesc(&desc);
    return UINT(desc.DedicatedVideoMemory);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetDirect3D(IDirect3D9** ppD3D9)
{
    d3d9->AddRef();
    (*ppD3D9) = d3d9;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetDeviceCaps(D3DCAPS9* pCaps)
{
    return d3d9->GetDeviceCaps(0, D3DDEVTYPE_HAL, pCaps);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetDisplayMode(UINT iSwapChain, D3DDISPLAYMODE* pMode)
{
    return d3d9->GetAdapterDisplayMode(0, pMode);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetCreationParameters(D3DDEVICE_CREATION_PARAMETERS* pParameters)
{
    pParameters->AdapterOrdinal = adapter;
    pParameters->DeviceType = deviceType;
    pParameters->hFocusWindow = focusWindow;
    pParameters->BehaviorFlags = behaviorFlag;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateAdditionalSwapChain(D3DPRESENT_PARAMETERS* pPresentationParameters, IDirect3DSwapChain9** pSwapChain)
{
    ComPtr<Direct3DSwapChain9> direct3DSwapChain9 = new Direct3DSwapChain9(this, pPresentationParameters);
    if (direct3DSwapChain9 == nullptr || direct3DSwapChain9->dxgiSwapChain == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    direct3DSwapChain9->AddRef();
    (*pSwapChain) = direct3DSwapChain9;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetSwapChain(UINT iSwapChain, IDirect3DSwapChain9** pSwapChain)
{
    if (swapChain == nullptr)
        return D3DERR_NOTAVAILABLE;

    swapChain->AddRef();
    (*pSwapChain) = swapChain;
    return D3D_OK;
}
//------------------------------------------------------------------------------
UINT Direct3DDevice9::GetNumberOfSwapChains()
{
    return 1;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetBackBuffer(UINT iSwapChain, UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface9** ppBackBuffer)
{
    if (swapChain == nullptr)
        return D3DERR_NOTAVAILABLE;

    return swapChain->GetBackBuffer(iBackBuffer, Type, ppBackBuffer);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetRasterStatus(UINT iSwapChain, D3DRASTER_STATUS* pRasterStatus)
{
    if (swapChain == nullptr)
        return D3DERR_NOTAVAILABLE;

    return swapChain->GetRasterStatus(pRasterStatus);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DTexture9** ppTexture, HANDLE* pSharedHandle)
{
    D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_DEFAULT };
    D3D12_RESOURCE_DESC desc =
    {
        .Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
        .Width = Width,
        .Height = Height,
        .DepthOrArraySize = 1,
        .MipLevels = UINT16(Levels),
        .Format = to<DXGI_FORMAT>(Format),
        .SampleDesc = { .Count = 1 },
        .Flags = to<D3D12_RESOURCE_FLAGS>(Usage, Pool),
    };
    D3D12_CLEAR_VALUE clearValue =
    {
        .Format = desc.Format,
        .DepthStencil = { .Depth = 1.0f },
    };
    D3D12_CLEAR_VALUE* pClearValue = nullptr;
    if (desc.Flags & (D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET | D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL))
    {
        if (desc.Format != DXGI_FORMAT_R8_TYPELESS)
        {
            if (desc.Format == DXGI_FORMAT_R24G8_TYPELESS)
            {
                desc.Format = clearValue.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
            }
            pClearValue = &clearValue;
        }
    }

    if (desc.Format == DXGI_FORMAT_UNKNOWN)
        return D3DERR_WRONGTEXTUREFORMAT;

    if (Pool == D3DPOOL_SYSTEMMEM)
    {
        prop.Type = D3D12_HEAP_TYPE_UPLOAD;
        desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
        desc.Width = D3D12ComputeSize(desc.Format, Width, Height, 1, Levels);
        desc.Height = 1;
        desc.DepthOrArraySize = 1;
        desc.MipLevels = 1;
        desc.Format = DXGI_FORMAT_UNKNOWN;
        desc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
    }

    ComPtr<ID3D12Resource> d3d12Resource;
    if (d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_GENERIC_READ, pClearValue, IID_PPV_ARGS(&d3d12Resource.ref())) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DTexture9> texture = new Direct3DTexture9(this, d3d12Resource, D3D12_RESOURCE_STATE_GENERIC_READ, Levels);
    if (texture == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    if (Pool == D3DPOOL_SYSTEMMEM)
    {
        texture->d3d12ResourceDesc.Width = Width;
        texture->d3d12ResourceDesc.Height = Height;
        texture->d3d12ResourceDesc.DepthOrArraySize = 1;
        texture->d3d12ResourceDesc.MipLevels = UINT16(Levels);
        texture->d3d12ResourceDesc.Format = to<DXGI_FORMAT>(Format);
        for (UINT mip = 0; mip < Levels; ++mip)
        {
            texture->surfaces[mip]->d3d12ResourceDesc = texture->d3d12ResourceDesc;
        }
    }

    texture->AddRef();
    (*ppTexture) = texture;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateVolumeTexture(UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DVolumeTexture9** ppVolumeTexture, HANDLE* pSharedHandle)
{
    D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_DEFAULT };
    D3D12_RESOURCE_DESC desc =
    {
        .Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE3D,
        .Width = Width,
        .Height = Height,
        .DepthOrArraySize = UINT16(Depth),
        .MipLevels = UINT16(Levels),
        .Format = to<DXGI_FORMAT>(Format),
        .SampleDesc = { .Count = 1 },
        .Flags = to<D3D12_RESOURCE_FLAGS>(Usage, Pool),
    };

    if (desc.Format == DXGI_FORMAT_UNKNOWN)
        return D3DERR_WRONGTEXTUREFORMAT;

    if (Pool == D3DPOOL_SYSTEMMEM)
    {
        prop.Type = D3D12_HEAP_TYPE_UPLOAD;
        desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
        desc.Width = D3D12ComputeSize(desc.Format, Width, Height, Depth, Levels);
        desc.Height = 1;
        desc.DepthOrArraySize = 1;
        desc.MipLevels = 1;
        desc.Format = DXGI_FORMAT_UNKNOWN;
        desc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
    }

    ComPtr<ID3D12Resource> d3d12Resource;
    if (d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&d3d12Resource.ref())) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DVolumeTexture9> texture = new Direct3DVolumeTexture9(this, d3d12Resource, D3D12_RESOURCE_STATE_GENERIC_READ, Levels);
    if (texture == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    if (Pool == D3DPOOL_SYSTEMMEM)
    {
        texture->d3d12ResourceDesc.Width = Width;
        texture->d3d12ResourceDesc.Height = Height;
        texture->d3d12ResourceDesc.DepthOrArraySize = Depth;
        texture->d3d12ResourceDesc.MipLevels = UINT16(Levels);
        texture->d3d12ResourceDesc.Format = to<DXGI_FORMAT>(Format);
        for (UINT mip = 0; mip < Levels; ++mip)
        {
            texture->volumes[mip]->d3d12ResourceDesc = texture->d3d12ResourceDesc;
        }
    }

    texture->AddRef();
    (*ppVolumeTexture) = texture;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateCubeTexture(UINT EdgeLength, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DCubeTexture9** ppCubeTexture, HANDLE* pSharedHandle)
{
    D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_DEFAULT };
    D3D12_RESOURCE_DESC desc =
    {
        .Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
        .Width = EdgeLength,
        .Height = EdgeLength,
        .DepthOrArraySize = 6,
        .MipLevels = UINT16(Levels),
        .Format = to<DXGI_FORMAT>(Format),
        .SampleDesc = { .Count = 1 },
        .Flags = to<D3D12_RESOURCE_FLAGS>(Usage, Pool),
    };

    if (desc.Format == DXGI_FORMAT_UNKNOWN)
        return D3DERR_WRONGTEXTUREFORMAT;

    if (Pool == D3DPOOL_SYSTEMMEM)
    {
        prop.Type = D3D12_HEAP_TYPE_UPLOAD;
        desc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
        desc.Width = D3D12ComputeSize(desc.Format, EdgeLength, EdgeLength, 6, Levels);
        desc.Height = 1;
        desc.DepthOrArraySize = 1;
        desc.MipLevels = 1;
        desc.Format = DXGI_FORMAT_UNKNOWN;
        desc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
    }

    ComPtr<ID3D12Resource> d3d12Resource;
    if (d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&d3d12Resource.ref())) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DCubeTexture9> texture = new Direct3DCubeTexture9(this, d3d12Resource, D3D12_RESOURCE_STATE_GENERIC_READ, Levels);
    if (texture == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    if (Pool == D3DPOOL_SYSTEMMEM)
    {
        texture->d3d12ResourceDesc.Width = EdgeLength;
        texture->d3d12ResourceDesc.Height = EdgeLength;
        texture->d3d12ResourceDesc.DepthOrArraySize = 6;
        texture->d3d12ResourceDesc.MipLevels = UINT16(Levels);
        texture->d3d12ResourceDesc.Format = to<DXGI_FORMAT>(Format);
        for (UINT face = 0; face < 6; ++face)
        {
            for (UINT mip = 0; mip < Levels; ++mip)
            {
                texture->surfaces[face][mip]->d3d12ResourceDesc = texture->d3d12ResourceDesc;
            }
        }
    }

    texture->AddRef();
    (*ppCubeTexture) = texture;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool, IDirect3DVertexBuffer9** ppVertexBuffer, HANDLE* pSharedHandle)
{
    D3D12_HEAP_PROPERTIES prop = { .Type = to<D3D12_HEAP_TYPE>(Usage) };
//  D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_UPLOAD };
    D3D12_RESOURCE_DESC desc =
    {
        .Dimension = D3D12_RESOURCE_DIMENSION_BUFFER,
        .Width = Length,
        .Height = 1,
        .DepthOrArraySize = 1,
        .MipLevels = 1,
        .SampleDesc = { .Count = 1 },
        .Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR,
    };

    ComPtr<ID3D12Resource> d3d12Resource;
    if (d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&d3d12Resource.ref())) != S_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DVertexBuffer9> buffer = new Direct3DVertexBuffer9(this, d3d12Resource, D3D12_RESOURCE_STATE_COMMON);
    if (buffer == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    buffer->AddRef();
    (*ppVertexBuffer) = buffer;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DIndexBuffer9** ppIndexBuffer, HANDLE* pSharedHandle)
{
    D3D12_HEAP_PROPERTIES prop = { .Type = to<D3D12_HEAP_TYPE>(Usage) };
//  D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_UPLOAD };
    D3D12_RESOURCE_DESC desc =
    {
        .Dimension = D3D12_RESOURCE_DIMENSION_BUFFER,
        .Width = Length,
        .Height = 1,
        .DepthOrArraySize = 1,
        .MipLevels = 1,
        .SampleDesc = { .Count = 1 },
        .Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR,
    };

    ComPtr<ID3D12Resource> d3d12Resource;
    if (d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&d3d12Resource.ref())) != S_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DIndexBuffer9> buffer = new Direct3DIndexBuffer9(this, d3d12Resource, D3D12_RESOURCE_STATE_COMMON);
    if (buffer == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    buffer->AddRef();
    (*ppIndexBuffer) = buffer;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::UpdateSurface(IDirect3DSurface9* pSourceSurface, CONST RECT* pSourceRect, IDirect3DSurface9* pDestinationSurface, CONST POINT* pDestPoint)
{
    auto sourceSurface = (Direct3DSurface9*)pSourceSurface;
    auto destinationSurface = (Direct3DSurface9*)pDestinationSurface;
    ID3D12Resource* sourceResource = sourceSurface->d3d12Resource;
    ID3D12Resource* destinationResource = destinationSurface->d3d12Resource;
    ComPtr<ID3D12CommandAllocator> commandAllocator;
    ComPtr<ID3D12GraphicsCommandList> commandList;
    BeginImmediatedCommandList(&commandList.ref(), &commandAllocator.ref(), Direct3D9::COMMANDLIST);
    sourceSurface->Barrier(commandList, D3D12_RESOURCE_STATE_COPY_SOURCE);
    destinationSurface->Barrier(commandList, D3D12_RESOURCE_STATE_COPY_DEST);
    if (sourceSurface->mipLevels == 1 && destinationSurface->mipLevels == 1)
    {
        commandList->CopyResource(destinationResource, sourceResource);
    }
    else
    {
        D3D12_TEXTURE_COPY_LOCATION source =
        {
            .pResource = sourceResource,
            .Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX,
            .SubresourceIndex = D3D12CalcSubresource(sourceSurface->mipSlice, 0, 0, sourceSurface->mipLevels, 1),
        };
        D3D12_TEXTURE_COPY_LOCATION destination =
        {
            .pResource = destinationResource,
            .Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX,
            .SubresourceIndex = D3D12CalcSubresource(destinationSurface->mipSlice, 0, 0, destinationSurface->mipLevels, 1),
        };
        commandList->CopyTextureRegion(&destination, 0, 0, 0, &source, nullptr);
    }

    // Special case
    if (d3d12ThreadID == GetCurrentThreadId())
    {
        if (sourceSurface->d3d12ResourceDesc.Flags & (D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET | D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL))
            renderTargetDirty = TRUE;
    }

    EndImmediatedCommandList(commandList, commandAllocator, nullptr);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::UpdateTexture(IDirect3DBaseTexture9* pSourceTexture, IDirect3DBaseTexture9* pDestinationTexture)
{
    auto sourceTexture = (Direct3DBaseTexture9<IDirect3DBaseTexture9>*)pSourceTexture;
    auto destinationTexture = (Direct3DBaseTexture9<IDirect3DBaseTexture9>*)pDestinationTexture;
    ComPtr<ID3D12CommandAllocator> commandAllocator;
    ComPtr<ID3D12GraphicsCommandList> commandList;
    BeginImmediatedCommandList(&commandList.ref(), &commandAllocator.ref(), Direct3D9::COMMANDLIST_PROLOG);
    sourceTexture->Barrier(commandList, D3D12_RESOURCE_STATE_COPY_SOURCE);
    destinationTexture->Barrier(commandList, D3D12_RESOURCE_STATE_COPY_DEST);
    if (sourceTexture->d3d12ResourceDesc.Dimension == D3D12_RESOURCE_DIMENSION_BUFFER)
    {
        UINT width = UINT(sourceTexture->d3d12ResourceDesc.Width);
        UINT height = sourceTexture->d3d12ResourceDesc.Height;
        UINT depth = sourceTexture->d3d12ResourceDesc.DepthOrArraySize;
        D3D12_TEXTURE_COPY_LOCATION source =
        {
            .pResource = sourceTexture->d3d12Resource,
            .Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT,
            .PlacedFootprint =
            {
                .Footprint =
                {
                    .Format = sourceTexture->d3d12ResourceDesc.Format,
                },
            },
        };
        D3D12_TEXTURE_COPY_LOCATION destination =
        {
            .pResource = destinationTexture->d3d12Resource,
            .Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX,
        };
        for (UINT mip = 0; mip < sourceTexture->d3d12ResourceDesc.MipLevels; ++mip)
        {
            source.PlacedFootprint.Footprint.Width = width;
            source.PlacedFootprint.Footprint.Height = height;
            source.PlacedFootprint.Footprint.Depth = depth;
            D3D12ComputePitch(sourceTexture->d3d12ResourceDesc.Format, width, height, (INT*)&source.PlacedFootprint.Footprint.RowPitch, nullptr);
            destination.SubresourceIndex = D3D12CalcSubresource(mip, 0, 0, destinationTexture->d3d12ResourceDesc.MipLevels, 1);
            commandList->CopyTextureRegion(&destination, 0, 0, 0, &source, nullptr);
            source.PlacedFootprint.Offset += D3D12ComputeSize(sourceTexture->d3d12ResourceDesc.Format, width, height, depth, 1);
            width >>= 1;
            height >>= 1;
            depth >>= 1;
            if (width == 0)
                width = 1;
            if (height == 0)
                height = 1;
            if (depth == 0)
                depth = 1;
        }
    }
    else
    {
        commandList->CopyResource(destinationTexture->d3d12Resource, sourceTexture->d3d12Resource);
    }
    EndImmediatedCommandList(commandList, commandAllocator, nullptr);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetRenderTargetData(IDirect3DSurface9* pRenderTarget, IDirect3DSurface9* pDestSurface)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetFrontBufferData(UINT iSwapChain, IDirect3DSurface9* pDestSurface)
{
    if (swapChain == nullptr)
        return D3DERR_NOTAVAILABLE;

    return swapChain->GetFrontBufferData(pDestSurface);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::StretchRect(IDirect3DSurface9* pSourceSurface, CONST RECT* pSourceRect, IDirect3DSurface9* pDestSurface, CONST RECT* pDestRect, D3DTEXTUREFILTERTYPE Filter)
{
    auto sourceSurface = (Direct3DSurface9*)pSourceSurface;
    auto destinationSurface = (Direct3DSurface9*)pDestSurface;

    if (sourceSurface == destinationSurface)
        return D3D_OK;

    if (sourceSurface->d3d12ResourceDesc.Width == destinationSurface->d3d12ResourceDesc.Width &&
        sourceSurface->d3d12ResourceDesc.Height == destinationSurface->d3d12ResourceDesc.Height)
    {
        UpdateSurface(pSourceSurface, nullptr, pDestSurface, nullptr);
        return D3D_OK;
    }

    if (sourceSurface->d3d12ShaderResourceView.right.ptr == 0 || destinationSurface->d3d12RenderTargetView.left.ptr == 0)
        return D3D_OK;

    if (d3d12CommandList == nullptr)
        return D3DERR_NOTAVAILABLE;

    destinationSurface->Barrier(d3d12CommandList, D3D12_RESOURCE_STATE_RENDER_TARGET);
    d3d12CommandList->OMSetRenderTargets(1, &destinationSurface->d3d12RenderTargetView.left, FALSE, nullptr);

    D3D12_VIEWPORT viewport =
    {
        .TopLeftX = 0.0f,
        .TopLeftY = 0.0f,
        .Width = FLOAT(destinationSurface->d3d12ResourceDesc.Width),
        .Height = FLOAT(destinationSurface->d3d12ResourceDesc.Height),
        .MinDepth = 0.0f,
        .MaxDepth = 1.0f,
    };
    d3d12CommandList->RSSetViewports(1, &viewport);

    D3D12_RECT scissorRect =
    {
        .left = 0,
        .top = 0,
        .right = (LONG)destinationSurface->d3d12ResourceDesc.Width,
        .bottom = (LONG)destinationSurface->d3d12ResourceDesc.Height,
    };
    d3d12CommandList->RSSetScissorRects(1, &scissorRect);

    WORD backupBlendStateKey = blendStateKey;
    BYTE backupDepthStencilStateKey = depthStencilStateKey;
    char backupRasterizerStateKey = rasterizerStateKey;
    ComPtr<Direct3DSurface9> backupDepthStencil = depthStencil;
    ComPtr<Direct3DVertexDeclaration9> backupVertexDeclaration = vertexDeclaration;
    ComPtr<D3D12Shader> backupD3D12VertexShader = d3d12VertexShader;
    ComPtr<D3D12Shader> backupD3D12PixelShader = d3d12PixelShader;

    blendStateKey = copyBlendStateKey;
    depthStencilStateKey = copyDepthStencilStateKey;
    rasterizerStateKey = copyRasterizerStateKey;
    vertexDeclaration = nullptr;
    depthStencil = nullptr;
    d3d12VertexShader = d3d12CopyVertexShader;
    d3d12PixelShader = d3d12CopyPixelShader;

    d3d12VertexShader->SetPipelineState(d3d12CommandList);

    sourceSurface->Barrier(d3d12CommandList, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    d3d12CommandList->SetGraphicsRootDescriptorTable(Direct3D9::DESCRIPTOR_TEXTURE_PIXEL, sourceSurface->d3d12ShaderResourceView.right);
    if (d3d12PrimitiveTopology != D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST && d3d12PrimitiveTopology != D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP)
    {
        d3d12PrimitiveTopology = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
        d3d12CommandList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    }
    d3d12CommandList->DrawInstanced(3, 1, 0, 0);

    blendStateKey = backupBlendStateKey;
    depthStencilStateKey = backupDepthStencilStateKey;
    rasterizerStateKey = backupRasterizerStateKey;
    depthStencil = backupDepthStencil;
    vertexDeclaration = backupVertexDeclaration;
    d3d12VertexShader = backupD3D12VertexShader;
    d3d12PixelShader = backupD3D12PixelShader;

    renderTargetDirty = TRUE;
    blendStateDirty = TRUE;
    depthStencilStateDirty = TRUE;
    rasterizerStateDirty = TRUE;
    textureDirty = textureSet;
    samplerDirty = samplerSet;

    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetRenderTarget(DWORD RenderTargetIndex, IDirect3DSurface9* pRenderTarget)
{
    auto* renderTarget = (Direct3DSurface9*)pRenderTarget;
    renderTargets[RenderTargetIndex] = renderTarget;
    renderTargetDirty = TRUE;
    depthStencilTextureSet = 0;
    textureDirty = 0;
    textureSet = 0;
    samplerDirty = 0;
    samplerSet = 0;

    // Pipeline
    blendStateDirty = TRUE;

    // Setup SwapChain
    if (RenderTargetIndex == 0 && renderTarget && renderTarget->swapChain && renderTarget->swapChain != swapChainCurrent)
    {
        d3d12CommandListReset = nullptr;
        d3d12CommandList = nullptr;
        d3d12VertexConstant = nullptr;
        d3d12PixelConstant = nullptr;

        swapChainCurrent = renderTarget->swapChain;
        swapChainCurrent->GetCommandList(&d3d12CommandListReset.ref(), Direct3D9::COMMANDLIST_RESET, &d3d12FenceComplete);
        swapChainCurrent->GetCommandList(&d3d12CommandList.ref(), Direct3D9::COMMANDLIST, &d3d12FenceComplete);
        swapChainCurrent->GetVertexConstantBuffer(&d3d12VertexConstant.ref(), &d3d12VertexConstantSize, FALSE);
        swapChainCurrent->GetPixelConstantBuffer(&d3d12PixelConstant.ref(), &d3d12PixelConstantSize, FALSE);
        if (d3d12CommandList)
        {
            ID3D12DescriptorHeap* heaps[] = { d3d12Heaps[D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV], d3d12Heaps[D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER] };
            d3d12CommandList->SetDescriptorHeaps(_ARRAYSIZE(heaps), heaps);
            d3d12CommandList->SetGraphicsRootSignature(d3d12RootSignature);
        }
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetRenderTarget(DWORD RenderTargetIndex, IDirect3DSurface9** ppRenderTarget)
{
    if (renderTargets[RenderTargetIndex] == nullptr)
        return D3DERR_NOTAVAILABLE;

    renderTargets[RenderTargetIndex]->AddRef();
    (*ppRenderTarget) = renderTargets[RenderTargetIndex];
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetDepthStencilSurface(IDirect3DSurface9* pNewZStencil)
{
    depthStencil = (Direct3DSurface9*)pNewZStencil;
    renderTargetDirty = TRUE;
    depthStencilTextureSet = 0;
    textureDirty = 0;
    textureSet = 0;
    samplerDirty = 0;
    samplerSet = 0;

    // Pipeline
    blendStateDirty = TRUE;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetDepthStencilSurface(IDirect3DSurface9** ppZStencilSurface)
{
    if (depthStencil == nullptr)
        return D3DERR_NOTAVAILABLE;

    depthStencil->AddRef();
    (*ppZStencilSurface) = depthStencil;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::BeginScene()
{
    viewportDirty = TRUE;
    scissorDirty = TRUE;
    renderTargetDirty = TRUE;

    blendStateDirty = TRUE;
    depthStencilStateDirty = TRUE;
    rasterizerStateDirty = TRUE;

    textureDirty = textureSet = 0;
    samplerDirty = samplerSet = 0;

    swapChainCurrent = nullptr;
    d3d12CommandListProlog = nullptr;
    d3d12CommandListReset = nullptr;
    d3d12CommandList = nullptr;
    d3d12CommandListEpilog = nullptr;
    d3d12PrimitiveTopology = D3D_PRIMITIVE_TOPOLOGY_UNDEFINED;

    // Default SwapChain
    if (swapChain)
    {
        SetRenderTarget(0, swapChain->backBuffer);
        SetDepthStencilSurface(swapChain->depthStencil);
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::EndScene()
{
    if (d3d12VertexConstantCurrent)
    {
        d3d12VertexConstantCurrent = nullptr;
        d3d12VertexConstant->Unmap(0, nullptr);
    }
    if (d3d12PixelConstantCurrent)
    {
        d3d12PixelConstantCurrent = nullptr;
        d3d12PixelConstant->Unmap(0, nullptr);
    }
    d3d12VertexConstant = nullptr;
    d3d12PixelConstant = nullptr;
    d3d12VertexConstantWrite = 0;
    d3d12PixelConstantWrite = 0;
    d3d12VertexConstantSize = 0;
    d3d12PixelConstantSize = 0;

    if (d3d12QueryIndex != d3d12QueryStart)
    {
        d3d12QueryDefaultBarrier.Transition.StateBefore = d3d12QueryDefaultBarrier.Transition.StateAfter;
        d3d12QueryDefaultBarrier.Transition.StateAfter = D3D12_RESOURCE_STATE_COPY_DEST;
        d3d12CommandList->ResourceBarrier(1, &d3d12QueryDefaultBarrier);

        if (d3d12QueryIndex >= d3d12QueryTotal)
        {
            d3d12QueryIndex = d3d12QueryIndex & (d3d12QueryTotal - 1);
            UINT start = d3d12QueryStart;
            UINT count = d3d12QueryTotal - start;
            if (count)
            {
                d3d12CommandList->ResolveQueryData(d3d12Query, D3D12_QUERY_TYPE_BINARY_OCCLUSION, start, count, d3d12QueryDefault, sizeof(UINT64) * start);
            }
            d3d12QueryStart = 0;
        }
        UINT start = d3d12QueryStart;
        UINT count = d3d12QueryIndex - start;
        if (count)
        {
            d3d12CommandList->ResolveQueryData(d3d12Query, D3D12_QUERY_TYPE_BINARY_OCCLUSION, start, count, d3d12QueryDefault, sizeof(UINT64) * start);
        }
        d3d12QueryStart = d3d12QueryIndex;

        d3d12QueryDefaultBarrier.Transition.StateBefore = d3d12QueryDefaultBarrier.Transition.StateAfter;
        d3d12QueryDefaultBarrier.Transition.StateAfter = D3D12_RESOURCE_STATE_COPY_SOURCE;
        d3d12CommandList->ResourceBarrier(1, &d3d12QueryDefaultBarrier);
        d3d12CommandList->CopyResource(d3d12QueryReadback, d3d12QueryDefault);
        d3d12QueryDefaultBarrier.Transition.StateBefore = d3d12QueryDefaultBarrier.Transition.StateAfter;
        d3d12QueryDefaultBarrier.Transition.StateAfter = D3D12_RESOURCE_STATE_PREDICATION;
        d3d12CommandList->ResourceBarrier(1, &d3d12QueryDefaultBarrier);
    }

    swapChainCurrent = nullptr;
    d3d12CommandListProlog = nullptr;
    d3d12CommandListReset = nullptr;
    d3d12CommandList = nullptr;
    d3d12CommandListEpilog = nullptr;
    d3d12PrimitiveTopology = D3D_PRIMITIVE_TOPOLOGY_UNDEFINED;

    // Recycle
    Recycle(FALSE);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::Clear(DWORD Count, CONST D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z, DWORD Stencil)
{
    if (d3d12CommandList == nullptr)
        return D3DERR_NOTAVAILABLE;

    if (Flags & D3DCLEAR_TARGET)
    {
        FLOAT colorRGBA[4];
        bool discard;
        if (Color == MAKEFOURCC('D','R','O','P'))
        {
            discard = true;
        }
        else
        {
            colorRGBA[0] = ((Color >> 16) & 255) / 255.0f;
            colorRGBA[1] = ((Color >>  8) & 255) / 255.0f;
            colorRGBA[2] = ((Color >>  0) & 255) / 255.0f;
            colorRGBA[3] = ((Color >> 24) & 255) / 255.0f;
            discard = false;
        }

        for (DWORD i = 0; i < 8; ++i)
        {
            Direct3DSurface9* renderTarget = renderTargets[i];
            if (renderTarget == nullptr)
                break;

            // Reset
            ID3D12GraphicsCommandList* commandList = d3d12CommandList;
            if (renderTarget->d3d12FenceReset != d3d12FenceComplete)
            {
                renderTarget->d3d12FenceReset = d3d12FenceComplete;
                commandList = d3d12CommandListReset;
            }

            renderTarget->Barrier(commandList, D3D12_RESOURCE_STATE_RENDER_TARGET);
            if (discard)
            {
                commandList->DiscardResource(renderTarget->d3d12Resource, nullptr);
            }
            else
            {
                commandList->ClearRenderTargetView(renderTarget->d3d12RenderTargetView.left, colorRGBA, Count, (D3D12_RECT*)pRects);
            }
        }
    }
    if (depthStencil && (Flags & (D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL)))
    {
        D3D12_CLEAR_FLAGS clearFlags = D3D12_CLEAR_FLAGS(0);
        clearFlags |= (Flags & D3DCLEAR_ZBUFFER) ? D3D12_CLEAR_FLAG_DEPTH : D3D12_CLEAR_FLAGS(0);
        clearFlags |= (Flags & D3DCLEAR_STENCIL) ? D3D12_CLEAR_FLAG_STENCIL : D3D12_CLEAR_FLAGS(0);

        // Reset
        ID3D12GraphicsCommandList* commandList = d3d12CommandList;
        if (depthStencil->d3d12FenceReset != d3d12FenceComplete)
        {
            depthStencil->d3d12FenceReset = d3d12FenceComplete;
            commandList = d3d12CommandListReset;
        }

        depthStencil->Barrier(commandList, D3D12_RESOURCE_STATE_DEPTH_WRITE);
        commandList->ClearDepthStencilView(depthStencil->d3d12DepthStencilView.left, clearFlags, Z, UINT8(Stencil), Count, (D3D12_RECT*)pRects);
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetViewport(CONST D3DVIEWPORT9* pViewport)
{
    if (viewport == (*pViewport))
        return D3D_OK;
    viewport = (*pViewport);
    d3d12Viewport.TopLeftX = FLOAT(pViewport->X) + 0.5f;
    d3d12Viewport.TopLeftY = FLOAT(pViewport->Y) + 0.5f;
    d3d12Viewport.Width = FLOAT(pViewport->Width);
    d3d12Viewport.Height = FLOAT(pViewport->Height);
    d3d12Viewport.MinDepth = pViewport->MinZ;
    d3d12Viewport.MaxDepth = pViewport->MaxZ;
    viewportDirty = TRUE;
    scissorDirty = TRUE;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetViewport(D3DVIEWPORT9* pViewport)
{
    (*pViewport) = viewport;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetTexture(DWORD Stage, IDirect3DBaseTexture9** ppTexture)
{
    Stage = DWORD(Stage & 0xF);
    if (pixelTextures[Stage] == nullptr)
        return D3DERR_NOTAVAILABLE;

    pixelTextures[Stage]->AddRef();
    (*ppTexture) = pixelTextures[Stage];
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetTexture(DWORD Stage, IDirect3DBaseTexture9* pTexture)
{
    auto texture = (Direct3DBaseTexture9<IDirect3DBaseTexture9>*)pTexture;

    Stage = DWORD(Stage & 0xF);
    pixelTextures[Stage] = pTexture;

    // DSV Read-only
    WORD set = depthStencilTextureSet;
    if (texture && texture->d3d12DepthStencil)
        depthStencilTextureSet |= (1 << Stage);
    else
        depthStencilTextureSet &= ~(1 << Stage);
    if (set != depthStencilTextureSet)
        renderTargetDirty |= TRUE;

    textureDirty |= (1 << Stage);
    textureSet |= (1 << Stage);
    samplerDirty |= (1 << Stage) & ~samplerSet;
    samplerSet |= (1 << Stage);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetScissorRect(CONST RECT* pRect)
{
    if (d3d12ScissorRect == (*pRect))
        return D3D_OK;
    d3d12ScissorRect = (*pRect);
    scissorDirty = TRUE;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetScissorRect(RECT* pRect)
{
    (*pRect) = d3d12ScissorRect;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount)
{
    if (d3d12CommandList == nullptr || d3d12VertexShader == nullptr)
        return D3DERR_NOTAVAILABLE;

    SetupRenderState();

    if (PrimitiveCount == 0)
        return D3D_OK;

    D3D12_PRIMITIVE_TOPOLOGY primitiveTopology = to<D3D12_PRIMITIVE_TOPOLOGY>(PrimitiveType);
    if (d3d12PrimitiveTopology != primitiveTopology)
    {
        d3d12PrimitiveTopology = primitiveTopology;
        d3d12CommandList->IASetPrimitiveTopology(primitiveTopology);
    }

    if (vertexBufferSettings[0] & D3DSTREAMSOURCE_INDEXEDDATA)
    {
        d3d12CommandList->DrawInstanced(to<UINT>(PrimitiveType, PrimitiveCount), vertexBufferSettings[0] & 0x3FFFFFFF, StartVertex, 0);
    }
    else
    {
        d3d12CommandList->DrawInstanced(to<UINT>(PrimitiveType, PrimitiveCount), 1, StartVertex, 0);
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType, INT BaseVertexIndex, UINT MinVertexIndex, UINT NumVertices, UINT startIndex, UINT primCount)
{
    if (d3d12CommandList == nullptr || d3d12VertexShader == nullptr)
        return D3DERR_NOTAVAILABLE;

    SetupRenderState();

    if (primCount == 0)
        return D3D_OK;

    D3D12_PRIMITIVE_TOPOLOGY primitiveTopology = to<D3D12_PRIMITIVE_TOPOLOGY>(PrimitiveType);
    if (d3d12PrimitiveTopology != primitiveTopology)
    {
        d3d12PrimitiveTopology = primitiveTopology;
        d3d12CommandList->IASetPrimitiveTopology(primitiveTopology);
    }

    if (vertexBufferSettings[0] & D3DSTREAMSOURCE_INDEXEDDATA)
    {
        d3d12CommandList->DrawIndexedInstanced(to<UINT>(PrimitiveType, primCount), vertexBufferSettings[0] & 0x3FFFFFFF, startIndex, BaseVertexIndex, 0);
    }
    else
    {
        d3d12CommandList->DrawIndexedInstanced(to<UINT>(PrimitiveType, primCount), 1, startIndex, BaseVertexIndex, 0);
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateVertexDeclaration(CONST D3DVERTEXELEMENT9* pVertexElements, IDirect3DVertexDeclaration9** ppDecl)
{
    ComPtr<Direct3DVertexDeclaration9> vertexDeclaration = new Direct3DVertexDeclaration9(this, pVertexElements);
    if (vertexDeclaration == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    vertexDeclaration->AddRef();
    (*ppDecl) = vertexDeclaration;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetVertexDeclaration(IDirect3DVertexDeclaration9* pDecl)
{
    vertexDeclaration = (Direct3DVertexDeclaration9*)pDecl;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetVertexDeclaration(IDirect3DVertexDeclaration9** ppDecl)
{
    if (vertexDeclaration == nullptr)
        return D3DERR_NOTAVAILABLE;

    vertexDeclaration->AddRef();
    (*ppDecl) = vertexDeclaration;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateVertexShader(CONST DWORD* pFunction, IDirect3DVertexShader9** ppShader)
{
    D3D12Shader* shader = new D3D12Shader(this, D3DVS_VERSION(4, 0), pFunction);
    if (shader == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    shader->AddRef();
    (*ppShader) = (IDirect3DVertexShader9*)shader;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetVertexShader(IDirect3DVertexShader9* pShader)
{
    d3d12VertexShader = (D3D12Shader*)pShader;
    blendStateDirty = TRUE;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetVertexShader(IDirect3DVertexShader9** ppShader)
{
    if (d3d12VertexShader == nullptr)
        return D3DERR_NOTAVAILABLE;

    d3d12VertexShader->AddRef();
    (*ppShader) = (IDirect3DVertexShader9*)d3d12VertexShader.ref();
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetVertexShaderConstantF(UINT StartRegister, CONST float* pConstantData, UINT Vector4fCount)
{
    if (d3d12VertexConstantSize < d3d12VertexConstantOffset + 256)
    {
        if (swapChainCurrent == nullptr)
            return D3DERR_OUTOFVIDEOMEMORY;

        if (d3d12VertexConstantCurrent)
        {
            d3d12VertexConstantCurrent = nullptr;
            d3d12VertexConstant->Unmap(0, nullptr);
        }
        d3d12VertexConstant = nullptr;
        d3d12VertexConstantOffset = 0;

        swapChainCurrent->GetVertexConstantBuffer(&d3d12VertexConstant.ref(), &d3d12VertexConstantSize, TRUE);
    }

    if (d3d12VertexConstantCurrent == nullptr)
    {
        void* data = nullptr;
        if (d3d12VertexConstant)
        {
            D3D12_RANGE range = {};
            d3d12VertexConstant->Map(0, &range, &data);
        }
        if (data)
        {
            d3d12VertexConstantCurrent = data;
        }
    }

    if (d3d12VertexConstantCurrent)
    {
        __m128* source = (__m128*)pConstantData;
        __m128* target = (__m128*)d3d12VertexConstantCurrent + d3d12VertexConstantOffset + StartRegister;
        for (UINT i = 0; i < Vector4fCount; ++i)
        {
            _mm_storeu_ps(target++, _mm_loadu_ps(source++));
        }
    }

    if (d3d12VertexConstantWrite < (StartRegister + Vector4fCount))
    {
        d3d12VertexConstantWrite = (StartRegister + Vector4fCount);
    }

    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetStreamSource(UINT StreamNumber, IDirect3DVertexBuffer9* pStreamData, UINT OffsetInBytes, UINT Stride)
{
    auto* vertexBuffer = (Direct3DVertexBuffer9*)pStreamData;
    StreamNumber = UINT(StreamNumber & 0x7);
    vertexBuffers[StreamNumber] = vertexBuffer;
    vertexBufferOffsets[StreamNumber] = OffsetInBytes;
    vertexBufferStrides[StreamNumber] = Stride;

    if (d3d12CommandList == nullptr)
        return D3DERR_NOTAVAILABLE;

    if (vertexBuffer == nullptr)
        return D3D_OK;

    D3D12_VERTEX_BUFFER_VIEW d3d12VertexBufferView =
    {
        .BufferLocation = vertexBuffer->d3d12ResourceAddress + OffsetInBytes,
        .SizeInBytes = UINT(vertexBuffer->d3d12ResourceDesc.Width - OffsetInBytes),
        .StrideInBytes = Stride,
    };
    d3d12CommandList->IASetVertexBuffers(StreamNumber, 1, &d3d12VertexBufferView);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetStreamSource(UINT StreamNumber, IDirect3DVertexBuffer9** ppStreamData, UINT* pOffsetInBytes, UINT* pStride)
{
    StreamNumber = UINT(StreamNumber & 0x7);
    if (vertexBuffers[StreamNumber] == nullptr)
        return D3DERR_NOTAVAILABLE;

    vertexBuffers[StreamNumber]->AddRef();
    (*ppStreamData) = vertexBuffers[StreamNumber];
    (*pOffsetInBytes) = vertexBufferOffsets[StreamNumber];
    (*pStride) = vertexBufferStrides[StreamNumber];
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetStreamSourceFreq(UINT StreamNumber, UINT Setting)
{
    StreamNumber = UINT(StreamNumber & 0x7);
    vertexBufferSettings[StreamNumber] = Setting;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetStreamSourceFreq(UINT StreamNumber, UINT* pSetting)
{
    StreamNumber = UINT(StreamNumber & 0x7);
    (*pSetting) = vertexBufferSettings[StreamNumber];
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetIndices(IDirect3DIndexBuffer9* pIndexData)
{
    indexBuffer = (Direct3DIndexBuffer9*)pIndexData;

    if (d3d12CommandList == nullptr)
        return D3DERR_NOTAVAILABLE;

    if (indexBuffer == nullptr)
        return D3D_OK;

    D3D12_INDEX_BUFFER_VIEW d3d12IndexBufferView =
    {
        .BufferLocation = indexBuffer->d3d12ResourceAddress,
        .SizeInBytes = UINT(indexBuffer->d3d12ResourceDesc.Width),
        .Format = DXGI_FORMAT_R16_UINT,
    };
    d3d12CommandList->IASetIndexBuffer(&d3d12IndexBufferView);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetIndices(IDirect3DIndexBuffer9** ppIndexData)
{
    if (indexBuffer == nullptr)
        return D3DERR_NOTAVAILABLE;

    indexBuffer->AddRef();
    (*ppIndexData) = indexBuffer;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreatePixelShader(CONST DWORD* pFunction, IDirect3DPixelShader9** ppShader)
{
    D3D12Shader* shader = new D3D12Shader(this, D3DPS_VERSION(4, 0), pFunction);
    if (shader == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    shader->AddRef();
    (*ppShader) = (IDirect3DPixelShader9*)shader;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetPixelShader(IDirect3DPixelShader9* pShader)
{
    d3d12PixelShader = (D3D12Shader*)pShader;
    blendStateDirty = TRUE;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetPixelShader(IDirect3DPixelShader9** ppShader)
{
    if (d3d12PixelShader == nullptr)
        return D3DERR_NOTAVAILABLE;

    d3d12PixelShader->AddRef();
    (*ppShader) = (IDirect3DPixelShader9*)d3d12PixelShader.ref();
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetPixelShaderConstantF(UINT StartRegister, CONST float* pConstantData, UINT Vector4fCount)
{
    if (d3d12PixelConstantSize < d3d12PixelConstantOffset + 256)
    {
        if (swapChainCurrent == nullptr)
            return D3DERR_OUTOFVIDEOMEMORY;

        if (d3d12PixelConstantCurrent)
        {
            d3d12PixelConstantCurrent = nullptr;
            d3d12PixelConstant->Unmap(0, nullptr);
        }
        d3d12PixelConstant = nullptr;
        d3d12PixelConstantOffset = 0;

        swapChainCurrent->GetPixelConstantBuffer(&d3d12PixelConstant.ref(), &d3d12PixelConstantSize, TRUE);
    }

    if (d3d12PixelConstantCurrent == nullptr)
    {
        void* data = nullptr;
        if (d3d12PixelConstant)
        {
            D3D12_RANGE range = {};
            d3d12PixelConstant->Map(0, &range, &data);
        }
        if (data)
        {
            d3d12PixelConstantCurrent = data;
        }
    }

    if (d3d12PixelConstantCurrent)
    {
        __m128* source = (__m128*)pConstantData;
        __m128* target = (__m128*)d3d12PixelConstantCurrent + d3d12PixelConstantOffset + StartRegister;
        for (UINT i = 0; i < Vector4fCount; ++i)
        {
            _mm_storeu_ps(target++, _mm_loadu_ps(source++));
        }
    }

    if (d3d12PixelConstantWrite < (StartRegister + Vector4fCount))
    {
        d3d12PixelConstantWrite = (StartRegister + Vector4fCount);
    }

    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateQuery(D3DQUERYTYPE Type, IDirect3DQuery9** ppQuery)
{
    D3D12_QUERY_TYPE d3d12Type = to<D3D12_QUERY_TYPE>(Type);
    if (d3d12Type == D3D12_QUERY_TYPE(-1))
        return D3DERR_NOTAVAILABLE;

    ComPtr<Direct3DQuery9> query = new Direct3DQuery9(this, Type, d3d12Type);
    if (query == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    query->AddRef();
    (*ppQuery) = query;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::PresentEx(CONST RECT* pSourceRect, CONST RECT* pDestRect, HWND hDestWindowOverride, CONST RGNDATA* pDirtyRegion, DWORD dwFlags)
{
    if (swapChain == nullptr)
        return D3DERR_NOTAVAILABLE;

    return swapChain->Present(pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion, dwFlags);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateRenderTargetEx(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, BOOL Lockable, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle, DWORD Usage)
{
    D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_DEFAULT };
    D3D12_RESOURCE_DESC desc =
    {
        .Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
        .Width = Width,
        .Height = Height,
        .DepthOrArraySize = 1,
        .MipLevels = 1,
        .Format = to<DXGI_FORMAT>(Format),
        .SampleDesc = { .Count = 1 },
        .Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET | D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS,
    };
    D3D12_CLEAR_VALUE clearValue =
    {
        .Format = to<DXGI_FORMAT>(Format),
    };

    if (desc.Format == DXGI_FORMAT_UNKNOWN)
        return D3DERR_WRONGTEXTUREFORMAT;

    if (desc.Format == DXGI_FORMAT_B8G8R8X8_UNORM)
        desc.Flags &= ~D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;

    ComPtr<ID3D12Resource> d3d12Resource;
    if (d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_RENDER_TARGET, &clearValue, IID_PPV_ARGS(&d3d12Resource.ref())) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DSurface9> surface = new Direct3DSurface9(this, d3d12Resource, D3D12_RESOURCE_STATE_RENDER_TARGET);
    if (surface == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    surface->AddRef();
    (*ppSurface) = surface;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateDepthStencilSurfaceEx(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, BOOL Discard, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle, DWORD Usage)
{
    D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_DEFAULT };
    D3D12_RESOURCE_DESC desc =
    {
        .Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D,
        .Width = Width,
        .Height = Height,
        .DepthOrArraySize = 1,
        .MipLevels = 1,
        .Format = to<DXGI_FORMAT>(Format),
        .SampleDesc = { .Count = 1 },
        .Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL,
    };
    D3D12_CLEAR_VALUE clearValue =
    {
        .Format = to<DXGI_FORMAT>(Format),
        .DepthStencil = { .Depth = 1.0f },
    };

    if (desc.Format == DXGI_FORMAT_UNKNOWN)
        return D3DERR_WRONGTEXTUREFORMAT;

    ComPtr<ID3D12Resource> d3d12Resource;
    if (d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_DEPTH_WRITE, &clearValue, IID_PPV_ARGS(&d3d12Resource.ref())) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DSurface9> surface = new Direct3DSurface9(this, d3d12Resource, D3D12_RESOURCE_STATE_DEPTH_WRITE);
    if (surface == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    surface->AddRef();
    (*ppSurface) = surface;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::ResetEx(D3DPRESENT_PARAMETERS* pPresentationParameters, D3DDISPLAYMODEEX* pFullscreenDisplayMode)
{
    if (pPresentationParameters->hDeviceWindow == GetDesktopWindow())
        return D3D_OK;

    Fence(TRUE, nullptr);

    for (DWORD i = 0; i < 8; ++i)
        renderTargets[i] = nullptr;
    depthStencil = nullptr;

    if (swapChain && swapChain->Reset(pPresentationParameters) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;
    if (swapChain == nullptr && CreateAdditionalSwapChain(pPresentationParameters, (IDirect3DSwapChain9**)&swapChain) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    D3DSURFACE_DESC desc = {};
    swapChain->backBuffer->GetDesc(&desc);
    CreateDepthStencilSurfaceEx(desc.Width, desc.Height, D3DFMT_D24S8, D3DMULTISAMPLE_NONMASKABLE, 0, FALSE, (IDirect3DSurface9**)&swapChain->depthStencil.ref(), nullptr, 0);

    SetRenderTarget(0, swapChain->backBuffer);
    SetDepthStencilSurface(swapChain->depthStencil);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetDisplayModeEx(UINT iSwapChain, D3DDISPLAYMODEEX* pMode, D3DDISPLAYROTATION* pRotation)
{
    if (swapChain == nullptr)
        return D3DERR_NOTAVAILABLE;

    return swapChain->GetDisplayModeEx(pMode, pRotation);
}
//------------------------------------------------------------------------------
//  Utility
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetupRenderState()
{
    if (renderTargetDirty)
    {
        renderTargetDirty = FALSE;

        UINT64 width = 0;
        UINT height = 0;
        UINT count = 0;
        D3D12_CPU_DESCRIPTOR_HANDLE rtv[8] = {};
        D3D12_CPU_DESCRIPTOR_HANDLE dsv = {};
        for (UINT i = 0; i < 8; ++i)
        {
            Direct3DSurface9* renderTarget = renderTargets[i];
            if (renderTarget == nullptr)
            {
                count = i;
                break;
            }

            // Reset
            ID3D12GraphicsCommandList* commandList = d3d12CommandList;
            if (renderTarget->d3d12FenceReset != d3d12FenceComplete)
            {
                renderTarget->d3d12FenceReset = d3d12FenceComplete;
                commandList = d3d12CommandListReset;
            }

            renderTarget->Barrier(commandList, D3D12_RESOURCE_STATE_RENDER_TARGET);
            width = renderTarget->d3d12ResourceDesc.Width;
            height = renderTarget->d3d12ResourceDesc.Height;
            rtv[i] = renderTarget->d3d12RenderTargetView.left;
        }
        switch (NULL) case NULL:
        {
            if (depthStencil == nullptr)
                break;
            if (width != 0 && depthStencil->d3d12ResourceDesc.Width != width)
                break;
            if (height != 0 && depthStencil->d3d12ResourceDesc.Height != height)
                break;

            // Reset
            ID3D12GraphicsCommandList* commandList = d3d12CommandList;
            if (depthStencil->d3d12FenceReset != d3d12FenceComplete)
            {
                depthStencil->d3d12FenceReset = d3d12FenceComplete;
                commandList = d3d12CommandListReset;
            }

            // DSV Read-only
            BOOL depthStencilReadOnly = FALSE;

            DWORD count = 0;
            if (BitScanReverse(&count, textureSet))
            {
                for (UINT i = 0; i <= count; ++i)
                {
                    auto texture = (Direct3DBaseTexture9<IDirect3DBaseTexture9>*)pixelTextures[i].ref();
                    if (texture && texture->d3d12Resource.ref() == depthStencil->d3d12Resource.ref())
                    {
                        depthStencilReadOnly = TRUE;
                        break;
                    }
                }
            }

            depthStencil->Barrier(commandList, depthStencilReadOnly ? D3D12_RESOURCE_STATE_DEPTH_READ : D3D12_RESOURCE_STATE_DEPTH_WRITE);
            width = depthStencil->d3d12ResourceDesc.Width;
            height = depthStencil->d3d12ResourceDesc.Height;
            dsv = depthStencilReadOnly ? depthStencil->d3d12DepthStencilViewReadOnly.left : depthStencil->d3d12DepthStencilView.left;
            break;
        }

        D3D12_CPU_DESCRIPTOR_HANDLE* pRTV = rtv[0].ptr ? rtv : nullptr;
        D3D12_CPU_DESCRIPTOR_HANDLE* pDSV = dsv.ptr ? &dsv : nullptr;
        if (pRTV || pDSV)
        {
            d3d12CommandList->OMSetRenderTargets(pRTV ? count : 0, pRTV, FALSE, pDSV);
        }

        if (scissorDirty == FALSE)
        {
            RECT scissorRect =
            {
                .right = LONG(width),
                .bottom = LONG(height),
            };
            SetScissorRect(&scissorRect);
        }

        if (viewportDirty == FALSE)
        {
            D3DVIEWPORT9 viewport =
            {
                .Width = DWORD(width),
                .Height = DWORD(height),
                .MaxZ = 1.0f,
            };
            SetViewport(&viewport);
        }
    }

    if (viewportDirty)
    {
        viewportDirty = FALSE;

        d3d12CommandList->RSSetViewports(1, &d3d12Viewport);
    }

    if (scissorDirty)
    {
        scissorDirty = FALSE;

        if (scissorTest)
        {
            d3d12CommandList->RSSetScissorRects(1, &d3d12ScissorRect);
        }
        else
        {
            RECT scissorRect =
            {
                .left = LONG(d3d12Viewport.TopLeftX),
                .top = LONG(d3d12Viewport.TopLeftY),
                .right = LONG(d3d12Viewport.TopLeftX + d3d12Viewport.Width),
                .bottom = LONG(d3d12Viewport.TopLeftY + d3d12Viewport.Height),
            };
            d3d12CommandList->RSSetScissorRects(1, &scissorRect);
        }
    }

#if defined(_DEBUG) || defined(_RELEASE)
    if (d3d12VertexConstantCurrent)
    {
        d3d12VertexConstantCurrent = nullptr;
        d3d12VertexConstant->Unmap(0, nullptr);
    }
    if (d3d12PixelConstantCurrent)
    {
        d3d12PixelConstantCurrent = nullptr;
        d3d12PixelConstant->Unmap(0, nullptr);
    }
#endif
    if (d3d12VertexConstantWrite)
    {
        D3D12_GPU_VIRTUAL_ADDRESS address = d3d12VertexConstant->GetGPUVirtualAddress() + d3d12VertexConstantOffset * sizeof(__m128);
        d3d12CommandList->SetGraphicsRootConstantBufferView(Direct3D9::DESCRIPTOR_CONSTANT_VERTEX, address);
        d3d12VertexConstantOffset += (d3d12VertexConstantWrite + 15) & ~15,
        d3d12VertexConstantWrite = 0;
    }
    if (d3d12PixelConstantWrite)
    {
        D3D12_GPU_VIRTUAL_ADDRESS address = d3d12PixelConstant->GetGPUVirtualAddress() + d3d12PixelConstantOffset * sizeof(__m128);
        d3d12CommandList->SetGraphicsRootConstantBufferView(Direct3D9::DESCRIPTOR_CONSTANT_PIXEL, address);
        d3d12PixelConstantOffset += (d3d12PixelConstantWrite + 15) & ~15,
        d3d12PixelConstantWrite = 0;
    }

    if (textureDirty)
    {
        do
        {
            DWORD i = 0;
            BitScanForward(&i, textureDirty);
            textureDirty &= ~(1 << i);

            auto texture = (Direct3DBaseTexture9<IDirect3DBaseTexture9>*)pixelTextures[i].ref();
            if (texture == nullptr)
                continue;
            if (texture->d3d12ResourceDesc.Flags & D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL)
            {
                // Reset
                auto texture = (Direct3DTexture9*)pixelTextures[i].ref();
                texture->surfaces[0]->d3d12FenceReset = d3d12FenceComplete;

                texture->Barrier(d3d12CommandList, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE | D3D12_RESOURCE_STATE_DEPTH_READ);
            }
            else
            {
                texture->Barrier(d3d12CommandList, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
            }

            D3D12_GPU_DESCRIPTOR_HANDLE handle = texture->d3d12ShaderResourceView;
            if (handle.ptr)
            {
                d3d12CommandList->SetGraphicsRootDescriptorTable(Direct3D9::DESCRIPTOR_TEXTURE_PIXEL + i, handle);
            }
        } while (textureDirty);
    }

    if (samplerDirty)
    {
        do
        {
            DWORD i = 0;
            BitScanForward(&i, samplerDirty);
            samplerDirty &= ~(1 << i);

            BYTE key = samplerKeys[i];
            if (samplerMipmapLODBiasDirty & (1 << i))
            {
                samplerMipmapLODBiasDirty &= ~(1 << i);
                d3d12SamplerPool[key] = DWORD(-1);
            }
            if (d3d12SamplerPool[key] != samplers[i][D3DSAMP_MIPMAPLODBIAS])
            {
                d3d12SamplerPool[key] = samplers[i][D3DSAMP_MIPMAPLODBIAS];
                D3D12_SAMPLER_DESC desc = to<D3D12_SAMPLER_DESC>(key, samplers[i]);
                d3d12Device->CreateSampler(&desc, d3d12HeapHandles[D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER][key].left);
            }

            D3D12_GPU_DESCRIPTOR_HANDLE handle = d3d12HeapHandles[D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER][key].right;
            if (handle.ptr)
            {
                d3d12CommandList->SetGraphicsRootDescriptorTable(Direct3D9::DESCRIPTOR_SAMPLE_PIXEL + i, handle);
            }
        } while (samplerDirty);
    }

    if (depthStencilStateDirty && renderStates[D3DRS_STENCILENABLE] == TRUE)
    {
        d3d12CommandList->OMSetStencilRef(renderStates[D3DRS_STENCILREF]);
    }

    if (blendStateDirty || depthStencilStateDirty || rasterizerStateDirty)
    {
        blendStateDirty = FALSE;
        depthStencilStateDirty = FALSE;
        rasterizerStateDirty = FALSE;

        d3d12VertexShader->SetPipelineState(d3d12CommandList);
    }

    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::Fence(BOOL Wait, UINT64* pValue)
{
    UINT64 value = InterlockedExchangeAdd64((LONG64*)&d3d12FenceCurrent, 1);
    d3d12CommandQueue->Signal(d3d12Fence, value);
    if (Wait)
    {
        if (d3d12ThreadID != GetCurrentThreadId())
        {
            HANDLE event = CreateEventA(nullptr, FALSE, FALSE, nullptr);
            d3d12Fence->SetEventOnCompletion(value, event);
            WaitForSingleObject(event, INFINITE);
            CloseHandle(event);
        }
        else
        {
            d3d12Fence->SetEventOnCompletion(value, d3d12FenceEvent);
            WaitForSingleObject(d3d12FenceEvent, INFINITE);
        }
    }
    if (pValue)
    {
        (*pValue) = value;
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::BeginImmediatedCommandList(ID3D12GraphicsCommandList** pCommandList, ID3D12CommandAllocator** pCommandAllocator, UINT iPriority)
{
    if (d3d12CommandList == nullptr || d3d12ThreadID != GetCurrentThreadId())
    {
        d3d12Device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(pCommandAllocator));
        d3d12Device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, *pCommandAllocator, nullptr, IID_PPV_ARGS(pCommandList));
        return D3D_OK;
    }
    ID3D12GraphicsCommandList* commandList = nullptr;
    switch (iPriority)
    {
    case Direct3D9::COMMANDLIST_PROLOG:
        if (d3d12CommandListProlog == nullptr && swapChainCurrent)
        {
            UINT64 fenceValue = 0;
            swapChainCurrent->GetCommandList(&d3d12CommandListProlog.ref(), Direct3D9::COMMANDLIST_PROLOG, &fenceValue);
        }
        commandList = d3d12CommandListProlog;
        break;
    case Direct3D9::COMMANDLIST_RESET:
        commandList = d3d12CommandListReset;
        break;
    case Direct3D9::COMMANDLIST:
        commandList = d3d12CommandList;
        break;
    case Direct3D9::COMMANDLIST_EPILOG:
        if (d3d12CommandListEpilog == nullptr && swapChainCurrent)
        {
            UINT64 fenceValue = 0;
            swapChainCurrent->GetCommandList(&d3d12CommandListEpilog.ref(), Direct3D9::COMMANDLIST_EPILOG, &fenceValue);
        }
        commandList = d3d12CommandListEpilog;
        break;
    }
    if (commandList == nullptr)
        commandList = d3d12CommandList;
    commandList->AddRef();
    (*pCommandList) = commandList;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::EndImmediatedCommandList(ID3D12GraphicsCommandList* pCommandList, ID3D12CommandAllocator* pCommandAllocator, ID3D12Resource* pResource)
{
    if (pCommandAllocator)
    {
        pCommandList->Close();
        d3d12CommandQueue->ExecuteCommandLists(1, (ID3D12CommandList**)&pCommandList);
        if (d3d12ThreadID != GetCurrentThreadId())
        {
            Fence(TRUE, nullptr);
            return D3D_OK;
        }
        Destroy(D3D12_DESCRIPTOR_HEAP_TYPE(0), {}, pCommandList);
        Destroy(D3D12_DESCRIPTOR_HEAP_TYPE(0), {}, pCommandAllocator);
    }
    Destroy(D3D12_DESCRIPTOR_HEAP_TYPE(0), {}, pResource);
    Recycle(FALSE);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::HeapAlloc(D3D12_DESCRIPTOR_HEAP_TYPE Type, Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE>* pHandle)
{
    if (pHandle == nullptr)
        return D3DERR_INVALIDCALL;
    if (d3d12HeapAvailables[Type] == 0)
        return D3DERR_OUTOFVIDEOMEMORY;
    UINT index = InterlockedDecrement(&d3d12HeapAvailables[Type]);
    (*pHandle) = d3d12HeapHandles[Type][index];
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::HeapFree(D3D12_DESCRIPTOR_HEAP_TYPE Type, Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE> Handle)
{
    if (Handle.left.ptr == 0)
        return D3D_OK;
    UINT index = InterlockedExchangeAdd(&d3d12HeapAvailables[Type], 1);
    d3d12HeapHandles[Type][index] = Handle;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::Destroy(D3D12_DESCRIPTOR_HEAP_TYPE Type, Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE> Handle, IUnknown* Resource)
{
    if (Handle.left.ptr == 0 && Resource == nullptr)
        return D3D_OK;

    auto* recycle = new D3D12RecycleResource;
    recycle->next = nullptr;
    recycle->fence = d3d12FenceCurrent;
    recycle->type = Type;
    recycle->handle = Handle;
    recycle->resource = Resource;

    EnterCriticalSection(&d3d12CriticalSection);
    if (d3d12RecycleResourceTail)
        d3d12RecycleResourceTail->next = recycle;
    else
        d3d12RecycleResourceHead = recycle;
    d3d12RecycleResourceTail = recycle;
    LeaveCriticalSection(&d3d12CriticalSection);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::Recycle(BOOL Wait)
{
    if (Wait)
    {
        Fence(TRUE, &d3d12FenceComplete);
    }
    if (TryEnterCriticalSection(&d3d12CriticalSection) == FALSE)
        return D3D_OK;
    while (d3d12RecycleResourceHead && d3d12RecycleResourceHead->fence <= d3d12FenceComplete)
    {
        auto* recycle = d3d12RecycleResourceHead;
        d3d12RecycleResourceHead = recycle->next;
        if (d3d12RecycleResourceHead == nullptr)
            d3d12RecycleResourceTail = nullptr;

        HeapFree(recycle->type, recycle->handle);
        delete recycle;
    }
    LeaveCriticalSection(&d3d12CriticalSection);
    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
