//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <d3d11_1.h>
#include "Direct3D9.h"
#include "Direct3DDevice9.h"
#include "Direct3DVolume9.h"

//------------------------------------------------------------------------------
namespace d3d11
{
//------------------------------------------------------------------------------
Direct3DVolume9::Direct3DVolume9(Direct3DDevice9* pDevice, ID3D11Texture3D* pD3D11Texture, UINT MipSlice, UINT ArraySlice, UINT MipLevels)
{
    pD3D11Texture->GetDesc(&d3d11TextureDesc);

    device = pDevice;

    mipSlice = MipSlice;
    arraySlice = ArraySlice;
    mipLevels = MipLevels;

    d3d11Texture = pD3D11Texture;

    if (mipSlice != 0 || arraySlice != 0)
        return;

    if (d3d11TextureDesc.BindFlags & D3D11_BIND_SHADER_RESOURCE)
    {
        D3D11_SHADER_RESOURCE_VIEW_DESC shaderResourceViewDesc =
        {
            .Format = d3d11TextureDesc.Format,
            .ViewDimension = D3D11_SRV_DIMENSION_TEXTURE3D,
            .Texture3D =
            {
                .MipLevels = d3d11TextureDesc.MipLevels,
            },
        };

        device->d3d11Device->CreateShaderResourceView(d3d11Texture, &shaderResourceViewDesc, &d3d11ShaderResourceView.ref());
    }
}
//------------------------------------------------------------------------------
Direct3DVolume9::~Direct3DVolume9()
{
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DVolume9) ||
        riid == __uuidof(IUnknown))
    {
        this->AddRef();
        (*ppvObj) = this;
        return S_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::GetDevice(IDirect3DDevice9** ppDevice)
{
    device->AddRef();
    (*ppDevice) = device;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::SetPrivateData(REFGUID refguid, CONST void* pData, DWORD SizeOfData, DWORD Flags)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::GetPrivateData(REFGUID refguid, void* pData, DWORD* pSizeOfData)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::FreePrivateData(REFGUID refguid)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::GetContainer(REFIID riid, void** ppContainer)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::GetDesc(D3DVOLUME_DESC* pDesc)
{
    pDesc->Format = to<D3DFORMAT>(d3d11TextureDesc.Format);
    pDesc->Type = D3DRTYPE_VOLUME;
    pDesc->Usage = to<DWORD>(d3d11TextureDesc.BindFlags, d3d11TextureDesc.Usage);
    pDesc->Pool = to<D3DPOOL>(d3d11TextureDesc.Usage);
    pDesc->Width = d3d11TextureDesc.Width >> mipSlice;
    pDesc->Height = d3d11TextureDesc.Height >> mipSlice;
    pDesc->Depth = d3d11TextureDesc.Depth >> mipSlice;

    if (pDesc->Width == 0)
        pDesc->Width = 1;
    if (pDesc->Height == 0)
        pDesc->Height = 1;
    if (pDesc->Depth == 0)
        pDesc->Depth = 1;

    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::LockBox(D3DLOCKED_BOX* pLockedVolume, CONST D3DBOX* pBox, DWORD Flags)
{
    UINT subresource = D3D11CalcSubresource(mipSlice, arraySlice, mipLevels);
    D3D11_MAPPED_SUBRESOURCE mappedSubresource = {};
    if (device->Enter() != D3D_OK)
        return D3DERR_NOTAVAILABLE;
    if (device->d3d11DeviceContext->Map(d3d11Texture, subresource, to<D3D11_MAP>(Flags, D3DRTYPE_VOLUME), 0, &mappedSubresource) == S_OK)
    {
        device->Leave();
        pLockedVolume->RowPitch = mappedSubresource.RowPitch;
        pLockedVolume->SlicePitch = mappedSubresource.DepthPitch;
        pLockedVolume->pBits = mappedSubresource.pData;
        return D3D_OK;
    }
    device->Leave();
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::UnlockBox()
{
    UINT subresource = D3D11CalcSubresource(mipSlice, arraySlice, mipLevels);
    device->Enter();
    device->d3d11DeviceContext->Unmap(d3d11Texture, subresource);
    device->Leave();
    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d11
//------------------------------------------------------------------------------
