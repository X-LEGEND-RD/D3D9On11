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

#include "Direct3DEnum9.h"

struct Direct3DQuery9 : public Unknown<IDirect3DQuery9>
                      , public Direct3DEnum9
{
    Direct3DDevice9* device = nullptr;

    D3DQUERYTYPE type = D3DQUERYTYPE();

    ComPtr<ID3D12QueryHeap> d3d12Query;
    D3D12_QUERY_TYPE d3d12Type = D3D12_QUERY_TYPE();

    ComPtr<ID3D12Resource> d3d12ResourceDefault;
    ComPtr<ID3D12Resource> d3d12ResourceReadback;
    D3D12_RESOURCE_BARRIER d3d12ResourceBarrier = {};
    UINT64 d3d12Fence = 0;

    Direct3DQuery9(Direct3DDevice9* pDevice, ID3D12QueryHeap* pD3D12Query, D3DQUERYTYPE Type, D3D12_QUERY_TYPE D3D12Type);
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

}   // namespace d3d12
