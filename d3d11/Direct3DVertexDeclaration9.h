//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#pragma once

#include "Unknown.h"

namespace d3d11
{

struct Direct3DVertexDeclaration9 : public Unknown<IDirect3DVertexDeclaration9>
{
    Direct3DDevice9* device = nullptr;

    D3DVERTEXELEMENT9 elements[MAXD3DDECLLENGTH] = {};
    UINT numElements = 0;

    ComPtr<ID3D11InputLayout> d3d11InputLayout;

    Direct3DVertexDeclaration9(Direct3DDevice9* pDevice, CONST D3DVERTEXELEMENT9* pElement);
    virtual ~Direct3DVertexDeclaration9();

    /*** IUnknown methods ***/
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) override;

    /*** IDirect3DVertexDeclaration9 methods ***/
    HRESULT STDMETHODCALLTYPE GetDevice(IDirect3DDevice9** ppDevice) override;
    HRESULT STDMETHODCALLTYPE GetDeclaration(D3DVERTEXELEMENT9* pElement, UINT* pNumElements) override;
};

}   // namespace d3d11
