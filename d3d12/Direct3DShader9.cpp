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
#include "Direct3DShader9.h"
#include "Direct3DSurface9.h"
#include "Direct3DVertexDeclaration9.h"

typedef std::pair<void*, size_t> Key;
typedef std::unordered_map<Key, ComPtr<ID3D12PipelineState>> ShaderMap;

namespace std {
    template<> struct hash<Key> {
        size_t operator () (const Key& key) const {
            return std::hash<void*>()(key.first) ^ std::hash<size_t>()(key.second);
        }
    };
}

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
Direct3DShader9::Direct3DShader9(Direct3DDevice9* pDevice, CONST DWORD* pFunction) : Direct3DResource9(pDevice)
{
    length = pFunction[6] / sizeof(DWORD);
    function = new DWORD[length];
    for (DWORD i = 0; i < length; ++i)
    {
        function[i] = pFunction[i];
    }
}
//------------------------------------------------------------------------------
Direct3DShader9::~Direct3DShader9()
{
    delete[] function;
    delete (ShaderMap*)pipelineStates;
}
//------------------------------------------------------------------------------
HRESULT Direct3DShader9::QueryInterface(REFIID riid, void** ppvObj)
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
HRESULT Direct3DShader9::SetPipelineState(ID3D12GraphicsCommandList* pCommandList)
{
    if (pipelineStates == nullptr)
    {
        pipelineStates = new ShaderMap;
    }
    auto& map = *(ShaderMap*)pipelineStates;
    auto* vertexDeclaration = device->vertexDeclaration.ref();
    auto* depthStencl = device->depthStencil.ref();
    int shift = 0;

    Key key;
    key.first = device->d3d12PixelShader;
    key.second = 0;
    key.second ^= size_t(device->blendStateKey)                                             << shift; shift += 15;
    key.second ^= size_t(device->depthStencilStateKey)                                      << shift; shift +=  8;
    key.second ^= size_t(device->rasterizerStateKey)                                        << shift; shift +=  5;
    key.second ^= size_t(vertexDeclaration ? vertexDeclaration->d3d12InputElementCount : 0) << shift; shift +=  5;
    key.second ^= size_t(depthStencl ? depthStencl->d3d12ResourceDesc.Format : 0)           << shift; shift +=  6;
    for (auto& renderTarget : device->renderTargets)
    {
        if (renderTarget == nullptr)
            break;
        key.second ^= size_t(renderTarget->d3d12ResourceDesc.Format)                        << shift; shift +=  7;
    }

    auto& pipelineState = map[key];
    if (pipelineState == nullptr)
    {
        Direct3DShader9* pixelShader = device->d3d12PixelShader;

        D3D12_GRAPHICS_PIPELINE_STATE_DESC desc =
        {
            .pRootSignature = device->d3d12RootSignature,
            .VS =
            {
                .pShaderBytecode = function,
                .BytecodeLength = length * sizeof(DWORD),
            },
            .PS =
            {
                .pShaderBytecode = pixelShader ? pixelShader->function : nullptr,
                .BytecodeLength = pixelShader ? pixelShader->length * sizeof(DWORD) : 0,
            },
            .BlendState = to<D3D12_BLEND_DESC>(device->blendStateKey),
            .SampleMask = UINT_MAX,
            .RasterizerState = to<D3D12_RASTERIZER_DESC>(device->rasterizerStateKey),
            .DepthStencilState = to<D3D12_DEPTH_STENCIL_DESC>(device->depthStencilStateKey),
            .InputLayout =
            {
                .pInputElementDescs = vertexDeclaration->d3d12InputElements,
                .NumElements = vertexDeclaration->d3d12InputElementCount,
            },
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
