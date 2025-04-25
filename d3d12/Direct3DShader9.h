//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#pragma once

#include "Unknown.h"

namespace d3d12
{

struct Direct3DShader9 : public Unknown<IUnknown>
{
    DWORD* function;

    Direct3DShader9(CONST DWORD* pFunction);
    virtual ~Direct3DShader9();

    /*** IUnknown methods ***/
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj) override;
};

}   // namespace d3d12
