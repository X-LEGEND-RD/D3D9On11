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

struct Direct3DSwapChain9;
struct Direct3DSurface9 : public Direct3DResource9<IDirect3DSurface9>
                        , public Direct3DEnum9
{
    UINT mipSlice = 0;
    UINT arraySlice = 0;
    UINT mipLevels = 0;

    Direct3DSwapChain9* swapChain = nullptr;

    ComPtr<ID3D12Resource> d3d12Resource;
    D3D12_RESOURCE_DESC d3d12ResourceDesc = {};
    D3D12_RESOURCE_BARRIER d3d12ResourceBarrier = {};
    D3D12_HEAP_PROPERTIES d3d12ResourceHeapProperties = {};

    ComPtr<ID3D12Resource> d3d12Upload;

    Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE> d3d12RenderTargetView = {};
    Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE> d3d12DepthStencilView = {};
    Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE> d3d12DepthStencilViewReadOnly = {};
    Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE> d3d12ShaderResourceView = {};
    Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE> d3d12UnorderedAccessView = {};

    Direct3DSurface9(Direct3DDevice9* pDevice, ID3D12Resource* pD3D12Resource, D3D12_RESOURCE_STATES States, UINT MipSlice = 0, UINT ArraySlice = 0, UINT MipLevels = 0);
    Direct3DSurface9(Direct3DDevice9* pDevice);
    virtual ~Direct3DSurface9();

    /*** IUnknown methods ***/
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) override;

    /*** IDirect3DResource9 methods ***/
    D3DRESOURCETYPE STDMETHODCALLTYPE GetType() override;

    /*** IDirect3DSurface9 methods ***/
    HRESULT STDMETHODCALLTYPE GetContainer(REFIID riid, void** ppContainer) override;
    HRESULT STDMETHODCALLTYPE GetDesc(D3DSURFACE_DESC* pDesc) override;
    HRESULT STDMETHODCALLTYPE LockRect(D3DLOCKED_RECT* pLockedRect, CONST RECT* pRect, DWORD Flags) override;
    HRESULT STDMETHODCALLTYPE UnlockRect() override;
    HRESULT STDMETHODCALLTYPE GetDC(HDC* phdc) override;
    HRESULT STDMETHODCALLTYPE ReleaseDC(HDC hdc) override;

    /*** Barrier ***/
    HRESULT STDMETHODCALLTYPE Barrier(ID3D12GraphicsCommandList* pD3D12CommandList, D3D12_RESOURCE_STATES State);
};

}   // namespace d3d12
