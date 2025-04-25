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
#include "Direct3DCubeTexture9.h"
#include "Direct3DIndexBuffer9.h"
#include "Direct3DQuery9.h"
#include "Direct3DShader9.h"
#include "Direct3DSurface9.h"
#include "Direct3DSwapChain9.h"
#include "Direct3DTexture9.h"
#include "Direct3DVertexBuffer9.h"
#include "Direct3DVertexDeclaration9.h"
#include "Direct3DVolume9.h"
#include "Direct3DVolumeTexture9.h"

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
Direct3DDevice9::Direct3DDevice9(Direct3D9* pD3D9, UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow, DWORD BehaviorFlags, D3DPRESENT_PARAMETERS* pPresentationParameters, D3DDISPLAYMODEEX* pFullscreenDisplayMode)
{
    d3d9 = pD3D9;
    adapter = Adapter;
    deviceType = DeviceType;
    focusWindow = hFocusWindow;
    behaviorFlag = BehaviorFlags;
    presentationParameters = (*pPresentationParameters);
    if (pFullscreenDisplayMode)
        fullscreenDisplayMode = (*pFullscreenDisplayMode);

    d3d12Device = d3d9->d3d12Device;

    D3D12_COMMAND_QUEUE_DESC queueDesc = {};
    queueDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
    queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    d3d12Device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&d3d12CommandQueue.ref()));
    d3d12Device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&d3d12CommandAllocator.ref()));
    d3d12Device->CreateFence(d3d12FenceCurrent, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&d3d12Fence.ref()));
    d3d12FenceEvent = CreateEventA(nullptr, FALSE, TRUE, nullptr);
    d3d12FenceCurrent++;

    Reset(&presentationParameters);

    static const struct { unsigned char type; char value; } defaultRenderStates[] =
    {
        { D3DRS_ZENABLE,                    D3DZB_TRUE },
        { D3DRS_FILLMODE,                   D3DFILL_SOLID },
        { D3DRS_ZWRITEENABLE,               TRUE },
        { D3DRS_SRCBLEND,                   D3DBLEND_ONE },
        { D3DRS_DESTBLEND,                  D3DBLEND_ZERO },
        { D3DRS_CULLMODE,                   D3DCULL_CCW },
        { D3DRS_ZFUNC,                      D3DCMP_ALWAYS },
        { D3DRS_ALPHABLENDENABLE,           FALSE },
        { D3DRS_STENCILENABLE,              FALSE },
        { D3DRS_STENCILFAIL,                D3DSTENCILOP_KEEP },
        { D3DRS_STENCILZFAIL,               D3DSTENCILOP_KEEP },
        { D3DRS_STENCILPASS,                D3DSTENCILOP_KEEP },
        { D3DRS_STENCILFUNC,                D3DCMP_ALWAYS },
        { D3DRS_STENCILREF,                 0 },
        { D3DRS_STENCILMASK,                -1 },
        { D3DRS_STENCILWRITEMASK,           -1 },
        { D3DRS_CLIPPING,                   TRUE },
        { D3DRS_COLORWRITEENABLE,           0xF },
        { D3DRS_BLENDOP,                    D3DBLENDOP_ADD },
        { D3DRS_SCISSORTESTENABLE,          FALSE },
        { D3DRS_SLOPESCALEDEPTHBIAS,        0 },
        { D3DRS_COLORWRITEENABLE1,          0xF },
        { D3DRS_COLORWRITEENABLE2,          0xF },
        { D3DRS_COLORWRITEENABLE3,          0xF },
        { D3DRS_BLENDFACTOR,                -1 },
        { D3DRS_SEPARATEALPHABLENDENABLE,   FALSE },
        { D3DRS_SRCBLENDALPHA,              D3DBLEND_ONE },
        { D3DRS_DESTBLENDALPHA,             D3DBLEND_ZERO },
        { D3DRS_BLENDOPALPHA,               D3DBLENDOP_ADD },
    };
    for (auto renderState : defaultRenderStates)
    {
        SetRenderState(D3DRENDERSTATETYPE(renderState.type), renderState.value);
    }

    static const struct { unsigned char type; char value; } defaultSamplerStates[] =
    {
        { D3DSAMP_ADDRESSU,     D3DTADDRESS_WRAP },
        { D3DSAMP_ADDRESSV,     D3DTADDRESS_WRAP },
        { D3DSAMP_ADDRESSW,     D3DTADDRESS_WRAP },
        { D3DSAMP_MAGFILTER,    D3DTEXF_POINT },
        { D3DSAMP_MINFILTER,    D3DTEXF_POINT },
        { D3DSAMP_MIPFILTER,    D3DTEXF_NONE },
    };
    for (UINT i = 0; i < 16; ++i)
    {
        for (auto samplerState : defaultSamplerStates)
        {
            SetSamplerState(i, D3DSAMPLERSTATETYPE(samplerState.type), samplerState.value);
        }
    }

    if (d3d12ViewHeap == nullptr)
    {
        D3D12_DESCRIPTOR_HEAP_DESC desc =
        {
            .Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV,
            .NumDescriptors = 65536,
            .Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE,
            .NodeMask = 1,
        };
        d3d12Device->CreateDescriptorHeap(&desc, IID_PPV_ARGS(&d3d12ViewHeap.ref()));
    }
    d3d12ViewHandle = new Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE>[65536]{};
    d3d12ViewHeapAvailable = 65536;
    if (d3d12ViewHeap)
    {
        D3D12_CPU_DESCRIPTOR_HANDLE cpuHandle = d3d12ViewHeap->GetCPUDescriptorHandleForHeapStart();
        D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle = d3d12ViewHeap->GetGPUDescriptorHandleForHeapStart();
        UINT size = d3d12Device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
        for (int i = 0; i < 65536; ++i)
        {
            d3d12ViewHandle[i].left = cpuHandle;
            d3d12ViewHandle[i].right = gpuHandle;
            cpuHandle.ptr += size;
            gpuHandle.ptr += size;
        }
    }
    if (d3d12SamplerHeap == nullptr)
    {
        D3D12_DESCRIPTOR_HEAP_DESC desc =
        {
            .Type = D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER,
            .NumDescriptors = 128,
            .Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE,
            .NodeMask = 1,
        };
        d3d12Device->CreateDescriptorHeap(&desc, IID_PPV_ARGS(&d3d12SamplerHeap.ref()));
    }
    d3d12SamplerHandle = new Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE>[128]{};
    d3d12SamplerPool = new BOOL[128]{};
    if (d3d12SamplerHeap)
    {
        D3D12_CPU_DESCRIPTOR_HANDLE cpuHandle = d3d12SamplerHeap->GetCPUDescriptorHandleForHeapStart();
        D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle = d3d12SamplerHeap->GetGPUDescriptorHandleForHeapStart();
        UINT size = d3d12Device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_SAMPLER);
        for (int i = 0; i < 128; ++i)
        {
            d3d12SamplerHandle[i].left = cpuHandle;
            d3d12SamplerHandle[i].right = gpuHandle;
            cpuHandle.ptr += size;
            gpuHandle.ptr += size;
        }
    }

    rasterizerStateDirty = TRUE;
    SetupRenderState();
    //d3d12CopyRasterizerState = d3d12RasterizerStatePool[rasterizerStateKey];
    //d3d12Device->CreateVertexShader(copyVertexShader, copyVertexShader[6], nullptr, &d3d12CopyVertexShader.ref());
    //d3d12Device->CreatePixelShader(copyPixelShader, copyPixelShader[6], nullptr, &d3d12CopyPixelShader.ref());
}
//------------------------------------------------------------------------------
Direct3DDevice9::~Direct3DDevice9()
{
    delete[] d3d12ViewHandle;
    delete[] d3d12SamplerHandle;
    delete[] d3d12SamplerPool;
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
HRESULT Direct3DDevice9::TestCooperativeLevel()
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
UINT Direct3DDevice9::GetAvailableTextureMem()
{
    DXGI_ADAPTER_DESC desc = {};
    d3d9->dxgiAdapter->GetDesc(&desc);
    return UINT(desc.DedicatedVideoMemory);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::EvictManagedResources()
{
    return D3D_OK;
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
HRESULT Direct3DDevice9::SetCursorProperties(UINT XHotSpot, UINT YHotSpot, IDirect3DSurface9* pCursorBitmap)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
void Direct3DDevice9::SetCursorPosition(int X, int Y, DWORD Flags)
{
}
//------------------------------------------------------------------------------
BOOL Direct3DDevice9::ShowCursor(BOOL bShow)
{
    return FALSE;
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
HRESULT Direct3DDevice9::Reset(D3DPRESENT_PARAMETERS* pPresentationParameters)
{
    return ResetEx(pPresentationParameters, nullptr);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::Present(CONST RECT* pSourceRect, CONST RECT* pDestRect, HWND hDestWindowOverride, CONST RGNDATA* pDirtyRegion)
{
    return PresentEx(pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion, 0);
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
HRESULT Direct3DDevice9::SetDialogBoxMode(BOOL bEnableDialogs)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
void Direct3DDevice9::SetGammaRamp(UINT iSwapChain, DWORD Flags, CONST D3DGAMMARAMP* pRamp)
{
}
//------------------------------------------------------------------------------
void Direct3DDevice9::GetGammaRamp(UINT iSwapChain, D3DGAMMARAMP* pRamp)
{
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
        .SampleDesc = { .Count = 1 },
    };

    if (desc.Format == DXGI_FORMAT_UNKNOWN)
        return D3DERR_WRONGTEXTUREFORMAT;

    ComPtr<ID3D12Resource> d3d12Resource;
    if (d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&d3d12Resource.ref())) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DTexture9> texture = new Direct3DTexture9(this, d3d12Resource);
    if (texture == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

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
        .SampleDesc = { .Count = 1 },
    };

    if (desc.Format == DXGI_FORMAT_UNKNOWN)
        return D3DERR_WRONGTEXTUREFORMAT;

    ComPtr<ID3D12Resource> d3d12Resource;
    if (d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&d3d12Resource.ref())) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DVolumeTexture9> texture = new Direct3DVolumeTexture9(this, d3d12Resource);
    if (texture == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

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
        .SampleDesc = {.Count = 1 },
    };

    if (desc.Format == DXGI_FORMAT_UNKNOWN)
        return D3DERR_WRONGTEXTUREFORMAT;

    ComPtr<ID3D12Resource> d3d12Resource;
    if (d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&d3d12Resource.ref())) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DCubeTexture9> texture = new Direct3DCubeTexture9(this, d3d12Resource);
    if (texture == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    texture->AddRef();
    (*ppCubeTexture) = texture;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool, IDirect3DVertexBuffer9** ppVertexBuffer, HANDLE* pSharedHandle)
{
    D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_UPLOAD };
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
    if (d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&d3d12Resource.ref())) != S_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DVertexBuffer9> buffer = new Direct3DVertexBuffer9(this, d3d12Resource);
    if (buffer == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    buffer->AddRef();
    (*ppVertexBuffer) = buffer;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DIndexBuffer9** ppIndexBuffer, HANDLE* pSharedHandle)
{
    D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_UPLOAD };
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
    if (d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&d3d12Resource.ref())) != S_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DIndexBuffer9> buffer = new Direct3DIndexBuffer9(this, d3d12Resource);
    if (buffer == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    buffer->AddRef();
    (*ppIndexBuffer) = buffer;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateRenderTarget(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, BOOL Lockable, IDirect3DSurface9** ppSurface, HANDLE*
pSharedHandle)
{
    return CreateRenderTargetEx(Width, Height, Format, MultiSample, MultisampleQuality, Lockable, ppSurface, pSharedHandle, 0);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateDepthStencilSurface(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, BOOL Discard, IDirect3DSurface9** ppSurface, HANDLE*
pSharedHandle)
{
    return CreateDepthStencilSurfaceEx(Width, Height, Format, MultiSample, MultisampleQuality, Discard, ppSurface, pSharedHandle, 0);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::UpdateSurface(IDirect3DSurface9* pSourceSurface, CONST RECT* pSourceRect, IDirect3DSurface9* pDestinationSurface, CONST POINT* pDestPoint)
{
    auto sourceSurface = (Direct3DSurface9*)pSourceSurface;
    auto destinationSurface = (Direct3DSurface9*)pDestinationSurface;
    D3D12_TEXTURE_COPY_LOCATION source =
    {
        .pResource = sourceSurface->d3d12Resource,
        .SubresourceIndex = D3D12CalcSubresource(sourceSurface->mipSlice, 0, 1, sourceSurface->mipLevels, 1),
    };
    D3D12_TEXTURE_COPY_LOCATION destination =
    {
        .pResource = destinationSurface->d3d12Resource,
        .SubresourceIndex = D3D12CalcSubresource(destinationSurface->mipSlice, 0, 1, destinationSurface->mipLevels, 1),
    };
    d3d12CommandList->CopyTextureRegion(&destination, 0, 0, 0, &source, nullptr);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::UpdateTexture(IDirect3DBaseTexture9* pSourceTexture, IDirect3DBaseTexture9* pDestinationTexture)
{
    auto sourceTexture = (Direct3DBaseTexture9<IDirect3DBaseTexture9>*)pSourceTexture;
    auto destinationTexture = (Direct3DBaseTexture9<IDirect3DBaseTexture9>*)pDestinationTexture;
    if (Enter() != D3D_OK)
        return D3DERR_NOTAVAILABLE;
    d3d12CommandList->CopyResource(destinationTexture->d3d12Resource, sourceTexture->d3d12Resource);
    Leave();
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
#if 0
    auto sourceSurface = (Direct3DSurface9*)pSourceSurface;
    auto destinationSurface = (Direct3DSurface9*)pDestSurface;

    if (sourceSurface == destinationSurface)
        return D3D_OK;

    if (sourceSurface->d3d12TextureDesc.Width == destinationSurface->d3d12TextureDesc.Width &&
        sourceSurface->d3d12TextureDesc.Height == destinationSurface->d3d12TextureDesc.Height)
    {
        UINT sourceSubresource = D3D11CalcSubresource(sourceSurface->mipSlice, 0, sourceSurface->mipLevels);
        UINT destinationSubresource = D3D11CalcSubresource(destinationSurface->mipSlice, 0, destinationSurface->mipLevels);
        d3d12DeviceContext->CopySubresourceRegion(destinationSurface->d3d12Texture, destinationSubresource, 0, 0, 0, sourceSurface->d3d12Texture, sourceSubresource, nullptr);
        return D3D_OK;
    }

    if (sourceSurface->d3d12ShaderResourceView.ref() == nullptr || destinationSurface->d3d12RenderTargetView.ref() == nullptr)
        return D3D_OK;

#if defined(_DEBUG)
    static ID3D11ShaderResourceView* const dummy[16] = {};
    d3d12DeviceContext->PSSetShaderResources(0, 16, dummy);
#endif
    ID3D11RenderTargetView* views[8] = { destinationSurface->d3d12RenderTargetView.ref() };
    d3d12DeviceContext->OMSetRenderTargets(8, views, nullptr);

    D3D11_VIEWPORT viewport =
    {
        .TopLeftX = 0.5f,
        .TopLeftY = 0.5f,
        .Width = FLOAT(destinationSurface->d3d12TextureDesc.Width),
        .Height = FLOAT(destinationSurface->d3d12TextureDesc.Height),
        .MinDepth = 0.0f,
        .MaxDepth = 1.0f,
    };
    d3d12DeviceContext->RSSetViewports(1, &viewport);

    D3D11_RECT scissorRect =
    {
        .left = 0,
        .top = 0,
        .right = (LONG)destinationSurface->d3d12TextureDesc.Width,
        .bottom = (LONG)destinationSurface->d3d12TextureDesc.Height,
    };
    d3d12DeviceContext->RSSetScissorRects(1, &scissorRect);

    d3d12DeviceContext->OMSetBlendState(nullptr, nullptr, 0xFFFFFFFF);
    d3d12DeviceContext->OMSetDepthStencilState(nullptr, 0);
    d3d12DeviceContext->RSSetState(d3d12CopyRasterizerState);

    d3d12DeviceContext->VSSetShader(d3d12CopyVertexShader, nullptr, 0);
    d3d12DeviceContext->PSSetShader(d3d12CopyPixelShader, nullptr, 0);
    d3d12DeviceContext->PSSetShaderResources(0, 1, &sourceSurface->d3d12ShaderResourceView.ref());
    if (d3d12PrimitiveTopology != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST && d3d12PrimitiveTopology != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP)
    {
        d3d12PrimitiveTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
        d3d12DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    }
    d3d12DeviceContext->Draw(3, 0);
    d3d12DeviceContext->VSSetShader(d3d12VertexShader, nullptr, 0);
    d3d12DeviceContext->PSSetShader(d3d12PixelShader, nullptr, 0);

    renderTargetDirty = TRUE;
    blendStateDirty = TRUE;
    depthStencilStateDirty = TRUE;
    rasterizerStateDirty = TRUE;
    textureDirty = TRUE;
    samplerDirty = TRUE;
#endif
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::ColorFill(IDirect3DSurface9* pSurface, CONST RECT* pRect, D3DCOLOR color)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateOffscreenPlainSurface(UINT Width, UINT Height, D3DFORMAT Format, D3DPOOL Pool, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle)
{
    return CreateOffscreenPlainSurfaceEx(Width, Height, Format, Pool, ppSurface, pSharedHandle, 0);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetRenderTarget(DWORD RenderTargetIndex, IDirect3DSurface9* pRenderTarget)
{
    renderTargets[RenderTargetIndex] = (Direct3DSurface9*)pRenderTarget;
    renderTargetDirty = TRUE;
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
    if (swapChain == nullptr)
        return D3DERR_NOTAVAILABLE;

    UINT index = swapChain->dxgiSwapChain->GetCurrentBackBufferIndex();
    if (d3d12Fence->GetCompletedValue() < swapChain->d3d12Fences[index])
    {
        d3d12Fence->SetEventOnCompletion(swapChain->d3d12Fences[index], d3d12FenceEvent);
        WaitForSingleObjectEx(d3d12FenceEvent, 1000, FALSE);
    }

    d3d12CommandList = swapChain->d3d12CommandLists[index];
    d3d12FenceComplete = swapChain->d3d12Fences[index];
    if (d3d12CommandList == nullptr)
        return D3DERR_NOTAVAILABLE;
    d3d12CommandList->Reset(d3d12CommandAllocator, nullptr);

    ID3D12DescriptorHeap* heaps[] = { d3d12ViewHeap, d3d12SamplerHeap };
    d3d12CommandList->SetDescriptorHeaps(_ARRAYSIZE(heaps), heaps);

    viewportDirty = TRUE;
    scissorDirty = TRUE;
    renderTargetDirty = TRUE;
#if defined(_DEBUG)
    blendStateDirty = TRUE;
    depthStencilStateDirty = TRUE;
    rasterizerStateDirty = TRUE;
    textureDirty = TRUE;
    samplerDirty = TRUE;
#endif
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::EndScene()
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::Clear(DWORD Count, CONST D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z, DWORD Stencil)
{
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
            if (renderTargets[i] == nullptr)
                break;
            if (discard)
            {
                d3d12CommandList->DiscardResource(renderTargets[i]->d3d12Resource, nullptr);
            }
            else
            {
                d3d12CommandList->ClearRenderTargetView(renderTargets[i]->d3d12RenderTargetView.left, colorRGBA, 0, nullptr);
            }
        }
    }
    if (depthStencil && (Flags & (D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL)))
    {
        D3D12_CLEAR_FLAGS clearFlags = D3D12_CLEAR_FLAGS(0);
        clearFlags |= (Flags & D3DCLEAR_ZBUFFER) ? D3D12_CLEAR_FLAG_DEPTH : D3D12_CLEAR_FLAGS(0);
        clearFlags |= (Flags & D3DCLEAR_STENCIL) ? D3D12_CLEAR_FLAG_STENCIL : D3D12_CLEAR_FLAGS(0);
        d3d12CommandList->ClearDepthStencilView(depthStencil->d3d12DepthStencilView.left, clearFlags, Z, UINT8(Stencil), 0, nullptr);
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetTransform(D3DTRANSFORMSTATETYPE State, CONST D3DMATRIX* pMatrix)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetTransform(D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::MultiplyTransform(D3DTRANSFORMSTATETYPE, CONST D3DMATRIX*)
{
    return D3DERR_NOTAVAILABLE;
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
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetViewport(D3DVIEWPORT9* pViewport)
{
    (*pViewport) = viewport;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetMaterial(CONST D3DMATERIAL9* pMaterial)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetMaterial(D3DMATERIAL9* pMaterial)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetLight(DWORD Index, CONST D3DLIGHT9*)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetLight(DWORD Index, D3DLIGHT9*)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::LightEnable(DWORD Index, BOOL Enable)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetLightEnable(DWORD Index, BOOL* pEnable)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetClipPlane(DWORD Index, CONST float* pPlane)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetClipPlane(DWORD Index, float* pPlane)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetRenderState(D3DRENDERSTATETYPE State, DWORD Value)
{
    State = D3DRENDERSTATETYPE(State & 255);
    renderStates[State] = Value;
    switch (State)
    {
    case 0:
        if (Value == MAKEFOURCC('D','S','R','O'))
        {
            renderTargetDirty = TRUE;
            depthStencilReadOnly = TRUE;
            break;
        }
        else if (Value == MAKEFOURCC('D','S','R','W'))
        {
            renderTargetDirty = TRUE;
            depthStencilReadOnly = FALSE;
        }
        break;
    case D3DRS_SRCBLEND:
    case D3DRS_DESTBLEND:
    case D3DRS_ALPHABLENDENABLE:
    case D3DRS_COLORWRITEENABLE:
    case D3DRS_BLENDOP:
    case D3DRS_SEPARATEALPHABLENDENABLE:
    case D3DRS_SRCBLENDALPHA:
    case D3DRS_DESTBLENDALPHA:
        to<void>(&blendStateKey, renderStates, State, Value);
        blendStateDirty = TRUE;
        break;
    case D3DRS_ZENABLE:
    case D3DRS_ZWRITEENABLE:
    case D3DRS_ZFUNC:
    case D3DRS_STENCILENABLE:
    case D3DRS_STENCILPASS:
    case D3DRS_STENCILFUNC:
    case D3DRS_STENCILREF:
    case D3DRS_STENCILWRITEMASK:
        to<void>(&depthStencilStateKey, renderStates, State, Value);
        depthStencilStateDirty = TRUE;
        break;
    case D3DRS_FILLMODE:
    case D3DRS_CULLMODE:
    case D3DRS_SCISSORTESTENABLE:
        to<void>(&rasterizerStateKey, renderStates, State, Value);
        rasterizerStateDirty = TRUE;
        break;
    case D3DRS_SLOPESCALEDEPTHBIAS:
        to<void>(&rasterizerStateKey, renderStates, State, Value);
        slopeScaledDepthBiasDirty = TRUE;
        break;
    default:
        break;
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetRenderState(D3DRENDERSTATETYPE State, DWORD* pValue)
{
    State = D3DRENDERSTATETYPE(State & 255);
    (*pValue) = renderStates[State];
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateStateBlock(D3DSTATEBLOCKTYPE Type, IDirect3DStateBlock9** ppSB)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::BeginStateBlock()
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::EndStateBlock(IDirect3DStateBlock9** ppSB)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetClipStatus(CONST D3DCLIPSTATUS9* pClipStatus)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetClipStatus(D3DCLIPSTATUS9* pClipStatus)
{
    return D3DERR_NOTAVAILABLE;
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
    D3D12_GPU_DESCRIPTOR_HANDLE d3d12ShaderResourceView = texture ? texture->d3d12ShaderResourceView : D3D12_GPU_DESCRIPTOR_HANDLE{};

    Stage = DWORD(Stage & 0xF);
    pixelTextures[Stage] = pTexture;
    d3d12Textures[Stage] = d3d12ShaderResourceView;
    textureDirty = TRUE;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD* pValue)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD* pValue)
{
    Sampler = DWORD(Sampler & 0xF);
    Type = D3DSAMPLERSTATETYPE(Type & 0xF);
    (*pValue) = samplers[Sampler][Type];
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value)
{
    Sampler = DWORD(Sampler & 0xF);
    Type = D3DSAMPLERSTATETYPE(Type & 0xF);
    samplers[Sampler][Type] = Value;
    to<void>(&samplerKeys[Sampler], samplers[Sampler], Type, Value);
    samplerDirty |= (1 << Sampler);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::ValidateDevice(DWORD* pNumPasses)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetPaletteEntries(UINT PaletteNumber, CONST PALETTEENTRY* pEntries)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetPaletteEntries(UINT PaletteNumber, PALETTEENTRY* pEntries)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetCurrentTexturePalette(UINT PaletteNumber)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetCurrentTexturePalette(UINT* PaletteNumber)
{
    return D3DERR_NOTAVAILABLE;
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
HRESULT Direct3DDevice9::SetSoftwareVertexProcessing(BOOL bSoftware)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
BOOL Direct3DDevice9::GetSoftwareVertexProcessing()
{
    return FALSE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetNPatchMode(float nSegments)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
float Direct3DDevice9::GetNPatchMode()
{
    return 1.0f;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount)
{
    //if (d3d12VertexShader == nullptr)
    //    return D3DERR_NOTAVAILABLE;

    SetupRenderState();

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
    //if (d3d12VertexShader == nullptr)
    //    return D3DERR_NOTAVAILABLE;

    SetupRenderState();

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
HRESULT Direct3DDevice9::DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex, UINT NumVertices, UINT PrimitiveCount, CONST void* pIndexData, D3DFORMAT IndexDataFormat, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::ProcessVertices(UINT SrcStartIndex, UINT DestIndex, UINT VertexCount, IDirect3DVertexBuffer9* pDestBuffer, IDirect3DVertexDeclaration9* pVertexDecl, DWORD Flags)
{
    return D3DERR_NOTAVAILABLE;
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
HRESULT Direct3DDevice9::SetFVF(DWORD FVF)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetFVF(DWORD* pFVF)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateVertexShader(CONST DWORD* pFunction, IDirect3DVertexShader9** ppShader)
{
    Direct3DShader9* shader = new Direct3DShader9(pFunction);
    if (shader == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    shader->AddRef();
    (*ppShader) = (IDirect3DVertexShader9*)shader;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetVertexShader(IDirect3DVertexShader9* pShader)
{
    d3d12VertexShader = (Direct3DShader9*)pShader;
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
        d3d12VertexConstantSize = d3d12VertexConstantSize ? d3d12VertexConstantSize * 2 : 256;
        d3d12VertexConstantOffset = 0;

        if (d3d12VertexConstant)
        {
            d3d12VertexConstant = nullptr;
            d3d12VertexConstantCurrent = nullptr;
            d3d12VertexConstants[constantIndex].right->Unmap(0, nullptr);
        }

        D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_UPLOAD };
        D3D12_RESOURCE_DESC resourceDesc =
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
            ViewFree(d3d12VertexConstants[i].left);
            d3d12VertexConstants[i].right = nullptr;

            d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &resourceDesc, D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&d3d12VertexConstants[i].right.ref()));
            if (d3d12VertexConstants[i].right == nullptr)
                continue;
            ViewAlloc(d3d12VertexConstants[i].left);

            D3D12_CONSTANT_BUFFER_VIEW_DESC viewDesc = {};
            viewDesc.BufferLocation = d3d12VertexConstants[i].right->GetGPUVirtualAddress();
            viewDesc.SizeInBytes = UINT(resourceDesc.Width);
            d3d12Device->CreateConstantBufferView(&viewDesc, d3d12VertexConstants[i].left.left);
        }
    }

    if (d3d12VertexConstantCurrent == nullptr)
    {
        if (d3d12VertexConstant == nullptr && d3d12VertexConstants[constantIndex].right)
        {
            d3d12VertexConstants[constantIndex].right->Map(0, nullptr, &d3d12VertexConstant);
        }
        if (d3d12VertexConstant)
        {
            d3d12VertexConstantCurrent = (__m128*)d3d12VertexConstant + d3d12VertexConstantOffset;
        }
    }

    if (d3d12VertexConstantCurrent)
    {
        __m128* source = (__m128*)pConstantData;
        __m128* target = (__m128*)d3d12VertexConstantCurrent + StartRegister;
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
HRESULT Direct3DDevice9::GetVertexShaderConstantF(UINT StartRegister, float* pConstantData, UINT Vector4fCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetVertexShaderConstantI(UINT StartRegister, CONST int* pConstantData, UINT Vector4iCount)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetVertexShaderConstantI(UINT StartRegister, int* pConstantData, UINT Vector4iCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetVertexShaderConstantB(UINT StartRegister, CONST BOOL* pConstantData, UINT BoolCount)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetVertexShaderConstantB(UINT StartRegister, BOOL* pConstantData, UINT BoolCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetStreamSource(UINT StreamNumber, IDirect3DVertexBuffer9* pStreamData, UINT OffsetInBytes, UINT Stride)
{
    StreamNumber = UINT(StreamNumber & 0x7);
    vertexBuffers[StreamNumber] = (Direct3DVertexBuffer9*)pStreamData;
    vertexBufferOffsets[StreamNumber] = OffsetInBytes;
    vertexBufferStrides[StreamNumber] = Stride;

    D3D12_VERTEX_BUFFER_VIEW d3d12VertexBufferView =
    {
        .BufferLocation = vertexBuffers[StreamNumber] ? vertexBuffers[StreamNumber]->d3d12ResourceAddress + OffsetInBytes : 0,
        .SizeInBytes = vertexBuffers[StreamNumber] ? UINT(vertexBuffers[StreamNumber]->d3d12ResourceDesc.Width) : 0,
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

    D3D12_INDEX_BUFFER_VIEW d3d12IndexBufferView =
    {
        .BufferLocation = indexBuffer ? indexBuffer->d3d12ResourceAddress : 0,
        .SizeInBytes = indexBuffer ? UINT(indexBuffer->d3d12ResourceDesc.Width) : 0,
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
    Direct3DShader9* shader = new Direct3DShader9(pFunction);
    if (shader == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    shader->AddRef();
    (*ppShader) = (IDirect3DPixelShader9*)shader;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetPixelShader(IDirect3DPixelShader9* pShader)
{
    d3d12PixelShader = (Direct3DShader9*)pShader;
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
        d3d12PixelConstantSize = d3d12PixelConstantSize ? d3d12PixelConstantSize * 2 : 256;
        d3d12PixelConstantOffset = 0;

        if (d3d12PixelConstant)
        {
            d3d12PixelConstant = nullptr;
            d3d12PixelConstantCurrent = nullptr;
            d3d12PixelConstants[constantIndex].right->Unmap(0, nullptr);
        }

        D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_UPLOAD };
        D3D12_RESOURCE_DESC resourceDesc =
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
            ViewFree(d3d12PixelConstants[i].left);
            d3d12PixelConstants[i].right = nullptr;

            d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &resourceDesc, D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&d3d12PixelConstants[i].right.ref()));
            if (d3d12PixelConstants[i].right == nullptr)
                continue;
            ViewAlloc(d3d12PixelConstants[i].left);

            D3D12_CONSTANT_BUFFER_VIEW_DESC viewDesc = {};
            viewDesc.BufferLocation = d3d12PixelConstants[i].right->GetGPUVirtualAddress();
            viewDesc.SizeInBytes = UINT(resourceDesc.Width);
            d3d12Device->CreateConstantBufferView(&viewDesc, d3d12PixelConstants[i].left.left);
        }
    }

    if (d3d12PixelConstantCurrent == nullptr)
    {
        if (d3d12PixelConstant == nullptr && d3d12PixelConstants[constantIndex].right)
        {
            d3d12PixelConstants[constantIndex].right->Map(0, nullptr, &d3d12PixelConstant);
        }
        if (d3d12PixelConstant)
        {
            d3d12PixelConstantCurrent = (__m128*)d3d12PixelConstant + d3d12PixelConstantOffset;
        }
    }

    if (d3d12PixelConstantCurrent)
    {
        __m128* source = (__m128*)pConstantData;
        __m128* target = (__m128*)d3d12PixelConstantCurrent + StartRegister;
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
HRESULT Direct3DDevice9::GetPixelShaderConstantF(UINT StartRegister, float* pConstantData, UINT Vector4fCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetPixelShaderConstantI(UINT StartRegister, CONST int* pConstantData, UINT Vector4iCount)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetPixelShaderConstantI(UINT StartRegister, int* pConstantData, UINT Vector4iCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetPixelShaderConstantB(UINT StartRegister, CONST BOOL* pConstantData, UINT BoolCount)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetPixelShaderConstantB(UINT StartRegister, BOOL* pConstantData, UINT BoolCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::DrawRectPatch(UINT Handle, CONST float* pNumSegs, CONST D3DRECTPATCH_INFO* pRectPatchInfo)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::DrawTriPatch(UINT Handle, CONST float* pNumSegs, CONST D3DTRIPATCH_INFO* pTriPatchInfo)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::DeletePatch(UINT Handle)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateQuery(D3DQUERYTYPE Type, IDirect3DQuery9** ppQuery)
{
    D3D12_QUERY_HEAP_DESC desc =
    {
        .Type = D3D12_QUERY_HEAP_TYPE_OCCLUSION,
        .Count = 1,
    };

    D3D12_QUERY_TYPE d3d12Type = to<D3D12_QUERY_TYPE>(Type);
    if (d3d12Type == D3D12_QUERY_TYPE(-1))
        return D3DERR_NOTAVAILABLE;

    ComPtr<ID3D12QueryHeap> d3d12Query;
    if (d3d12Device->CreateQueryHeap(&desc, IID_PPV_ARGS(&d3d12Query.ref())) != S_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DQuery9> query = new Direct3DQuery9(this, d3d12Query, Type, d3d12Type);
    if (query == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    query->AddRef();
    (*ppQuery) = query;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetConvolutionMonoKernel(UINT width, UINT height, float* rows, float* columns)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::ComposeRects(IDirect3DSurface9* pSrc, IDirect3DSurface9* pDst, IDirect3DVertexBuffer9* pSrcRectDescs, UINT NumRects, IDirect3DVertexBuffer9* pDstRectDescs, D3DCOMPOSERECTSOP Operation, int Xoffset, int Yoffset)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::PresentEx(CONST RECT* pSourceRect, CONST RECT* pDestRect, HWND hDestWindowOverride, CONST RGNDATA* pDirtyRegion, DWORD dwFlags)
{
    if (swapChain == nullptr)
        return D3DERR_NOTAVAILABLE;

    UINT index = swapChain->dxgiSwapChain->GetCurrentBackBufferIndex();
    swapChain->backBuffers[index]->Barrier(d3d12CommandList, D3D12_RESOURCE_STATE_PRESENT);
    swapChain->d3d12Fences[index] = d3d12FenceCurrent;
    d3d12CommandQueue->Signal(d3d12Fence, d3d12FenceCurrent);
    d3d12FenceCurrent++;

    d3d12CommandList->Close();
    d3d12CommandQueue->ExecuteCommandLists(1, (ID3D12CommandList**)&d3d12CommandList.ref());
    d3d12CommandList = nullptr;

    HRESULT result = swapChain->Present(pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion, dwFlags);
    if (result == DXGI_ERROR_DEVICE_REMOVED)
    {
        if (presentDeviceRemoved == false)
        {
            presentDeviceRemoved = true;

            const char* text;
            HRESULT reason = d3d12Device->GetDeviceRemovedReason();
            switch (reason)
            {
            case S_OK:
                text = "S_OK";
                break;
            case DXGI_ERROR_DEVICE_HUNG:
                text = "DXGI_ERROR_DEVICE_HUNG";
                break;
            case DXGI_ERROR_DEVICE_REMOVED:
                text = "DXGI_ERROR_DEVICE_REMOVED";
                break;
            case DXGI_ERROR_DEVICE_RESET:
                text = "DXGI_ERROR_DEVICE_RESET";
                break;
            case DXGI_ERROR_DRIVER_INTERNAL_ERROR:
                text = "DXGI_ERROR_DRIVER_INTERNAL_ERROR";
                break;
            case DXGI_ERROR_INVALID_CALL:
                text = "DXGI_ERROR_INVALID_CALL";
                break;
            default:
                text = "Unknown";
                break;
            }

            D3DADAPTER_IDENTIFIER9 identifier = {};
            d3d9->GetAdapterIdentifier(0, 0, &identifier);

            char* message = (char*)malloc(1024);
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
            free(message);
        }
    }
    return result;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetGPUThreadPriority(INT* pPriority)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetGPUThreadPriority(INT Priority)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::WaitForVBlank(UINT iSwapChain)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CheckResourceResidency(IDirect3DResource9** pResourceArray, UINT32 NumResources)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetMaximumFrameLatency(UINT MaxLatency)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetMaximumFrameLatency(UINT* pMaxLatency)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CheckDeviceState(HWND hDestinationWindow)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateRenderTargetEx(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, BOOL Lockable, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle, DWORD Usage)
{
    D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_DEFAULT };
    D3D12_RESOURCE_DESC desc =
    {
        .Width = Width,
        .Height = Height,
        .DepthOrArraySize = 1,
        .MipLevels = 1,
        .Format = to<DXGI_FORMAT>(Format),
        .SampleDesc = { .Count = 1 },
        .Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET,
    };

    if (desc.Format == DXGI_FORMAT_UNKNOWN)
        return D3DERR_WRONGTEXTUREFORMAT;

    ComPtr<ID3D12Resource> d3d12Resource;
    if (d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&d3d12Resource.ref())) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DSurface9> surface = new Direct3DSurface9(this, d3d12Resource);
    if (surface == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    surface->AddRef();
    (*ppSurface) = surface;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateOffscreenPlainSurfaceEx(UINT Width, UINT Height, D3DFORMAT Format, D3DPOOL Pool, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle, DWORD Usage)
{
    return CreateRenderTargetEx(Width, Height, Format, D3DMULTISAMPLE_NONMASKABLE, 0, TRUE, ppSurface, pSharedHandle, Usage);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateDepthStencilSurfaceEx(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, BOOL Discard, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle, DWORD Usage)
{
    D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_DEFAULT };
    D3D12_RESOURCE_DESC desc =
    {
        .Width = Width,
        .Height = Height,
        .DepthOrArraySize = 1,
        .MipLevels = 1,
        .Format = to<DXGI_FORMAT>(Format),
        .SampleDesc = { .Count = 1 },
        .Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL,
    };

    if (desc.Format == DXGI_FORMAT_UNKNOWN)
        return D3DERR_WRONGTEXTUREFORMAT;

    ComPtr<ID3D12Resource> d3d12Resource;
    if (d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&d3d12Resource.ref())) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DSurface9> surface = new Direct3DSurface9(this, d3d12Resource);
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

    d3d12CommandQueue->Signal(d3d12Fence, d3d12FenceCurrent);
    d3d12Fence->SetEventOnCompletion(d3d12FenceCurrent, d3d12FenceEvent);
    WaitForSingleObjectEx(d3d12FenceEvent, 1000, FALSE);
    d3d12FenceCurrent++;

    for (DWORD i = 0; i < 8; ++i)
        renderTargets[i] = nullptr;
    depthStencil = nullptr;

    if (swapChain && swapChain->Reset(pPresentationParameters) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;
    if (swapChain == nullptr && CreateAdditionalSwapChain(pPresentationParameters, (IDirect3DSwapChain9**)&swapChain) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    D3DSURFACE_DESC desc = {};
    swapChain->backBuffers[0]->GetDesc(&desc);
    CreateDepthStencilSurfaceEx(desc.Width, desc.Height, D3DFMT_D24S8, D3DMULTISAMPLE_NONMASKABLE, 0, FALSE, (IDirect3DSurface9**)&swapChain->depthStencil.ref(), nullptr, 0);

    SetRenderTarget(0, swapChain->backBuffers[0]);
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
HRESULT Direct3DDevice9::Enter()
{
    if (d3d12ThreadID == GetCurrentThreadId())
        return D3D_OK;

    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::Leave()
{
    if (d3d12ThreadID == GetCurrentThreadId())
        return D3D_OK;

    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetupRenderState()
{
    if (renderTargetDirty)
    {
        renderTargetDirty = FALSE;

        UINT64 width = 0;
        UINT height = 0;
        D3D12_CPU_DESCRIPTOR_HANDLE rtv[8] = {};
        D3D12_CPU_DESCRIPTOR_HANDLE dsv = {};
        for (DWORD i = 0; i < 8; ++i)
        {
            if (renderTargets[i] == nullptr)
                break;
            renderTargets[i]->Barrier(d3d12CommandList, D3D12_RESOURCE_STATE_RENDER_TARGET);
            width = renderTargets[i]->d3d12ResourceDesc.Width;
            height = renderTargets[i]->d3d12ResourceDesc.Height;
            rtv[i] = renderTargets[i]->d3d12RenderTargetView.left;
        }
        switch (NULL) case NULL:
        {
            if (depthStencil == nullptr)
                break;
            if (width != 0 && depthStencil->d3d12ResourceDesc.Width != width)
                break;
            if (height != 0 && depthStencil->d3d12ResourceDesc.Height != height)
                break;
            width = depthStencil->d3d12ResourceDesc.Width;
            height = depthStencil->d3d12ResourceDesc.Height;
            dsv = depthStencilReadOnly ? depthStencil->d3d12DepthStencilViewReadOnly.left : depthStencil->d3d12DepthStencilView.left;
            break;
        }

        d3d12CommandList->OMSetRenderTargets(8, rtv, TRUE, &dsv);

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

        if (scissorDirty == FALSE)
        {
            RECT scissorRect =
            {
                .right = LONG(width),
                .bottom = LONG(height),
            };
            SetScissorRect(&scissorRect);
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

        d3d12CommandList->RSSetScissorRects(1, &d3d12ScissorRect);
    }

    UINT block = 4096;

    if (d3d12VertexConstantCurrent)
    {
        d3d12VertexConstantCurrent = nullptr;
#if defined(_DEBUG) || defined(_RELEASE)
        d3d12VertexConstant = nullptr;
        d3d12VertexConstants[constantIndex].right->Unmap(0, nullptr);
#endif
        d3d12CommandList->SetGraphicsRootDescriptorTable(Direct3D9::INDEX_CONSTANT_VERTEX, d3d12VertexConstants[constantIndex].left.right);
        d3d12VertexConstantOffset += (d3d12VertexConstantWrite + 15) & ~15;
        d3d12VertexConstantWrite = 0;
    }
    if (d3d12PixelConstantCurrent)
    {
        d3d12PixelConstantCurrent = nullptr;
#if defined(_DEBUG) || defined(_RELEASE)
        d3d12PixelConstant = nullptr;
        d3d12PixelConstants[constantIndex].right->Unmap(0, nullptr);
#endif
        d3d12CommandList->SetGraphicsRootDescriptorTable(Direct3D9::INDEX_CONSTANT_PIXEL, d3d12PixelConstants[constantIndex].left.right);
        d3d12PixelConstantOffset += (d3d12PixelConstantWrite + 15) & ~15;
        d3d12PixelConstantWrite = 0;
    }

    if (textureDirty)
    {
        textureDirty = FALSE;

        for (UINT i = 0; i < 16; ++i)
        {
            D3D12_GPU_DESCRIPTOR_HANDLE handle = d3d12Textures[i];
            if (handle.ptr == 0)
                break;

            d3d12CommandList->SetGraphicsRootDescriptorTable(Direct3D9::INDEX_TEXTURE_PIXEL + i, handle);
        }
    }

    if (textureDirty)
    {
        textureDirty = FALSE;

        do
        {
            DWORD i = 0;
            BitScanForward(&i, samplerDirty);
            samplerDirty &= ~(1 << i);

            BYTE key = samplerKeys[i];
            if (d3d12SamplerPool[key] == FALSE)
            {
                d3d12SamplerPool[key] = TRUE;
                D3D12_SAMPLER_DESC desc = to<D3D12_SAMPLER_DESC>(key);
                d3d12Device->CreateSampler(&desc, d3d12SamplerHandle[key].left);
            }

            d3d12Samplers[i] = d3d12SamplerHandle[key].right;
        } while (samplerDirty);

        for (UINT i = 0; i < 16; ++i)
        {
            D3D12_GPU_DESCRIPTOR_HANDLE handle = d3d12Samplers[i];
            if (handle.ptr == 0)
                break;

            d3d12CommandList->SetGraphicsRootDescriptorTable(Direct3D9::INDEX_SAMPLE_PIXEL + i, handle);
        }
    }
#if 0
    if (blendStateDirty)
    {
        blendStateDirty = FALSE;

        WORD key = blendStateKey;
        if (d3d12BlendStatePool[key] == nullptr)
        {
            D3D11_BLEND_DESC desc = to<D3D11_BLEND_DESC>(key);
            d3d12Device->CreateBlendState(&desc, &d3d12BlendStatePool[key].ref());
        }

        d3d12DeviceContext->OMSetBlendState(d3d12BlendStatePool[key], nullptr, 0xFFFFFFFF);
    }

    if (depthStencilStateDirty)
    {
        depthStencilStateDirty = FALSE;

        BYTE key = depthStencilStateKey;
        if (d3d12DepthStencilPool[key] == nullptr)
        {
            D3D11_DEPTH_STENCIL_DESC desc = to<D3D11_DEPTH_STENCIL_DESC>(key);
            d3d12Device->CreateDepthStencilState(&desc, &d3d12DepthStencilPool[key].ref());
        }

        d3d12DeviceContext->OMSetDepthStencilState(d3d12DepthStencilPool[key], renderStates[D3DRS_STENCILREF]);
    }

    if (rasterizerStateDirty)
    {
        rasterizerStateDirty = FALSE;

        char key = rasterizerStateKey;
        if (slopeScaledDepthBiasDirty)
        {
            slopeScaledDepthBiasDirty = FALSE;
            if (d3d12RasterizerStatePool[key])
            {
                D3D11_RASTERIZER_DESC desc;
                d3d12RasterizerStatePool[key]->GetDesc(&desc);
                if (desc.SlopeScaledDepthBias != *(FLOAT*)&renderStates[D3DRS_SLOPESCALEDEPTHBIAS])
                {
                    d3d12RasterizerStatePool[key] = nullptr;
                }
            }
        }
        if (d3d12RasterizerStatePool[key] == nullptr)
        {
            D3D11_RASTERIZER_DESC desc = to<D3D11_RASTERIZER_DESC>(key);
            desc.SlopeScaledDepthBias = *(FLOAT*)&renderStates[D3DRS_SLOPESCALEDEPTHBIAS];
            d3d12Device->CreateRasterizerState(&desc, &d3d12RasterizerStatePool[key].ref());
        }

        d3d12DeviceContext->RSSetState(d3d12RasterizerStatePool[key]);
    }
#endif
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::FlushShaderConstant()
{
    if (d3d12VertexConstant)
    {
        d3d12VertexConstant = nullptr;
        d3d12VertexConstants[constantIndex].right->Unmap(0, nullptr);
    }
    if (d3d12PixelConstant)
    {
        d3d12PixelConstant = nullptr;
        d3d12PixelConstants[constantIndex].right->Unmap(0, nullptr);
    }
    d3d12VertexConstantCurrent = nullptr;
    d3d12PixelConstantCurrent = nullptr;
    d3d12VertexConstantOffset = 0;
    d3d12PixelConstantOffset = 0;
    d3d12VertexConstantWrite = 0;
    d3d12PixelConstantWrite = 0;
    frame++;
    constantIndex = frame & 0x3;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::ViewAlloc(Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE>& Handle)
{
    if (d3d12ViewHeapAvailable == 0)
        return D3DERR_OUTOFVIDEOMEMORY;
    d3d12ViewHeapAvailable--;
    Handle = d3d12ViewHandle[d3d12ViewHeapAvailable];
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::ViewFree(Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE> Handle)
{
    if (Handle.left.ptr == 0 || Handle.right.ptr == 0)
        return D3D_OK;
    if (d3d12ViewHeapAvailable >= 65536)
        return D3DERR_INVALIDCALL;
    d3d12ViewHandle[d3d12ViewHeapAvailable] = Handle;
    d3d12ViewHeapAvailable++;
    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
