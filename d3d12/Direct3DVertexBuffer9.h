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

#include "Direct3DResource9.h"

struct Direct3DVertexBuffer9 : public Direct3DResource9<IDirect3DVertexBuffer9>
                             , public Direct3DEnum9
{
    ComPtr<ID3D12Resource> d3d12Resource;
    D3D12_RESOURCE_DESC d3d12ResourceDesc = {};
    D3D12_RESOURCE_BARRIER d3d12ResourceBarrier = {};
    D3D12_GPU_VIRTUAL_ADDRESS d3d12ResourceAddress = 0;
    D3D12_HEAP_PROPERTIES d3d12ResourceHeapProperties = {};

    ComPtr<ID3D12Resource> d3d12Upload;
    UINT d3d12UploadOffset = 0;
    UINT d3d12UploadSize = 0;

    Direct3DVertexBuffer9(Direct3DDevice9* pDevice, ID3D12Resource* pD3D12Resource, D3D12_RESOURCE_STATES States);
    virtual ~Direct3DVertexBuffer9();

    /*** IUnknown methods ***/
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) override;

    /*** IDirect3DResource9 methods ***/
    D3DRESOURCETYPE STDMETHODCALLTYPE GetType() override;

    /*** IDirect3DVertexBuffer9 methods ***/
    HRESULT STDMETHODCALLTYPE Lock(UINT OffsetToLock, UINT SizeToLock, void** ppbData, DWORD Flags) override;
    HRESULT STDMETHODCALLTYPE Unlock() override;
    HRESULT STDMETHODCALLTYPE GetDesc(D3DVERTEXBUFFER_DESC* pDesc) override;

    /*** Barrier ***/
    HRESULT STDMETHODCALLTYPE Barrier(ID3D12GraphicsCommandList* pD3D12CommandList, D3D12_RESOURCE_STATES State);
};

}   // namespace d3d12
