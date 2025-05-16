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
D3D11_MAP Direct3DEnum9::to(D3D11_USAGE Usage, DWORD Flags, D3DRESOURCETYPE Type, int)
{
    if (Flags & D3DLOCK_READONLY)       return D3D11_MAP_READ;
    if (Flags & D3DLOCK_NOOVERWRITE)    return D3D11_MAP_WRITE_NO_OVERWRITE;
    if (Flags & D3DLOCK_DISCARD)        return D3D11_MAP_WRITE_DISCARD;
    if (Usage == D3D11_USAGE_DYNAMIC)   return D3D11_MAP_WRITE_NO_OVERWRITE;
    return D3D11_MAP_WRITE;
}
//------------------------------------------------------------------------------
template<> inline
D3D11_QUERY Direct3DEnum9::to(D3DQUERYTYPE Type, int, int, int)
{
    switch (Type)
    {
    case D3DQUERYTYPE_EVENT:            return D3D11_QUERY_EVENT;
    case D3DQUERYTYPE_OCCLUSION:        return D3D11_QUERY_OCCLUSION_PREDICATE;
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
    D3D11_BIND_FLAG flags = D3D11_BIND_SHADER_RESOURCE;
    if (Usage & D3DUSAGE_DEPTHSTENCIL)  flags = D3D11_BIND_FLAG(D3D11_BIND_DEPTH_STENCIL | flags);
    if (Usage & D3DUSAGE_RENDERTARGET)  flags = D3D11_BIND_FLAG(D3D11_BIND_RENDER_TARGET | flags);
    if (Pool == D3DPOOL_SYSTEMMEM)      flags = D3D11_BIND_FLAG(0);
    return flags;
}
//------------------------------------------------------------------------------
template<> inline
D3D11_CPU_ACCESS_FLAG Direct3DEnum9::to(DWORD Usage, D3DPOOL Pool, int, int)
{
    D3D11_CPU_ACCESS_FLAG flags = D3D11_CPU_ACCESS_FLAG(0);
    if (Usage & D3DUSAGE_WRITEONLY) flags = D3D11_CPU_ACCESS_FLAG(D3D11_CPU_ACCESS_WRITE);
    if (Pool == D3DPOOL_DEFAULT)    flags = D3D11_CPU_ACCESS_FLAG(0);
    if (Usage & D3DUSAGE_DYNAMIC)   flags = D3D11_CPU_ACCESS_FLAG(D3D11_CPU_ACCESS_WRITE);
    if (Pool == D3DPOOL_SYSTEMMEM)  flags = D3D11_CPU_ACCESS_FLAG(D3D11_CPU_ACCESS_READ | D3D11_CPU_ACCESS_WRITE);
    return flags;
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
    D3D11_RENDER_TARGET_BLEND_DESC none =
    {
        .BlendEnable = FALSE,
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
        none.RenderTargetWriteMask = 0;
    }
    else if ((key.SRCBLEND + D3DBLEND_ZERO) != D3DBLEND_ONE ||
        (key.DESTBLEND + D3DBLEND_ZERO) != D3DBLEND_ZERO ||
        (key.BLENDOP) == 1 ||
        (key.SRCBLENDALPHA + D3DBLEND_ZERO) != D3DBLEND_ONE ||
        (key.DESTBLENDALPHA + D3DBLEND_ZERO) != D3DBLEND_ZERO)
    {
        desc.BlendEnable = TRUE;
    }
    return D3D11_BLEND_DESC{ .IndependentBlendEnable = TRUE, .RenderTarget = { desc, none, none, none, none, none, none, none } };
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
template<> inline
D3D11_RASTERIZER_DESC Direct3DEnum9::to(char Key, DWORD* State, int, int)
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
    if (key.SLOPESCALEDEPTHBIAS)desc.SlopeScaledDepthBias = *(FLOAT*)&State[D3DRS_SLOPESCALEDEPTHBIAS];
    return desc;
}
//------------------------------------------------------------------------------
template<> inline
D3D11_SAMPLER_DESC Direct3DEnum9::to(BYTE Key, DWORD* Sampler, int, int)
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
    if (key.MIPMAPLODBIAS == 1)
    {
        desc.MipLODBias = *(FLOAT*)&Sampler[D3DSAMP_MIPMAPLODBIAS];
    }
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
