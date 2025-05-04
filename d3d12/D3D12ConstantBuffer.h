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
#include "Direct3DResource9.h"

namespace d3d12
{

struct D3D12ConstantBuffer : public Direct3DResource9<IDirect3DResource9>
                           , public Direct3DEnum9
{
    ComPtr<ID3D12Resource> d3d12Resource;
    D3D12_GPU_VIRTUAL_ADDRESS d3d12ResourceAddress = 0;
    UINT d3d12ResourceSize = 0;

    D3D12ConstantBuffer(Direct3DDevice9* pDevice);
    virtual ~D3D12ConstantBuffer();

    /*** IUnknown methods ***/
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) override;

    /*** D3D12ConstantBuffer methods ***/
    HRESULT STDMETHODCALLTYPE Map(void** ppData);
    HRESULT STDMETHODCALLTYPE Unmap();
    HRESULT STDMETHODCALLTYPE GetSize(UINT* pSize, BOOL Expand);
    HRESULT STDMETHODCALLTYPE SetConstantBuffer(ID3D12GraphicsCommandList* pCommandList, UINT RootParameterIndex, UINT Offset);
};

}   // namespace d3d12
