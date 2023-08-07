//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#pragma once

#include "Direct3DResource9.h"
#include "Direct3DEnum9.h"

struct Direct3DVertexBuffer9 : public Direct3DResource9<IDirect3DVertexBuffer9>
                             , public Direct3DEnum9
{
    D3D11_BUFFER_DESC d3d11BufferDesc = {};
    ComPtr<ID3D11Buffer> d3d11Buffer;

    Direct3DVertexBuffer9(Direct3DDevice9* pDevice, ID3D11Buffer* pD3D11Buffer);
    virtual ~Direct3DVertexBuffer9();

    /*** IUnknown methods ***/
    HRESULT QueryInterface(REFIID riid, void** ppvObj) override;

    /*** IDirect3DResource9 methods ***/
    D3DRESOURCETYPE GetType() override;

    /*** IDirect3DVertexBuffer9 methods ***/
    HRESULT Lock(UINT OffsetToLock, UINT SizeToLock, void** ppbData, DWORD Flags) override;
    HRESULT Unlock() override;
    HRESULT GetDesc(D3DVERTEXBUFFER_DESC* pDesc) override;
};
