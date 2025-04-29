//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <d3d12.h>
#include "Direct3DDevice9.h"
#include "Direct3DIndexBuffer9.h"

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
Direct3DIndexBuffer9::Direct3DIndexBuffer9(Direct3DDevice9* pDevice, ID3D12Resource* pD3D12Resource) : Direct3DResource9<IDirect3DIndexBuffer9>(pDevice)
{
    d3d12Resource = pD3D12Resource;
    d3d12ResourceDesc = pD3D12Resource->GetDesc();
    d3d12ResourceAddress = pD3D12Resource->GetGPUVirtualAddress();
}
//------------------------------------------------------------------------------
Direct3DIndexBuffer9::~Direct3DIndexBuffer9()
{
    device->Destroy(D3D12_DESCRIPTOR_HEAP_TYPE(0), {}, d3d12Resource);
}
//------------------------------------------------------------------------------
HRESULT Direct3DIndexBuffer9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DIndexBuffer9) ||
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
D3DRESOURCETYPE Direct3DIndexBuffer9::GetType()
{
    return D3DRTYPE_INDEXBUFFER;
}
//------------------------------------------------------------------------------
HRESULT Direct3DIndexBuffer9::Lock(UINT OffsetToLock, UINT SizeToLock, void** ppbData, DWORD Flags)
{
    D3D12_RANGE range = {};
    void* data = nullptr;
    if (d3d12Resource->Map(0, &range, &data) != S_OK)
        return D3DERR_NOTAVAILABLE;

    (*ppbData) = (char*)data + OffsetToLock;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DIndexBuffer9::Unlock()
{
    d3d12Resource->Unmap(0, nullptr);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DIndexBuffer9::GetDesc(D3DINDEXBUFFER_DESC* pDesc)
{
    pDesc->Format = D3DFMT_INDEX16;
    pDesc->Type = D3DRTYPE_INDEXBUFFER;
    pDesc->Usage = D3DUSAGE_WRITEONLY;
    pDesc->Pool = D3DPOOL_DEFAULT;
    pDesc->Size = UINT(d3d12ResourceDesc.Width);

    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
