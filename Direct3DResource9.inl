//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include "Direct3DDevice9.h"
#include "Direct3DResource9.h"

//------------------------------------------------------------------------------
template<class T>
Direct3DResource9<T>::Direct3DResource9(Direct3DDevice9* pDevice)
{
    device = pDevice;
}
//------------------------------------------------------------------------------
template<class T>
HRESULT Direct3DResource9<T>::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DResource9) ||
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
HRESULT Direct3DResource9<T>::GetDevice(IDirect3DDevice9** ppDevice)
{
    device->AddRef();
    (*ppDevice) = device;
    return D3D_OK;
}
//------------------------------------------------------------------------------
template<class T>
HRESULT Direct3DResource9<T>::SetPrivateData(REFGUID refguid, CONST void* pData, DWORD SizeOfData, DWORD Flags)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
template<class T>
HRESULT Direct3DResource9<T>::GetPrivateData(REFGUID refguid, void* pData, DWORD* pSizeOfData)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
template<class T>
HRESULT Direct3DResource9<T>::FreePrivateData(REFGUID refguid)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
template<class T>
DWORD Direct3DResource9<T>::SetPriority(DWORD PriorityNew)
{
    return 0;
}
//------------------------------------------------------------------------------
template<class T>
DWORD Direct3DResource9<T>::GetPriority()
{
    return 0;
}
//------------------------------------------------------------------------------
template<class T>
void Direct3DResource9<T>::PreLoad()
{
}
//------------------------------------------------------------------------------
template<class T>
D3DRESOURCETYPE Direct3DResource9<T>::GetType()
{
    return D3DRESOURCETYPE(0);
}
//------------------------------------------------------------------------------
