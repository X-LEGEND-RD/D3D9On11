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
#include "Direct3DCubeTexture9.h"

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
Direct3DCubeTexture9::Direct3DCubeTexture9(Direct3DDevice9* pDevice, ID3D12Resource* pD3D12Resource, D3D12_RESOURCE_STATES States, UINT Levels) : Direct3DBaseTexture9<IDirect3DCubeTexture9>(pDevice)
{
    d3d12Resource = pD3D12Resource;
    d3d12ResourceDesc = pD3D12Resource->GetDesc();

    for (UINT face = 0; face < 6; ++face)
    {
        for (UINT mip = 0; mip < Levels; ++mip)
        {
            surfaces[face][mip] = new Direct3DSurface9(pDevice, pD3D12Resource, States, mip, face, Levels);
        }
    }

    d3d12ShaderResourceView = surfaces[0][0]->d3d12ShaderResourceView.right;
    d3d12DepthStencil = surfaces[0][0]->d3d12DepthStencilView.left.ptr != NULL;

    BarrierImpl = BarrierWarp { &Direct3DCubeTexture9::Barrier }.BarrierImpl;
}
//------------------------------------------------------------------------------
Direct3DCubeTexture9::~Direct3DCubeTexture9()
{
    device->Destroy(D3D12_DESCRIPTOR_HEAP_TYPE(0), {}, d3d12Resource);
    d3d12Resource = nullptr;

    for (UINT face = 0; face < 6; ++face)
    {
        for (UINT mip = 0; mip < d3d12ResourceDesc.MipLevels; ++mip)
        {
            surfaces[face][mip]->d3d12Resource = nullptr;
        }
    }
}
//------------------------------------------------------------------------------
HRESULT Direct3DCubeTexture9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DCubeTexture9) ||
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
D3DRESOURCETYPE Direct3DCubeTexture9::GetType()
{
    return D3DRTYPE_CUBETEXTURE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DCubeTexture9::GetLevelDesc(UINT Level, D3DSURFACE_DESC* pDesc)
{
    pDesc->Format = to<D3DFORMAT>(d3d12ResourceDesc.Format);
    pDesc->Type = D3DRTYPE_CUBETEXTURE;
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
HRESULT Direct3DCubeTexture9::GetCubeMapSurface(D3DCUBEMAP_FACES FaceType, UINT Level, IDirect3DSurface9** ppSurfaceLevel)
{
    if (FaceType >= 6 || Level >= 16 || surfaces[FaceType][Level] == nullptr)
        return D3DERR_NOTAVAILABLE;

    surfaces[FaceType][Level]->AddRef();
    (*ppSurfaceLevel) = surfaces[FaceType][Level];
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DCubeTexture9::LockRect(D3DCUBEMAP_FACES FaceType, UINT Level, D3DLOCKED_RECT* pLockedRect, CONST RECT* pRect, DWORD Flags)
{
    if (FaceType >= 6 || Level >= 16 || surfaces[FaceType][Level] == nullptr)
        return D3DERR_NOTAVAILABLE;

    return surfaces[FaceType][Level]->LockRect(pLockedRect, pRect, Flags);
}
//------------------------------------------------------------------------------
HRESULT Direct3DCubeTexture9::UnlockRect(D3DCUBEMAP_FACES FaceType, UINT Level)
{
    if (FaceType >= 6 || Level >= 16 || surfaces[FaceType][Level] == nullptr)
        return D3DERR_NOTAVAILABLE;

    return surfaces[FaceType][Level]->UnlockRect();
}
//------------------------------------------------------------------------------
HRESULT Direct3DCubeTexture9::AddDirtyRect(D3DCUBEMAP_FACES FaceType, CONST RECT* pDirtyRect)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DCubeTexture9::Barrier(ID3D12GraphicsCommandList* pD3D12CommandList, D3D12_RESOURCE_STATES State)
{
    Direct3DSurface9* surface = surfaces[0][0];
    if (surface->d3d12ResourceBarrier.Transition.StateAfter == State)
        return D3D_OK;
    surface->Barrier(pD3D12CommandList, State);

    for (UINT face = 0; face < 6; ++face)
    {
        for (UINT mip = 0; mip < d3d12ResourceDesc.MipLevels; ++mip)
        {
            if (face == 0 && mip == 0)
                continue;
            surfaces[face][mip]->d3d12ResourceBarrier.Transition.StateBefore = surface->d3d12ResourceBarrier.Transition.StateBefore;
            surfaces[face][mip]->d3d12ResourceBarrier.Transition.StateAfter = surface->d3d12ResourceBarrier.Transition.StateAfter;
        }
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
