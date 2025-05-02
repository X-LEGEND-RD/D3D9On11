//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#pragma once

#include "base/Direct3DResource9.h"

namespace d3d12
{

template<class T, class Base = base::Direct3DResource9<T, Direct3DDevice9>>
struct Direct3DResource9 : public Base
{
    Direct3DResource9(Direct3DDevice9* pDevice) : Base(pDevice) {}
};

}   // namespace d3d12
