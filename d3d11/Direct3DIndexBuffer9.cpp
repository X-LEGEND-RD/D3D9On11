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
#include "Direct3DIndexBuffer9.h"

//------------------------------------------------------------------------------
namespace d3d11
{
//------------------------------------------------------------------------------
Direct3DIndexBuffer9::Direct3DIndexBuffer9(Direct3DDevice9* pDevice, ID3D11Buffer* pD3D11Buffer) : Direct3DResource9<IDirect3DIndexBuffer9>(pDevice)
{
    pD3D11Buffer->GetDesc(&d3d11BufferDesc);

    d3d11Buffer = pD3D11Buffer;
}
//------------------------------------------------------------------------------
Direct3DIndexBuffer9::~Direct3DIndexBuffer9()
{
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
    ID3D11Buffer* buffer = d3d11Buffer;
    if (d3d11BufferDesc.Usage == D3D11_USAGE_DEFAULT)
    {
        if (d3d11Upload == nullptr)
        {
            D3D11_BUFFER_DESC desc =
            {
                .ByteWidth = d3d11BufferDesc.ByteWidth,
                .Usage = D3D11_USAGE_STAGING,
                .CPUAccessFlags = D3D11_CPU_ACCESS_WRITE,
            };

            if (device->d3d11Device->CreateBuffer(&desc, nullptr, &d3d11Upload.ref()) != S_OK)
                return D3DERR_OUTOFVIDEOMEMORY;
        }

        d3d11UploadOffset = OffsetToLock;
        d3d11UploadSize = SizeToLock;
        Flags = 0;

        buffer = d3d11Upload;
    }

    D3D11_MAPPED_SUBRESOURCE mappedSubresource = {};
    if (device->d3d11DeviceContext->Map(buffer, 0, to<D3D11_MAP>(d3d11BufferDesc.Usage, Flags, D3DRTYPE_INDEXBUFFER), 0, &mappedSubresource) != S_OK)
        return D3DERR_NOTAVAILABLE;

    (*ppbData) = (char*)mappedSubresource.pData + OffsetToLock;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DIndexBuffer9::Unlock()
{
    if (d3d11Upload == nullptr)
    {
        device->d3d11DeviceContext->Unmap(d3d11Buffer, 0);
        return D3D_OK;
    }
    device->d3d11DeviceContext->Unmap(d3d11Upload, 0);

    D3D11_BOX box =
    {
        .left = d3d11UploadOffset,
        .right = d3d11UploadOffset + d3d11UploadSize,
        .bottom = 1,
        .back = 1,
    };
    device->d3d11DeviceContext->CopySubresourceRegion(d3d11Buffer, 0, d3d11UploadOffset, 0, 0, d3d11Upload, 0, &box);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DIndexBuffer9::GetDesc(D3DINDEXBUFFER_DESC* pDesc)
{
    pDesc->Format = D3DFMT_INDEX16;
    pDesc->Type = D3DRTYPE_INDEXBUFFER;
    pDesc->Usage = D3DUSAGE_WRITEONLY;
    pDesc->Pool = D3DPOOL_DEFAULT;
    pDesc->Size = d3d11BufferDesc.ByteWidth;

    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d11
//------------------------------------------------------------------------------
