//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include "Direct3D9.h"
#include "Direct3DDevice9.h"
#include "Direct3DSurface9.h"

//------------------------------------------------------------------------------
Direct3DSurface9::Direct3DSurface9(Direct3DDevice9* pDevice, ID3D11Texture2D* pD3D11Texture, UINT MipSlice, UINT ArraySlice, UINT MipLevels) : Direct3DResource9<IDirect3DSurface9>(pDevice)
{
    pD3D11Texture->GetDesc(&d3d11TextureDesc);

    mipSlice = MipSlice;
    arraySlice = ArraySlice;
    mipLevels = MipLevels;

    d3d11Texture = pD3D11Texture;

    if (d3d11TextureDesc.BindFlags & D3D11_BIND_RENDER_TARGET)
    {
        device->d3d11Device->CreateRenderTargetView(pD3D11Texture, nullptr, &d3d11RenderTargetView.ref());
    }
    if (d3d11TextureDesc.BindFlags & D3D11_BIND_DEPTH_STENCIL)
    {
        D3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc = {};
        depthStencilViewDesc.Format = d3d11TextureDesc.Format;
        depthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;

        if (depthStencilViewDesc.Format == DXGI_FORMAT_R24G8_TYPELESS)
            depthStencilViewDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;

        device->d3d11Device->CreateDepthStencilView(pD3D11Texture, &depthStencilViewDesc, &d3d11DepthStencilView.ref());
    }
    if (d3d11TextureDesc.BindFlags & D3D11_BIND_SHADER_RESOURCE)
    {
        D3D11_SHADER_RESOURCE_VIEW_DESC shaderResourceViewDesc =
        {
            .Format = d3d11TextureDesc.Format,
            .ViewDimension = (d3d11TextureDesc.MiscFlags & D3D11_RESOURCE_MISC_TEXTURECUBE) ? D3D11_SRV_DIMENSION_TEXTURECUBE : D3D11_SRV_DIMENSION_TEXTURE2D,
            .Texture2D =
            {
                .MipLevels = d3d11TextureDesc.MipLevels,
            },
        };

        if (shaderResourceViewDesc.Format == DXGI_FORMAT_R24G8_TYPELESS)
            shaderResourceViewDesc.Format = DXGI_FORMAT_R24_UNORM_X8_TYPELESS;

        device->d3d11Device->CreateShaderResourceView(d3d11Texture, &shaderResourceViewDesc, &d3d11ShaderResourceView.ref());
    }
}
//------------------------------------------------------------------------------
Direct3DSurface9::~Direct3DSurface9()
{
}
//------------------------------------------------------------------------------
HRESULT Direct3DSurface9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DSurface9) ||
        riid == __uuidof(IDirect3DResource9) ||
        riid == __uuidof(IUnknown))
    {
        this->AddRef();
        (*ppvObj) = this;
        return S_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
D3DRESOURCETYPE Direct3DSurface9::GetType()
{
    return D3DRTYPE_SURFACE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSurface9::GetContainer(REFIID riid, void** ppContainer)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSurface9::GetDesc(D3DSURFACE_DESC* pDesc)
{
    pDesc->Format = to<D3DFORMAT>(d3d11TextureDesc.Format);
    pDesc->Type = D3DRTYPE_SURFACE;
    pDesc->Usage = 0;
    pDesc->Pool = D3DPOOL_DEFAULT;
    pDesc->MultiSampleType = D3DMULTISAMPLE_TYPE(d3d11TextureDesc.SampleDesc.Count);
    pDesc->MultiSampleQuality = d3d11TextureDesc.SampleDesc.Quality;
    pDesc->Width = d3d11TextureDesc.Width >> mipSlice;
    pDesc->Height = d3d11TextureDesc.Height >> mipSlice;

    if (pDesc->Width == 0)
        pDesc->Width = 1;
    if (pDesc->Height == 0)
        pDesc->Height = 1;

    if (d3d11TextureDesc.BindFlags & D3D11_BIND_RENDER_TARGET)  pDesc->Usage |= D3DUSAGE_RENDERTARGET;
    if (d3d11TextureDesc.BindFlags & D3D11_BIND_DEPTH_STENCIL)  pDesc->Usage |= D3DUSAGE_DEPTHSTENCIL;
    if (d3d11TextureDesc.Usage == D3D11_USAGE_DYNAMIC)          pDesc->Usage |= D3DUSAGE_DYNAMIC;
    if (d3d11TextureDesc.Usage == D3D11_USAGE_DEFAULT)          pDesc->Pool = D3DPOOL_DEFAULT;
    if (d3d11TextureDesc.Usage == D3D11_USAGE_STAGING)          pDesc->Pool = D3DPOOL_SYSTEMMEM;

    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSurface9::LockRect(D3DLOCKED_RECT* pLockedRect, CONST RECT* pRect, DWORD Flags)
{
    UINT subresource = D3D11CalcSubresource(mipSlice, arraySlice, mipLevels);
    D3D11_MAPPED_SUBRESOURCE mappedSubresource = {};
    if (device->d3d11DeviceContext->Map(d3d11Texture, subresource, to<D3D11_MAP>(Flags, D3DRTYPE_SURFACE), 0, &mappedSubresource) != S_OK)
        return D3DERR_NOTAVAILABLE;

    pLockedRect->Pitch = mappedSubresource.RowPitch;
    pLockedRect->pBits = mappedSubresource.pData;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSurface9::UnlockRect()
{
    UINT subresource = D3D11CalcSubresource(mipSlice, arraySlice, mipLevels);
    device->d3d11DeviceContext->Unmap(d3d11Texture, subresource);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSurface9::GetDC(HDC* phdc)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSurface9::ReleaseDC(HDC hdc)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
