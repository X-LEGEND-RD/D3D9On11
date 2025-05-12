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

struct Direct3DDevice9;
struct D3D12Shader : public Unknown<IUnknown>
                   , public Direct3DEnum9
{
    Direct3DDevice9* device = nullptr;

    DWORD shaderType = 0;
    DWORD shaderId = 0;

    D3D12_SHADER_BYTECODE d3d12ShaderCode = {};

    void* pipelineStates = nullptr;
    DWORD slopeScaledDepthBias = 0;

    D3D12Shader(Direct3DDevice9* pDevice, DWORD Type, CONST DWORD* pFunction);
    virtual ~D3D12Shader();

    /*** IUnknown methods ***/
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) override;

    /*** D3D12Shader methods ***/
    HRESULT STDMETHODCALLTYPE SetPipelineState(ID3D12GraphicsCommandList* pCommandList);
};

}   // namespace d3d12
