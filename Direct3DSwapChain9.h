//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#pragma once

#include "Unknown.h"
#include "Direct3DEnum9.h"

struct Direct3DSwapChain9 : public Unknown<IDirect3DSwapChain9Ex>
                          , public Direct3DEnum9
{
    Direct3DDevice9* device = nullptr;

    ComPtr<Direct3DSurface9> backBuffer;
    ComPtr<Direct3DSurface9> depthStencil;

    D3DPRESENT_PARAMETERS presentationParameters = {};

    ComPtr<IDXGISwapChain> dxgiSwapChain;

    Direct3DSwapChain9(Direct3DDevice9* pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters);
    virtual ~Direct3DSwapChain9();

    /*** IUnknown methods ***/
    HRESULT QueryInterface(REFIID riid, void** ppvObj) override;

    /*** IDirect3DSwapChain9 methods ***/
    HRESULT Present(CONST RECT* pSourceRect, CONST RECT* pDestRect, HWND hDestWindowOverride, CONST RGNDATA* pDirtyRegion, DWORD dwFlags) override;
    HRESULT GetFrontBufferData(IDirect3DSurface9* pDestSurface) override;
    HRESULT GetBackBuffer(UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface9** ppBackBuffer) override;
    HRESULT GetRasterStatus(D3DRASTER_STATUS* pRasterStatus) override;
    HRESULT GetDisplayMode(D3DDISPLAYMODE* pMode) override;
    HRESULT GetDevice(IDirect3DDevice9** ppDevice) override;
    HRESULT GetPresentParameters(D3DPRESENT_PARAMETERS* pPresentationParameters) override;
    HRESULT GetLastPresentCount(UINT* pLastPresentCount) override;
    HRESULT GetPresentStats(D3DPRESENTSTATS* pPresentationStatistics) override;
    HRESULT GetDisplayModeEx(D3DDISPLAYMODEEX* pMode, D3DDISPLAYROTATION* pRotation) override;
};
