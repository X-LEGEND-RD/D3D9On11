//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#pragma once

#include "Direct3DBaseTexture9.h"
#include "Direct3DEnum9.h"

struct Direct3DVolumeTexture9 : public Direct3DBaseTexture9<IDirect3DVolumeTexture9>
                              , public Direct3DEnum9
{
    ComPtr<Direct3DVolume9> volumes[16];

    D3D11_TEXTURE3D_DESC d3d11TextureDesc = {};
    ComPtr<ID3D11Texture3D> d3d11Texture;

    Direct3DVolumeTexture9(Direct3DDevice9* pDevice, ID3D11Texture3D* pD3D11Texture);
    virtual ~Direct3DVolumeTexture9();

    /*** IUnknown methods ***/
    HRESULT QueryInterface(REFIID riid, void** ppvObj) override;

    /*** IDirect3DResource9 methods ***/
    D3DRESOURCETYPE GetType() override;

    /*** IDirect3DVolumeTexture9 methods ***/
    HRESULT GetLevelDesc(UINT Level, D3DVOLUME_DESC* pDesc) override;
    HRESULT GetVolumeLevel(UINT Level, IDirect3DVolume9** ppVolumeLevel) override;
    HRESULT LockBox(UINT Level, D3DLOCKED_BOX* pLockedVolume, CONST D3DBOX* pBox, DWORD Flags) override;
    HRESULT UnlockBox(UINT Level) override;
    HRESULT AddDirtyBox(CONST D3DBOX* pDirtyBox) override;
};
