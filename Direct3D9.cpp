//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include "Direct3D9.h"
#include "Direct3DDevice9.h"

//------------------------------------------------------------------------------
Direct3D9::Direct3D9()
{
    d3d11 = LoadLibraryA("D3D11.DLL");
    if (d3d11 == nullptr)
        return;

    PFN_D3D11_CREATE_DEVICE D3D11CreateDevice;
    (void*&)D3D11CreateDevice = GetProcAddress(d3d11, "D3D11CreateDevice");
    if (D3D11CreateDevice == nullptr)
        return;

#if defined(_DEBUG)
    UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT | D3D11_CREATE_DEVICE_DEBUG;
#else
    UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
#endif
    D3D_FEATURE_LEVEL featureLevels[] =
    {
        D3D_FEATURE_LEVEL_12_1,
        D3D_FEATURE_LEVEL_12_0,
        D3D_FEATURE_LEVEL_11_1,
        D3D_FEATURE_LEVEL_11_0,
        D3D_FEATURE_LEVEL_10_1,
        D3D_FEATURE_LEVEL_10_0,
    };
    D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, featureLevels, ARRAYSIZE(featureLevels), D3D11_SDK_VERSION, &d3d11Device.ref(), nullptr, nullptr);
    if (d3d11Device == nullptr)
        return;
    if (d3d11Device->QueryInterface(IID_PPV_ARGS(&dxgiDevice.ref())) != S_OK)
        return;
    if (dxgiDevice->GetParent(IID_PPV_ARGS(&dxgiAdapter.ref())) != S_OK)
        return;
    if (dxgiAdapter->GetParent(IID_PPV_ARGS(&dxgiFactory.ref())) != S_OK)
        return;
    if (dxgiAdapter->EnumOutputs(0, &dxgiOutput.ref()) != S_OK)
        return;
}
//------------------------------------------------------------------------------
Direct3D9::~Direct3D9()
{
    dxgiOutput = nullptr;
    dxgiFactory = nullptr;
    dxgiDevice = nullptr;
    dxgiAdapter = nullptr;

    if (d3d11Device)
    {
#if defined(_DEBUG)
        ComPtr<ID3D11Debug> debug;
        d3d11Device->QueryInterface(IID_PPV_ARGS(&debug.ref()));
        if (debug)
        {
            debug->ReportLiveDeviceObjects(D3D11_RLDO_DETAIL);
            debug = nullptr;
        }
#endif
        d3d11Device = nullptr;
    }

    if (d3d11)
    {
        FreeLibrary(d3d11);
        d3d11 = nullptr;
    }
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3D9Ex) ||
        riid == __uuidof(IDirect3D9) ||
        riid == __uuidof(IUnknown))
    {
        this->AddRef();
        (*ppvObj) = this;
        return S_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::RegisterSoftwareDevice(void* pInitializeFunction)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
UINT Direct3D9::GetAdapterCount()
{
    return 1;
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::GetAdapterIdentifier(UINT Adapter, DWORD Flags, D3DADAPTER_IDENTIFIER9* pIdentifier)
{
    memset(pIdentifier, 0, sizeof(D3DADAPTER_IDENTIFIER9));
    strcpy(pIdentifier->Driver, "D3D9On11");

    DXGI_OUTPUT_DESC outputDesc = {};
    dxgiOutput->GetDesc(&outputDesc);
    for (size_t i = 0; i < 32; ++i)
    {
        char c = (char)outputDesc.DeviceName[i];
        pIdentifier->DeviceName[i] = c;
        if (c == 0)
            break;
    }

    dxgiAdapter->CheckInterfaceSupport(__uuidof(IDXGIDevice), &pIdentifier->DriverVersion);

    DXGI_ADAPTER_DESC adapterDesc = {};
    dxgiAdapter->GetDesc(&adapterDesc);
    for (size_t i = 0; i < 128; ++i)
    {
        char c = (char)adapterDesc.Description[i];
        pIdentifier->Description[i] = c;
        if (c == 0)
            break;
    }
    pIdentifier->VendorId = adapterDesc.VendorId;
    pIdentifier->DeviceId = adapterDesc.DeviceId;
    pIdentifier->SubSysId = adapterDesc.SubSysId;
    pIdentifier->Revision = adapterDesc.Revision;

    return D3D_OK;
}
//------------------------------------------------------------------------------
UINT Direct3D9::GetAdapterModeCount(UINT Adapter, D3DFORMAT Format)
{
    D3DDISPLAYMODEFILTER displayModeFilter =
    {
        .Size = sizeof(D3DDISPLAYMODEFILTER),
        .Format = Format,
        .ScanLineOrdering = D3DSCANLINEORDERING_PROGRESSIVE,
    };
    return GetAdapterModeCountEx(Adapter, &displayModeFilter);
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::EnumAdapterModes(UINT Adapter, D3DFORMAT Format, UINT Mode, D3DDISPLAYMODE* pMode)
{
    D3DDISPLAYMODEFILTER displayModeFilter =
    {
        .Size = sizeof(D3DDISPLAYMODEFILTER),
        .Format = Format,
        .ScanLineOrdering = D3DSCANLINEORDERING_PROGRESSIVE,
    };
    D3DDISPLAYMODEEX displayMode = {};
    if (EnumAdapterModesEx(Adapter, &displayModeFilter, Mode, &displayMode) == D3D_OK)
    {
        pMode->Width = displayMode.Width;
        pMode->Height = displayMode.Height;
        pMode->RefreshRate = displayMode.RefreshRate;
        pMode->Format = Format;
        return D3D_OK;
    }
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::GetAdapterDisplayMode(UINT Adapter, D3DDISPLAYMODE* pMode)
{
    return EnumAdapterModes(Adapter, D3DFMT_X8R8G8B8, 0, pMode);
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::CheckDeviceType(UINT Adapter, D3DDEVTYPE DevType, D3DFORMAT AdapterFormat, D3DFORMAT BackBufferFormat, BOOL bWindowed)
{
    return BackBufferFormat == D3DFMT_X8R8G8B8 ? D3D_OK : D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::CheckDeviceFormat(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat, DWORD Usage, D3DRESOURCETYPE RType, D3DFORMAT CheckFormat)
{
    switch (CheckFormat)
    {
    case D3DFMT_R5G6B5:
    case D3DFMT_A1R5G5B5:
    case D3DFMT_A4R4G4B4:
    case D3DFMT_A8B8G8R8:
    case D3DFMT_A8R8G8B8:
    case D3DFMT_X8R8G8B8:
        return D3D_OK;
    case D3DFMT_D24S8:
        return D3D_OK;
    case D3DFMT_R16F:
    case D3DFMT_G16R16F:
    case D3DFMT_A16B16G16R16F:
    case D3DFMT_R32F:
    case D3DFMT_G32R32F:
    case D3DFMT_A32B32G32R32F:
        return D3D_OK;
    case D3DFMT_DXT1:
    case D3DFMT_DXT3:
    case D3DFMT_DXT5:
        return D3D_OK;
    case D3DFMT_INTZ:
    case D3DFMT_NULL:
        return D3D_OK;
    default:
        return D3DERR_NOTAVAILABLE;
    }
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::CheckDeviceMultiSampleType(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT SurfaceFormat, BOOL Windowed, D3DMULTISAMPLE_TYPE MultiSampleType, DWORD* pQualityLevels)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::CheckDepthStencilMatch(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT AdapterFormat, D3DFORMAT RenderTargetFormat, D3DFORMAT DepthStencilFormat)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::CheckDeviceFormatConversion(UINT Adapter, D3DDEVTYPE DeviceType, D3DFORMAT SourceFormat, D3DFORMAT TargetFormat)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::GetDeviceCaps(UINT Adapter, D3DDEVTYPE DeviceType, D3DCAPS9* pCaps)
{
    memset(pCaps, 0, sizeof(D3DCAPS9));

    /* Device Info */
    pCaps->DeviceType = D3DDEVTYPE_HAL;
    pCaps->AdapterOrdinal = Adapter;

    /* Caps from DX7 Draw */
    pCaps->Caps;
    pCaps->Caps2 |= D3DCAPS2_FULLSCREENGAMMA;
    pCaps->Caps2 |= D3DCAPS2_DYNAMICTEXTURES;
    pCaps->Caps3 |= D3DCAPS3_COPY_TO_VIDMEM;
    pCaps->Caps3 |= D3DCAPS3_COPY_TO_SYSTEMMEM;
    pCaps->PresentationIntervals |= D3DPRESENT_INTERVAL_ONE;
    pCaps->PresentationIntervals |= D3DPRESENT_INTERVAL_IMMEDIATE;

    /* Cursor Caps */
    pCaps->CursorCaps;

    /* 3D Device Caps */
    pCaps->DevCaps |= D3DDEVCAPS_TEXTURESYSTEMMEMORY;
    pCaps->DevCaps |= D3DDEVCAPS_TEXTUREVIDEOMEMORY;
    pCaps->DevCaps |= D3DDEVCAPS_HWTRANSFORMANDLIGHT;
    pCaps->DevCaps |= D3DDEVCAPS_HWRASTERIZATION;
    pCaps->DevCaps |= D3DDEVCAPS_PUREDEVICE;

    pCaps->PrimitiveMiscCaps |= D3DPMISCCAPS_MASKZ;
    pCaps->PrimitiveMiscCaps |= D3DPMISCCAPS_CULLNONE;
    pCaps->PrimitiveMiscCaps |= D3DPMISCCAPS_CULLCW;
    pCaps->PrimitiveMiscCaps |= D3DPMISCCAPS_CULLCCW;
    pCaps->PrimitiveMiscCaps |= D3DPMISCCAPS_COLORWRITEENABLE;
    pCaps->PrimitiveMiscCaps |= D3DPMISCCAPS_CLIPPLANESCALEDPOINTS;
    pCaps->PrimitiveMiscCaps |= D3DPMISCCAPS_CLIPTLVERTS;
    pCaps->PrimitiveMiscCaps |= D3DPMISCCAPS_BLENDOP;
    pCaps->PrimitiveMiscCaps |= D3DPMISCCAPS_INDEPENDENTWRITEMASKS;
    pCaps->PrimitiveMiscCaps |= D3DPMISCCAPS_SEPARATEALPHABLEND;
    pCaps->PrimitiveMiscCaps |= D3DPMISCCAPS_MRTINDEPENDENTBITDEPTHS;
    pCaps->PrimitiveMiscCaps |= D3DPMISCCAPS_MRTPOSTPIXELSHADERBLENDING;
    pCaps->RasterCaps |= D3DPRASTERCAPS_FOGVERTEX;
    pCaps->RasterCaps |= D3DPRASTERCAPS_MIPMAPLODBIAS;
    pCaps->RasterCaps |= D3DPRASTERCAPS_ANISOTROPY;
    pCaps->RasterCaps |= D3DPRASTERCAPS_COLORPERSPECTIVE;
    pCaps->RasterCaps |= D3DPRASTERCAPS_SCISSORTEST;
    pCaps->RasterCaps |= D3DPRASTERCAPS_SLOPESCALEDEPTHBIAS;
    pCaps->RasterCaps |= D3DPRASTERCAPS_DEPTHBIAS;
    pCaps->ZCmpCaps |= D3DPCMPCAPS_NEVER;
    pCaps->ZCmpCaps |= D3DPCMPCAPS_LESS;
    pCaps->ZCmpCaps |= D3DPCMPCAPS_EQUAL;
    pCaps->ZCmpCaps |= D3DPCMPCAPS_LESSEQUAL;
    pCaps->ZCmpCaps |= D3DPCMPCAPS_GREATER;
    pCaps->ZCmpCaps |= D3DPCMPCAPS_NOTEQUAL;
    pCaps->ZCmpCaps |= D3DPCMPCAPS_GREATEREQUAL;
    pCaps->ZCmpCaps |= D3DPCMPCAPS_ALWAYS;
    pCaps->SrcBlendCaps |= D3DPBLENDCAPS_ZERO;
    pCaps->SrcBlendCaps |= D3DPBLENDCAPS_ONE;
    pCaps->SrcBlendCaps |= D3DPBLENDCAPS_SRCCOLOR;
    pCaps->SrcBlendCaps |= D3DPBLENDCAPS_INVSRCCOLOR;
    pCaps->SrcBlendCaps |= D3DPBLENDCAPS_SRCALPHA;
    pCaps->SrcBlendCaps |= D3DPBLENDCAPS_INVSRCALPHA;
    pCaps->SrcBlendCaps |= D3DPBLENDCAPS_DESTALPHA;
    pCaps->SrcBlendCaps |= D3DPBLENDCAPS_INVDESTALPHA;
    pCaps->SrcBlendCaps |= D3DPBLENDCAPS_DESTCOLOR;
    pCaps->SrcBlendCaps |= D3DPBLENDCAPS_INVDESTCOLOR;
    pCaps->SrcBlendCaps |= D3DPBLENDCAPS_SRCALPHASAT;
    pCaps->SrcBlendCaps |= D3DPBLENDCAPS_BOTHSRCALPHA;
    pCaps->SrcBlendCaps |= D3DPBLENDCAPS_BOTHINVSRCALPHA;
    pCaps->SrcBlendCaps |= D3DPBLENDCAPS_BLENDFACTOR;
    pCaps->DestBlendCaps |= D3DPBLENDCAPS_ZERO;
    pCaps->DestBlendCaps |= D3DPBLENDCAPS_ONE;
    pCaps->DestBlendCaps |= D3DPBLENDCAPS_SRCCOLOR;
    pCaps->DestBlendCaps |= D3DPBLENDCAPS_INVSRCCOLOR;
    pCaps->DestBlendCaps |= D3DPBLENDCAPS_SRCALPHA;
    pCaps->DestBlendCaps |= D3DPBLENDCAPS_INVSRCALPHA;
    pCaps->DestBlendCaps |= D3DPBLENDCAPS_DESTALPHA;
    pCaps->DestBlendCaps |= D3DPBLENDCAPS_INVDESTALPHA;
    pCaps->DestBlendCaps |= D3DPBLENDCAPS_DESTCOLOR;
    pCaps->DestBlendCaps |= D3DPBLENDCAPS_INVDESTCOLOR;
    pCaps->DestBlendCaps |= D3DPBLENDCAPS_BLENDFACTOR;
    pCaps->AlphaCmpCaps;
    pCaps->ShadeCaps |= D3DPSHADECAPS_COLORGOURAUDRGB;
    pCaps->ShadeCaps |= D3DPSHADECAPS_SPECULARGOURAUDRGB;
    pCaps->ShadeCaps |= D3DPSHADECAPS_ALPHAGOURAUDBLEND;
    pCaps->ShadeCaps |= D3DPSHADECAPS_FOGGOURAUD;
    pCaps->TextureCaps |= D3DPTEXTURECAPS_PERSPECTIVE;
    pCaps->TextureCaps |= D3DPTEXTURECAPS_ALPHA;
    pCaps->TextureCaps |= D3DPTEXTURECAPS_TEXREPEATNOTSCALEDBYSIZE;
    pCaps->TextureCaps |= D3DPTEXTURECAPS_NONPOW2CONDITIONAL;
    pCaps->TextureCaps |= D3DPTEXTURECAPS_PROJECTED;
    pCaps->TextureCaps |= D3DPTEXTURECAPS_CUBEMAP;
    pCaps->TextureCaps |= D3DPTEXTURECAPS_VOLUMEMAP;
    pCaps->TextureCaps |= D3DPTEXTURECAPS_MIPMAP;
    pCaps->TextureCaps |= D3DPTEXTURECAPS_MIPVOLUMEMAP;
    pCaps->TextureCaps |= D3DPTEXTURECAPS_MIPCUBEMAP;
    pCaps->TextureFilterCaps |= D3DPTFILTERCAPS_MINFPOINT;
    pCaps->TextureFilterCaps |= D3DPTFILTERCAPS_MINFLINEAR;
    pCaps->TextureFilterCaps |= D3DPTFILTERCAPS_MINFANISOTROPIC;
    pCaps->TextureFilterCaps |= D3DPTFILTERCAPS_MIPFPOINT;
    pCaps->TextureFilterCaps |= D3DPTFILTERCAPS_MIPFLINEAR;
    pCaps->TextureFilterCaps |= D3DPTFILTERCAPS_MAGFPOINT;
    pCaps->TextureFilterCaps |= D3DPTFILTERCAPS_MAGFLINEAR;
    pCaps->CubeTextureFilterCaps |= D3DPTFILTERCAPS_MINFPOINT;
    pCaps->CubeTextureFilterCaps |= D3DPTFILTERCAPS_MINFLINEAR;
    pCaps->CubeTextureFilterCaps |= D3DPTFILTERCAPS_MIPFPOINT;
    pCaps->CubeTextureFilterCaps |= D3DPTFILTERCAPS_MIPFLINEAR;
    pCaps->CubeTextureFilterCaps |= D3DPTFILTERCAPS_MAGFPOINT;
    pCaps->CubeTextureFilterCaps |= D3DPTFILTERCAPS_MAGFLINEAR;
    pCaps->VolumeTextureFilterCaps |= D3DPTFILTERCAPS_MINFPOINT;
    pCaps->VolumeTextureFilterCaps |= D3DPTFILTERCAPS_MINFLINEAR;
    pCaps->VolumeTextureFilterCaps |= D3DPTFILTERCAPS_MIPFPOINT;
    pCaps->VolumeTextureFilterCaps |= D3DPTFILTERCAPS_MIPFLINEAR;
    pCaps->VolumeTextureFilterCaps |= D3DPTFILTERCAPS_MAGFPOINT;
    pCaps->VolumeTextureFilterCaps |= D3DPTFILTERCAPS_MAGFLINEAR;
    pCaps->TextureAddressCaps |= D3DPTADDRESSCAPS_WRAP;
    pCaps->TextureAddressCaps |= D3DPTADDRESSCAPS_MIRROR;
    pCaps->TextureAddressCaps |= D3DPTADDRESSCAPS_CLAMP;
    pCaps->TextureAddressCaps |= D3DPTADDRESSCAPS_BORDER;
    pCaps->TextureAddressCaps |= D3DPTADDRESSCAPS_INDEPENDENTUV;
    pCaps->TextureAddressCaps |= D3DPTADDRESSCAPS_MIRRORONCE;
    pCaps->VolumeTextureAddressCaps |= D3DPTADDRESSCAPS_MIRRORONCE;

    pCaps->LineCaps;

    pCaps->MaxTextureWidth = 4096;
    pCaps->MaxTextureHeight = 4096;
    pCaps->MaxVolumeExtent = 256;

    pCaps->MaxTextureRepeat = 8192;
    pCaps->MaxTextureAspectRatio;
    pCaps->MaxAnisotropy = 16;
    pCaps->MaxVertexW = 10000000000.0f;

    pCaps->GuardBandLeft = 8192;
    pCaps->GuardBandTop = 8192;
    pCaps->GuardBandRight = 8192;
    pCaps->GuardBandBottom = 8192;

    pCaps->ExtentsAdjust;
    pCaps->StencilCaps |= D3DSTENCILCAPS_KEEP;
    pCaps->StencilCaps |= D3DSTENCILCAPS_ZERO;
    pCaps->StencilCaps |= D3DSTENCILCAPS_REPLACE;
    pCaps->StencilCaps |= D3DSTENCILCAPS_INCRSAT;
    pCaps->StencilCaps |= D3DSTENCILCAPS_DECRSAT;
    pCaps->StencilCaps |= D3DSTENCILCAPS_INVERT;
    pCaps->StencilCaps |= D3DSTENCILCAPS_INCR;
    pCaps->StencilCaps |= D3DSTENCILCAPS_DECR;
    pCaps->StencilCaps |= D3DSTENCILCAPS_TWOSIDED;

    pCaps->FVFCaps |= D3DFVFCAPS_PSIZE;
    pCaps->TextureOpCaps |= D3DTEXOPCAPS_DISABLE;
    pCaps->TextureOpCaps |= D3DTEXOPCAPS_SELECTARG1;
    pCaps->TextureOpCaps |= D3DTEXOPCAPS_SELECTARG2;
    pCaps->TextureOpCaps |= D3DTEXOPCAPS_MODULATE;
    pCaps->MaxTextureBlendStages = 8;
    pCaps->MaxSimultaneousTextures = 8;

    pCaps->VertexProcessingCaps;
    pCaps->MaxActiveLights;
    pCaps->MaxUserClipPlanes = 6;
    pCaps->MaxVertexBlendMatrices = 4;
    pCaps->MaxVertexBlendMatrixIndex;

    pCaps->MaxPointSize;

    pCaps->MaxPrimitiveCount = 1048575;
    pCaps->MaxVertexIndex = 1048575;
    pCaps->MaxStreams = 8;
    pCaps->MaxStreamStride;

    pCaps->VertexShaderVersion = D3DVS_VERSION(4, 0);
    pCaps->MaxVertexShaderConst = 256;

    pCaps->PixelShaderVersion = D3DPS_VERSION(4, 0);
    pCaps->PixelShader1xMaxValue;

    // Here are the DX9 specific ones
    pCaps->DevCaps2 |= D3DDEVCAPS2_STREAMOFFSET;
    pCaps->DevCaps2 |= D3DDEVCAPS2_CAN_STRETCHRECT_FROM_TEXTURES;
    pCaps->DevCaps2 |= D3DDEVCAPS2_VERTEXELEMENTSCANSHARESTREAMOFFSET;

    pCaps->MaxNpatchTessellationLevel;
    pCaps->Reserved5;

    pCaps->MasterAdapterOrdinal;
    pCaps->AdapterOrdinalInGroup;
    pCaps->NumberOfAdaptersInGroup;
    pCaps->DeclTypes |= D3DDTCAPS_UBYTE4;
    pCaps->DeclTypes |= D3DDTCAPS_UBYTE4N;
    pCaps->DeclTypes |= D3DDTCAPS_SHORT2N;
    pCaps->DeclTypes |= D3DDTCAPS_SHORT4N;
    pCaps->DeclTypes |= D3DDTCAPS_FLOAT16_2;
    pCaps->DeclTypes |= D3DDTCAPS_FLOAT16_4;
    pCaps->NumSimultaneousRTs = 4;
    pCaps->StretchRectFilterCaps |= D3DPTFILTERCAPS_MAGFLINEAR;
    pCaps->StretchRectFilterCaps |= D3DPTFILTERCAPS_MAGFPOINT;
    pCaps->StretchRectFilterCaps |= D3DPTFILTERCAPS_MINFLINEAR;
    pCaps->StretchRectFilterCaps |= D3DPTFILTERCAPS_MINFPOINT;
    pCaps->VS20Caps.Caps |= D3DVS20CAPS_PREDICATION;
    pCaps->VS20Caps.DynamicFlowControlDepth = 24;
    pCaps->VS20Caps.NumTemps = 32;
    pCaps->VS20Caps.StaticFlowControlDepth = 4;
    pCaps->PS20Caps.Caps |= D3DPS20CAPS_ARBITRARYSWIZZLE;
    pCaps->PS20Caps.Caps |= D3DPS20CAPS_GRADIENTINSTRUCTIONS;
    pCaps->PS20Caps.Caps |= D3DPS20CAPS_PREDICATION;
    pCaps->PS20Caps.Caps |= D3DPS20CAPS_NODEPENDENTREADLIMIT;
    pCaps->PS20Caps.Caps |= D3DPS20CAPS_NOTEXINSTRUCTIONLIMIT;
    pCaps->PS20Caps.DynamicFlowControlDepth = 24;
    pCaps->PS20Caps.NumTemps = 32;
    pCaps->PS20Caps.StaticFlowControlDepth = 4;
    pCaps->PS20Caps.NumInstructionSlots = 512;
    pCaps->VertexTextureFilterCaps |= D3DPTFILTERCAPS_MINFPOINT;
    pCaps->VertexTextureFilterCaps |= D3DPTFILTERCAPS_MAGFPOINT;
    pCaps->MaxVShaderInstructionsExecuted;
    pCaps->MaxPShaderInstructionsExecuted;
    pCaps->MaxVertexShader30InstructionSlots = 512;
    pCaps->MaxPixelShader30InstructionSlots = 512;

    return D3D_OK;
}
//------------------------------------------------------------------------------
HMONITOR Direct3D9::GetAdapterMonitor(UINT Adapter)
{
    DXGI_OUTPUT_DESC outputDesc = {};
    dxgiOutput->GetDesc(&outputDesc);
    return outputDesc.Monitor;
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::CreateDevice(UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow, DWORD BehaviorFlags, D3DPRESENT_PARAMETERS* pPresentationParameters, IDirect3DDevice9** ppReturnedDeviceInterface)
{
    D3DDISPLAYMODEEX displayMode =
    {
        .Size = sizeof(D3DDISPLAYMODEEX),
        .Width = pPresentationParameters->BackBufferWidth,
        .Height = pPresentationParameters->BackBufferHeight,
        .RefreshRate = pPresentationParameters->FullScreen_RefreshRateInHz,
        .Format = pPresentationParameters->BackBufferFormat,
        .ScanLineOrdering = D3DSCANLINEORDERING_PROGRESSIVE,
    };
    return CreateDeviceEx(Adapter, DeviceType, hFocusWindow, BehaviorFlags, pPresentationParameters, &displayMode, (IDirect3DDevice9Ex**)ppReturnedDeviceInterface);
}
//------------------------------------------------------------------------------
UINT Direct3D9::GetAdapterModeCountEx(UINT Adapter, CONST D3DDISPLAYMODEFILTER* pFilter)
{
    UINT modeCount = 0;
    dxgiOutput->GetDisplayModeList(to<DXGI_FORMAT>(pFilter->Format), 0, &modeCount, nullptr);
    return modeCount;
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::EnumAdapterModesEx(UINT Adapter, CONST D3DDISPLAYMODEFILTER* pFilter, UINT Mode, D3DDISPLAYMODEEX* pMode)
{
    UINT requestModeCount = 0;
    dxgiOutput->GetDisplayModeList(to<DXGI_FORMAT>(pFilter->Format), 0, &requestModeCount, nullptr);
    UINT currentModeCount = requestModeCount;
    DXGI_MODE_DESC* modeDescArray = new DXGI_MODE_DESC[requestModeCount];
    dxgiOutput->GetDisplayModeList(to<DXGI_FORMAT>(pFilter->Format), 0, &currentModeCount, modeDescArray);
    for (UINT i = 0; i < requestModeCount; ++i)
    {
        pMode->Width = modeDescArray[i].Width;
        pMode->Height = modeDescArray[i].Height;
        pMode->RefreshRate = modeDescArray[i].RefreshRate.Numerator;
        pMode->Format = pFilter->Format;
        pMode->ScanLineOrdering = D3DSCANLINEORDERING_PROGRESSIVE;
    }
    delete[] modeDescArray;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::GetAdapterDisplayModeEx(UINT Adapter, D3DDISPLAYMODEEX* pMode, D3DDISPLAYROTATION* pRotation)
{
    (*pRotation) = D3DDISPLAYROTATION_IDENTITY;
    return EnumAdapterModesEx(Adapter, nullptr, 0, pMode);
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::CreateDeviceEx(UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow, DWORD BehaviorFlags, D3DPRESENT_PARAMETERS* pPresentationParameters, D3DDISPLAYMODEEX* pFullscreenDisplayMode, IDirect3DDevice9Ex** ppReturnedDeviceInterface)
{
    ComPtr<Direct3DDevice9> direct3DDevice9 = new Direct3DDevice9(this, Adapter, DeviceType, hFocusWindow, BehaviorFlags, pPresentationParameters, pFullscreenDisplayMode);
    if (direct3DDevice9 == nullptr || direct3DDevice9->d3d11DeviceContext == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    direct3DDevice9->AddRef();
    (*ppReturnedDeviceInterface) = direct3DDevice9;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::GetAdapterLUID(UINT Adapter, LUID* pLUID)
{
    DXGI_ADAPTER_DESC adapterDesc = {};
    dxgiAdapter->GetDesc(&adapterDesc);
    (*pLUID) = adapterDesc.AdapterLuid;
    return S_OK;
}
//------------------------------------------------------------------------------
//  Export
//------------------------------------------------------------------------------
extern "C" __declspec(dllexport)
IDirect3D9* WINAPI Direct3DCreate9(UINT SDKVersion)
{
    ComPtr<Direct3D9> direct3D9 = new Direct3D9;
    if (direct3D9 == nullptr || direct3D9->dxgiFactory == nullptr)
        return nullptr;

    direct3D9->AddRef();
    return direct3D9;
}
//------------------------------------------------------------------------------
extern "C" __declspec(dllexport)
HRESULT WINAPI Direct3DCreate9Ex(UINT SDKVersion, IDirect3D9Ex** pDirect3D9Ex)
{
    ComPtr<Direct3D9> direct3D9 = new Direct3D9;
    if (direct3D9 == nullptr || direct3D9->dxgiFactory == nullptr)
        return S_FALSE;

    direct3D9->AddRef();
    (*pDirect3D9Ex) = direct3D9;
    return S_OK;
}
//------------------------------------------------------------------------------
extern "C" __declspec(dllexport)
HRESULT WINAPI Direct3DCreate9On11(UINT SDKVersion, IDirect3D9Ex** pDirect3D9Ex)
{
    ComPtr<Direct3D9> direct3D9 = new Direct3D9;
    if (direct3D9 == nullptr || direct3D9->dxgiFactory == nullptr)
        return S_FALSE;

    direct3D9->AddRef();
    (*pDirect3D9Ex) = direct3D9;
    return S_OK;
}
//------------------------------------------------------------------------------
