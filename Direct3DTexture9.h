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

struct Direct3DTexture9 : public Direct3DBaseTexture9<IDirect3DTexture9>
                        , public Direct3DEnum9
{
    ComPtr<Direct3DSurface9> surfaces[16];

    D3D11_TEXTURE2D_DESC d3d11TextureDesc = {};
    ComPtr<ID3D11Texture2D> d3d11Texture;

    Direct3DTexture9(Direct3DDevice9* pDevice, ID3D11Texture2D* pD3D11Texture);
    virtual ~Direct3DTexture9();

    /*** IUnknown methods ***/
    HRESULT QueryInterface(REFIID riid, void** ppvObj) override;

    /*** IDirect3DResource9 methods ***/
    D3DRESOURCETYPE GetType() override;

    /*** IDirect3DTexture9 methods ***/
    HRESULT GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc) override;
    HRESULT GetSurfaceLevel(UINT Level, IDirect3DSurface9** ppSurfaceLevel) override;
    HRESULT LockRect(UINT Level, D3DLOCKED_RECT* pLockedRect, CONST RECT* pRect, DWORD Flags) override;
    HRESULT UnlockRect(UINT Level) override;
    HRESULT AddDirtyRect(CONST RECT* pDirtyRect) override;
};
