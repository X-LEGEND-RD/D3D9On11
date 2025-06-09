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
#include "Direct3DSurface9.h"
#include "Direct3DCubeTexture9.h"

//------------------------------------------------------------------------------
namespace d3d11
{
//------------------------------------------------------------------------------
Direct3DCubeTexture9::Direct3DCubeTexture9(Direct3DDevice9* pDevice, ID3D11Texture2D* pD3D11Texture) : Direct3DBaseTexture9<IDirect3DCubeTexture9>(pDevice, pD3D11Texture)
{
    pD3D11Texture->GetDesc(&d3d11TextureDesc);

    for (UINT face = 0; face < 6; ++face)
    {
        for (UINT mip = 0; mip < d3d11TextureDesc.MipLevels; ++mip)
        {
            surfaces[face][mip] = new Direct3DSurface9(pDevice, pD3D11Texture, mip, face, d3d11TextureDesc.MipLevels);
        }
    }

    d3d11Texture = pD3D11Texture;
    d3d11ShaderResourceView = surfaces[0][0]->d3d11ShaderResourceView;
    d3d11DepthStencil = FALSE;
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
    pDesc->Format = to<D3DFORMAT>(d3d11TextureDesc.Format);
    pDesc->Type = D3DRTYPE_CUBETEXTURE;
    pDesc->Usage = to<DWORD>(d3d11TextureDesc.BindFlags, d3d11TextureDesc.Usage);
    pDesc->Pool = to<D3DPOOL>(d3d11TextureDesc.Usage);
    pDesc->MultiSampleType = D3DMULTISAMPLE_TYPE(d3d11TextureDesc.SampleDesc.Count);
    pDesc->MultiSampleQuality = d3d11TextureDesc.SampleDesc.Quality;
    pDesc->Width = d3d11TextureDesc.Width >> Level;
    pDesc->Height = d3d11TextureDesc.Height >> Level;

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
}   // namespace d3d11
//------------------------------------------------------------------------------
