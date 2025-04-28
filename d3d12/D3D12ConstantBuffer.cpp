//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <d3d12.h>
#include "Direct3D9.h"
#include "Direct3DDevice9.h"
#include "Direct3DSurface9.h"
#include "Direct3DVertexDeclaration9.h"
#include "D3D12ConstantBuffer.h"

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
D3D12ConstantBuffer::D3D12ConstantBuffer(Direct3DDevice9* pDevice) : Direct3DResource9(pDevice)
{
    GetSize(&d3d12ResourceSize, TRUE);

    d3d12Handles = new Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE>[256]{};
    d3d12HandleAvailable = 256;
    d3d12HandleSize = 256;
}
//------------------------------------------------------------------------------
D3D12ConstantBuffer::~D3D12ConstantBuffer()
{
    for (UINT i = 0; i < d3d12HandleSize; ++i)
    {
        if (d3d12Handles[i].right.ptr == 0)
            continue;
        device->Destroy(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, d3d12Handles[i], nullptr);
    }
    delete[] d3d12Handles;

    device->Destroy(D3D12_DESCRIPTOR_HEAP_TYPE(0), {}, d3d12Resource);
}
//------------------------------------------------------------------------------
HRESULT D3D12ConstantBuffer::QueryInterface(REFIID riid, void** ppvObj)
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
HRESULT D3D12ConstantBuffer::Map(void** ppData)
{
    D3D12_RANGE range = {};
    return d3d12Resource->Map(0, &range, ppData);
}
//------------------------------------------------------------------------------
HRESULT D3D12ConstantBuffer::Unmap()
{
    d3d12Resource->Unmap(0, nullptr);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT D3D12ConstantBuffer::Present()
{
    d3d12HandleAvailable = d3d12HandleSize;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT D3D12ConstantBuffer::GetSize(UINT* pSize, BOOL Expand)
{
    if (Expand)
    {
        device->Destroy(D3D12_DESCRIPTOR_HEAP_TYPE(0), {}, d3d12Resource);

        d3d12Resource = nullptr;
        d3d12ResourceSize = d3d12ResourceSize ? d3d12ResourceSize * 2 : 256;

        D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_UPLOAD };
        D3D12_RESOURCE_DESC resourceDesc =
        {
            .Dimension = D3D12_RESOURCE_DIMENSION_BUFFER,
            .Width = (sizeof(__m128) * d3d12ResourceSize + D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT - 1) & ~(D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT - 1),
            .Height = 1,
            .DepthOrArraySize = 1,
            .MipLevels = 1,
            .SampleDesc = {.Count = 1 },
            .Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR,
        };

        device->d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &resourceDesc, D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER, nullptr, IID_PPV_ARGS(&d3d12Resource.ref()));
    }
    (*pSize) = d3d12ResourceSize;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT D3D12ConstantBuffer::SetConstantBuffer(ID3D12GraphicsCommandList* pCommandList, UINT RootParameterIndex, D3D12_RANGE Range)
{
    if (d3d12HandleAvailable == 0)
    {
        Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE>* handles = new Pair<D3D12_CPU_DESCRIPTOR_HANDLE, D3D12_GPU_DESCRIPTOR_HANDLE>[d3d12HandleSize * 2]{};
        for (UINT i = 0; i < d3d12HandleSize; ++i)
        {
            handles[d3d12HandleSize + i] = d3d12Handles[i];
        }
        delete[] d3d12Handles;
        d3d12Handles = handles;
        d3d12HandleAvailable = d3d12HandleSize;
        d3d12HandleSize = d3d12HandleSize * 2;
    }
    d3d12HandleAvailable--;
    if (d3d12Handles[d3d12HandleAvailable].right.ptr == 0)
    {
        device->HeapAlloc(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, &d3d12Handles[d3d12HandleAvailable]);
    }

    D3D12_CONSTANT_BUFFER_VIEW_DESC desc =
    {
        .BufferLocation = d3d12Resource->GetGPUVirtualAddress() + Range.Begin * sizeof(__m128),
        .SizeInBytes = UINT(Range.End - Range.Begin) * sizeof(__m128),
    };
    device->d3d12Device->CreateConstantBufferView(&desc, d3d12Handles[d3d12HandleAvailable].left);
 
    pCommandList->SetGraphicsRootDescriptorTable(RootParameterIndex, d3d12Handles[d3d12HandleAvailable].right);
    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
