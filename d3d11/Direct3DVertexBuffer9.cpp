//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <d3d11_1.h>
#include "Direct3DDevice9.h"
#include "Direct3DVertexBuffer9.h"

//------------------------------------------------------------------------------
namespace d3d11
{
//------------------------------------------------------------------------------
Direct3DVertexBuffer9::Direct3DVertexBuffer9(Direct3DDevice9* pDevice, ID3D11Buffer* pD3D11Buffer) : Direct3DResource9<IDirect3DVertexBuffer9>(pDevice)
{
    pD3D11Buffer->GetDesc(&d3d11BufferDesc);

    d3d11Buffer = pD3D11Buffer;
}
//------------------------------------------------------------------------------
Direct3DVertexBuffer9::~Direct3DVertexBuffer9()
{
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
    D3D11_MAPPED_SUBRESOURCE mappedSubresource = {};
    if (device->d3d11DeviceContext->Map(d3d11Buffer, 0, to<D3D11_MAP>(Flags, D3DRTYPE_VERTEXBUFFER), 0, &mappedSubresource) != S_OK)
        return D3DERR_NOTAVAILABLE;

    (*ppbData) = (char*)mappedSubresource.pData + OffsetToLock;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVertexBuffer9::Unlock()
{
    device->d3d11DeviceContext->Unmap(d3d11Buffer, 0);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVertexBuffer9::GetDesc(D3DVERTEXBUFFER_DESC* pDesc)
{
    pDesc->Format = D3DFMT_VERTEXDATA;
    pDesc->Type = D3DRTYPE_VERTEXBUFFER;
    pDesc->Usage = D3DUSAGE_WRITEONLY;
    pDesc->Pool = D3DPOOL_DEFAULT;
    pDesc->Size = d3d11BufferDesc.ByteWidth;
    pDesc->FVF = 0;

    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d11
//------------------------------------------------------------------------------
