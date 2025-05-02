//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#pragma once

#include "Unknown.h"
#include "Direct3DEnum9.h"

namespace d3d12
{

#include "Direct3DBaseTexture9.h"

struct Direct3DVolumeTexture9 : public Direct3DBaseTexture9<IDirect3DVolumeTexture9>
                              , public Direct3DEnum9
{
    ComPtr<Direct3DVolume9> volumes[16];

    Direct3DVolumeTexture9(Direct3DDevice9* pDevice, ID3D12Resource* pD3D12Resource, D3D12_RESOURCE_STATES States, UINT Levels);
    virtual ~Direct3DVolumeTexture9();

    /*** IUnknown methods ***/
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) override;

    /*** IDirect3DResource9 methods ***/
    D3DRESOURCETYPE STDMETHODCALLTYPE GetType() override;

    /*** IDirect3DVolumeTexture9 methods ***/
    HRESULT STDMETHODCALLTYPE GetLevelDesc(UINT Level, D3DVOLUME_DESC* pDesc) override;
    HRESULT STDMETHODCALLTYPE GetVolumeLevel(UINT Level, IDirect3DVolume9** ppVolumeLevel) override;
    HRESULT STDMETHODCALLTYPE LockBox(UINT Level, D3DLOCKED_BOX* pLockedVolume, CONST D3DBOX* pBox, DWORD Flags) override;
    HRESULT STDMETHODCALLTYPE UnlockBox(UINT Level) override;
    HRESULT STDMETHODCALLTYPE AddDirtyBox(CONST D3DBOX* pDirtyBox) override;

    /*** Barrier ***/
    HRESULT STDMETHODCALLTYPE Barrier(ID3D12GraphicsCommandList* pD3D12CommandList, D3D12_RESOURCE_STATES State);
};

}   // namespace d3d12
