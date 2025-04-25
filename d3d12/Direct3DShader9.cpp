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
#include "Direct3DShader9.h"

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
Direct3DShader9::Direct3DShader9(CONST DWORD* pFunction)
{
    function = new DWORD[pFunction[6]];
}
//------------------------------------------------------------------------------
Direct3DShader9::~Direct3DShader9()
{
    delete[] function;
}
//------------------------------------------------------------------------------
HRESULT Direct3DShader9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IUnknown))
    {
        this->AddRef();
        (*ppvObj) = this;
        return S_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
