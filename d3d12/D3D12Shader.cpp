//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#undef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#include <unordered_map>
#include <d3d12.h>
#include "Direct3D9.h"
#include "Direct3DDevice9.h"
#include "Direct3DSurface9.h"
#include "Direct3DVertexDeclaration9.h"
#include "D3D12Shader.h"

typedef std::unordered_map<UINT64, ComPtr<ID3D12PipelineState>> ShaderMap;

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
D3D12Shader::D3D12Shader(Direct3DDevice9* pDevice, DWORD Type, CONST DWORD* pFunction)
{
    device = pDevice;

    shaderType = Type;
    if (Type == D3DPS_VERSION(4, 0))
    {
        static DWORD id = 0;
        shaderId = id++;
    }

    SIZE_T length = pFunction[6];
    DWORD* function = new DWORD[length];
    for (SIZE_T i = 0, count = length / sizeof(DWORD); i < count; ++i)
    {
        function[i] = pFunction[i];
    }
    d3d12ShaderCode = { function, length };
}
//------------------------------------------------------------------------------
D3D12Shader::~D3D12Shader()
{
    delete[] d3d12ShaderCode.pShaderBytecode;
    delete (ShaderMap*)pipelineStates;
}
//------------------------------------------------------------------------------
HRESULT D3D12Shader::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IUnknown))
    {
        this->AddRef();
        (*ppvObj) = this;
        return S_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
HRESULT D3D12Shader::SetPipelineState(ID3D12GraphicsCommandList* pCommandList)
{
    if (pipelineStates == nullptr)
    {
        pipelineStates = new ShaderMap;
        slopeScaledDepthBias = device->renderStates[D3DRS_SLOPESCALEDEPTHBIAS];
    }
    auto& map = *(ShaderMap*)pipelineStates;
    auto* pixelShader = device->d3d12PixelShader.ref();
    auto* depthStencl = device->depthStencil.ref();

    if (slopeScaledDepthBias != device->renderStates[D3DRS_SLOPESCALEDEPTHBIAS])
    {
        slopeScaledDepthBias = device->renderStates[D3DRS_SLOPESCALEDEPTHBIAS];
        for (auto& [key, pipelineState] : map)
        {
            char rasterizerStateKey = char(key >> (12 + 15 + 8));
            RasterizerStateKey state = *(RasterizerStateKey*)&rasterizerStateKey;
            if (state.SLOPESCALEDEPTHBIAS)
            {
                device->Destroy(D3D12_DESCRIPTOR_HEAP_TYPE(0), {}, pipelineState);
                pipelineState = nullptr;
            }
        }
#if defined(_DEBUG) || defined(_RELEASE)
        OutputDebugStringA("SlopeScaledDepthBias Updated\n");
#endif
    }

    UINT64 shift = 0;
    UINT64 key = 0;
    key ^= UINT64(pixelShader ? pixelShader->shaderId : 0)                  << shift; shift += 12;
    key ^= UINT64(device->blendStateKey)                                    << shift; shift += 15;
    key ^= UINT64(device->depthStencilStateKey)                             << shift; shift +=  8;
    key ^= UINT64(device->rasterizerStateKey)                               << shift; shift +=  5;
    key ^= UINT64(depthStencl ? depthStencl->d3d12ResourceDesc.Format : 0)  << shift; shift +=  6;
    for (auto& renderTarget : device->renderTargets)
    {
        if (renderTarget == nullptr)
            break;
        key ^= size_t(renderTarget->d3d12ResourceDesc.Format)               << shift; shift +=  7;
    }

    auto& pipelineState = map[key];
    if (pipelineState == nullptr)
    {
        auto* vertexDeclaration = device->vertexDeclaration.ref();

        D3D12_GRAPHICS_PIPELINE_STATE_DESC desc =
        {
            .pRootSignature = device->d3d12RootSignature,
            .VS = d3d12ShaderCode,
            .PS = pixelShader ? pixelShader->d3d12ShaderCode : D3D12_SHADER_BYTECODE{},
            .BlendState = to<D3D12_BLEND_DESC>(device->blendStateKey),
            .SampleMask = UINT_MAX,
            .RasterizerState = to<D3D12_RASTERIZER_DESC>(device->rasterizerStateKey, device->renderStates),
            .DepthStencilState = to<D3D12_DEPTH_STENCIL_DESC>(device->depthStencilStateKey),
            .InputLayout = vertexDeclaration ? vertexDeclaration->d3d12InputLayout : D3D12_INPUT_LAYOUT_DESC{},
            .PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE,
            .SampleDesc = { .Count = 1 },
            .NodeMask = 1,
        };

        for (auto& renderTarget : device->renderTargets)
        {
            if (renderTarget == nullptr)
                break;
            desc.RTVFormats[desc.NumRenderTargets] = renderTarget->d3d12ResourceDesc.Format;
            desc.NumRenderTargets++;
        }
        desc.DSVFormat = depthStencl ? depthStencl->d3d12ResourceDesc.Format : DXGI_FORMAT_UNKNOWN;

        device->d3d12Device->CreateGraphicsPipelineState(&desc, IID_PPV_ARGS(&pipelineState.ref()));
    }

    pCommandList->SetPipelineState(pipelineState);
    return S_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
