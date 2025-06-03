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
#include "Direct3DVertexBuffer9.h"

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
Direct3DVertexBuffer9::Direct3DVertexBuffer9(Direct3DDevice9* pDevice, ID3D12Resource* pD3D12Resource, D3D12_RESOURCE_STATES States) : Direct3DResource9<IDirect3DVertexBuffer9>(pDevice)
{
    d3d12Resource = pD3D12Resource;
    d3d12ResourceDesc = pD3D12Resource->GetDesc();
    d3d12ResourceBarrier =
    {
        .Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION,
        .Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE,
        .Transition =
        {
            .pResource = d3d12Resource,
            .Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES,
            .StateBefore = States,
            .StateAfter = States,
        },
    };
    d3d12ResourceAddress = pD3D12Resource->GetGPUVirtualAddress();
    pD3D12Resource->GetHeapProperties(&d3d12ResourceHeapProperties, nullptr);
}
//------------------------------------------------------------------------------
Direct3DVertexBuffer9::~Direct3DVertexBuffer9()
{
    device->Destroy(D3D12_DESCRIPTOR_HEAP_TYPE(0), {}, d3d12Resource);
}
//------------------------------------------------------------------------------
HRESULT Direct3DVertexBuffer9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DVertexBuffer9) ||
        riid == __uuidof(IDirect3DResource9) ||
        riid == __uuidof(IUnknown))
    {
        this->AddRef();
        (*ppvObj) = this;
        return S_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
D3DRESOURCETYPE Direct3DVertexBuffer9::GetType()
{
    return D3DRTYPE_VERTEXBUFFER;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVertexBuffer9::Lock(UINT OffsetToLock, UINT SizeToLock, void** ppbData, DWORD Flags)
{
    ID3D12Resource* resource = d3d12Resource;
    if (d3d12ResourceHeapProperties.Type == D3D12_HEAP_TYPE_DEFAULT)
    {
        if (d3d12Upload == nullptr)
        {
            D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_UPLOAD };
            D3D12_RESOURCE_DESC desc =
            {
                .Dimension = D3D12_RESOURCE_DIMENSION_BUFFER,
                .Width = d3d12ResourceDesc.Width,
                .Height = 1,
                .DepthOrArraySize = 1,
                .MipLevels = 1,
                .SampleDesc = { .Count = 1 },
                .Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR,
            };

            device->d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_COPY_SOURCE, nullptr, IID_PPV_ARGS(&d3d12Upload.ref()));
            if (d3d12Upload == nullptr)
                return D3DERR_OUTOFVIDEOMEMORY;
        }

        d3d12UploadOffset = OffsetToLock;
        d3d12UploadSize = SizeToLock;

        resource = d3d12Upload;
    }

    D3D12_RANGE range = {};
    void* data = nullptr;
    if (resource->Map(0, &range, &data) != S_OK)
        return D3DERR_NOTAVAILABLE;

    (*ppbData) = (char*)data + OffsetToLock;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVertexBuffer9::Unlock()
{
    if (d3d12Upload == nullptr)
    {
        d3d12Resource->Unmap(0, nullptr);
        return D3D_OK;
    }
    d3d12Upload->Unmap(0, nullptr);

    ComPtr<ID3D12CommandAllocator> commandAllocator;
    ComPtr<ID3D12GraphicsCommandList> commandList;
    device->BeginImmediatedCommandList(&commandList.ref(), &commandAllocator.ref(), Direct3D9::COMMANDLIST_PROLOG);

    Barrier(commandList, D3D12_RESOURCE_STATE_COPY_DEST);
    commandList->CopyBufferRegion(d3d12Resource, d3d12UploadOffset, d3d12Upload, d3d12UploadOffset, d3d12UploadSize);
    Barrier(commandList, D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);

    device->EndImmediatedCommandList(commandList, commandAllocator, d3d12Upload);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVertexBuffer9::GetDesc(D3DVERTEXBUFFER_DESC* pDesc)
{
    pDesc->Format = D3DFMT_VERTEXDATA;
    pDesc->Type = D3DRTYPE_VERTEXBUFFER;
    pDesc->Usage = D3DUSAGE_WRITEONLY;
    pDesc->Pool = D3DPOOL_DEFAULT;
    pDesc->Size = UINT(d3d12ResourceDesc.Width);
    pDesc->FVF = 0;

    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVertexBuffer9::Barrier(ID3D12GraphicsCommandList* pD3D12CommandList, D3D12_RESOURCE_STATES State)
{
    if (d3d12ResourceBarrier.Transition.StateAfter != State)
    {
        d3d12ResourceBarrier.Transition.StateBefore = d3d12ResourceBarrier.Transition.StateAfter;
        d3d12ResourceBarrier.Transition.StateAfter = State;
        pD3D12CommandList->ResourceBarrier(1, &d3d12ResourceBarrier);
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
