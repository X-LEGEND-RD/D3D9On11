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

struct Direct3DQuery9 : public Unknown<IDirect3DQuery9>
                      , public Direct3DEnum9
{
    Direct3DDevice9* device = nullptr;

    D3DQUERYTYPE type = D3DQUERYTYPE();

    ComPtr<ID3D11Query> d3d11Query;

    Direct3DQuery9(Direct3DDevice9* pDevice, ID3D11Query* pD3D11Query, D3DQUERYTYPE Type);
    virtual ~Direct3DQuery9();

    /*** IUnknown methods ***/
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) override;

    /*** IDirect3DQuery9 methods ***/
    HRESULT STDMETHODCALLTYPE GetDevice(IDirect3DDevice9** ppDevice) override;
    D3DQUERYTYPE STDMETHODCALLTYPE GetType() override;
    DWORD   STDMETHODCALLTYPE GetDataSize() override;
    HRESULT STDMETHODCALLTYPE Issue(DWORD dwIssueFlags) override;
    HRESULT STDMETHODCALLTYPE GetData(void* pData, DWORD dwSize, DWORD dwGetDataFlags) override;
};

}   // namespace d3d11
