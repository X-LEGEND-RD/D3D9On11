//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <dxgi.h>
#include "Direct3DEnum9.h"

//------------------------------------------------------------------------------
template<> inline
D3D_PRIMITIVE_TOPOLOGY Direct3DEnum9::to(D3DPRIMITIVETYPE Type, int, int, int)
{
    switch (Type)
    {
    case D3DPT_POINTLIST:       return D3D_PRIMITIVE_TOPOLOGY_POINTLIST;
    case D3DPT_LINELIST:        return D3D_PRIMITIVE_TOPOLOGY_LINELIST;
    case D3DPT_LINESTRIP:       return D3D_PRIMITIVE_TOPOLOGY_LINESTRIP;
    case D3DPT_TRIANGLELIST:    return D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    case D3DPT_TRIANGLESTRIP:   return D3D_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP;
    case D3DPT_TRIANGLEFAN:     return D3D_PRIMITIVE_TOPOLOGY_UNDEFINED;
    default:                    return D3D_PRIMITIVE_TOPOLOGY_UNDEFINED;
    }
}
//------------------------------------------------------------------------------
template<> inline
DXGI_SWAP_EFFECT Direct3DEnum9::to(D3DSWAPEFFECT SwapEffect, int, int, int)
{
    switch (SwapEffect)
    {
    case D3DSWAPEFFECT_DISCARD: return DXGI_SWAP_EFFECT_DISCARD;
    case D3DSWAPEFFECT_FLIP:    return DXGI_SWAP_EFFECT_SEQUENTIAL;
    case D3DSWAPEFFECT_COPY:    return DXGI_SWAP_EFFECT_SEQUENTIAL;
    case D3DSWAPEFFECT_OVERLAY: return DXGI_SWAP_EFFECT_DISCARD;
    case D3DSWAPEFFECT_FLIPEX:  return DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    default:                    return DXGI_SWAP_EFFECT_DISCARD;
    }
}
//------------------------------------------------------------------------------
template<> inline
DXGI_FORMAT Direct3DEnum9::to(D3DFORMAT Format, int, int, int)
{
    switch (Format)
    {
    case D3DFMT_R5G6B5:         return DXGI_FORMAT_B5G6R5_UNORM;
    case D3DFMT_A1R5G5B5:       return DXGI_FORMAT_B5G5R5A1_UNORM;
    case D3DFMT_A4R4G4B4:       return DXGI_FORMAT_B4G4R4A4_UNORM;
    case D3DFMT_A8B8G8R8:       return DXGI_FORMAT_R8G8B8A8_UNORM;
    case D3DFMT_A8R8G8B8:       return DXGI_FORMAT_B8G8R8A8_UNORM;
    case D3DFMT_X8R8G8B8:       return DXGI_FORMAT_B8G8R8A8_UNORM;  // Force
    case D3DFMT_D24S8:          return DXGI_FORMAT_D24_UNORM_S8_UINT;
    case D3DFMT_R16F:           return DXGI_FORMAT_R16_FLOAT;
    case D3DFMT_G16R16F:        return DXGI_FORMAT_R16G16_FLOAT;
    case D3DFMT_A16B16G16R16F:  return DXGI_FORMAT_R16G16B16A16_FLOAT;
    case D3DFMT_R32F:           return DXGI_FORMAT_R32_FLOAT;
    case D3DFMT_G32R32F:        return DXGI_FORMAT_R32G32_FLOAT;
    case D3DFMT_A32B32G32R32F:  return DXGI_FORMAT_R32G32B32A32_FLOAT;
    case D3DFMT_DXT1:           return DXGI_FORMAT_BC1_UNORM;
    case D3DFMT_DXT3:           return DXGI_FORMAT_BC2_UNORM;
    case D3DFMT_DXT5:           return DXGI_FORMAT_BC3_UNORM;
    case D3DFMT_INTZ:           return DXGI_FORMAT_R24G8_TYPELESS;
    case D3DFMT_NULL:           return DXGI_FORMAT_R8_TYPELESS;
    default:                    return DXGI_FORMAT_UNKNOWN;
    }
}
//------------------------------------------------------------------------------
template<> inline
D3DFORMAT Direct3DEnum9::to(DXGI_FORMAT Format, int, int, int)
{
    switch (Format)
    {
    case DXGI_FORMAT_B5G6R5_UNORM:      return D3DFMT_R5G6B5;
    case DXGI_FORMAT_B5G5R5A1_UNORM:    return D3DFMT_A1R5G5B5;
    case DXGI_FORMAT_B4G4R4A4_UNORM:    return D3DFMT_A4R4G4B4;
    case DXGI_FORMAT_R8G8B8A8_UNORM:    return D3DFMT_A8B8G8R8;
    case DXGI_FORMAT_B8G8R8A8_UNORM:    return D3DFMT_A8R8G8B8;
    case DXGI_FORMAT_B8G8R8X8_UNORM:    return D3DFMT_X8R8G8B8;
    case DXGI_FORMAT_D24_UNORM_S8_UINT: return D3DFMT_D24S8;
    case DXGI_FORMAT_R16_FLOAT:         return D3DFMT_R16F;
    case DXGI_FORMAT_R16G16_FLOAT:      return D3DFMT_G16R16F;
    case DXGI_FORMAT_R16G16B16A16_FLOAT:return D3DFMT_A16B16G16R16F;
    case DXGI_FORMAT_R32_FLOAT:         return D3DFMT_R32F;
    case DXGI_FORMAT_R32G32_FLOAT:      return D3DFMT_G32R32F;
    case DXGI_FORMAT_R32G32B32A32_FLOAT:return D3DFMT_A32B32G32R32F;
    case DXGI_FORMAT_BC1_UNORM:         return D3DFMT_DXT1;
    case DXGI_FORMAT_BC2_UNORM:         return D3DFMT_DXT3;
    case DXGI_FORMAT_BC3_UNORM:         return D3DFMT_DXT5;
    case DXGI_FORMAT_R24G8_TYPELESS:    return D3DFMT_INTZ;
    case DXGI_FORMAT_R8_TYPELESS:       return D3DFMT_NULL;
    default:                            return D3DFMT_UNKNOWN;
    }
}
//------------------------------------------------------------------------------
inline bool operator == (const D3DVIEWPORT9& l, const D3DVIEWPORT9& r)
{
    return l.X == r.X && l.Y == r.Y && l.Width == r.Width && l.Height == r.Height && l.MinZ == r.MinZ && l.MaxZ == r.MaxZ;
}
//------------------------------------------------------------------------------