//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <d3dcommon.h>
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
template<> inline
UINT Direct3DEnum9::to(D3DPRIMITIVETYPE Type, UINT PrimitiveCount, int, int)
{
    switch (Type)
    {
    case D3DPT_POINTLIST:       return PrimitiveCount;
    case D3DPT_LINELIST:        return PrimitiveCount * 2;
    case D3DPT_LINESTRIP:       return PrimitiveCount + 1;
    case D3DPT_TRIANGLELIST:    return PrimitiveCount * 3;
    case D3DPT_TRIANGLESTRIP:   return PrimitiveCount + 2;
    case D3DPT_TRIANGLEFAN:     return 0;
    default:                    return 0;
    }
}
//------------------------------------------------------------------------------
// BlendState
//------------------------------------------------------------------------------
union BlendStateKey
{
    unsigned short key;
    struct
    {
        unsigned short SRCBLEND:4;
        unsigned short DESTBLEND:4;
        unsigned short BLENDOP:1;
        unsigned short SRCBLENDALPHA:3;
        unsigned short DESTBLENDALPHA:3;
    };
};
static_assert(sizeof(BlendStateKey) == 2, "");
//------------------------------------------------------------------------------
template<> inline
void Direct3DEnum9::to(WORD* pKey, DWORD* RenderState, D3DRENDERSTATETYPE State, DWORD Value)
{
    BlendStateKey& key = *(BlendStateKey*)pKey;
    switch (State)
    {
    case D3DRS_SRCBLEND:
        if (RenderState[D3DRS_COLORWRITEENABLE] == 0)
            key.SRCBLEND = D3DBLEND_ZERO - D3DBLEND_ZERO;
        else if (RenderState[D3DRS_ALPHABLENDENABLE])
            key.SRCBLEND = Value - D3DBLEND_ZERO;
        else
            key.SRCBLEND = D3DBLEND_ONE - D3DBLEND_ZERO;
        break;
    case D3DRS_DESTBLEND:
        if (RenderState[D3DRS_COLORWRITEENABLE] == 0)
            key.DESTBLEND = D3DBLEND_ONE - D3DBLEND_ZERO;
        else if (RenderState[D3DRS_ALPHABLENDENABLE])
            key.DESTBLEND = Value - D3DBLEND_ZERO;
        else
            key.DESTBLEND = D3DBLEND_ZERO - D3DBLEND_ZERO;
        break;
    case D3DRS_ALPHABLENDENABLE:
    case D3DRS_COLORWRITEENABLE:
        to<void>(pKey, RenderState, D3DRS_SRCBLEND, RenderState[D3DRS_SRCBLEND]);
        to<void>(pKey, RenderState, D3DRS_DESTBLEND, RenderState[D3DRS_DESTBLEND]);
        to<void>(pKey, RenderState, D3DRS_BLENDOP, RenderState[D3DRS_BLENDOP]);
        to<void>(pKey, RenderState, D3DRS_SRCBLENDALPHA, RenderState[D3DRS_SRCBLENDALPHA]);
        to<void>(pKey, RenderState, D3DRS_DESTBLENDALPHA, RenderState[D3DRS_DESTBLENDALPHA]);
        break;
    case D3DRS_BLENDOP:
        if (RenderState[D3DRS_COLORWRITEENABLE] == 0)
            key.BLENDOP = 0;
        else if (RenderState[D3DRS_ALPHABLENDENABLE] && Value == D3DBLENDOP_MAX)
            key.BLENDOP = 1;
        else
            key.BLENDOP = 0;
        break;
    case D3DRS_SEPARATEALPHABLENDENABLE:
        to<void>(pKey, RenderState, D3DRS_SRCBLENDALPHA, RenderState[D3DRS_SRCBLENDALPHA]);
        to<void>(pKey, RenderState, D3DRS_DESTBLENDALPHA, RenderState[D3DRS_DESTBLENDALPHA]);
        break;
    case D3DRS_SRCBLENDALPHA:
        if (RenderState[D3DRS_COLORWRITEENABLE] == 0)
            key.SRCBLENDALPHA = D3DBLEND_ZERO - D3DBLEND_ZERO;
        else if (RenderState[D3DRS_ALPHABLENDENABLE] && RenderState[D3DRS_SEPARATEALPHABLENDENABLE])
            key.SRCBLENDALPHA = Value - D3DBLEND_ZERO;
        else
            key.SRCBLENDALPHA = D3DBLEND_ONE - D3DBLEND_ZERO;
        break;
    case D3DRS_DESTBLENDALPHA:
        if (RenderState[D3DRS_COLORWRITEENABLE] == 0)
            key.DESTBLENDALPHA = D3DBLEND_ONE - D3DBLEND_ZERO;
        else if (RenderState[D3DRS_ALPHABLENDENABLE] && RenderState[D3DRS_SEPARATEALPHABLENDENABLE])
            key.DESTBLENDALPHA = Value - D3DBLEND_ZERO;
        else
            key.DESTBLENDALPHA = D3DBLEND_ZERO - D3DBLEND_ZERO;
        break;
    }
}
//------------------------------------------------------------------------------
// DepthStencilState
//------------------------------------------------------------------------------
union DepthStencilStateKey
{
    unsigned char key;
    struct
    {
        unsigned char ZFUNC:3;
        unsigned char ZWRITEENABLE:1;
        unsigned char STENCILPASS:1;
        unsigned char STENCILFUNC:3;
    };
};
static_assert(sizeof(DepthStencilStateKey) == 1, "");
//------------------------------------------------------------------------------
template<> inline
void Direct3DEnum9::to(BYTE* pKey, DWORD* RenderState, D3DRENDERSTATETYPE State, DWORD Value)
{
    DepthStencilStateKey& key = *(DepthStencilStateKey*)pKey;
    switch (State)
    {
    case D3DRS_ZENABLE:
        to<void>(pKey, RenderState, D3DRS_ZFUNC, RenderState[D3DRS_ZFUNC]);
        break;
    case D3DRS_ZFUNC:
        if (RenderState[D3DRS_ZENABLE] == D3DZB_TRUE)
        {
            key.ZFUNC = Value - D3DCMP_NEVER;
        }
        else
        {
            key.ZFUNC = D3DCMP_ALWAYS - D3DCMP_NEVER;
        }
        break;
    case D3DRS_ZWRITEENABLE:
        key.ZWRITEENABLE = Value;
        break;
    case D3DRS_STENCILENABLE:
    case D3DRS_STENCILWRITEMASK:
        to<void>(pKey, RenderState, D3DRS_STENCILPASS, RenderState[D3DRS_STENCILPASS]);
        to<void>(pKey, RenderState, D3DRS_STENCILFUNC, RenderState[D3DRS_STENCILFUNC]);
        break;
    case D3DRS_STENCILPASS:
        if (RenderState[D3DRS_STENCILENABLE] == TRUE && RenderState[D3DRS_STENCILWRITEMASK] != 0)
        {
            if (Value == D3DSTENCILOP_KEEP)         key.STENCILPASS = 0;
            else if (Value == D3DSTENCILOP_REPLACE) key.STENCILPASS = 1;
        }
        else
        {
            key.STENCILPASS = 0;
        }
        break;
    case D3DRS_STENCILFUNC:
        if (RenderState[D3DRS_STENCILENABLE] == TRUE && RenderState[D3DRS_STENCILWRITEMASK] != 0)
        {
            key.STENCILFUNC = Value - D3DCMP_NEVER;
        }
        else
        {
            key.STENCILFUNC = D3DCMP_ALWAYS - D3DCMP_NEVER;
        }
        break;
    }
}
//------------------------------------------------------------------------------
// RasterizerState
//------------------------------------------------------------------------------
union RasterizerStateKey
{
    unsigned char key;
    struct
    {
        unsigned char FILLMODE:1;
        unsigned char CULLMODE:2;
        unsigned char SCISSORTESTENABLE:1;
        unsigned char SLOPESCALEDEPTHBIAS:1;
    };
};
static_assert(sizeof(RasterizerStateKey) == 1, "");
//------------------------------------------------------------------------------
template<> inline
void Direct3DEnum9::to(char* pKey, DWORD* RenderState, D3DRENDERSTATETYPE State, DWORD Value)
{
    RasterizerStateKey& key = *(RasterizerStateKey*)pKey;
    switch (State)
    {
    case D3DRS_FILLMODE:            key.FILLMODE = Value - D3DFILL_WIREFRAME;   break;
    case D3DRS_CULLMODE:            key.CULLMODE = Value - D3DCULL_NONE;        break;
    case D3DRS_SCISSORTESTENABLE:   key.SCISSORTESTENABLE = Value;              break;
    case D3DRS_SLOPESCALEDEPTHBIAS: key.SLOPESCALEDEPTHBIAS = (Value != 0);     break;
    }
}
//------------------------------------------------------------------------------
// Sampler
//------------------------------------------------------------------------------
union SamplerKey
{
    unsigned char key;
    struct
    {
        unsigned char MINFILTER:1;
        unsigned char MIPFILTER:1;
        unsigned char MAGFILTER:1;
        unsigned char ANISOTROPY:1;
        unsigned char ADDRESSU:1;
        unsigned char ADDRESSV:1;
        unsigned char ADDRESSW:1;
        unsigned char MIPMAPLODBIAS:1;
    };
    unsigned char MAXANISOTROPY:2;
};
static_assert(sizeof(SamplerKey) == 1, "");
//------------------------------------------------------------------------------
template<> inline
void Direct3DEnum9::to(BYTE* pKey, DWORD* Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value)
{
    SamplerKey& key = *(SamplerKey*)pKey;
    switch (Type)
    {
    case D3DSAMP_ADDRESSU:  key.ADDRESSU = Value > D3DTADDRESS_WRAP;    break;
    case D3DSAMP_ADDRESSV:  key.ADDRESSV = Value > D3DTADDRESS_WRAP;    break;
    case D3DSAMP_ADDRESSW:  key.ADDRESSW = Value > D3DTADDRESS_WRAP;    break;
    case D3DSAMP_MAGFILTER: key.MAGFILTER = Value > D3DTEXF_POINT;      break;
    case D3DSAMP_MINFILTER:
        if (Value != D3DTEXF_ANISOTROPIC)
        {
            key.MINFILTER = Value > D3DTEXF_POINT;
            if (key.ANISOTROPY != 0)
            {
                key.ANISOTROPY = 0;
                to<void>(pKey, Sampler, D3DSAMP_MIPFILTER, Sampler[D3DSAMP_MIPFILTER]);
            }
        }
        else
        {
            if (key.ANISOTROPY != 1)
            {
                key.ANISOTROPY = 1;
                to<void>(pKey, Sampler, D3DSAMP_MAXANISOTROPY, Sampler[D3DSAMP_MAXANISOTROPY]);
            }
        }
        break;
    case D3DSAMP_MIPFILTER:
        if (key.ANISOTROPY == 0)
        {
            key.MIPFILTER = Value > D3DTEXF_POINT;
        }
        break;
    case D3DSAMP_MIPMAPLODBIAS:     key.MIPMAPLODBIAS = Value != 0;     break;
    case D3DSAMP_MAXANISOTROPY:
        if (key.ANISOTROPY == 1)
        {
            if (Value >= 16)        key.MAXANISOTROPY = 3;
            else if (Value >= 8)    key.MAXANISOTROPY = 2;
            else if (Value >= 4)    key.MAXANISOTROPY = 1;
            else                    key.MAXANISOTROPY = 0;
        }
        break;
    }
}
//------------------------------------------------------------------------------
#ifndef __d3d11_h__
inline bool operator == (const RECT& l, const RECT& r)
{
    return l.left == r.left && l.top == r.top && l.right == r.right && l.bottom == r.bottom;
}
#endif
//------------------------------------------------------------------------------
inline bool operator == (const D3DVIEWPORT9& l, const D3DVIEWPORT9& r)
{
    return l.X == r.X && l.Y == r.Y && l.Width == r.Width && l.Height == r.Height && l.MinZ == r.MinZ && l.MaxZ == r.MaxZ;
}
//------------------------------------------------------------------------------