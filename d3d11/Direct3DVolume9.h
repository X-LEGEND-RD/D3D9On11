//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#pragma once

#include "Unknown.h"

namespace d3d11
{

#include "Direct3DEnum9.h"

struct Direct3DVolume9 : public Unknown<IDirect3DVolume9>
                       , public Direct3DEnum9
{
    Direct3DDevice9* device = nullptr;

    UINT mipSlice = 0;
    UINT arraySlice = 0;
    UINT mipLevels = 0;

    D3D11_TEXTURE3D_DESC d3d11TextureDesc = {};
    ComPtr<ID3D11Texture3D> d3d11Texture;
    ComPtr<ID3D11RenderTargetView> d3d11RenderTargetView;
    ComPtr<ID3D11DepthStencilView> d3d11DepthStencilView;
    ComPtr<ID3D11ShaderResourceView> d3d11ShaderResourceView;

    Direct3DVolume9(Direct3DDevice9* pDevice, ID3D11Texture3D* pD3D11Texture, UINT MipSlice = 0, UINT ArraySlice = 0, UINT MipLevels = 0);
    virtual ~Direct3DVolume9();

    /*** IUnknown methods ***/
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) override;

    /*** IDirect3DVolume9 methods ***/
    HRESULT STDMETHODCALLTYPE GetDevice(IDirect3DDevice9** ppDevice) override;
    HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID refguid, CONST void* pData, DWORD SizeOfData, DWORD Flags) override;
    HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID refguid, void* pData, DWORD* pSizeOfData) override;
    HRESULT STDMETHODCALLTYPE FreePrivateData(REFGUID refguid) override;
    HRESULT STDMETHODCALLTYPE GetContainer(REFIID riid, void** ppContainer) override;
    HRESULT STDMETHODCALLTYPE GetDesc(D3DVOLUME_DESC* pDesc) override;
    HRESULT STDMETHODCALLTYPE LockBox(D3DLOCKED_BOX* pLockedVolume, CONST D3DBOX* pBox, DWORD Flags) override;
    HRESULT STDMETHODCALLTYPE UnlockBox() override;
};

}   // namespace d3d11
