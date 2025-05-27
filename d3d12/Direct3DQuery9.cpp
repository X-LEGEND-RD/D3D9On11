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
Direct3DQuery9::Direct3DQuery9(Direct3DDevice9* pDevice, D3DQUERYTYPE Type, D3D12_QUERY_TYPE D3D12Type)
{
    device = pDevice;
    type = Type;

    if (type == D3DQUERYTYPE_TIMESTAMPFREQ)
        return;

    d3d12Type = D3D12Type;

    d3d12QueryIndex = UINT_MAX;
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
    {
        return D3D_OK;
    }
    if (device->d3d12CommandList == nullptr)
        return D3DERR_NOTAVAILABLE;

    switch (dwIssueFlags)
    {
    case D3DISSUE_BEGIN:
        d3d12QueryIndex = (device->d3d12QueryIndex++) & (device->d3d12QueryTotal - 1);
        device->d3d12CommandList->BeginQuery(device->d3d12Query, d3d12Type, d3d12QueryIndex);
        return D3D_OK;
    case D3DISSUE_END:
        device->d3d12CommandList->EndQuery(device->d3d12Query, d3d12Type, d3d12QueryIndex);
        d3d12Fence = device->d3d12FenceCurrent;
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
    D3D12_RANGE range = { sizeof(UINT64) * d3d12QueryIndex, sizeof(UINT64) * (d3d12QueryIndex + 1) };
    device->d3d12QueryReadback->Map(0, &range, &data);
    if (data)
    {
        memcpy(pData, (UINT64*)data + d3d12QueryIndex, dwSize);
    }
    device->d3d12QueryReadback->Unmap(0, nullptr);
    d3d12Fence = UINT64_MAX;

    return S_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
