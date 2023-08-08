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
DXGI_FORMAT Direct3DEnum9::to(D3DFORMAT Format, int, int, int)
{
    switch (Format)
    {
    case D3DFMT_R5G6B5:     return DXGI_FORMAT_B5G6R5_UNORM;
    case D3DFMT_A1R5G5B5:   return DXGI_FORMAT_B5G5R5A1_UNORM;
    case D3DFMT_A4R4G4B4:   return DXGI_FORMAT_B4G4R4A4_UNORM;
    case D3DFMT_A8B8G8R8:   return DXGI_FORMAT_R8G8B8A8_UNORM;
    case D3DFMT_A8R8G8B8:   return DXGI_FORMAT_B8G8R8A8_UNORM;
    case D3DFMT_X8R8G8B8:   return DXGI_FORMAT_B8G8R8A8_UNORM;  // Force
    case D3DFMT_D24S8:      return DXGI_FORMAT_D24_UNORM_S8_UINT;
    case D3DFMT_R32F:       return DXGI_FORMAT_R32_FLOAT;
    case D3DFMT_DXT1:       return DXGI_FORMAT_BC1_UNORM;
    case D3DFMT_DXT3:       return DXGI_FORMAT_BC2_UNORM;
    case D3DFMT_DXT5:       return DXGI_FORMAT_BC3_UNORM;
    case D3DFMT_INTZ:       return DXGI_FORMAT_R24G8_TYPELESS;
    default:                return DXGI_FORMAT_UNKNOWN;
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
    case DXGI_FORMAT_R32_FLOAT:         return D3DFMT_R32F;
    case DXGI_FORMAT_BC1_UNORM:         return D3DFMT_DXT1;
    case DXGI_FORMAT_BC2_UNORM:         return D3DFMT_DXT3;
    case DXGI_FORMAT_BC3_UNORM:         return D3DFMT_DXT5;
    case DXGI_FORMAT_R24G8_TYPELESS:    return D3DFMT_INTZ;
    default:                            return D3DFMT_UNKNOWN;
    }
}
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
// SamplerKey
//------------------------------------------------------------------------------
union SamplerKey
{
    unsigned char key;
    union
    {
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
};
static_assert(sizeof(SamplerKey) == 1, "");
//------------------------------------------------------------------------------
template<> inline
void Direct3DEnum9::to(BYTE* Key, DWORD* Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value)
{
    SamplerKey& key = *(SamplerKey*)Key;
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
                to<void>(Key, Sampler, D3DSAMP_MIPFILTER, Sampler[D3DSAMP_MIPFILTER]);
            }
        }
        else
        {
            if (key.ANISOTROPY != 1)
            {
                key.ANISOTROPY = 1;
                to<void>(Key, Sampler, D3DSAMP_MAXANISOTROPY, Sampler[D3DSAMP_MAXANISOTROPY]);
            }
        }
        break;
    case D3DSAMP_MIPFILTER:
        if (key.ANISOTROPY == 0)
            key.MIPFILTER = Value > D3DTEXF_POINT;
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
        case 3: desc.MaxAnisotropy = 2;     break;
        case 2: desc.MaxAnisotropy = 4;     break;
        case 1: desc.MaxAnisotropy = 8;     break;
        case 0: desc.MaxAnisotropy = 16;    break;
        }
    }
    return desc;
}
//------------------------------------------------------------------------------
