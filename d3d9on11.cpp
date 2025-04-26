//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <d3d11.h>
#include <d3d12.h>
#include "d3d11/Direct3D9.h"
#include "d3d12/Direct3D9.h"

//------------------------------------------------------------------------------
//  Export
//------------------------------------------------------------------------------
extern "C" __declspec(dllexport)
IDirect3D9* WINAPI Direct3DCreate9(UINT SDKVersion)
{
    ComPtr<IDirect3D9Ex> direct3D9 = new d3d11::Direct3D9;
    if (direct3D9 == nullptr)
        return nullptr;

    direct3D9->AddRef();
    return direct3D9;
}
//------------------------------------------------------------------------------
extern "C" __declspec(dllexport)
HRESULT WINAPI Direct3DCreate9Ex(UINT SDKVersion, IDirect3D9Ex** pDirect3D9Ex)
{
    ComPtr<IDirect3D9Ex> direct3D9 = new d3d11::Direct3D9;
    if (direct3D9 == nullptr)
        return S_FALSE;

    direct3D9->AddRef();
    (*pDirect3D9Ex) = direct3D9;
    return S_OK;
}
//------------------------------------------------------------------------------
extern "C" __declspec(dllexport)
HRESULT WINAPI Direct3DCreate9On11(UINT SDKVersion, IDirect3D9Ex** pDirect3D9Ex)
{
    ComPtr<IDirect3D9Ex> direct3D9 = new d3d11::Direct3D9;
    if (direct3D9 == nullptr)
        return S_FALSE;

    direct3D9->AddRef();
    (*pDirect3D9Ex) = direct3D9;
    return S_OK;
}
//------------------------------------------------------------------------------
extern "C" __declspec(dllexport)
HRESULT WINAPI Direct3DCreate9On12(UINT SDKVersion, IDirect3D9Ex** pDirect3D9Ex)
{
    ComPtr<IDirect3D9Ex> direct3D9 = new d3d12::Direct3D9;
    if (direct3D9 == nullptr)
        return S_FALSE;

    direct3D9->AddRef();
    (*pDirect3D9Ex) = direct3D9;
    return S_OK;
}
//------------------------------------------------------------------------------
