//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#pragma once

#include "Unknown.h"

namespace d3d12
{

#include "Direct3DResource9.h"
#include "Direct3DEnum9.h"

struct Direct3DShader9 : public Direct3DResource9<IDirect3DResource9>
                       , public Direct3DEnum9
{
    DWORD* function = nullptr;
    DWORD length = 0;

    void* pipelineStates = nullptr;

    Direct3DShader9(Direct3DDevice9* pDevice, CONST DWORD* pFunction);
    virtual ~Direct3DShader9();

    /*** IUnknown methods ***/
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) override;

    /*** ID3D12PipelineState ***/
    HRESULT STDMETHODCALLTYPE SetPipelineState(ID3D12GraphicsCommandList* pCommandList);
};

}   // namespace d3d12
