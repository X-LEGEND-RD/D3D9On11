//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#pragma once

#include "Unknown.h"
#include "Direct3DEnum9.h"

namespace d3d11
{

#include "Direct3DResource9.h"

struct Direct3DSurface9 : public Direct3DResource9<IDirect3DSurface9>
                        , public Direct3DEnum9
{
    UINT mipSlice = 0;
    UINT arraySlice = 0;
    UINT mipLevels = 0;

    Direct3DSwapChain9* swapChain = nullptr;

    D3D11_TEXTURE2D_DESC d3d11TextureDesc = {};
    ComPtr<ID3D11Texture2D> d3d11Texture;

    ComPtr<ID3D11RenderTargetView> d3d11RenderTargetView;
    ComPtr<ID3D11DepthStencilView> d3d11DepthStencilView;
    ComPtr<ID3D11DepthStencilView> d3d11DepthStencilViewReadOnly;
    ComPtr<ID3D11ShaderResourceView> d3d11ShaderResourceView;
    ComPtr<ID3D11UnorderedAccessView> d3d11UnorderedAccessView;

    Direct3DSurface9(Direct3DDevice9* pDevice, ID3D11Texture2D* pD3D11Texture, UINT MipSlice = 0, UINT ArraySlice = 0, UINT MipLevels = 0);
    virtual ~Direct3DSurface9();

    /*** IUnknown methods ***/
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) override;

    /*** IDirect3DResource9 methods ***/
    D3DRESOURCETYPE STDMETHODCALLTYPE GetType() override;

    /*** IDirect3DSurface9 methods ***/
    HRESULT STDMETHODCALLTYPE GetContainer(REFIID riid, void** ppContainer) override;
    HRESULT STDMETHODCALLTYPE GetDesc(D3DSURFACE_DESC* pDesc) override;
    HRESULT STDMETHODCALLTYPE LockRect(D3DLOCKED_RECT* pLockedRect, CONST RECT* pRect, DWORD Flags) override;
    HRESULT STDMETHODCALLTYPE UnlockRect() override;
    HRESULT STDMETHODCALLTYPE GetDC(HDC* phdc) override;
    HRESULT STDMETHODCALLTYPE ReleaseDC(HDC hdc) override;
};

}   // namespace d3d11
