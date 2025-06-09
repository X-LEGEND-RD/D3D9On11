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
#include "Direct3DVolume9.h"
#include "Direct3DVolumeTexture9.h"

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
Direct3DVolumeTexture9::Direct3DVolumeTexture9(Direct3DDevice9* pDevice, ID3D12Resource* pD3D12Resource, D3D12_RESOURCE_STATES States, UINT Levels) : Direct3DBaseTexture9<IDirect3DVolumeTexture9>(pDevice)
{
    d3d12Resource = pD3D12Resource;
    d3d12ResourceDesc = pD3D12Resource->GetDesc();

    for (UINT mip = 0; mip < Levels; ++mip)
    {
        volumes[mip] = new Direct3DVolume9(pDevice, pD3D12Resource, States, mip, 0, Levels);
    }

    d3d12ShaderResourceView = volumes[0]->d3d12ShaderResourceView.right;
    d3d12DepthStencil = FALSE;

    BarrierImpl = BarrierWarp{ &Direct3DVolumeTexture9::Barrier }.BarrierImpl;
}
//------------------------------------------------------------------------------
Direct3DVolumeTexture9::~Direct3DVolumeTexture9()
{
    device->Destroy(D3D12_DESCRIPTOR_HEAP_TYPE(0), {}, d3d12Resource);
    d3d12Resource = nullptr;

    for (UINT mip = 0; mip < d3d12ResourceDesc.MipLevels; ++mip)
    {
        volumes[mip]->d3d12Resource = nullptr;
    }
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
    pDesc->Format = to<D3DFORMAT>(d3d12ResourceDesc.Format);
    pDesc->Type = D3DRTYPE_VOLUMETEXTURE;
    pDesc->Usage = to<DWORD>(d3d12ResourceDesc.Flags);
    pDesc->Pool = D3DPOOL_DEFAULT;
    pDesc->Width = UINT(d3d12ResourceDesc.Width >> Level);
    pDesc->Height = d3d12ResourceDesc.Height >> Level;
    pDesc->Depth = d3d12ResourceDesc.DepthOrArraySize >> Level;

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
    if (volumes[Level] == nullptr)
        return D3DERR_NOTAVAILABLE;

    return volumes[Level]->LockBox(pLockedVolume, pBox, Flags);
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolumeTexture9::UnlockBox(UINT Level)
{
    if (volumes[Level] == nullptr)
        return D3DERR_NOTAVAILABLE;

    return volumes[Level]->UnlockBox();
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolumeTexture9::AddDirtyBox(CONST D3DBOX* pDirtyBox)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolumeTexture9::Barrier(ID3D12GraphicsCommandList* pD3D12CommandList, D3D12_RESOURCE_STATES State)
{
    Direct3DVolume9* volume = volumes[0];
    if (volume->d3d12ResourceBarrier.Transition.StateAfter == State)
        return D3D_OK;
    volume->Barrier(pD3D12CommandList, State);

    for (UINT mip = 1; mip < d3d12ResourceDesc.MipLevels; ++mip)
    {
        volumes[mip]->d3d12ResourceBarrier.Transition.StateBefore = volume->d3d12ResourceBarrier.Transition.StateBefore;
        volumes[mip]->d3d12ResourceBarrier.Transition.StateAfter = volume->d3d12ResourceBarrier.Transition.StateAfter;
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
