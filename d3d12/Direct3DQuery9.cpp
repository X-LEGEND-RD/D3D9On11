//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <d3d12.h>
#include <dxgi1_4.h>
#include "Direct3D9.h"
#include "Direct3DDevice9.h"
#include "Direct3DSwapchain9.h"
#include "Direct3DQuery9.h"

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
Direct3DQuery9::Direct3DQuery9(Direct3DDevice9* pDevice, ID3D12QueryHeap* pD3D12Query, D3DQUERYTYPE Type, D3D12_QUERY_TYPE D3D12Type)
{
    device = pDevice;
    type = Type;

    if (type == D3DQUERYTYPE_TIMESTAMPFREQ)
        return;

    d3d12Query = pD3D12Query;
    d3d12Type = D3D12Type;

    D3D12_HEAP_PROPERTIES propDefault = { .Type = D3D12_HEAP_TYPE_DEFAULT };
    D3D12_HEAP_PROPERTIES propReadback = { .Type = D3D12_HEAP_TYPE_READBACK };
    D3D12_RESOURCE_DESC desc =
    {
        .Dimension = D3D12_RESOURCE_DIMENSION_BUFFER,
        .Width = sizeof(UINT64),
        .Height = 1,
        .DepthOrArraySize = 1,
        .MipLevels = 1,
        .SampleDesc = { .Count = 1 },
        .Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR,
    };
    device->d3d12Device->CreateCommittedResource(&propDefault, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&d3d12ResourceDefault.ref()));
    device->d3d12Device->CreateCommittedResource(&propReadback, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_COMMON, nullptr, IID_PPV_ARGS(&d3d12ResourceReadback.ref()));

    d3d12ResourceBarrier =
    {
        .Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION,
        .Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE,
        .Transition =
        {
            .pResource = d3d12ResourceDefault,
            .StateBefore = D3D12_RESOURCE_STATE_COMMON,
            .StateAfter = D3D12_RESOURCE_STATE_COMMON,
        },
    };
    d3d12Fence = UINT64_MAX;
}
//------------------------------------------------------------------------------
Direct3DQuery9::~Direct3DQuery9()
{
}
//------------------------------------------------------------------------------
HRESULT Direct3DQuery9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DQuery9) ||
        riid == __uuidof(IUnknown))
    {
        this->AddRef();
        (*ppvObj) = this;
        return S_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DQuery9::GetDevice(IDirect3DDevice9** ppDevice)
{
    device->AddRef();
    (*ppDevice) = device;
    return D3D_OK;
}
//------------------------------------------------------------------------------
D3DQUERYTYPE Direct3DQuery9::GetType()
{
    return type;
}
//------------------------------------------------------------------------------
DWORD Direct3DQuery9::GetDataSize()
{
    switch (type)
    {
    case D3DQUERYTYPE_OCCLUSION:            return sizeof(DWORD);
    case D3DQUERYTYPE_TIMESTAMP:            return sizeof(UINT64);
    case D3DQUERYTYPE_TIMESTAMPFREQ:        return sizeof(UINT64);
    default:                                return 0;
    }
}
//------------------------------------------------------------------------------
HRESULT Direct3DQuery9::Issue(DWORD dwIssueFlags)
{
    if (type == D3DQUERYTYPE_TIMESTAMPFREQ)
        return S_OK;

    switch (dwIssueFlags)
    {
    case D3DISSUE_BEGIN:
        device->d3d12CommandList->BeginQuery(d3d12Query, d3d12Type, 0);
        return D3D_OK;
    case D3DISSUE_END:
        device->d3d12CommandList->EndQuery(d3d12Query, d3d12Type, 0);
        if (d3d12ResourceBarrier.Transition.StateAfter != D3D12_RESOURCE_STATE_COPY_DEST)
        {
            d3d12ResourceBarrier.Transition.StateBefore = d3d12ResourceBarrier.Transition.StateAfter;
            d3d12ResourceBarrier.Transition.StateAfter = D3D12_RESOURCE_STATE_COPY_DEST;
            device->d3d12CommandList->ResourceBarrier(1, &d3d12ResourceBarrier);
        }
        device->d3d12CommandList->ResolveQueryData(d3d12Query, d3d12Type, 0, 1, d3d12ResourceDefault, 0);
        if (true)
        {
            ComPtr<ID3D12CommandAllocator> commandAllocator;
            ComPtr<ID3D12GraphicsCommandList> commandList;
            device->BeginImmediatedCommandList(&commandList.ref(), &commandAllocator.ref(), 2);
            d3d12ResourceBarrier.Transition.StateBefore = D3D12_RESOURCE_STATE_COPY_DEST;
            d3d12ResourceBarrier.Transition.StateAfter = D3D12_RESOURCE_STATE_COPY_SOURCE;
            commandList->ResourceBarrier(1, &d3d12ResourceBarrier);
            commandList->CopyResource(d3d12ResourceReadback, d3d12ResourceDefault);
            d3d12ResourceBarrier.Transition.StateBefore = D3D12_RESOURCE_STATE_COPY_SOURCE;
            d3d12ResourceBarrier.Transition.StateAfter = D3D12_RESOURCE_STATE_PREDICATION;
            commandList->ResourceBarrier(1, &d3d12ResourceBarrier);
            d3d12ResourceBarrier.Transition.StateBefore = D3D12_RESOURCE_STATE_PREDICATION;
            d3d12ResourceBarrier.Transition.StateAfter = D3D12_RESOURCE_STATE_COPY_DEST;
            commandList->ResourceBarrier(1, &d3d12ResourceBarrier);
            d3d12Fence = device->d3d12FenceCurrent;
            device->EndImmediatedCommandList(commandList, commandAllocator, nullptr);
        }
        return D3D_OK;
    default:
        return D3DERR_NOTAVAILABLE;
    }
}
//------------------------------------------------------------------------------
HRESULT Direct3DQuery9::GetData(void* pData, DWORD dwSize, DWORD dwGetDataFlags)
{
    if (type == D3DQUERYTYPE_TIMESTAMPFREQ)
    {
        device->d3d12CommandQueue->GetTimestampFrequency((UINT64*)pData);
        return S_OK;
    }
    if (d3d12Fence > device->d3d12FenceComplete)
        return S_FALSE;

    void* data = nullptr;
    d3d12ResourceReadback->Map(0, nullptr, &data);
    if (data)
    {
        memcpy(pData, data, dwSize);
    }
    d3d12ResourceReadback->Unmap(0, nullptr);
    d3d12Fence = UINT64_MAX;

    return S_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
