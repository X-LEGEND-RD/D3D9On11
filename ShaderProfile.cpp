//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"

//------------------------------------------------------------------------------
extern "C" __declspec(dllexport)
const char* STDMETHODCALLTYPE D3D9On11GetVertexShaderProfile(LPDIRECT3DDEVICE9 pDevice)
{
    if (!pDevice)
        return "";

    D3DCAPS9 kCaps;
    if (FAILED(pDevice->GetDeviceCaps(&kCaps)))
        return "";

    DWORD dwVS2A =
        D3DPS20CAPS_PREDICATION;

    switch (kCaps.VertexShaderVersion)
    {
    case D3DVS_VERSION(1, 1):
        return "vs_1_1";
    case D3DVS_VERSION(2, 0):
        if ((kCaps.VS20Caps.NumTemps >= 13) &&
            (kCaps.VS20Caps.DynamicFlowControlDepth == 24) &&
            (kCaps.VS20Caps.Caps & dwVS2A) == dwVS2A)
        {
            return "vs_2_a";
        }
        return "vs_2_0";
    case D3DVS_VERSION(3, 0):
        return "vs_3_0";
    case D3DVS_VERSION(4, 0):
        return "vs_4_0";
    }

    return "";
}
//------------------------------------------------------------------------------
extern "C" __declspec(dllexport)
const char* STDMETHODCALLTYPE D3D9On11GetPixelShaderProfile(LPDIRECT3DDEVICE9 pDevice)
{
    if (!pDevice)
        return "";

    D3DCAPS9 kCaps;
    if (FAILED(pDevice->GetDeviceCaps(&kCaps)))
        return "";

    DWORD dwPS2A =
        D3DPS20CAPS_ARBITRARYSWIZZLE |
        D3DPS20CAPS_GRADIENTINSTRUCTIONS |
        D3DPS20CAPS_PREDICATION |
        D3DPS20CAPS_NODEPENDENTREADLIMIT |
        D3DPS20CAPS_NOTEXINSTRUCTIONLIMIT;

    DWORD dwPS2B =
        D3DPS20CAPS_NOTEXINSTRUCTIONLIMIT;

    switch (kCaps.PixelShaderVersion)
    {
    case D3DPS_VERSION(1, 1):
        return "ps_1_1";
    case D3DPS_VERSION(1, 2):
        return "ps_1_2";
    case D3DPS_VERSION(1, 3):
        return "ps_1_3";
    case D3DPS_VERSION(1, 4):
        return "ps_1_4";
    case D3DPS_VERSION(2, 0):
        if ((kCaps.PS20Caps.NumTemps >= 22) &&
            (kCaps.PS20Caps.Caps & dwPS2A) == dwPS2A)
        {
            return "ps_2_a";
        }
        if ((kCaps.PS20Caps.NumTemps >= 32) &&
            (kCaps.PS20Caps.Caps & dwPS2B) == dwPS2B)
        {
            return "ps_2_b";
        }
        return "ps_2_0";
    case D3DPS_VERSION(3, 0):
        return "ps_3_0";
    case D3DPS_VERSION(4, 0):
        return "ps_4_0";
    }

    return "";
}
//------------------------------------------------------------------------------
