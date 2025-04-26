//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#pragma once

#include "Unknown.h"

namespace d3d12
{

#include "Direct3DBaseTexture9.h"
#include "Direct3DEnum9.h"

struct Direct3DSurface9;
struct Direct3DCubeTexture9 : public Direct3DBaseTexture9<IDirect3DCubeTexture9>
                            , public Direct3DEnum9
{
    ComPtr<Direct3DSurface9> surfaces[6][16];

    ComPtr<ID3D12Resource> d3d12Resource;
    D3D12_RESOURCE_DESC d3d12ResourceDesc = {};
    D3D12_GPU_VIRTUAL_ADDRESS d3d12ResourceAddress = 0;

    Direct3DCubeTexture9(Direct3DDevice9* pDevice, ID3D12Resource* pD3D12Resource, D3D12_RESOURCE_STATES States);
    virtual ~Direct3DCubeTexture9();

    /*** IUnknown methods ***/
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) override;

    /*** IDirect3DResource9 methods ***/
    D3DRESOURCETYPE STDMETHODCALLTYPE GetType() override;

    /*** IDirect3DCubeTexture9 methods ***/
    HRESULT STDMETHODCALLTYPE GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc) override;
    HRESULT STDMETHODCALLTYPE GetCubeMapSurface(D3DCUBEMAP_FACES FaceType, UINT Level, IDirect3DSurface9** ppCubeMapSurface) override;
    HRESULT STDMETHODCALLTYPE LockRect(D3DCUBEMAP_FACES FaceType, UINT Level, D3DLOCKED_RECT* pLockedRect, CONST RECT* pRect, DWORD Flags) override;
    HRESULT STDMETHODCALLTYPE UnlockRect(D3DCUBEMAP_FACES FaceType, UINT Level) override;
    HRESULT STDMETHODCALLTYPE AddDirtyRect(D3DCUBEMAP_FACES FaceType, CONST RECT* pDirtyRect) override;
};

}   // namespace d3d12
