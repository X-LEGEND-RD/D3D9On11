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
Direct3DCubeTexture9::Direct3DCubeTexture9(Direct3DDevice9* pDevice, ID3D12Resource* pD3D12Resource) : Direct3DBaseTexture9<IDirect3DCubeTexture9>(pDevice, pD3D12Resource)
{
    d3d12Resource = pD3D12Resource;
    d3d12ResourceDesc = pD3D12Resource->GetDesc();
    d3d12ResourceAddress = pD3D12Resource->GetGPUVirtualAddress();

    for (UINT face = 0; face < 6; ++face)
    {
        for (UINT mip = 0; mip < d3d12ResourceDesc.MipLevels; ++mip)
        {
            surfaces[face][mip] = new Direct3DSurface9(pDevice, pD3D12Resource, mip, face, d3d12ResourceDesc.MipLevels);
        }
    }

    d3d12ShaderResourceView = surfaces[0][0]->d3d12ShaderResourceView.right;
}
//------------------------------------------------------------------------------
Direct3DCubeTexture9::~Direct3DCubeTexture9()
{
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
    D3D12_HEAP_PROPERTIES prop = {};
    d3d12Resource->GetHeapProperties(&prop, nullptr);

    pDesc->Format = to<D3DFORMAT>(d3d12ResourceDesc.Format);
    pDesc->Type = D3DRTYPE_CUBETEXTURE;
    pDesc->Usage = to<DWORD>(d3d12ResourceDesc.Flags);
    pDesc->Pool = to<D3DPOOL>(prop.Type);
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
    UINT subresource = D3D12CalcSubresource(Level, FaceType, 1, d3d12ResourceDesc.MipLevels, 1);
    void* data = nullptr;
    if (device->Enter() != D3D_OK)
        return D3DERR_NOTAVAILABLE;
    if (d3d12Resource->Map(subresource, nullptr, &data) == S_OK)
    {
        device->Leave();
        D3D12ComputePitch(d3d12ResourceDesc.Format, d3d12ResourceDesc.Width, d3d12ResourceDesc.Height, &pLockedRect->Pitch, nullptr);
        pLockedRect->pBits = data;
        return D3D_OK;
    }
    device->Leave();
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DCubeTexture9::UnlockRect(D3DCUBEMAP_FACES FaceType, UINT Level)
{
    UINT subresource = D3D12CalcSubresource(Level, FaceType, 1, d3d12ResourceDesc.MipLevels, 1);
    device->Enter();
    d3d12Resource->Unmap(subresource, nullptr);
    device->Leave();
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DCubeTexture9::AddDirtyRect(D3DCUBEMAP_FACES FaceType, CONST RECT* pDirtyRect)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
