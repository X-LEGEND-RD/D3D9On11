//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include "Direct3DEnum9.h"

//------------------------------------------------------------------------------
template<> inline
D3D12_QUERY_TYPE Direct3DEnum9::to(D3DQUERYTYPE Type, int, int, int)
{
    switch (Type)
    {
    case D3DQUERYTYPE_OCCLUSION:    return D3D12_QUERY_TYPE_OCCLUSION;
    case D3DQUERYTYPE_TIMESTAMP:    return D3D12_QUERY_TYPE_TIMESTAMP;
    default:                        return D3D12_QUERY_TYPE(-1);
    }
}
//------------------------------------------------------------------------------
template<> inline
D3D12_HEAP_TYPE Direct3DEnum9::to(DWORD Usage, D3DPOOL Pool, int, int)
{
    if (Usage & D3DUSAGE_DYNAMIC)   return D3D12_HEAP_TYPE_DEFAULT;
    if (Pool == D3DPOOL_DEFAULT)    return D3D12_HEAP_TYPE_DEFAULT;
    if (Pool == D3DPOOL_MANAGED)    return D3D12_HEAP_TYPE_CUSTOM;
    if (Pool == D3DPOOL_SYSTEMMEM)  return D3D12_HEAP_TYPE_UPLOAD;
    if (Pool == D3DPOOL_SCRATCH)    return D3D12_HEAP_TYPE_UPLOAD;
    return D3D12_HEAP_TYPE_CUSTOM;
}
//------------------------------------------------------------------------------
template<> inline
D3DPOOL Direct3DEnum9::to(D3D12_HEAP_TYPE Type, int, int, int)
{
    if (Type == D3D12_HEAP_TYPE_DEFAULT)    return D3DPOOL_DEFAULT;
    if (Type == D3D12_HEAP_TYPE_UPLOAD)     return D3DPOOL_SYSTEMMEM;
    return D3DPOOL_DEFAULT;
}
//------------------------------------------------------------------------------
template<> inline
DWORD Direct3DEnum9::to(D3D12_RESOURCE_FLAGS Flags, D3D12_CPU_PAGE_PROPERTY Property, int, int)
{
    DWORD usage = 0;
    if (Flags & D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET)    usage |= D3DUSAGE_RENDERTARGET;
    if (Flags & D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL)    usage |= D3DUSAGE_DEPTHSTENCIL;
//  if (Property == D3D12_CPU_PAGE_PROPERTY_WRITE_COMBINE)  usage |= D3DUSAGE_DYNAMIC;
    return usage;
}
//------------------------------------------------------------------------------
template<> inline
D3D12_RESOURCE_FLAGS Direct3DEnum9::to(DWORD Usage, D3DPOOL Pool, int, int)
{
    if (Usage & D3DUSAGE_DEPTHSTENCIL)  return D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;
    if (Usage & D3DUSAGE_RENDERTARGET)  return D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;
    if (Pool == D3DPOOL_SYSTEMMEM)      return D3D12_RESOURCE_FLAG_NONE;
    return D3D12_RESOURCE_FLAG_NONE;
}
//------------------------------------------------------------------------------
template<> inline
D3D12_CPU_PAGE_PROPERTY Direct3DEnum9::to(DWORD Usage, D3DPOOL Pool, int, int)
{
//  if (Usage & D3DUSAGE_WRITEONLY) return D3D12_CPU_PAGE_PROPERTY_WRITE_COMBINE;
//  if (Usage & D3DUSAGE_DYNAMIC)   return D3D12_CPU_PAGE_PROPERTY_WRITE_COMBINE;
    if (Pool == D3DPOOL_SYSTEMMEM)  return D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
    return D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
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
    case D3DPT_TRIANGLEFAN:     return D3D12_PRIMITIVE_TOPOLOGY_TYPE_UNDEFINED;
    default:                    return D3D12_PRIMITIVE_TOPOLOGY_TYPE_UNDEFINED;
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
D3D12_BLEND_DESC Direct3DEnum9::to(WORD Key, int, int, int)
{
    BlendStateKey key = *(BlendStateKey*)&Key;
    D3D12_RENDER_TARGET_BLEND_DESC desc =
    {
        .BlendEnable = FALSE,
        .SrcBlend = D3D12_BLEND_ONE,
        .DestBlend = D3D12_BLEND_ZERO,
        .BlendOp = D3D12_BLEND_OP_ADD,
        .SrcBlendAlpha = D3D12_BLEND_ONE,
        .DestBlendAlpha = D3D12_BLEND_ZERO,
        .BlendOpAlpha = D3D12_BLEND_OP_ADD,
        .RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL,
    };
    switch (key.SRCBLEND + D3DBLEND_ZERO)
    {
    case D3DBLEND_ZERO:             desc.SrcBlend = D3D12_BLEND_ZERO;                   break;
    case D3DBLEND_ONE:              desc.SrcBlend = D3D12_BLEND_ONE;                    break;
    case D3DBLEND_SRCCOLOR:         desc.SrcBlend = D3D12_BLEND_SRC_COLOR;              break;
    case D3DBLEND_INVSRCCOLOR:      desc.SrcBlend = D3D12_BLEND_INV_SRC_COLOR;          break;
    case D3DBLEND_SRCALPHA:         desc.SrcBlend = D3D12_BLEND_SRC_ALPHA;              break;
    case D3DBLEND_INVSRCALPHA:      desc.SrcBlend = D3D12_BLEND_INV_SRC_ALPHA;          break;
    case D3DBLEND_DESTALPHA:        desc.SrcBlend = D3D12_BLEND_DEST_ALPHA;             break;
    case D3DBLEND_INVDESTALPHA:     desc.SrcBlend = D3D12_BLEND_INV_DEST_ALPHA;         break;
    case D3DBLEND_DESTCOLOR:        desc.SrcBlend = D3D12_BLEND_DEST_COLOR;             break;
    case D3DBLEND_INVDESTCOLOR:     desc.SrcBlend = D3D12_BLEND_INV_DEST_COLOR;         break;
    case D3DBLEND_SRCALPHASAT:      desc.SrcBlend = D3D12_BLEND_SRC_ALPHA_SAT;          break;
    case D3DBLEND_BLENDFACTOR:      desc.SrcBlend = D3D12_BLEND_BLEND_FACTOR;           break;
    case D3DBLEND_INVBLENDFACTOR:   desc.SrcBlend = D3D12_BLEND_INV_BLEND_FACTOR;       break;
    }
    switch (key.DESTBLEND + D3DBLEND_ZERO)
    {
    case D3DBLEND_ZERO:             desc.DestBlend = D3D12_BLEND_ZERO;                  break;
    case D3DBLEND_ONE:              desc.DestBlend = D3D12_BLEND_ONE;                   break;
    case D3DBLEND_SRCCOLOR:         desc.DestBlend = D3D12_BLEND_SRC_COLOR;             break;
    case D3DBLEND_INVSRCCOLOR:      desc.DestBlend = D3D12_BLEND_INV_SRC_COLOR;         break;
    case D3DBLEND_SRCALPHA:         desc.DestBlend = D3D12_BLEND_SRC_ALPHA;             break;
    case D3DBLEND_INVSRCALPHA:      desc.DestBlend = D3D12_BLEND_INV_SRC_ALPHA;         break;
    case D3DBLEND_DESTALPHA:        desc.DestBlend = D3D12_BLEND_DEST_ALPHA;            break;
    case D3DBLEND_INVDESTALPHA:     desc.DestBlend = D3D12_BLEND_INV_DEST_ALPHA;        break;
    case D3DBLEND_DESTCOLOR:        desc.DestBlend = D3D12_BLEND_DEST_COLOR;            break;
    case D3DBLEND_INVDESTCOLOR:     desc.DestBlend = D3D12_BLEND_INV_DEST_COLOR;        break;
    case D3DBLEND_SRCALPHASAT:      desc.DestBlend = D3D12_BLEND_SRC_ALPHA_SAT;         break;
    case D3DBLEND_BLENDFACTOR:      desc.DestBlend = D3D12_BLEND_BLEND_FACTOR;          break;
    case D3DBLEND_INVBLENDFACTOR:   desc.DestBlend = D3D12_BLEND_INV_BLEND_FACTOR;      break;
    }
    switch (key.BLENDOP)
    {
    case 0:                         desc.BlendOp = D3D12_BLEND_OP_ADD;                  break;
    case 1:                         desc.BlendOp = D3D12_BLEND_OP_MAX;                  break;
    }
    switch (key.SRCBLENDALPHA + D3DBLEND_ZERO)
    {
    case D3DBLEND_ZERO:             desc.SrcBlendAlpha = D3D12_BLEND_ZERO;              break;
    case D3DBLEND_ONE:              desc.SrcBlendAlpha = D3D12_BLEND_ONE;               break;
    case D3DBLEND_SRCALPHA:         desc.SrcBlendAlpha = D3D12_BLEND_SRC_ALPHA;         break;
    case D3DBLEND_INVSRCALPHA:      desc.SrcBlendAlpha = D3D12_BLEND_INV_SRC_ALPHA;     break;
    case D3DBLEND_DESTALPHA:        desc.SrcBlendAlpha = D3D12_BLEND_DEST_ALPHA;        break;
    case D3DBLEND_INVDESTALPHA:     desc.SrcBlendAlpha = D3D12_BLEND_INV_DEST_ALPHA;    break;
    }
    switch (key.DESTBLENDALPHA + D3DBLEND_ZERO)
    {
    case D3DBLEND_ZERO:             desc.DestBlendAlpha = D3D12_BLEND_ZERO;             break;
    case D3DBLEND_ONE:              desc.DestBlendAlpha = D3D12_BLEND_ONE;              break;
    case D3DBLEND_SRCALPHA:         desc.DestBlendAlpha = D3D12_BLEND_SRC_ALPHA;        break;
    case D3DBLEND_INVSRCALPHA:      desc.DestBlendAlpha = D3D12_BLEND_INV_SRC_ALPHA;    break;
    case D3DBLEND_DESTALPHA:        desc.DestBlendAlpha = D3D12_BLEND_DEST_ALPHA;       break;
    case D3DBLEND_INVDESTALPHA:     desc.DestBlendAlpha = D3D12_BLEND_INV_DEST_ALPHA;   break;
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
    return D3D12_BLEND_DESC{ .RenderTarget = { desc } };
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
D3D12_DEPTH_STENCIL_DESC Direct3DEnum9::to(BYTE Key, int, int, int)
{
    DepthStencilStateKey key = *(DepthStencilStateKey*)&Key;
    D3D12_DEPTH_STENCIL_DESC desc =
    {
        .DepthEnable = FALSE,
        .DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ZERO,
        .DepthFunc = D3D12_COMPARISON_FUNC_ALWAYS,
        .StencilEnable = FALSE,
        .StencilReadMask = 0xFF,
        .StencilWriteMask = 0xFF,
        .BackFace =
        {
            .StencilFailOp = D3D12_STENCIL_OP_KEEP,
            .StencilDepthFailOp = D3D12_STENCIL_OP_KEEP,
            .StencilPassOp = D3D12_STENCIL_OP_KEEP,
            .StencilFunc = D3D12_COMPARISON_FUNC_ALWAYS,
        },
    };
    switch (key.ZFUNC + D3DCMP_NEVER)
    {
    case D3DCMP_NEVER:          desc.DepthFunc = D3D12_COMPARISON_FUNC_NEVER;                       break;
    case D3DCMP_LESS:           desc.DepthFunc = D3D12_COMPARISON_FUNC_LESS;                        break;
    case D3DCMP_EQUAL:          desc.DepthFunc = D3D12_COMPARISON_FUNC_EQUAL;                       break;
    case D3DCMP_LESSEQUAL:      desc.DepthFunc = D3D12_COMPARISON_FUNC_LESS_EQUAL;                  break;
    case D3DCMP_GREATER:        desc.DepthFunc = D3D12_COMPARISON_FUNC_GREATER;                     break;
    case D3DCMP_NOTEQUAL:       desc.DepthFunc = D3D12_COMPARISON_FUNC_NOT_EQUAL;                   break;
    case D3DCMP_GREATEREQUAL:   desc.DepthFunc = D3D12_COMPARISON_FUNC_GREATER_EQUAL;               break;
    case D3DCMP_ALWAYS:         desc.DepthFunc = D3D12_COMPARISON_FUNC_ALWAYS;                      break;
    }
    if (key.ZWRITEENABLE)       desc.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;
    switch (key.STENCILPASS)
    {
    case 0:                     desc.BackFace.StencilPassOp = D3D12_STENCIL_OP_KEEP;                break;
    case 1:                     desc.BackFace.StencilPassOp = D3D12_STENCIL_OP_REPLACE;             break;
    }
    switch (key.STENCILFUNC + D3DCMP_NEVER)
    {
    case D3DCMP_NEVER:          desc.BackFace.StencilFunc = D3D12_COMPARISON_FUNC_NEVER;            break;
    case D3DCMP_LESS:           desc.BackFace.StencilFunc = D3D12_COMPARISON_FUNC_LESS;             break;
    case D3DCMP_EQUAL:          desc.BackFace.StencilFunc = D3D12_COMPARISON_FUNC_EQUAL;            break;
    case D3DCMP_LESSEQUAL:      desc.BackFace.StencilFunc = D3D12_COMPARISON_FUNC_LESS_EQUAL;       break;
    case D3DCMP_GREATER:        desc.BackFace.StencilFunc = D3D12_COMPARISON_FUNC_GREATER;          break;
    case D3DCMP_NOTEQUAL:       desc.BackFace.StencilFunc = D3D12_COMPARISON_FUNC_NOT_EQUAL;        break;
    case D3DCMP_GREATEREQUAL:   desc.BackFace.StencilFunc = D3D12_COMPARISON_FUNC_GREATER_EQUAL;    break;
    case D3DCMP_ALWAYS:         desc.BackFace.StencilFunc = D3D12_COMPARISON_FUNC_ALWAYS;           break;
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
D3D12_RASTERIZER_DESC Direct3DEnum9::to(char Key, int, int, int)
{
    RasterizerStateKey key = *(RasterizerStateKey*)&Key;
    D3D12_RASTERIZER_DESC desc =
    {
        .FillMode = D3D12_FILL_MODE_WIREFRAME,
        .CullMode = D3D12_CULL_MODE_NONE,
        .DepthClipEnable = TRUE,
    };
    switch (key.FILLMODE + D3DFILL_WIREFRAME)
    {
    case D3DFILL_WIREFRAME:     desc.FillMode = D3D12_FILL_MODE_WIREFRAME;  break;
    case D3DFILL_SOLID:         desc.FillMode = D3D12_FILL_MODE_SOLID;      break;
    }
    switch (key.CULLMODE + D3DCULL_NONE)
    {
    case D3DCULL_NONE:          desc.CullMode = D3D12_CULL_MODE_NONE;       break;
    case D3DCULL_CW:            desc.CullMode = D3D12_CULL_MODE_FRONT;      break;
    case D3DCULL_CCW:           desc.CullMode = D3D12_CULL_MODE_BACK;       break;
    }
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
D3D12_SAMPLER_DESC Direct3DEnum9::to(BYTE Key, int, int, int)
{
    SamplerKey key = *(SamplerKey*)&Key;
    D3D12_SAMPLER_DESC desc =
    {
        .Filter = D3D12_FILTER( ((key.MAGFILTER ? D3D12_FILTER_TYPE_LINEAR : D3D12_FILTER_TYPE_POINT) << D3D12_MAG_FILTER_SHIFT)
                              | ((key.MINFILTER ? D3D12_FILTER_TYPE_LINEAR : D3D12_FILTER_TYPE_POINT) << D3D12_MIN_FILTER_SHIFT)
                              | ((key.MIPFILTER ? D3D12_FILTER_TYPE_LINEAR : D3D12_FILTER_TYPE_POINT) << D3D12_MIP_FILTER_SHIFT) ),
        .AddressU = key.ADDRESSU ? D3D12_TEXTURE_ADDRESS_MODE_CLAMP : D3D12_TEXTURE_ADDRESS_MODE_WRAP,
        .AddressV = key.ADDRESSV ? D3D12_TEXTURE_ADDRESS_MODE_CLAMP : D3D12_TEXTURE_ADDRESS_MODE_WRAP,
        .AddressW = key.ADDRESSW ? D3D12_TEXTURE_ADDRESS_MODE_CLAMP : D3D12_TEXTURE_ADDRESS_MODE_WRAP,
        .ComparisonFunc = D3D12_COMPARISON_FUNC_NEVER,
        .MinLOD = 0.0f,
        .MaxLOD = D3D12_FLOAT32_MAX,
    };
    if (key.ANISOTROPY == 1)
    {
        desc.Filter = D3D12_FILTER( (D3D12_FILTER_TYPE_LINEAR << D3D12_MAG_FILTER_SHIFT)
                                  | (D3D12_FILTER_TYPE_LINEAR << D3D12_MIN_FILTER_SHIFT)
                                  | (D3D12_FILTER_TYPE_LINEAR << D3D12_MIP_FILTER_SHIFT)
                                  | (D3D12_ANISOTROPIC_FILTERING_BIT) );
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
inline bool operator == (const RECT& l, const RECT& r)
{
    return l.left == r.left && l.top == r.top && l.right == r.right && l.bottom == r.bottom;
}
//------------------------------------------------------------------------------
inline UINT D3D12CalcSubresource(UINT MipSlice, UINT ArraySlice, UINT PlaneSlice, UINT MipLevels, UINT ArraySize)
{
    return MipSlice + ArraySlice * MipLevels + PlaneSlice * MipLevels * ArraySize;
}
//------------------------------------------------------------------------------
inline void D3D12ComputePitch(DXGI_FORMAT Format, UINT64 Width, UINT Height, INT* RowPitch, INT* SlicePitch)
{
    switch (Format)
    {
    case DXGI_FORMAT_R8_TYPELESS:
    case DXGI_FORMAT_R8_UNORM:
    case DXGI_FORMAT_R8_UINT:
    case DXGI_FORMAT_R8_SNORM:
    case DXGI_FORMAT_R8_SINT:
    case DXGI_FORMAT_A8_UNORM:
        if (RowPitch) (*RowPitch) = INT(Width);
        if (SlicePitch) (*SlicePitch) = INT(Width * Height);
        break;
    case DXGI_FORMAT_R8G8_TYPELESS:
    case DXGI_FORMAT_R8G8_UNORM:
    case DXGI_FORMAT_R8G8_UINT:
    case DXGI_FORMAT_R8G8_SNORM:
    case DXGI_FORMAT_R8G8_SINT:
    case DXGI_FORMAT_R16_TYPELESS:
    case DXGI_FORMAT_R16_FLOAT:
    case DXGI_FORMAT_D16_UNORM:
    case DXGI_FORMAT_R16_UNORM:
    case DXGI_FORMAT_R16_UINT:
    case DXGI_FORMAT_R16_SNORM:
    case DXGI_FORMAT_R16_SINT:
    case DXGI_FORMAT_B5G6R5_UNORM:
    case DXGI_FORMAT_B5G5R5A1_UNORM:
    case DXGI_FORMAT_B4G4R4A4_UNORM:
        if (RowPitch) (*RowPitch) = INT(Width * 2);
        if (SlicePitch) (*SlicePitch) = INT(Width * Height * 2);
        break;
    case DXGI_FORMAT_R10G10B10A2_TYPELESS:
    case DXGI_FORMAT_R10G10B10A2_UNORM:
    case DXGI_FORMAT_R10G10B10A2_UINT:
    case DXGI_FORMAT_R11G11B10_FLOAT:
    case DXGI_FORMAT_R8G8B8A8_TYPELESS:
    case DXGI_FORMAT_R8G8B8A8_UNORM:
    case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
    case DXGI_FORMAT_R8G8B8A8_UINT:
    case DXGI_FORMAT_R8G8B8A8_SNORM:
    case DXGI_FORMAT_R8G8B8A8_SINT:
    case DXGI_FORMAT_R16G16_TYPELESS:
    case DXGI_FORMAT_R16G16_FLOAT:
    case DXGI_FORMAT_R16G16_UNORM:
    case DXGI_FORMAT_R16G16_UINT:
    case DXGI_FORMAT_R16G16_SNORM:
    case DXGI_FORMAT_R16G16_SINT:
    case DXGI_FORMAT_R32_TYPELESS:
    case DXGI_FORMAT_D32_FLOAT:
    case DXGI_FORMAT_R32_FLOAT:
    case DXGI_FORMAT_R32_UINT:
    case DXGI_FORMAT_R32_SINT:
    case DXGI_FORMAT_R24G8_TYPELESS:
    case DXGI_FORMAT_D24_UNORM_S8_UINT:
    case DXGI_FORMAT_R24_UNORM_X8_TYPELESS:
    case DXGI_FORMAT_X24_TYPELESS_G8_UINT:
    case DXGI_FORMAT_R9G9B9E5_SHAREDEXP:
    case DXGI_FORMAT_R8G8_B8G8_UNORM:
    case DXGI_FORMAT_G8R8_G8B8_UNORM:
    case DXGI_FORMAT_B8G8R8A8_UNORM:
    case DXGI_FORMAT_B8G8R8X8_UNORM:
    case DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM:
    case DXGI_FORMAT_B8G8R8A8_TYPELESS:
    case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
    case DXGI_FORMAT_B8G8R8X8_TYPELESS:
    case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
        if (RowPitch) (*RowPitch) = INT(Width * 4);
        if (SlicePitch) (*SlicePitch) = INT(Width * Height * 4);
        break;
    case DXGI_FORMAT_BC1_TYPELESS:
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC1_UNORM_SRGB:
    case DXGI_FORMAT_BC4_TYPELESS:
    case DXGI_FORMAT_BC4_UNORM:
    case DXGI_FORMAT_BC4_SNORM:
        Width = (Width + 3) / 4;
        Height = (Height + 3) / 4;
    case DXGI_FORMAT_R32G32_TYPELESS:
    case DXGI_FORMAT_R32G32_FLOAT:
    case DXGI_FORMAT_R32G32_UINT:
    case DXGI_FORMAT_R32G32_SINT:
    case DXGI_FORMAT_R32G8X24_TYPELESS:
    case DXGI_FORMAT_D32_FLOAT_S8X24_UINT:
    case DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS:
    case DXGI_FORMAT_X32_TYPELESS_G8X24_UINT:
    case DXGI_FORMAT_R16G16B16A16_TYPELESS:
    case DXGI_FORMAT_R16G16B16A16_FLOAT:
    case DXGI_FORMAT_R16G16B16A16_UNORM:
    case DXGI_FORMAT_R16G16B16A16_UINT:
    case DXGI_FORMAT_R16G16B16A16_SNORM:
    case DXGI_FORMAT_R16G16B16A16_SINT:
        if (RowPitch) (*RowPitch) = INT(Width * 8);
        if (SlicePitch) (*SlicePitch) = INT(Width * Height * 8);
        break;
    case DXGI_FORMAT_BC2_TYPELESS:
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC2_UNORM_SRGB:
    case DXGI_FORMAT_BC3_TYPELESS:
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC3_UNORM_SRGB:
    case DXGI_FORMAT_BC5_TYPELESS:
    case DXGI_FORMAT_BC5_UNORM:
    case DXGI_FORMAT_BC5_SNORM:
    case DXGI_FORMAT_BC6H_TYPELESS:
    case DXGI_FORMAT_BC6H_UF16:
    case DXGI_FORMAT_BC6H_SF16:
    case DXGI_FORMAT_BC7_TYPELESS:
    case DXGI_FORMAT_BC7_UNORM:
    case DXGI_FORMAT_BC7_UNORM_SRGB:
        Width = (Width + 3) / 4;
        Height = (Height + 3) / 4;
    case DXGI_FORMAT_R32G32B32A32_TYPELESS:
    case DXGI_FORMAT_R32G32B32A32_FLOAT:
    case DXGI_FORMAT_R32G32B32A32_UINT:
    case DXGI_FORMAT_R32G32B32A32_SINT:
        if (RowPitch) (*RowPitch) = INT(Width * 16);
        if (SlicePitch) (*SlicePitch) = INT(Width * Height * 16);
        break;
    default:
        if (RowPitch) (*RowPitch) = 0;
        if (SlicePitch) (*SlicePitch) = 0;
        break;
    }
}
//------------------------------------------------------------------------------
