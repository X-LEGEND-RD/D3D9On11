//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#pragma once

#include "Unknown.h"

struct Direct3DSwapChain9 : public Unknown<IDirect3DSwapChain9Ex>
{
    Direct3DDevice9* device = nullptr;

    ComPtr<Direct3DSurface9> backBuffer;
    ComPtr<Direct3DSurface9> depthStencil;

    D3DPRESENT_PARAMETERS presentationParameters = {};

    ComPtr<IDXGISwapChain> dxgiSwapChain;

    Direct3DSwapChain9(Direct3DDevice9* pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters);
    virtual ~Direct3DSwapChain9();

    /*** IUnknown methods ***/
    HRESULT QueryInterface(REFIID riid, void** ppvObj);

    /*** IDirect3DSwapChain9 methods ***/
    HRESULT Present(CONST RECT* pSourceRect, CONST RECT* pDestRect, HWND hDestWindowOverride, CONST RGNDATA* pDirtyRegion, DWORD dwFlags);
    HRESULT GetFrontBufferData(IDirect3DSurface9* pDestSurface);
    HRESULT GetBackBuffer(UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface9** ppBackBuffer);
    HRESULT GetRasterStatus(D3DRASTER_STATUS* pRasterStatus);
    HRESULT GetDisplayMode(D3DDISPLAYMODE* pMode);
    HRESULT GetDevice(IDirect3DDevice9** ppDevice);
    HRESULT GetPresentParameters(D3DPRESENT_PARAMETERS* pPresentationParameters);
    HRESULT GetLastPresentCount(UINT* pLastPresentCount);
    HRESULT GetPresentStats(D3DPRESENTSTATS* pPresentationStatistics);
    HRESULT GetDisplayModeEx(D3DDISPLAYMODEEX* pMode, D3DDISPLAYROTATION* pRotation);
};
