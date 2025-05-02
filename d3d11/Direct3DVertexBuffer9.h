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

namespace d3d11
{

#include "Direct3DResource9.h"

struct Direct3DVertexBuffer9 : public Direct3DResource9<IDirect3DVertexBuffer9>
                             , public Direct3DEnum9
{
    D3D11_BUFFER_DESC d3d11BufferDesc = {};
    ComPtr<ID3D11Buffer> d3d11Buffer;

    Direct3DVertexBuffer9(Direct3DDevice9* pDevice, ID3D11Buffer* pD3D11Buffer);
    virtual ~Direct3DVertexBuffer9();

    ComPtr<ID3D11Buffer> d3d11Upload;
    UINT d3d11UploadOffset = 0;
    UINT d3d11UploadSize = 0;

    /*** IUnknown methods ***/
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) override;

    /*** IDirect3DResource9 methods ***/
    D3DRESOURCETYPE STDMETHODCALLTYPE GetType() override;

    /*** IDirect3DVertexBuffer9 methods ***/
    HRESULT STDMETHODCALLTYPE Lock(UINT OffsetToLock, UINT SizeToLock, void** ppbData, DWORD Flags) override;
    HRESULT STDMETHODCALLTYPE Unlock() override;
    HRESULT STDMETHODCALLTYPE GetDesc(D3DVERTEXBUFFER_DESC* pDesc) override;
};

}   // namespace d3d11
