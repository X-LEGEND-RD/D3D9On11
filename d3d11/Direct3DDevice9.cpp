//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <stdio.h>
#include <d3d11_1.h>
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

//------------------------------------------------------------------------------
namespace d3d11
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

    ComPtr<ID3D11DeviceContext> d3d11DeviceContext;
    d3d11Device = d3d9->d3d11Device;
    d3d11Device->GetImmediateContext(&d3d11DeviceContext.ref());
    d3d11DeviceContext->QueryInterface(IID_PPV_ARGS(&this->d3d11DeviceContext.ref()));

    d3d11ThreadID = GetCurrentThreadId();
    d3d11Device->QueryInterface(IID_PPV_ARGS(&d3d11Multithread.ref()));
    if (d3d11Multithread)
        d3d11Multithread->SetMultithreadProtected(TRUE);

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

    d3d11BlendStatePool = new ComPtr<ID3D11BlendState>[32768];
    d3d11DepthStencilPool = new ComPtr<ID3D11DepthStencilState>[256];
    d3d11RasterizerStatePool = new ComPtr<ID3D11RasterizerState>[32];
    d3d11SamplerPool = new ComPtr<ID3D11SamplerState>[128];

    rasterizerStateDirty = TRUE;
    SetupRenderState();
    d3d11CopyRasterizerState = d3d11RasterizerStatePool[rasterizerStateKey];
    d3d11Device->CreateVertexShader(copyVertexShader, copyVertexShader[6], nullptr, &d3d11CopyVertexShader.ref());
    d3d11Device->CreatePixelShader(copyPixelShader, copyPixelShader[6], nullptr, &d3d11CopyPixelShader.ref());
}
//------------------------------------------------------------------------------
Direct3DDevice9::~Direct3DDevice9()
{
    delete[] d3d11BlendStatePool;
    delete[] d3d11DepthStencilPool;
    delete[] d3d11RasterizerStatePool;
    delete[] d3d11SamplerPool;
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
    D3D11_TEXTURE2D_DESC desc =
    {
        .Width = Width,
        .Height = Height,
        .MipLevels = Levels,
        .ArraySize = 1,
        .Format = to<DXGI_FORMAT>(Format),
        .SampleDesc =
        {
            .Count = 1,
        },
        .Usage = to<D3D11_USAGE>(Usage, Pool),
        .BindFlags = (UINT)to<D3D11_BIND_FLAG>(Usage, Pool),
        .CPUAccessFlags = (UINT)to<D3D11_CPU_ACCESS_FLAG>(Usage, Pool),
    };

    if (desc.Format == DXGI_FORMAT_UNKNOWN)
        return D3DERR_WRONGTEXTUREFORMAT;

    ComPtr<ID3D11Texture2D> d3d11Texture;
    if (d3d11Device->CreateTexture2D(&desc, nullptr, &d3d11Texture.ref()) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DTexture9> texture = new Direct3DTexture9(this, d3d11Texture);
    if (texture == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    texture->AddRef();
    (*ppTexture) = texture;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateVolumeTexture(UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DVolumeTexture9** ppVolumeTexture, HANDLE* pSharedHandle)
{
    D3D11_TEXTURE3D_DESC desc =
    {
        .Width = Width,
        .Height = Height,
        .Depth = Depth,
        .MipLevels = Levels,
        .Format = to<DXGI_FORMAT>(Format),
        .Usage = to<D3D11_USAGE>(Usage, Pool),
        .BindFlags = (UINT)to<D3D11_BIND_FLAG>(Usage, Pool),
        .CPUAccessFlags = (UINT)to<D3D11_CPU_ACCESS_FLAG>(Usage, Pool),
    };

    if (desc.Format == DXGI_FORMAT_UNKNOWN)
        return D3DERR_WRONGTEXTUREFORMAT;

    ComPtr<ID3D11Texture3D> d3d11Texture;
    if (d3d11Device->CreateTexture3D(&desc, nullptr, &d3d11Texture.ref()) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DVolumeTexture9> texture = new Direct3DVolumeTexture9(this, d3d11Texture);
    if (texture == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    texture->AddRef();
    (*ppVolumeTexture) = texture;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateCubeTexture(UINT EdgeLength, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DCubeTexture9** ppCubeTexture, HANDLE* pSharedHandle)
{
    D3D11_TEXTURE2D_DESC desc =
    {
        .Width = EdgeLength,
        .Height = EdgeLength,
        .MipLevels = Levels,
        .ArraySize = 6,
        .Format = to<DXGI_FORMAT>(Format),
        .SampleDesc =
        {
            .Count = 1,
        },
        .Usage = to<D3D11_USAGE>(Usage, Pool),
        .BindFlags = (UINT)to<D3D11_BIND_FLAG>(Usage, Pool),
        .CPUAccessFlags = (UINT)to<D3D11_CPU_ACCESS_FLAG>(Usage, Pool),
        .MiscFlags = D3D11_RESOURCE_MISC_TEXTURECUBE,
    };

    if (desc.Format == DXGI_FORMAT_UNKNOWN)
        return D3DERR_WRONGTEXTUREFORMAT;

    ComPtr<ID3D11Texture2D> d3d11Texture;
    if (d3d11Device->CreateTexture2D(&desc, nullptr, &d3d11Texture.ref()) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DCubeTexture9> texture = new Direct3DCubeTexture9(this, d3d11Texture);
    if (texture == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    texture->AddRef();
    (*ppCubeTexture) = texture;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool, IDirect3DVertexBuffer9** ppVertexBuffer, HANDLE* pSharedHandle)
{
    D3D11_BUFFER_DESC desc =
    {
        .ByteWidth = Length,
        .Usage = D3D11_USAGE_DYNAMIC,
        .BindFlags = D3D11_BIND_VERTEX_BUFFER,
        .CPUAccessFlags = D3D11_CPU_ACCESS_WRITE,
    };

    ComPtr<ID3D11Buffer> d3d11Buffer;
    if (d3d11Device->CreateBuffer(&desc, nullptr, &d3d11Buffer.ref()) != S_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DVertexBuffer9> buffer = new Direct3DVertexBuffer9(this, d3d11Buffer);
    if (buffer == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    buffer->AddRef();
    (*ppVertexBuffer) = buffer;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DIndexBuffer9** ppIndexBuffer, HANDLE* pSharedHandle)
{
    D3D11_BUFFER_DESC desc =
    {
        .ByteWidth = Length,
        .Usage = D3D11_USAGE_DYNAMIC,
        .BindFlags = D3D11_BIND_INDEX_BUFFER,
        .CPUAccessFlags = D3D11_CPU_ACCESS_WRITE,
    };

    ComPtr<ID3D11Buffer> d3d11Buffer;
    if (d3d11Device->CreateBuffer(&desc, nullptr, &d3d11Buffer.ref()) != S_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DIndexBuffer9> buffer = new Direct3DIndexBuffer9(this, d3d11Buffer);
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
    UINT sourceSubresource = D3D11CalcSubresource(sourceSurface->mipSlice, 0, sourceSurface->mipLevels);
    UINT destinationSubresource = D3D11CalcSubresource(destinationSurface->mipSlice, 0, destinationSurface->mipLevels);
    d3d11DeviceContext->CopySubresourceRegion(destinationSurface->d3d11Texture, destinationSubresource, 0, 0, 0, sourceSurface->d3d11Texture, sourceSubresource, nullptr);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::UpdateTexture(IDirect3DBaseTexture9* pSourceTexture, IDirect3DBaseTexture9* pDestinationTexture)
{
    auto sourceTexture = (Direct3DBaseTexture9<IDirect3DBaseTexture9>*)pSourceTexture;
    auto destinationTexture = (Direct3DBaseTexture9<IDirect3DBaseTexture9>*)pDestinationTexture;
    if (Enter() != S_OK)
        return D3DERR_NOTAVAILABLE;
    d3d11DeviceContext->CopyResource(destinationTexture->d3d11Resource, sourceTexture->d3d11Resource);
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
    auto sourceSurface = (Direct3DSurface9*)pSourceSurface;
    auto destinationSurface = (Direct3DSurface9*)pDestSurface;

    if (sourceSurface == destinationSurface)
        return D3D_OK;

    if (sourceSurface->d3d11TextureDesc.Width == destinationSurface->d3d11TextureDesc.Width &&
        sourceSurface->d3d11TextureDesc.Height == destinationSurface->d3d11TextureDesc.Height)
    {
        UINT sourceSubresource = D3D11CalcSubresource(sourceSurface->mipSlice, 0, sourceSurface->mipLevels);
        UINT destinationSubresource = D3D11CalcSubresource(destinationSurface->mipSlice, 0, destinationSurface->mipLevels);
        d3d11DeviceContext->CopySubresourceRegion(destinationSurface->d3d11Texture, destinationSubresource, 0, 0, 0, sourceSurface->d3d11Texture, sourceSubresource, nullptr);
        return D3D_OK;
    }

    if (sourceSurface->d3d11ShaderResourceView.ref() == nullptr || destinationSurface->d3d11RenderTargetView.ref() == nullptr)
        return D3D_OK;

#if defined(_DEBUG)
    static ID3D11ShaderResourceView* const dummy[16] = {};
    d3d11DeviceContext->PSSetShaderResources(0, 16, dummy);
#endif
    ID3D11RenderTargetView* views[8] = { destinationSurface->d3d11RenderTargetView.ref() };
    d3d11DeviceContext->OMSetRenderTargets(8, views, nullptr);

    D3D11_VIEWPORT viewport =
    {
        .TopLeftX = 0.5f,
        .TopLeftY = 0.5f,
        .Width = FLOAT(destinationSurface->d3d11TextureDesc.Width),
        .Height = FLOAT(destinationSurface->d3d11TextureDesc.Height),
        .MinDepth = 0.0f,
        .MaxDepth = 1.0f,
    };
    d3d11DeviceContext->RSSetViewports(1, &viewport);

    D3D11_RECT scissorRect =
    {
        .left = 0,
        .top = 0,
        .right = (LONG)destinationSurface->d3d11TextureDesc.Width,
        .bottom = (LONG)destinationSurface->d3d11TextureDesc.Height,
    };
    d3d11DeviceContext->RSSetScissorRects(1, &scissorRect);

    d3d11DeviceContext->OMSetBlendState(nullptr, nullptr, 0xFFFFFFFF);
    d3d11DeviceContext->OMSetDepthStencilState(nullptr, 0);
    d3d11DeviceContext->RSSetState(d3d11CopyRasterizerState);

    d3d11DeviceContext->VSSetShader(d3d11CopyVertexShader, nullptr, 0);
    d3d11DeviceContext->PSSetShader(d3d11CopyPixelShader, nullptr, 0);
    d3d11DeviceContext->PSSetShaderResources(0, 1, &sourceSurface->d3d11ShaderResourceView.ref());
    if (d3d11PrimitiveTopology != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST && d3d11PrimitiveTopology != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP)
    {
        d3d11PrimitiveTopology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
        d3d11DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    }
    d3d11DeviceContext->Draw(3, 0);
    d3d11DeviceContext->VSSetShader(d3d11VertexShader, nullptr, 0);
    d3d11DeviceContext->PSSetShader(d3d11PixelShader, nullptr, 0);

    renderTargetDirty = TRUE;
    blendStateDirty = TRUE;
    depthStencilStateDirty = TRUE;
    rasterizerStateDirty = TRUE;
    textureDirty = TRUE;
    samplerDirty = TRUE;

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
                d3d11DeviceContext->DiscardView(renderTargets[i]->d3d11RenderTargetView);
            }
            else
            {
                d3d11DeviceContext->ClearRenderTargetView(renderTargets[i]->d3d11RenderTargetView, colorRGBA);
            }
        }
    }
    if (depthStencil && (Flags & (D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL)))
    {
        UINT clearFlags = 0;
        clearFlags |= (Flags & D3DCLEAR_ZBUFFER) ? D3D11_CLEAR_DEPTH : 0;
        clearFlags |= (Flags & D3DCLEAR_STENCIL) ? D3D11_CLEAR_STENCIL : 0;
        d3d11DeviceContext->ClearDepthStencilView(depthStencil->d3d11DepthStencilView, clearFlags, Z, UINT8(Stencil));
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
    if (memcmp(&viewport, pViewport, sizeof(D3DVIEWPORT9)) == 0)
        return D3D_OK;
    viewport = (*pViewport);
    d3d11Viewport.TopLeftX = FLOAT(pViewport->X) + 0.5f;
    d3d11Viewport.TopLeftY = FLOAT(pViewport->Y) + 0.5f;
    d3d11Viewport.Width = FLOAT(pViewport->Width);
    d3d11Viewport.Height = FLOAT(pViewport->Height);
    d3d11Viewport.MinDepth = pViewport->MinZ;
    d3d11Viewport.MaxDepth = pViewport->MaxZ;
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
    ID3D11ShaderResourceView* d3d11ShaderResourceView = texture ? texture->d3d11ShaderResourceView : nullptr;

    Stage = DWORD(Stage & 0xF);
    pixelTextures[Stage] = pTexture;
    d3d11Textures[Stage] = d3d11ShaderResourceView;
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
    if (d3d11ScissorRect == (*pRect))
        return D3D_OK;
    d3d11ScissorRect = (*pRect);
    scissorDirty = TRUE;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetScissorRect(RECT* pRect)
{
    (*pRect) = d3d11ScissorRect;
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
    if (d3d11VertexShader == nullptr)
        return D3DERR_NOTAVAILABLE;

    SetupRenderState();

    D3D11_PRIMITIVE_TOPOLOGY primitiveTopology = to<D3D11_PRIMITIVE_TOPOLOGY>(PrimitiveType);
    if (d3d11PrimitiveTopology != primitiveTopology)
    {
        d3d11PrimitiveTopology = primitiveTopology;
        d3d11DeviceContext->IASetPrimitiveTopology(primitiveTopology);
    }

    if (vertexBufferSettings[0] & D3DSTREAMSOURCE_INDEXEDDATA)
    {
        d3d11DeviceContext->DrawInstanced(to<UINT>(PrimitiveType, PrimitiveCount), vertexBufferSettings[0] & 0x3FFFFFFF, StartVertex, 0);
    }
    else
    {
        d3d11DeviceContext->Draw(to<UINT>(PrimitiveType, PrimitiveCount), StartVertex);
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType, INT BaseVertexIndex, UINT MinVertexIndex, UINT NumVertices, UINT startIndex, UINT primCount)
{
    if (d3d11VertexShader == nullptr)
        return D3DERR_NOTAVAILABLE;

    SetupRenderState();

    D3D11_PRIMITIVE_TOPOLOGY primitiveTopology = to<D3D11_PRIMITIVE_TOPOLOGY>(PrimitiveType);
    if (d3d11PrimitiveTopology != primitiveTopology)
    {
        d3d11PrimitiveTopology = primitiveTopology;
        d3d11DeviceContext->IASetPrimitiveTopology(primitiveTopology);
    }

    if (vertexBufferSettings[0] & D3DSTREAMSOURCE_INDEXEDDATA)
    {
        d3d11DeviceContext->DrawIndexedInstanced(to<UINT>(PrimitiveType, primCount), vertexBufferSettings[0] & 0x3FFFFFFF, startIndex, BaseVertexIndex, 0);
    }
    else
    {
        d3d11DeviceContext->DrawIndexed(to<UINT>(PrimitiveType, primCount), startIndex, BaseVertexIndex);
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
    if (vertexDeclaration == nullptr || vertexDeclaration->d3d11InputLayout == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    vertexDeclaration->AddRef();
    (*ppDecl) = vertexDeclaration;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetVertexDeclaration(IDirect3DVertexDeclaration9* pDecl)
{
    vertexDeclaration = (Direct3DVertexDeclaration9*)pDecl;

    ID3D11InputLayout* inputLayout = vertexDeclaration ? vertexDeclaration->d3d11InputLayout : nullptr;
    d3d11DeviceContext->IASetInputLayout(inputLayout);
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
    return d3d11Device->CreateVertexShader(pFunction, pFunction[6], nullptr, (ID3D11VertexShader**)ppShader);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetVertexShader(IDirect3DVertexShader9* pShader)
{
    d3d11VertexShader = (ID3D11VertexShader*)pShader;
    d3d11DeviceContext->VSSetShader(d3d11VertexShader, nullptr, 0);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetVertexShader(IDirect3DVertexShader9** ppShader)
{
    if (d3d11VertexShader == nullptr)
        return D3DERR_NOTAVAILABLE;

    d3d11VertexShader->AddRef();
    (*ppShader) = (IDirect3DVertexShader9*)d3d11VertexShader.ref();
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetVertexShaderConstantF(UINT StartRegister, CONST float* pConstantData, UINT Vector4fCount)
{
    if (d3d11VertexConstantSize < d3d11VertexConstantOffset + 256)
    {
        d3d11VertexConstantSize = d3d11VertexConstantSize ? d3d11VertexConstantSize * 2 : 256;
        d3d11VertexConstantOffset = 0;

        if (d3d11VertexConstant)
        {
            d3d11VertexConstant = nullptr;
            d3d11VertexConstantCurrent = nullptr;
            d3d11DeviceContext->Unmap(d3d11VertexConstants[constantIndex], 0);
        }

        D3D11_BUFFER_DESC desc =
        {
            .ByteWidth = sizeof(__m128) * d3d11VertexConstantSize,
            .Usage = D3D11_USAGE_DYNAMIC,
            .BindFlags = D3D11_BIND_CONSTANT_BUFFER,
            .CPUAccessFlags = D3D11_CPU_ACCESS_WRITE,
        };

        for (UINT i = 0; i < 4; ++i)
        {
            d3d11VertexConstants[i] = nullptr;
            d3d11Device->CreateBuffer(&desc, nullptr, &d3d11VertexConstants[i].ref());
        }
    }

    if (d3d11VertexConstantCurrent == nullptr)
    {
        if (d3d11VertexConstant == nullptr && d3d11VertexConstants[constantIndex])
        {
            D3D11_MAPPED_SUBRESOURCE mappedSubresource = {};
            d3d11DeviceContext->Map(d3d11VertexConstants[constantIndex], 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &mappedSubresource);
            d3d11VertexConstant = mappedSubresource.pData;
        }
        if (d3d11VertexConstant)
        {
            d3d11VertexConstantCurrent = (__m128*)d3d11VertexConstant + d3d11VertexConstantOffset;
        }
    }

    if (d3d11VertexConstantCurrent)
    {
        __m128* source = (__m128*)pConstantData;
        __m128* target = (__m128*)d3d11VertexConstantCurrent + StartRegister;
        for (UINT i = 0; i < Vector4fCount; ++i)
        {
            _mm_storeu_ps(target++, _mm_loadu_ps(source++));
        }
    }

    if (d3d11VertexConstantWrite < (StartRegister + Vector4fCount))
    {
        d3d11VertexConstantWrite = (StartRegister + Vector4fCount);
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

    ID3D11Buffer* d3d11Buffers[1] = { vertexBuffers[StreamNumber] ? vertexBuffers[StreamNumber]->d3d11Buffer.ref() : nullptr };
    d3d11DeviceContext->IASetVertexBuffers(StreamNumber, 1, d3d11Buffers, &Stride, &OffsetInBytes);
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

    ID3D11Buffer* d3d11Buffer = indexBuffer ? indexBuffer->d3d11Buffer : nullptr;
    d3d11DeviceContext->IASetIndexBuffer(d3d11Buffer, DXGI_FORMAT_R16_UINT, 0);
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
    return d3d11Device->CreatePixelShader(pFunction, pFunction[6], nullptr, (ID3D11PixelShader**)ppShader);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetPixelShader(IDirect3DPixelShader9* pShader)
{
    d3d11PixelShader = (ID3D11PixelShader*)pShader;
    d3d11DeviceContext->PSSetShader(d3d11PixelShader, nullptr, 0);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetPixelShader(IDirect3DPixelShader9** ppShader)
{
    if (d3d11PixelShader == nullptr)
        return D3DERR_NOTAVAILABLE;

    d3d11PixelShader->AddRef();
    (*ppShader) = (IDirect3DPixelShader9*)d3d11PixelShader.ref();
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetPixelShaderConstantF(UINT StartRegister, CONST float* pConstantData, UINT Vector4fCount)
{
    if (d3d11PixelConstantSize < d3d11PixelConstantOffset + 256)
    {
        d3d11PixelConstantSize = d3d11PixelConstantSize ? d3d11PixelConstantSize * 2 : 256;
        d3d11PixelConstantOffset = 0;

        if (d3d11PixelConstant)
        {
            d3d11PixelConstant = nullptr;
            d3d11PixelConstantCurrent = nullptr;
            d3d11DeviceContext->Unmap(d3d11PixelConstants[constantIndex], 0);
        }

        D3D11_BUFFER_DESC desc =
        {
            .ByteWidth = sizeof(__m128) * d3d11PixelConstantSize,
            .Usage = D3D11_USAGE_DYNAMIC,
            .BindFlags = D3D11_BIND_CONSTANT_BUFFER,
            .CPUAccessFlags = D3D11_CPU_ACCESS_WRITE,
        };

        for (UINT i = 0; i < 4; ++i)
        {
            d3d11PixelConstants[i] = nullptr;
            d3d11Device->CreateBuffer(&desc, nullptr, &d3d11PixelConstants[i].ref());
        }
    }

    if (d3d11PixelConstantCurrent == nullptr)
    {
        if (d3d11PixelConstant == nullptr && d3d11PixelConstants[constantIndex])
        {
            D3D11_MAPPED_SUBRESOURCE mappedSubresource = {};
            d3d11DeviceContext->Map(d3d11PixelConstants[constantIndex], 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &mappedSubresource);
            d3d11PixelConstant = mappedSubresource.pData;
        }
        if (d3d11PixelConstant)
        {
            d3d11PixelConstantCurrent = (__m128*)d3d11PixelConstant + d3d11PixelConstantOffset;
        }
    }

    if (d3d11PixelConstantCurrent)
    {
        __m128* source = (__m128*)pConstantData;
        __m128* target = (__m128*)d3d11PixelConstantCurrent + StartRegister;
        for (UINT i = 0; i < Vector4fCount; ++i)
        {
            _mm_storeu_ps(target++, _mm_loadu_ps(source++));
        }
    }

    if (d3d11PixelConstantWrite < (StartRegister + Vector4fCount))
    {
        d3d11PixelConstantWrite = (StartRegister + Vector4fCount);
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
    D3D11_QUERY_DESC desc =
    {
        .Query = to<D3D11_QUERY>(Type),
    };

    if (desc.Query == D3D11_QUERY(-1))
        return D3DERR_NOTAVAILABLE;

    ComPtr<ID3D11Query> d3d11Query;
    if (d3d11Device->CreateQuery(&desc, &d3d11Query.ref()) != S_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DQuery9> query = new Direct3DQuery9(this, d3d11Query, Type);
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

    HRESULT result = swapChain->Present(pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion, dwFlags);
    if (result == DXGI_ERROR_DEVICE_REMOVED)
    {
        if (presentDeviceRemoved == false)
        {
            presentDeviceRemoved = true;

            const char* text;
            HRESULT reason = d3d11Device->GetDeviceRemovedReason();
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
            if (MessageBoxExA(nullptr, message, "D3D9On11", MB_YESNO, 0x0409) == IDNO)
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
    D3D11_TEXTURE2D_DESC desc =
    {
        .Width = Width,
        .Height = Height,
        .MipLevels = 1,
        .ArraySize = 1,
        .Format = to<DXGI_FORMAT>(Format),
        .SampleDesc =
        {
            .Count = 1,
        },
        .Usage = D3D11_USAGE_DEFAULT,
        .BindFlags = D3D11_BIND_RENDER_TARGET,
    };

    if (desc.Format == DXGI_FORMAT_UNKNOWN)
        return D3DERR_WRONGTEXTUREFORMAT;

    ComPtr<ID3D11Texture2D> d3d11Texture;
    if (d3d11Device->CreateTexture2D(&desc, nullptr, &d3d11Texture.ref()) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DSurface9> surface = new Direct3DSurface9(this, d3d11Texture);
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
    D3D11_TEXTURE2D_DESC desc =
    {
        .Width = Width,
        .Height = Height,
        .MipLevels = 1,
        .ArraySize = 1,
        .Format = to<DXGI_FORMAT>(Format),
        .SampleDesc =
        {
            .Count = 1,
        },
        .Usage = D3D11_USAGE_DEFAULT,
        .BindFlags = D3D11_BIND_DEPTH_STENCIL,
    };

    if (desc.Format == DXGI_FORMAT_UNKNOWN)
        return D3DERR_WRONGTEXTUREFORMAT;

    ComPtr<ID3D11Texture2D> d3d11Texture;
    if (d3d11Device->CreateTexture2D(&desc, nullptr, &d3d11Texture.ref()) != D3D_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<Direct3DSurface9> surface = new Direct3DSurface9(this, d3d11Texture);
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

    for (DWORD i = 0; i < 8; ++i)
        renderTargets[i] = nullptr;
    depthStencil = nullptr;
    d3d11DeviceContext->ClearState();
    d3d11DeviceContext->Flush();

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
HRESULT Direct3DDevice9::Enter()
{
    if (d3d11ThreadID == GetCurrentThreadId())
        return D3D_OK;

    if (d3d11Multithread == nullptr)
        return D3DERR_NOTAVAILABLE;

    d3d11Multithread->Enter();
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::Leave()
{
    if (d3d11ThreadID == GetCurrentThreadId())
        return D3D_OK;

    if (d3d11Multithread == nullptr)
        return D3DERR_NOTAVAILABLE;

    d3d11Multithread->Leave();
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetupRenderState()
{
    if (renderTargetDirty)
    {
        renderTargetDirty = FALSE;

#if defined(_DEBUG)
        static ID3D11ShaderResourceView* const dummy[16] = {};
        d3d11DeviceContext->PSSetShaderResources(0, 16, dummy);
        textureDirty = TRUE;
#endif
        UINT width = 0;
        UINT height = 0;
        ID3D11RenderTargetView* rtv[8] = {};
        ID3D11DepthStencilView* dsv = nullptr;
        for (DWORD i = 0; i < 8; ++i)
        {
            if (renderTargets[i] == nullptr)
                break;
            width = renderTargets[i]->d3d11TextureDesc.Width;
            height = renderTargets[i]->d3d11TextureDesc.Height;
            rtv[i] = renderTargets[i]->d3d11RenderTargetView.ref();
        }
        switch (NULL) case NULL:
        {
            if (depthStencil == nullptr)
                break;
            if (width != 0 && depthStencil->d3d11TextureDesc.Width != width)
                break;
            if (height != 0 && depthStencil->d3d11TextureDesc.Height != height)
                break;
            width = depthStencil->d3d11TextureDesc.Width;
            height = depthStencil->d3d11TextureDesc.Height;
            dsv = depthStencilReadOnly ? depthStencil->d3d11DepthStencilViewReadOnly.ref() : depthStencil->d3d11DepthStencilView.ref();
            break;
        }

        d3d11DeviceContext->OMSetRenderTargets(8, rtv, dsv);

        if (viewportDirty == FALSE)
        {
            D3DVIEWPORT9 viewport =
            {
                .Width = width,
                .Height = height,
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

        d3d11DeviceContext->RSSetViewports(1, &d3d11Viewport);
    }

    if (scissorDirty)
    {
        scissorDirty = FALSE;

        d3d11DeviceContext->RSSetScissorRects(1, &d3d11ScissorRect);
    }

    UINT block = 4096;

    if (d3d11VertexConstantCurrent)
    {
        d3d11VertexConstantCurrent = nullptr;
#if defined(_DEBUG) || defined(_RELEASE)
        d3d11VertexConstant = nullptr;
        d3d11DeviceContext->Unmap(d3d11VertexConstants[constantIndex], 0);
#endif
        d3d11DeviceContext->VSSetConstantBuffers1(0, 1, &d3d11VertexConstants[constantIndex].ref(), &d3d11VertexConstantOffset, &block);
        d3d11VertexConstantOffset += (d3d11VertexConstantWrite + 15) & ~15;
        d3d11VertexConstantWrite = 0;
    }
    if (d3d11PixelConstantCurrent)
    {
        d3d11PixelConstantCurrent = nullptr;
#if defined(_DEBUG) || defined(_RELEASE)
        d3d11PixelConstant = nullptr;
        d3d11DeviceContext->Unmap(d3d11PixelConstants[constantIndex], 0);
#endif
        d3d11DeviceContext->PSSetConstantBuffers1(0, 1, &d3d11PixelConstants[constantIndex].ref(), &d3d11PixelConstantOffset, &block);
        d3d11PixelConstantOffset += (d3d11PixelConstantWrite + 15) & ~15;
        d3d11PixelConstantWrite = 0;
    }

    if (textureDirty)
    {
        textureDirty = FALSE;

#if defined(_DEBUG)
        ID3D11ShaderResourceView* views[16];
        for (UINT i = 0; i < 16; ++i)
        {
            ID3D11ShaderResourceView* view = d3d11Textures[i];
            if (view && renderTargets[i] && view != renderTargets[i]->d3d11ShaderResourceView.ref())
            {
                views[i] = view;
            }
            else
            {
                views[i] = nullptr;
            }
        }

        d3d11DeviceContext->PSSetShaderResources(0, 16, views);
#else
        d3d11DeviceContext->PSSetShaderResources(0, 16, &d3d11Textures[0].ref());
#endif
    }

    if (samplerDirty)
    {
        do
        {
            DWORD i = 0;
            BitScanForward(&i, samplerDirty);
            samplerDirty &= ~(1 << i);

            BYTE key = samplerKeys[i];
            if (d3d11SamplerPool[key] == nullptr)
            {
                D3D11_SAMPLER_DESC desc = to<D3D11_SAMPLER_DESC>(key);
                d3d11Device->CreateSamplerState(&desc, &d3d11SamplerPool[key].ref());
            }

            d3d11Samplers[i] = d3d11SamplerPool[key];
        } while (samplerDirty);

        d3d11DeviceContext->PSSetSamplers(0, 16, &d3d11Samplers[0].ref());
    }

    if (blendStateDirty)
    {
        blendStateDirty = FALSE;

        WORD key = blendStateKey;
        if (d3d11BlendStatePool[key] == nullptr)
        {
            D3D11_BLEND_DESC desc = to<D3D11_BLEND_DESC>(key);
            d3d11Device->CreateBlendState(&desc, &d3d11BlendStatePool[key].ref());
        }

        d3d11DeviceContext->OMSetBlendState(d3d11BlendStatePool[key], nullptr, 0xFFFFFFFF);
    }

    if (depthStencilStateDirty)
    {
        depthStencilStateDirty = FALSE;

        BYTE key = depthStencilStateKey;
        if (d3d11DepthStencilPool[key] == nullptr)
        {
            D3D11_DEPTH_STENCIL_DESC desc = to<D3D11_DEPTH_STENCIL_DESC>(key);
            d3d11Device->CreateDepthStencilState(&desc, &d3d11DepthStencilPool[key].ref());
        }

        d3d11DeviceContext->OMSetDepthStencilState(d3d11DepthStencilPool[key], renderStates[D3DRS_STENCILREF]);
    }

    if (rasterizerStateDirty)
    {
        rasterizerStateDirty = FALSE;

        char key = rasterizerStateKey;
        if (slopeScaledDepthBiasDirty)
        {
            slopeScaledDepthBiasDirty = FALSE;
            if (d3d11RasterizerStatePool[key])
            {
                D3D11_RASTERIZER_DESC desc;
                d3d11RasterizerStatePool[key]->GetDesc(&desc);
                if (desc.SlopeScaledDepthBias != *(FLOAT*)&renderStates[D3DRS_SLOPESCALEDEPTHBIAS])
                {
                    d3d11RasterizerStatePool[key] = nullptr;
                }
            }
        }
        if (d3d11RasterizerStatePool[key] == nullptr)
        {
            D3D11_RASTERIZER_DESC desc = to<D3D11_RASTERIZER_DESC>(key);
            desc.SlopeScaledDepthBias = *(FLOAT*)&renderStates[D3DRS_SLOPESCALEDEPTHBIAS];
            d3d11Device->CreateRasterizerState(&desc, &d3d11RasterizerStatePool[key].ref());
        }

        d3d11DeviceContext->RSSetState(d3d11RasterizerStatePool[key]);
    }

    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::FlushShaderConstant()
{
    if (d3d11VertexConstant)
    {
        d3d11VertexConstant = nullptr;
        d3d11DeviceContext->Unmap(d3d11VertexConstants[constantIndex], 0);
    }
    if (d3d11PixelConstant)
    {
        d3d11PixelConstant = nullptr;
        d3d11DeviceContext->Unmap(d3d11PixelConstants[constantIndex], 0);
    }
    d3d11VertexConstantCurrent = nullptr;
    d3d11PixelConstantCurrent = nullptr;
    d3d11VertexConstantOffset = 0;
    d3d11PixelConstantOffset = 0;
    d3d11VertexConstantWrite = 0;
    d3d11PixelConstantWrite = 0;
    frame++;
    constantIndex = frame & 0x3;
    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d11
//------------------------------------------------------------------------------
