//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#pragma once

struct Direct3DEnum9
{
    template<typename R, typename A = int, typename B = int, typename C = int, typename D = int>
    static R to(A = 0, B = 0, C = 0, D = 0);
};

#include "base/Direct3DEnum9.inl"
#include "d3d11/Direct3DEnum9.inl"
