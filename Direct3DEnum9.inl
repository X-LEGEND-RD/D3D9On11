//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include "Direct3DEnum9.h"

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
D3D11_PRIMITIVE_TOPOLOGY Direct3DEnum9::to(D3DPRIMITIVETYPE Type, int, int, int)
{
    switch (Type)
    {
    case D3DPT_POINTLIST:       return D3D11_PRIMITIVE_TOPOLOGY_POINTLIST;
    case D3DPT_LINELIST:        return D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
    case D3DPT_LINESTRIP:       return D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP;
    case D3DPT_TRIANGLELIST:    return D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
    case D3DPT_TRIANGLESTRIP:   return D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP;
    case D3DPT_TRIANGLEFAN:     return D3D11_PRIMITIVE_TOPOLOGY_UNDEFINED;
    default:                    return D3D11_PRIMITIVE_TOPOLOGY_UNDEFINED;
    }
}
//------------------------------------------------------------------------------
template<> inline
D3D11_MAP Direct3DEnum9::to(DWORD Flags, D3DRESOURCETYPE Type, int, int)
{
    if (Flags & D3DLOCK_READONLY)       return D3D11_MAP_READ;
    if (Flags & D3DLOCK_NOOVERWRITE)    return D3D11_MAP_WRITE_NO_OVERWRITE;
    if (Flags & D3DLOCK_DISCARD)        return D3D11_MAP_WRITE_DISCARD;
    if (Type == D3DRTYPE_VERTEXBUFFER)  return D3D11_MAP_WRITE_NO_OVERWRITE;
    if (Type == D3DRTYPE_INDEXBUFFER)   return D3D11_MAP_WRITE_NO_OVERWRITE;
    return D3D11_MAP_WRITE;
}
//------------------------------------------------------------------------------
template<> inline
D3D11_QUERY Direct3DEnum9::to(D3DQUERYTYPE Type, int, int, int)
{
    switch (Type)
    {
    case D3DQUERYTYPE_EVENT:            return D3D11_QUERY_EVENT;
    case D3DQUERYTYPE_OCCLUSION:        return D3D11_QUERY_OCCLUSION;
    case D3DQUERYTYPE_TIMESTAMP:        return D3D11_QUERY_TIMESTAMP;
    case D3DQUERYTYPE_TIMESTAMPDISJOINT:return D3D11_QUERY_TIMESTAMP_DISJOINT;
    case D3DQUERYTYPE_TIMESTAMPFREQ:    return D3D11_QUERY_TIMESTAMP_DISJOINT;
    default:                            return D3D11_QUERY(-1);
    }
}
//------------------------------------------------------------------------------
template<> inline
D3D11_USAGE Direct3DEnum9::to(DWORD Usage, D3DPOOL Pool, int, int)
{
    if (Usage & D3DUSAGE_DYNAMIC)   return D3D11_USAGE_DYNAMIC;
    if (Pool == D3DPOOL_DEFAULT)    return D3D11_USAGE_DEFAULT;
    if (Pool == D3DPOOL_MANAGED)    return D3D11_USAGE(5);
    if (Pool == D3DPOOL_SYSTEMMEM)  return D3D11_USAGE_STAGING;
    if (Pool == D3DPOOL_SCRATCH)    return D3D11_USAGE_STAGING;
    return D3D11_USAGE(5);
}
//------------------------------------------------------------------------------
template<> inline
D3DPOOL Direct3DEnum9::to(D3D11_USAGE Usage, int, int, int)
{
    if (Usage == D3D11_USAGE_DEFAULT)   return D3DPOOL_DEFAULT;
    if (Usage == D3D11_USAGE_STAGING)   return D3DPOOL_SYSTEMMEM;
    return D3DPOOL_DEFAULT;
}
//------------------------------------------------------------------------------
template<> inline
DWORD Direct3DEnum9::to(UINT BindFlags, D3D11_USAGE Usage, int, int)
{
    DWORD usage = 0;
    if (BindFlags & D3D11_BIND_RENDER_TARGET)   usage |= D3DUSAGE_RENDERTARGET;
    if (BindFlags & D3D11_BIND_DEPTH_STENCIL)   usage |= D3DUSAGE_DEPTHSTENCIL;
    if (Usage == D3D11_USAGE_DYNAMIC)           usage |= D3DUSAGE_DYNAMIC;
    return usage;
}
//------------------------------------------------------------------------------
template<> inline
D3D11_BIND_FLAG Direct3DEnum9::to(DWORD Usage, D3DPOOL Pool, int, int)
{
    if (Usage & D3DUSAGE_DEPTHSTENCIL)  return D3D11_BIND_FLAG(D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_DEPTH_STENCIL);
    if (Usage & D3DUSAGE_RENDERTARGET)  return D3D11_BIND_FLAG(D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET);
    if (Pool == D3DPOOL_SYSTEMMEM)      return D3D11_BIND_FLAG(0);
    return D3D11_BIND_FLAG(D3D11_BIND_SHADER_RESOURCE);
}
//------------------------------------------------------------------------------
template<> inline
D3D11_CPU_ACCESS_FLAG Direct3DEnum9::to(DWORD Usage, D3DPOOL Pool, int, int)
{
    if (Usage & D3DUSAGE_WRITEONLY) return D3D11_CPU_ACCESS_WRITE;
    if (Usage & D3DUSAGE_DYNAMIC)   return D3D11_CPU_ACCESS_WRITE;
    if (Pool == D3DPOOL_SYSTEMMEM)  return D3D11_CPU_ACCESS_FLAG(D3D11_CPU_ACCESS_READ | D3D11_CPU_ACCESS_WRITE);
    return D3D11_CPU_ACCESS_FLAG(0);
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
    case D3DPT_TRIANGLEFAN:     return D3D_PRIMITIVE_TOPOLOGY_UNDEFINED;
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
template<> inline
D3D11_BLEND_DESC Direct3DEnum9::to(WORD Key, int, int, int)
{
    BlendStateKey key = *(BlendStateKey*)&Key;
    D3D11_RENDER_TARGET_BLEND_DESC desc =
    {
        .BlendEnable = FALSE,
        .SrcBlend = D3D11_BLEND_ONE,
        .DestBlend = D3D11_BLEND_ZERO,
        .BlendOp = D3D11_BLEND_OP_ADD,
        .SrcBlendAlpha = D3D11_BLEND_ONE,
        .DestBlendAlpha = D3D11_BLEND_ZERO,
        .BlendOpAlpha = D3D11_BLEND_OP_ADD,
        .RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL,
    };
    switch (key.SRCBLEND + D3DBLEND_ZERO)
    {
    case D3DBLEND_ZERO:             desc.SrcBlend = D3D11_BLEND_ZERO;                   break;
    case D3DBLEND_ONE:              desc.SrcBlend = D3D11_BLEND_ONE;                    break;
    case D3DBLEND_SRCCOLOR:         desc.SrcBlend = D3D11_BLEND_SRC_COLOR;              break;
    case D3DBLEND_INVSRCCOLOR:      desc.SrcBlend = D3D11_BLEND_INV_SRC_COLOR;          break;
    case D3DBLEND_SRCALPHA:         desc.SrcBlend = D3D11_BLEND_SRC_ALPHA;              break;
    case D3DBLEND_INVSRCALPHA:      desc.SrcBlend = D3D11_BLEND_INV_SRC_ALPHA;          break;
    case D3DBLEND_DESTALPHA:        desc.SrcBlend = D3D11_BLEND_DEST_ALPHA;             break;
    case D3DBLEND_INVDESTALPHA:     desc.SrcBlend = D3D11_BLEND_INV_DEST_ALPHA;         break;
    case D3DBLEND_DESTCOLOR:        desc.SrcBlend = D3D11_BLEND_DEST_COLOR;             break;
    case D3DBLEND_INVDESTCOLOR:     desc.SrcBlend = D3D11_BLEND_INV_DEST_COLOR;         break;
    case D3DBLEND_SRCALPHASAT:      desc.SrcBlend = D3D11_BLEND_SRC_ALPHA_SAT;          break;
    case D3DBLEND_BLENDFACTOR:      desc.SrcBlend = D3D11_BLEND_BLEND_FACTOR;           break;
    case D3DBLEND_INVBLENDFACTOR:   desc.SrcBlend = D3D11_BLEND_INV_BLEND_FACTOR;       break;
    }
    switch (key.DESTBLEND + D3DBLEND_ZERO)
    {
    case D3DBLEND_ZERO:             desc.DestBlend = D3D11_BLEND_ZERO;                  break;
    case D3DBLEND_ONE:              desc.DestBlend = D3D11_BLEND_ONE;                   break;
    case D3DBLEND_SRCCOLOR:         desc.DestBlend = D3D11_BLEND_SRC_COLOR;             break;
    case D3DBLEND_INVSRCCOLOR:      desc.DestBlend = D3D11_BLEND_INV_SRC_COLOR;         break;
    case D3DBLEND_SRCALPHA:         desc.DestBlend = D3D11_BLEND_SRC_ALPHA;             break;
    case D3DBLEND_INVSRCALPHA:      desc.DestBlend = D3D11_BLEND_INV_SRC_ALPHA;         break;
    case D3DBLEND_DESTALPHA:        desc.DestBlend = D3D11_BLEND_DEST_ALPHA;            break;
    case D3DBLEND_INVDESTALPHA:     desc.DestBlend = D3D11_BLEND_INV_DEST_ALPHA;        break;
    case D3DBLEND_DESTCOLOR:        desc.DestBlend = D3D11_BLEND_DEST_COLOR;            break;
    case D3DBLEND_INVDESTCOLOR:     desc.DestBlend = D3D11_BLEND_INV_DEST_COLOR;        break;
    case D3DBLEND_SRCALPHASAT:      desc.DestBlend = D3D11_BLEND_SRC_ALPHA_SAT;         break;
    case D3DBLEND_BLENDFACTOR:      desc.DestBlend = D3D11_BLEND_BLEND_FACTOR;          break;
    case D3DBLEND_INVBLENDFACTOR:   desc.DestBlend = D3D11_BLEND_INV_BLEND_FACTOR;      break;
    }
    switch (key.BLENDOP)
    {
    case 0:                         desc.BlendOp = D3D11_BLEND_OP_ADD;                  break;
    case 1:                         desc.BlendOp = D3D11_BLEND_OP_MAX;                  break;
    }
    switch (key.SRCBLENDALPHA + D3DBLEND_ZERO)
    {
    case D3DBLEND_ZERO:             desc.SrcBlendAlpha = D3D11_BLEND_ZERO;              break;
    case D3DBLEND_ONE:              desc.SrcBlendAlpha = D3D11_BLEND_ONE;               break;
    case D3DBLEND_SRCALPHA:         desc.SrcBlendAlpha = D3D11_BLEND_SRC_ALPHA;         break;
    case D3DBLEND_INVSRCALPHA:      desc.SrcBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;     break;
    case D3DBLEND_DESTALPHA:        desc.SrcBlendAlpha = D3D11_BLEND_DEST_ALPHA;        break;
    case D3DBLEND_INVDESTALPHA:     desc.SrcBlendAlpha = D3D11_BLEND_INV_DEST_ALPHA;    break;
    }
    switch (key.DESTBLENDALPHA + D3DBLEND_ZERO)
    {
    case D3DBLEND_ZERO:             desc.DestBlendAlpha = D3D11_BLEND_ZERO;             break;
    case D3DBLEND_ONE:              desc.DestBlendAlpha = D3D11_BLEND_ONE;              break;
    case D3DBLEND_SRCALPHA:         desc.DestBlendAlpha = D3D11_BLEND_SRC_ALPHA;        break;
    case D3DBLEND_INVSRCALPHA:      desc.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;    break;
    case D3DBLEND_DESTALPHA:        desc.DestBlendAlpha = D3D11_BLEND_DEST_ALPHA;       break;
    case D3DBLEND_INVDESTALPHA:     desc.DestBlendAlpha = D3D11_BLEND_INV_DEST_ALPHA;   break;
    }
    if ((key.SRCBLEND + D3DBLEND_ZERO) == D3DBLEND_ZERO &&
        (key.DESTBLEND + D3DBLEND_ZERO) == D3DBLEND_ONE &&
        (key.BLENDOP) == 0)
    {
        desc.BlendEnable = FALSE;
        desc.RenderTargetWriteMask = 0;
    }
    else if ((key.SRCBLEND + D3DBLEND_ZERO) != D3DBLEND_ONE ||
        (key.DESTBLEND + D3DBLEND_ZERO) != D3DBLEND_ZERO ||
        (key.BLENDOP) == 1 ||
        (key.SRCBLENDALPHA + D3DBLEND_ZERO) != D3DBLEND_ONE ||
        (key.DESTBLENDALPHA + D3DBLEND_ZERO) != D3DBLEND_ZERO)
    {
        desc.BlendEnable = TRUE;
    }
    return D3D11_BLEND_DESC{ .RenderTarget = { desc } };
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
template<> inline
D3D11_DEPTH_STENCIL_DESC Direct3DEnum9::to(BYTE Key, int, int, int)
{
    DepthStencilStateKey key = *(DepthStencilStateKey*)&Key;
    D3D11_DEPTH_STENCIL_DESC desc =
    {
        .DepthEnable = FALSE,
        .DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO,
        .DepthFunc = D3D11_COMPARISON_ALWAYS,
        .StencilEnable = FALSE,
        .StencilReadMask = 0xFF,
        .StencilWriteMask = 0xFF,
        .BackFace =
        {
            .StencilFailOp = D3D11_STENCIL_OP_KEEP,
            .StencilDepthFailOp = D3D11_STENCIL_OP_KEEP,
            .StencilPassOp = D3D11_STENCIL_OP_KEEP,
            .StencilFunc = D3D11_COMPARISON_ALWAYS,
        },
    };
    switch (key.ZFUNC + D3DCMP_NEVER)
    {
    case D3DCMP_NEVER:          desc.DepthFunc = D3D11_COMPARISON_NEVER;                    break;
    case D3DCMP_LESS:           desc.DepthFunc = D3D11_COMPARISON_LESS;                     break;
    case D3DCMP_EQUAL:          desc.DepthFunc = D3D11_COMPARISON_EQUAL;                    break;
    case D3DCMP_LESSEQUAL:      desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;               break;
    case D3DCMP_GREATER:        desc.DepthFunc = D3D11_COMPARISON_GREATER;                  break;
    case D3DCMP_NOTEQUAL:       desc.DepthFunc = D3D11_COMPARISON_NOT_EQUAL;                break;
    case D3DCMP_GREATEREQUAL:   desc.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;            break;
    case D3DCMP_ALWAYS:         desc.DepthFunc = D3D11_COMPARISON_ALWAYS;                   break;
    }
    if (key.ZWRITEENABLE)       desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    switch (key.STENCILPASS)
    {
    case 0:                     desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_KEEP;        break;
    case 1:                     desc.BackFace.StencilPassOp = D3D11_STENCIL_OP_REPLACE;     break;
    }
    switch (key.STENCILFUNC + D3DCMP_NEVER)
    {
    case D3DCMP_NEVER:          desc.BackFace.StencilFunc = D3D11_COMPARISON_NEVER;         break;
    case D3DCMP_LESS:           desc.BackFace.StencilFunc = D3D11_COMPARISON_LESS;          break;
    case D3DCMP_EQUAL:          desc.BackFace.StencilFunc = D3D11_COMPARISON_EQUAL;         break;
    case D3DCMP_LESSEQUAL:      desc.BackFace.StencilFunc = D3D11_COMPARISON_LESS_EQUAL;    break;
    case D3DCMP_GREATER:        desc.BackFace.StencilFunc = D3D11_COMPARISON_GREATER;       break;
    case D3DCMP_NOTEQUAL:       desc.BackFace.StencilFunc = D3D11_COMPARISON_NOT_EQUAL;     break;
    case D3DCMP_GREATEREQUAL:   desc.BackFace.StencilFunc = D3D11_COMPARISON_GREATER_EQUAL; break;
    case D3DCMP_ALWAYS:         desc.BackFace.StencilFunc = D3D11_COMPARISON_ALWAYS;        break;
    }
    desc.FrontFace = desc.BackFace;
    if (key.ZWRITEENABLE || (key.ZFUNC + D3DCMP_NEVER) != D3DCMP_ALWAYS)
    {
        desc.DepthEnable = TRUE;
    }
    if (key.STENCILPASS || (key.STENCILFUNC + D3DCMP_NEVER) != D3DCMP_ALWAYS)
    {
        desc.StencilEnable = TRUE;
    }
    return desc;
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
template<> inline
D3D11_RASTERIZER_DESC Direct3DEnum9::to(char Key, int, int, int)
{
    RasterizerStateKey key = *(RasterizerStateKey*)&Key;
    D3D11_RASTERIZER_DESC desc =
    {
        .FillMode = D3D11_FILL_WIREFRAME,
        .CullMode = D3D11_CULL_NONE,
        .DepthClipEnable = TRUE,
        .ScissorEnable = FALSE,
    };
    switch (key.FILLMODE + D3DFILL_WIREFRAME)
    {
    case D3DFILL_WIREFRAME:     desc.FillMode = D3D11_FILL_WIREFRAME;   break;
    case D3DFILL_SOLID:         desc.FillMode = D3D11_FILL_SOLID;       break;
    }
    switch (key.CULLMODE + D3DCULL_NONE)
    {
    case D3DCULL_NONE:          desc.CullMode = D3D11_CULL_NONE;        break;
    case D3DCULL_CW:            desc.CullMode = D3D11_CULL_FRONT;       break;
    case D3DCULL_CCW:           desc.CullMode = D3D11_CULL_BACK;        break;
    }
    if (key.SCISSORTESTENABLE)  desc.ScissorEnable = TRUE;
    return desc;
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
template<> inline
D3D11_SAMPLER_DESC Direct3DEnum9::to(BYTE Key, int, int, int)
{
    SamplerKey key = *(SamplerKey*)&Key;
    D3D11_SAMPLER_DESC desc =
    {
        .Filter = D3D11_FILTER( ((key.MAGFILTER ? D3D11_FILTER_TYPE_LINEAR : D3D11_FILTER_TYPE_POINT) << D3D11_MAG_FILTER_SHIFT)
                              | ((key.MINFILTER ? D3D11_FILTER_TYPE_LINEAR : D3D11_FILTER_TYPE_POINT) << D3D11_MIN_FILTER_SHIFT)
                              | ((key.MIPFILTER ? D3D11_FILTER_TYPE_LINEAR : D3D11_FILTER_TYPE_POINT) << D3D11_MIP_FILTER_SHIFT) ),
        .AddressU = key.ADDRESSU ? D3D11_TEXTURE_ADDRESS_CLAMP : D3D11_TEXTURE_ADDRESS_WRAP,
        .AddressV = key.ADDRESSV ? D3D11_TEXTURE_ADDRESS_CLAMP : D3D11_TEXTURE_ADDRESS_WRAP,
        .AddressW = key.ADDRESSW ? D3D11_TEXTURE_ADDRESS_CLAMP : D3D11_TEXTURE_ADDRESS_WRAP,
        .ComparisonFunc = D3D11_COMPARISON_NEVER,
        .MinLOD = 0.0f,
        .MaxLOD = D3D11_FLOAT32_MAX,
    };
    if (key.ANISOTROPY == 1)
    {
        desc.Filter = D3D11_FILTER( (D3D11_FILTER_TYPE_LINEAR << D3D11_MAG_FILTER_SHIFT)
                                  | (D3D11_FILTER_TYPE_LINEAR << D3D11_MIN_FILTER_SHIFT)
                                  | (D3D11_FILTER_TYPE_LINEAR << D3D11_MIP_FILTER_SHIFT)
                                  | (D3D11_ANISOTROPIC_FILTERING_BIT) );
        switch (key.MAXANISOTROPY)
        {
        case 0: desc.MaxAnisotropy = 2;     break;
        case 1: desc.MaxAnisotropy = 4;     break;
        case 2: desc.MaxAnisotropy = 8;     break;
        case 3: desc.MaxAnisotropy = 16;    break;
        }
    }
    return desc;
}
//------------------------------------------------------------------------------
