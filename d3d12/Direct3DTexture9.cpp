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
#include "Direct3DTexture9.h"

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
Direct3DTexture9::Direct3DTexture9(Direct3DDevice9* pDevice, ID3D12Resource* pD3D12Resource, D3D12_RESOURCE_STATES States, UINT Levels) : Direct3DBaseTexture9<IDirect3DTexture9>(pDevice)
{
    d3d12Resource = pD3D12Resource;
    d3d12ResourceDesc = pD3D12Resource->GetDesc();

    for (UINT mip = 0; mip < Levels; ++mip)
    {
        surfaces[mip] = new Direct3DSurface9(pDevice, pD3D12Resource, States, mip, 0, Levels);
    }

    d3d12ShaderResourceView = surfaces[0]->d3d12ShaderResourceView.right;
    d3d12DepthStencil = surfaces[0]->d3d12DepthStencilView.left.ptr != NULL;

    BarrierImpl = BarrierWarp{ &Direct3DTexture9::Barrier }.BarrierImpl;
}
//------------------------------------------------------------------------------
Direct3DTexture9::~Direct3DTexture9()
{
    device->Destroy(D3D12_DESCRIPTOR_HEAP_TYPE(0), {}, d3d12Resource);
    d3d12Resource = nullptr;

    for (UINT mip = 0; mip < d3d12ResourceDesc.MipLevels; ++mip)
    {
        surfaces[mip]->d3d12Resource = nullptr;
    }
}
//------------------------------------------------------------------------------
HRESULT Direct3DTexture9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DTexture9) ||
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
D3DRESOURCETYPE Direct3DTexture9::GetType()
{
    return D3DRTYPE_TEXTURE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DTexture9::GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc)
{
    pDesc->Format = to<D3DFORMAT>(d3d12ResourceDesc.Format);
    pDesc->Type = D3DRTYPE_TEXTURE;
    pDesc->Usage = to<DWORD>(d3d12ResourceDesc.Flags);
    pDesc->Pool = D3DPOOL_DEFAULT;
    pDesc->MultiSampleType = D3DMULTISAMPLE_TYPE(d3d12ResourceDesc.SampleDesc.Count);
    pDesc->MultiSampleQuality = d3d12ResourceDesc.SampleDesc.Quality;
    pDesc->Width = UINT(d3d12ResourceDesc.Width >> Level);
    pDesc->Height = d3d12ResourceDesc.Height >> Level;

    if (pDesc->Width == 0)
        pDesc->Width = 1;
    if (pDesc->Height == 0)
        pDesc->Height = 1;

    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DTexture9::GetSurfaceLevel(UINT Level, IDirect3DSurface9** ppSurfaceLevel)
{
    if (Level >= 16 || surfaces[Level] == nullptr)
        return D3DERR_NOTAVAILABLE;

    surfaces[Level]->AddRef();
    (*ppSurfaceLevel) = surfaces[Level];
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DTexture9::LockRect(UINT Level, D3DLOCKED_RECT* pLockedRect, CONST RECT* pRect, DWORD Flags)
{
    if (Level >= 16 || surfaces[Level] == nullptr)
        return D3DERR_NOTAVAILABLE;

    return surfaces[Level]->LockRect(pLockedRect, pRect, Flags);
}
//------------------------------------------------------------------------------
HRESULT Direct3DTexture9::UnlockRect(UINT Level)
{
    if (Level >= 16 || surfaces[Level] == nullptr)
        return D3DERR_NOTAVAILABLE;

    return surfaces[Level]->UnlockRect();
}
//------------------------------------------------------------------------------
HRESULT Direct3DTexture9::AddDirtyRect(CONST RECT* pDirtyRect)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DTexture9::Barrier(ID3D12GraphicsCommandList* pD3D12CommandList, D3D12_RESOURCE_STATES State)
{
    Direct3DSurface9* surface = surfaces[0];
    if (surface->d3d12ResourceBarrier.Transition.StateAfter == State)
        return D3D_OK;
    surface->Barrier(pD3D12CommandList, State);

    for (UINT mip = 1; mip < d3d12ResourceDesc.MipLevels; ++mip)
    {
        surfaces[mip]->d3d12ResourceBarrier.Transition.StateBefore = surface->d3d12ResourceBarrier.Transition.StateBefore;
        surfaces[mip]->d3d12ResourceBarrier.Transition.StateAfter = surface->d3d12ResourceBarrier.Transition.StateAfter;
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
