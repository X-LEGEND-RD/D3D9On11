//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include "Direct3DDevice9.h"
#include "Direct3DBaseTexture9.h"

//------------------------------------------------------------------------------
template<class T>
Direct3DBaseTexture9<T>::Direct3DBaseTexture9(Direct3DDevice9* pDevice, ID3D12Resource* pD3D12Resource) : Direct3DResource9<T>(pDevice)
{
    d3d12Resource = pD3D12Resource;
}
//------------------------------------------------------------------------------
template<class T>
HRESULT Direct3DBaseTexture9<T>::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DBaseTexture9) ||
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
template<class T>
DWORD Direct3DBaseTexture9<T>::SetLOD(DWORD LODNew)
{
    return 0;
}
//------------------------------------------------------------------------------
template<class T>
DWORD Direct3DBaseTexture9<T>::GetLOD()
{
    return 0;
}
//------------------------------------------------------------------------------
template<class T>
DWORD Direct3DBaseTexture9<T>::GetLevelCount()
{
    return 1;
}
//------------------------------------------------------------------------------
template<class T>
HRESULT Direct3DBaseTexture9<T>::SetAutoGenFilterType(D3DTEXTUREFILTERTYPE FilterType)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
template<class T>
D3DTEXTUREFILTERTYPE Direct3DBaseTexture9<T>::GetAutoGenFilterType()
{
    return D3DTEXF_NONE;
}
//------------------------------------------------------------------------------
template<class T>
void Direct3DBaseTexture9<T>::GenerateMipSubLevels()
{
}
//------------------------------------------------------------------------------
