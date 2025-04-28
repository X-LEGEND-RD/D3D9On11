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

struct D3D12ConstantBuffer;
struct Direct3DSwapChain9 : public Unknown<IDirect3DSwapChain9Ex>
                          , public Direct3DEnum9
{
    Direct3DDevice9* device = nullptr;

    ComPtr<Direct3DSurface9> backBuffer;
    ComPtr<Direct3DSurface9> backBuffers[4];
    ComPtr<Direct3DSurface9> depthStencil;

    D3DPRESENT_PARAMETERS presentationParameters = {};

    ComPtr<IDXGISwapChain3> dxgiSwapChain;
    ComPtr<ID3D12CommandAllocator> d3d12CommandAllocators[4];
    ComPtr<ID3D12GraphicsCommandList> d3d12CommandList;
    UINT64 d3d12Fences[4] = {};
    UINT d3d12CurrentBackBufferIndex = 0;
    BOOL d3d12CommandListOpen = FALSE;

#if DIRECT
    Direct3DDevice9::D3D12ConstantBuffer d3d12VertexConstants[4] = {};
    Direct3DDevice9::D3D12ConstantBuffer d3d12PixelConstants[4] = {};
    UINT d3d12VertexConstantSize = 0;
    UINT d3d12PixelConstantSize = 0;
#else
    ComPtr<D3D12ConstantBuffer> d3d12VertexConstants[4];
    ComPtr<D3D12ConstantBuffer> d3d12PixelConstants[4];
#endif

    Direct3DSwapChain9(Direct3DDevice9* pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters);
    virtual ~Direct3DSwapChain9();

    /*** IUnknown methods ***/
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) override;

    /*** IDirect3DSwapChain9 methods ***/
    HRESULT STDMETHODCALLTYPE Present(CONST RECT* pSourceRect, CONST RECT* pDestRect, HWND hDestWindowOverride, CONST RGNDATA* pDirtyRegion, DWORD dwFlags) override;
    HRESULT STDMETHODCALLTYPE GetFrontBufferData(IDirect3DSurface9* pDestSurface) override;
    HRESULT STDMETHODCALLTYPE GetBackBuffer(UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface9** ppBackBuffer) override;
    HRESULT STDMETHODCALLTYPE GetRasterStatus(D3DRASTER_STATUS* pRasterStatus) override;
    HRESULT STDMETHODCALLTYPE GetDisplayMode(D3DDISPLAYMODE* pMode) override;
    HRESULT STDMETHODCALLTYPE GetDevice(IDirect3DDevice9** ppDevice) override;
    HRESULT STDMETHODCALLTYPE GetPresentParameters(D3DPRESENT_PARAMETERS* pPresentationParameters) override;
    HRESULT STDMETHODCALLTYPE GetLastPresentCount(UINT* pLastPresentCount) override;
    HRESULT STDMETHODCALLTYPE GetPresentStats(D3DPRESENTSTATS* pPresentationStatistics) override;
    HRESULT STDMETHODCALLTYPE GetDisplayModeEx(D3DDISPLAYMODEEX* pMode, D3DDISPLAYROTATION* pRotation) override;

    /*** Utility ***/
    HRESULT STDMETHODCALLTYPE Reset(D3DPRESENT_PARAMETERS* pPresentationParameters);
    HRESULT STDMETHODCALLTYPE GetCommandList(ID3D12GraphicsCommandList** pCommandList, UINT64* pFenceValue);
#if DIRECT
    HRESULT STDMETHODCALLTYPE GetVertexConstantBuffer(Direct3DDevice9::D3D12ConstantBuffer* pConstantBuffer, UINT* pSize, BOOL Expand);
    HRESULT STDMETHODCALLTYPE GetPixelConstantBuffer(Direct3DDevice9::D3D12ConstantBuffer* pConstantBuffer, UINT* pSize, BOOL Expand);
#else
    HRESULT STDMETHODCALLTYPE GetVertexConstantBuffer(D3D12ConstantBuffer** pConstantBuffer, UINT* pSize);
    HRESULT STDMETHODCALLTYPE GetPixelConstantBuffer(D3D12ConstantBuffer** pConstantBuffer, UINT* pSize);
#endif
    HRESULT STDMETHODCALLTYPE Push();
    HRESULT STDMETHODCALLTYPE Pop();
};

}   // namespace d3d12
