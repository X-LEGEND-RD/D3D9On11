//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include "Direct3D9.h"
#include "Direct3DDevice9.h"
#include "Direct3DQuery9.h"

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
    case D3DQUERYTYPE_OCCLUSION:            return sizeof(DWORD);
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
    switch (type)
    {
    case D3DQUERYTYPE_EVENT:
    case D3DQUERYTYPE_TIMESTAMP:
        return device->d3d11DeviceContext->GetData(d3d11Query, pData, dwSize, 0);
    case D3DQUERYTYPE_OCCLUSION:
    {
        UINT64 value = 0;
        if (device->d3d11DeviceContext->GetData(d3d11Query, &value, sizeof(value), 0) == S_OK)
        {
            memcpy(pData, &value, dwSize);
            return S_OK;
        }
        return S_FALSE;
    }
    case D3DQUERYTYPE_TIMESTAMPDISJOINT:
    {
        D3D11_TIMESTAMP_DISJOINT disjoint;
        if (device->d3d11DeviceContext->GetData(d3d11Query, &disjoint, sizeof(disjoint), 0) == S_OK)
        {
            memcpy(pData, &disjoint.Disjoint, dwSize);
            return S_OK;
        }
        return S_FALSE;
    }
    case D3DQUERYTYPE_TIMESTAMPFREQ:
    {
        D3D11_TIMESTAMP_DISJOINT disjoint;
        if (device->d3d11DeviceContext->GetData(d3d11Query, &disjoint, sizeof(disjoint), 0) == S_OK)
        {
            memcpy(pData, &disjoint.Frequency, dwSize);
            return S_OK;
        }
        return S_FALSE;
    }
    default:
        return S_FALSE;
    }
}
//------------------------------------------------------------------------------
