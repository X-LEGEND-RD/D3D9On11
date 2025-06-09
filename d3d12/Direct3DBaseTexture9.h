//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#pragma once

#include "Direct3DResource9.h"

namespace d3d12
{

template<class T>
struct Direct3DBaseTexture9 : public Direct3DResource9<T>
{
    ComPtr<ID3D12Resource> d3d12Resource;
    D3D12_RESOURCE_DESC d3d12ResourceDesc = {};

    D3D12_GPU_DESCRIPTOR_HANDLE d3d12ShaderResourceView = {};

    BOOL d3d12DepthStencil = FALSE;

    HRESULT(STDMETHODCALLTYPE T::*BarrierImpl)(ID3D12GraphicsCommandList* pD3D12CommandList, D3D12_RESOURCE_STATES State) = nullptr;

    template<class B>
    union BarrierWarp
    {
        HRESULT(STDMETHODCALLTYPE B::* Barrier)(ID3D12GraphicsCommandList*, D3D12_RESOURCE_STATES);
        HRESULT(STDMETHODCALLTYPE T::* BarrierImpl)(ID3D12GraphicsCommandList*, D3D12_RESOURCE_STATES);
    };

    Direct3DBaseTexture9(Direct3DDevice9* pDevice);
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

    /*** Barrier ***/
    HRESULT STDMETHODCALLTYPE Barrier(ID3D12GraphicsCommandList* pD3D12CommandList, D3D12_RESOURCE_STATES State);
};

#include "Direct3DBaseTexture9.inl"

}   // namespace d3d12