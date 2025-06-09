//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#pragma once

#include "Direct3DResource9.h"

namespace d3d11
{

template<class T>
struct Direct3DBaseTexture9 : public Direct3DResource9<T>
{
    ComPtr<ID3D11Resource> d3d11Resource;
    ComPtr<ID3D11ShaderResourceView> d3d11ShaderResourceView;

    BOOL d3d11DepthStencil = FALSE;

    Direct3DBaseTexture9(Direct3DDevice9* pDevice, ID3D11Resource* pD3D11Resource);
    virtual ~Direct3DBaseTexture9() = default;

    /*** IUnknown methods ***/
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) override;

    /*** IDirect3DBaseTexture9 methods ***/
    DWORD   STDMETHODCALLTYPE SetLOD(DWORD LODNew) override;
    DWORD   STDMETHODCALLTYPE GetLOD() override;
    DWORD   STDMETHODCALLTYPE GetLevelCount() override;
    HRESULT STDMETHODCALLTYPE SetAutoGenFilterType(D3DTEXTUREFILTERTYPE FilterType) override;
    D3DTEXTUREFILTERTYPE STDMETHODCALLTYPE GetAutoGenFilterType() override;
    void    STDMETHODCALLTYPE GenerateMipSubLevels() override;
};

#include "Direct3DBaseTexture9.inl"

}   // namespace d3d11
