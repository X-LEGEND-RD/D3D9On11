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
template<class T, class Direct3DDevice9>
Direct3DResource9<T, Direct3DDevice9>::Direct3DResource9(Direct3DDevice9* pDevice)
{
    device = pDevice;
}
//------------------------------------------------------------------------------
template<class T, class Direct3DDevice9>
HRESULT Direct3DResource9<T, Direct3DDevice9>::QueryInterface(REFIID riid, void** ppvObj)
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
template<class T, class Direct3DDevice9>
HRESULT Direct3DResource9<T, Direct3DDevice9>::GetDevice(IDirect3DDevice9** ppDevice)
{
    device->AddRef();
    (*ppDevice) = device;
    return D3D_OK;
}
//------------------------------------------------------------------------------
template<class T, class Direct3DDevice9>
HRESULT Direct3DResource9<T, Direct3DDevice9>::SetPrivateData(REFGUID refguid, CONST void* pData, DWORD SizeOfData, DWORD Flags)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
template<class T, class Direct3DDevice9>
HRESULT Direct3DResource9<T, Direct3DDevice9>::GetPrivateData(REFGUID refguid, void* pData, DWORD* pSizeOfData)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
template<class T, class Direct3DDevice9>
HRESULT Direct3DResource9<T, Direct3DDevice9>::FreePrivateData(REFGUID refguid)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
template<class T, class Direct3DDevice9>
DWORD Direct3DResource9<T, Direct3DDevice9>::SetPriority(DWORD PriorityNew)
{
    return 0;
}
//------------------------------------------------------------------------------
template<class T, class Direct3DDevice9>
DWORD Direct3DResource9<T, Direct3DDevice9>::GetPriority()
{
    return 0;
}
//------------------------------------------------------------------------------
template<class T, class Direct3DDevice9>
void Direct3DResource9<T, Direct3DDevice9>::PreLoad()
{
}
//------------------------------------------------------------------------------
template<class T, class Direct3DDevice9>
D3DRESOURCETYPE Direct3DResource9<T, Direct3DDevice9>::GetType()
{
    return D3DRESOURCETYPE(0);
}
//------------------------------------------------------------------------------
