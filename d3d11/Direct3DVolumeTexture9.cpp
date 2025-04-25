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
#include "Direct3DVolumeTexture9.h"

//------------------------------------------------------------------------------
namespace d3d11
{
//------------------------------------------------------------------------------
Direct3DVolumeTexture9::Direct3DVolumeTexture9(Direct3DDevice9* pDevice, ID3D11Texture3D* pD3D11Texture) : Direct3DBaseTexture9<IDirect3DVolumeTexture9>(pDevice, pD3D11Texture)
{
    pD3D11Texture->GetDesc(&d3d11TextureDesc);

    for (UINT mip = 0; mip < d3d11TextureDesc.MipLevels; ++mip)
    {
        volumes[mip] = new Direct3DVolume9(pDevice, pD3D11Texture, mip, 0, d3d11TextureDesc.MipLevels);
    }

    d3d11Texture = pD3D11Texture;
    d3d11ShaderResourceView = volumes[0]->d3d11ShaderResourceView;
}
//------------------------------------------------------------------------------
Direct3DVolumeTexture9::~Direct3DVolumeTexture9()
{
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolumeTexture9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DVolumeTexture9) ||
        riid == __uuidof(IDirect3DBaseTexture9) ||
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
D3DRESOURCETYPE Direct3DVolumeTexture9::GetType()
{
    return D3DRTYPE_VOLUMETEXTURE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolumeTexture9::GetLevelDesc(UINT Level, D3DVOLUME_DESC* pDesc)
{
    pDesc->Format = to<D3DFORMAT>(d3d11TextureDesc.Format);
    pDesc->Type = D3DRTYPE_VOLUMETEXTURE;
    pDesc->Usage = to<DWORD>(d3d11TextureDesc.BindFlags, d3d11TextureDesc.Usage);
    pDesc->Pool = to<D3DPOOL>(d3d11TextureDesc.Usage);
    pDesc->Width = d3d11TextureDesc.Width >> Level;
    pDesc->Height = d3d11TextureDesc.Height >> Level;
    pDesc->Depth = d3d11TextureDesc.Depth >> Level;

    if (pDesc->Width == 0)
        pDesc->Width = 1;
    if (pDesc->Height == 0)
        pDesc->Height = 1;
    if (pDesc->Depth == 0)
        pDesc->Depth = 1;

    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolumeTexture9::GetVolumeLevel(UINT Level, IDirect3DVolume9** ppVolumeLevel)
{
    if (volumes[Level] == nullptr)
        return D3DERR_NOTAVAILABLE;

    volumes[Level]->AddRef();
    (*ppVolumeLevel) = volumes[Level];
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolumeTexture9::LockBox(UINT Level, D3DLOCKED_BOX* pLockedVolume, CONST D3DBOX* pBox, DWORD Flags)
{
    UINT subresource = D3D11CalcSubresource(Level, 0, d3d11TextureDesc.MipLevels);
    D3D11_MAPPED_SUBRESOURCE mappedSubresource = {};
    if (device->Enter() != D3D_OK)
        return D3DERR_NOTAVAILABLE;
    if (device->d3d11DeviceContext->Map(d3d11Texture, subresource, to<D3D11_MAP>(Flags, D3DRTYPE_VOLUMETEXTURE), 0, &mappedSubresource) == S_OK)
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
HRESULT Direct3DVolumeTexture9::UnlockBox(UINT Level)
{
    UINT subresource = D3D11CalcSubresource(Level, 0, d3d11TextureDesc.MipLevels);
    device->Enter();
    device->d3d11DeviceContext->Unmap(d3d11Texture, subresource);
    device->Leave();
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolumeTexture9::AddDirtyBox(CONST D3DBOX* pDirtyBox)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
}   // namespace d3d11
//------------------------------------------------------------------------------
