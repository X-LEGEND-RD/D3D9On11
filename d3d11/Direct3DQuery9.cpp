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
#include "Direct3DQuery9.h"

//------------------------------------------------------------------------------
namespace d3d11
{
//------------------------------------------------------------------------------
Direct3DQuery9::Direct3DQuery9(Direct3DDevice9* pDevice, ID3D11Query* pD3D11Query, D3DQUERYTYPE Type)
{
    device = pDevice;
    type = Type;

    d3d11Query = pD3D11Query;
}
//------------------------------------------------------------------------------
Direct3DQuery9::~Direct3DQuery9()
{
}
//------------------------------------------------------------------------------
HRESULT Direct3DQuery9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DQuery9) ||
        riid == __uuidof(IUnknown))
    {
        this->AddRef();
        (*ppvObj) = this;
        return S_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DQuery9::GetDevice(IDirect3DDevice9** ppDevice)
{
    device->AddRef();
    (*ppDevice) = device;
    return D3D_OK;
}
//------------------------------------------------------------------------------
D3DQUERYTYPE Direct3DQuery9::GetType()
{
    return type;
}
//------------------------------------------------------------------------------
DWORD Direct3DQuery9::GetDataSize()
{
    switch (type)
    {
    case D3DQUERYTYPE_EVENT:                return sizeof(BOOL);
    case D3DQUERYTYPE_OCCLUSION:            return sizeof(BOOL);
    case D3DQUERYTYPE_TIMESTAMP:            return sizeof(UINT64);
    case D3DQUERYTYPE_TIMESTAMPDISJOINT:    return sizeof(BOOL);
    case D3DQUERYTYPE_TIMESTAMPFREQ:        return sizeof(UINT64);
    default:                                return 0;
    }
}
//------------------------------------------------------------------------------
HRESULT Direct3DQuery9::Issue(DWORD dwIssueFlags)
{
    switch (dwIssueFlags)
    {
    case D3DISSUE_BEGIN:
        device->d3d11DeviceContext->Begin(d3d11Query);
        return D3D_OK;
    case D3DISSUE_END:
        if (type == D3DQUERYTYPE_TIMESTAMPDISJOINT || type == D3DQUERYTYPE_TIMESTAMPFREQ)
            device->d3d11DeviceContext->Begin(d3d11Query);
        device->d3d11DeviceContext->End(d3d11Query);
        return D3D_OK;
    default:
        return D3DERR_NOTAVAILABLE;
    }
}
//------------------------------------------------------------------------------
HRESULT Direct3DQuery9::GetData(void* pData, DWORD dwSize, DWORD dwGetDataFlags)
{
    BOOL boolean = FALSE;
    D3D11_TIMESTAMP_DISJOINT disjoint = {};
    UINT flags = (dwGetDataFlags & D3DGETDATA_FLUSH) ? 0 : D3D11_ASYNC_GETDATA_DONOTFLUSH;
    switch (type)
    {
    case D3DQUERYTYPE_EVENT:
    case D3DQUERYTYPE_TIMESTAMP:
        return device->d3d11DeviceContext->GetData(d3d11Query, pData, dwSize, flags);
    case D3DQUERYTYPE_OCCLUSION:
        if (device->d3d11DeviceContext->GetData(d3d11Query, &boolean, sizeof(boolean), flags) == S_OK)
        {
            memcpy(pData, &boolean, dwSize);
            return S_OK;
        }
        return S_FALSE;
    case D3DQUERYTYPE_TIMESTAMPDISJOINT:
    case D3DQUERYTYPE_TIMESTAMPFREQ:
        if (device->d3d11DeviceContext->GetData(d3d11Query, &disjoint, sizeof(disjoint), flags) == S_OK)
        {
            switch (type)
            {
            case D3DQUERYTYPE_TIMESTAMPDISJOINT:
                memcpy(pData, &disjoint.Disjoint, dwSize);
                break;
            case D3DQUERYTYPE_TIMESTAMPFREQ:
                memcpy(pData, &disjoint.Frequency, dwSize);
                break;
            }
            return S_OK;
        }
        return S_FALSE;
    default:
        return S_FALSE;
    }
}
//------------------------------------------------------------------------------
}   // namespace d3d11
//------------------------------------------------------------------------------
