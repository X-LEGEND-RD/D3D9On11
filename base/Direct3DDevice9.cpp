//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include "Direct3DDevice9.h"

//------------------------------------------------------------------------------
namespace base
{
//------------------------------------------------------------------------------
Direct3DDevice9::Direct3DDevice9(UINT Adapter, D3DDEVTYPE DeviceType, HWND hFocusWindow, DWORD BehaviorFlags, D3DPRESENT_PARAMETERS* pPresentationParameters, D3DDISPLAYMODEEX* pFullscreenDisplayMode)
{
    adapter = Adapter;
    deviceType = DeviceType;
    focusWindow = hFocusWindow;
    behaviorFlag = BehaviorFlags;
    presentationParameters = (*pPresentationParameters);
    if (pFullscreenDisplayMode)
        fullscreenDisplayMode = (*pFullscreenDisplayMode);

    static const struct { unsigned char type; char value; } defaultRenderStates[] =
    {
        { D3DRS_ZENABLE,                    D3DZB_TRUE },
        { D3DRS_FILLMODE,                   D3DFILL_SOLID },
        { D3DRS_ZWRITEENABLE,               TRUE },
        { D3DRS_SRCBLEND,                   D3DBLEND_ONE },
        { D3DRS_DESTBLEND,                  D3DBLEND_ZERO },
        { D3DRS_CULLMODE,                   D3DCULL_CCW },
        { D3DRS_ZFUNC,                      D3DCMP_ALWAYS },
        { D3DRS_ALPHABLENDENABLE,           FALSE },
        { D3DRS_STENCILENABLE,              FALSE },
        { D3DRS_STENCILFAIL,                D3DSTENCILOP_KEEP },
        { D3DRS_STENCILZFAIL,               D3DSTENCILOP_KEEP },
        { D3DRS_STENCILPASS,                D3DSTENCILOP_KEEP },
        { D3DRS_STENCILFUNC,                D3DCMP_ALWAYS },
        { D3DRS_STENCILREF,                 0 },
        { D3DRS_STENCILMASK,                -1 },
        { D3DRS_STENCILWRITEMASK,           -1 },
        { D3DRS_CLIPPING,                   TRUE },
        { D3DRS_COLORWRITEENABLE,           0xF },
        { D3DRS_BLENDOP,                    D3DBLENDOP_ADD },
        { D3DRS_SCISSORTESTENABLE,          FALSE },
        { D3DRS_SLOPESCALEDEPTHBIAS,        0 },
        { D3DRS_COLORWRITEENABLE1,          0xF },
        { D3DRS_COLORWRITEENABLE2,          0xF },
        { D3DRS_COLORWRITEENABLE3,          0xF },
        { D3DRS_BLENDFACTOR,                -1 },
        { D3DRS_SEPARATEALPHABLENDENABLE,   FALSE },
        { D3DRS_SRCBLENDALPHA,              D3DBLEND_ONE },
        { D3DRS_DESTBLENDALPHA,             D3DBLEND_ZERO },
        { D3DRS_BLENDOPALPHA,               D3DBLENDOP_ADD },
    };
    for (auto renderState : defaultRenderStates)
    {
        SetRenderState(D3DRENDERSTATETYPE(renderState.type), renderState.value);
    }

    static const struct { unsigned char type; char value; } defaultSamplerStates[] =
    {
        { D3DSAMP_ADDRESSU,     D3DTADDRESS_WRAP },
        { D3DSAMP_ADDRESSV,     D3DTADDRESS_WRAP },
        { D3DSAMP_ADDRESSW,     D3DTADDRESS_WRAP },
        { D3DSAMP_MAGFILTER,    D3DTEXF_POINT },
        { D3DSAMP_MINFILTER,    D3DTEXF_POINT },
        { D3DSAMP_MIPFILTER,    D3DTEXF_NONE },
    };
    for (UINT i = 0; i < 16; ++i)
    {
        for (auto samplerState : defaultSamplerStates)
        {
            SetSamplerState(i, D3DSAMPLERSTATETYPE(samplerState.type), samplerState.value);
        }
    }
}
//------------------------------------------------------------------------------
Direct3DDevice9::~Direct3DDevice9()
{
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DDevice9On11) ||
        riid == __uuidof(IDirect3DDevice9Ex) ||
        riid == __uuidof(IDirect3DDevice9) ||
        riid == __uuidof(IUnknown))
    {
        this->AddRef();
        (*ppvObj) = this;
        return S_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::TestCooperativeLevel()
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
UINT Direct3DDevice9::GetAvailableTextureMem()
{
    return 0;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::EvictManagedResources()
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetDirect3D(IDirect3D9** ppD3D9)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetDeviceCaps(D3DCAPS9* pCaps)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetDisplayMode(UINT iSwapChain, D3DDISPLAYMODE* pMode)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetCreationParameters(D3DDEVICE_CREATION_PARAMETERS* pParameters)
{
    pParameters->AdapterOrdinal = adapter;
    pParameters->DeviceType = deviceType;
    pParameters->hFocusWindow = focusWindow;
    pParameters->BehaviorFlags = behaviorFlag;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetCursorProperties(UINT XHotSpot, UINT YHotSpot, IDirect3DSurface9* pCursorBitmap)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
void Direct3DDevice9::SetCursorPosition(int X, int Y, DWORD Flags)
{
}
//------------------------------------------------------------------------------
BOOL Direct3DDevice9::ShowCursor(BOOL bShow)
{
    return FALSE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateAdditionalSwapChain(D3DPRESENT_PARAMETERS* pPresentationParameters, IDirect3DSwapChain9** pSwapChain)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetSwapChain(UINT iSwapChain, IDirect3DSwapChain9** pSwapChain)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
UINT Direct3DDevice9::GetNumberOfSwapChains()
{
    return 1;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::Reset(D3DPRESENT_PARAMETERS* pPresentationParameters)
{
    return ResetEx(pPresentationParameters, nullptr);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::Present(CONST RECT* pSourceRect, CONST RECT* pDestRect, HWND hDestWindowOverride, CONST RGNDATA* pDirtyRegion)
{
    return PresentEx(pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion, 0);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetBackBuffer(UINT iSwapChain, UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface9** ppBackBuffer)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetRasterStatus(UINT iSwapChain, D3DRASTER_STATUS* pRasterStatus)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetDialogBoxMode(BOOL bEnableDialogs)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
void Direct3DDevice9::SetGammaRamp(UINT iSwapChain, DWORD Flags, CONST D3DGAMMARAMP* pRamp)
{
}
//------------------------------------------------------------------------------
void Direct3DDevice9::GetGammaRamp(UINT iSwapChain, D3DGAMMARAMP* pRamp)
{
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DTexture9** ppTexture, HANDLE* pSharedHandle)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateVolumeTexture(UINT Width, UINT Height, UINT Depth, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DVolumeTexture9** ppVolumeTexture, HANDLE* pSharedHandle)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateCubeTexture(UINT EdgeLength, UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DCubeTexture9** ppCubeTexture, HANDLE* pSharedHandle)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF, D3DPOOL Pool, IDirect3DVertexBuffer9** ppVertexBuffer, HANDLE* pSharedHandle)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool, IDirect3DIndexBuffer9** ppIndexBuffer, HANDLE* pSharedHandle)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateRenderTarget(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, BOOL Lockable, IDirect3DSurface9** ppSurface, HANDLE*
pSharedHandle)
{
    return CreateRenderTargetEx(Width, Height, Format, MultiSample, MultisampleQuality, Lockable, ppSurface, pSharedHandle, 0);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateDepthStencilSurface(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, BOOL Discard, IDirect3DSurface9** ppSurface, HANDLE*
pSharedHandle)
{
    return CreateDepthStencilSurfaceEx(Width, Height, Format, MultiSample, MultisampleQuality, Discard, ppSurface, pSharedHandle, 0);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::UpdateSurface(IDirect3DSurface9* pSourceSurface, CONST RECT* pSourceRect, IDirect3DSurface9* pDestinationSurface, CONST POINT* pDestPoint)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::UpdateTexture(IDirect3DBaseTexture9* pSourceTexture, IDirect3DBaseTexture9* pDestinationTexture)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetRenderTargetData(IDirect3DSurface9* pRenderTarget, IDirect3DSurface9* pDestSurface)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetFrontBufferData(UINT iSwapChain, IDirect3DSurface9* pDestSurface)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::StretchRect(IDirect3DSurface9* pSourceSurface, CONST RECT* pSourceRect, IDirect3DSurface9* pDestSurface, CONST RECT* pDestRect, D3DTEXTUREFILTERTYPE Filter)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::ColorFill(IDirect3DSurface9* pSurface, CONST RECT* pRect, D3DCOLOR color)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateOffscreenPlainSurface(UINT Width, UINT Height, D3DFORMAT Format, D3DPOOL Pool, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle)
{
    return CreateOffscreenPlainSurfaceEx(Width, Height, Format, Pool, ppSurface, pSharedHandle, 0);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetRenderTarget(DWORD RenderTargetIndex, IDirect3DSurface9* pRenderTarget)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetRenderTarget(DWORD RenderTargetIndex, IDirect3DSurface9** ppRenderTarget)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetDepthStencilSurface(IDirect3DSurface9* pNewZStencil)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetDepthStencilSurface(IDirect3DSurface9** ppZStencilSurface)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::BeginScene()
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::EndScene()
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::Clear(DWORD Count, CONST D3DRECT* pRects, DWORD Flags, D3DCOLOR Color, float Z, DWORD Stencil)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetTransform(D3DTRANSFORMSTATETYPE State, CONST D3DMATRIX* pMatrix)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetTransform(D3DTRANSFORMSTATETYPE State, D3DMATRIX* pMatrix)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::MultiplyTransform(D3DTRANSFORMSTATETYPE, CONST D3DMATRIX*)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetViewport(CONST D3DVIEWPORT9* pViewport)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetViewport(D3DVIEWPORT9* pViewport)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetMaterial(CONST D3DMATERIAL9* pMaterial)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetMaterial(D3DMATERIAL9* pMaterial)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetLight(DWORD Index, CONST D3DLIGHT9*)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetLight(DWORD Index, D3DLIGHT9*)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::LightEnable(DWORD Index, BOOL Enable)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetLightEnable(DWORD Index, BOOL* pEnable)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetClipPlane(DWORD Index, CONST float* pPlane)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetClipPlane(DWORD Index, float* pPlane)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetRenderState(D3DRENDERSTATETYPE State, DWORD Value)
{
    State = D3DRENDERSTATETYPE(State & 255);
    renderStates[State] = Value;
    switch (State)
    {
    case 0:
        if (Value == MAKEFOURCC('D','S','R','O'))
        {
            renderTargetDirty = TRUE;
            depthStencilReadOnly = TRUE;
            break;
        }
        else if (Value == MAKEFOURCC('D','S','R','W'))
        {
            renderTargetDirty = TRUE;
            depthStencilReadOnly = FALSE;
        }
        else if (Value == MAKEFOURCC('C','L','R','0'))
        {
            viewportDirty = FALSE;
            scissorDirty = FALSE;
        }
        break;
    case D3DRS_SRCBLEND:
    case D3DRS_DESTBLEND:
    case D3DRS_ALPHABLENDENABLE:
    case D3DRS_COLORWRITEENABLE:
    case D3DRS_BLENDOP:
    case D3DRS_SEPARATEALPHABLENDENABLE:
    case D3DRS_SRCBLENDALPHA:
    case D3DRS_DESTBLENDALPHA:
        to<void>(&blendStateKey, renderStates, State, Value);
        blendStateDirty = TRUE;
        break;
    case D3DRS_ZENABLE:
    case D3DRS_ZWRITEENABLE:
    case D3DRS_ZFUNC:
    case D3DRS_STENCILENABLE:
    case D3DRS_STENCILPASS:
    case D3DRS_STENCILFUNC:
    case D3DRS_STENCILREF:
    case D3DRS_STENCILWRITEMASK:
        to<void>(&depthStencilStateKey, renderStates, State, Value);
        depthStencilStateDirty = TRUE;
        break;
    case D3DRS_FILLMODE:
    case D3DRS_CULLMODE:
        to<void>(&rasterizerStateKey, renderStates, State, Value);
        rasterizerStateDirty = TRUE;
        break;
    case D3DRS_SCISSORTESTENABLE:
        to<void>(&rasterizerStateKey, renderStates, State, Value);
        rasterizerStateDirty = TRUE;
        scissorTest = (Value != FALSE);
        scissorDirty = TRUE;
        break;
    case D3DRS_SLOPESCALEDEPTHBIAS:
        to<void>(&rasterizerStateKey, renderStates, State, Value);
        rasterizerStateDirty = TRUE;
        if (Value)
        {
            slopeScaledDepthBiasDirty |= (Value != slopeScaledDepthBias);
            slopeScaledDepthBias = Value;
        }
        break;
    default:
        break;
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetRenderState(D3DRENDERSTATETYPE State, DWORD* pValue)
{
    State = D3DRENDERSTATETYPE(State & 255);
    (*pValue) = renderStates[State];
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateStateBlock(D3DSTATEBLOCKTYPE Type, IDirect3DStateBlock9** ppSB)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::BeginStateBlock()
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::EndStateBlock(IDirect3DStateBlock9** ppSB)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetClipStatus(CONST D3DCLIPSTATUS9* pClipStatus)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetClipStatus(D3DCLIPSTATUS9* pClipStatus)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetTexture(DWORD Stage, IDirect3DBaseTexture9** ppTexture)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetTexture(DWORD Stage, IDirect3DBaseTexture9* pTexture)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD* pValue)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type, DWORD Value)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD* pValue)
{
    Sampler = DWORD(Sampler & 0xF);
    Type = D3DSAMPLERSTATETYPE(Type & 0xF);
    (*pValue) = samplers[Sampler][Type];
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type, DWORD Value)
{
    Sampler = DWORD(Sampler & 0xF);
    Type = D3DSAMPLERSTATETYPE(Type & 0xF);
    samplers[Sampler][Type] = Value;
    to<void>(&samplerKeys[Sampler], samplers[Sampler], Type, Value);
    samplerDirty |= (1 << Sampler);
    samplerSet |= (1 << Sampler);
    samplerMipmapLODBiasDirty |= ((Type == D3DSAMP_MIPMAPLODBIAS ? 1 : 0) << Sampler);
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::ValidateDevice(DWORD* pNumPasses)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetPaletteEntries(UINT PaletteNumber, CONST PALETTEENTRY* pEntries)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetPaletteEntries(UINT PaletteNumber, PALETTEENTRY* pEntries)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetCurrentTexturePalette(UINT PaletteNumber)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetCurrentTexturePalette(UINT* PaletteNumber)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetScissorRect(CONST RECT* pRect)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetScissorRect(RECT* pRect)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetSoftwareVertexProcessing(BOOL bSoftware)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
BOOL Direct3DDevice9::GetSoftwareVertexProcessing()
{
    return FALSE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetNPatchMode(float nSegments)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
float Direct3DDevice9::GetNPatchMode()
{
    return 1.0f;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType, INT BaseVertexIndex, UINT MinVertexIndex, UINT NumVertices, UINT startIndex, UINT primCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex, UINT NumVertices, UINT PrimitiveCount, CONST void* pIndexData, D3DFORMAT IndexDataFormat, CONST void* pVertexStreamZeroData, UINT VertexStreamZeroStride)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::ProcessVertices(UINT SrcStartIndex, UINT DestIndex, UINT VertexCount, IDirect3DVertexBuffer9* pDestBuffer, IDirect3DVertexDeclaration9* pVertexDecl, DWORD Flags)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateVertexDeclaration(CONST D3DVERTEXELEMENT9* pVertexElements, IDirect3DVertexDeclaration9** ppDecl)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetVertexDeclaration(IDirect3DVertexDeclaration9* pDecl)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetVertexDeclaration(IDirect3DVertexDeclaration9** ppDecl)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetFVF(DWORD FVF)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetFVF(DWORD* pFVF)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateVertexShader(CONST DWORD* pFunction, IDirect3DVertexShader9** ppShader)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetVertexShader(IDirect3DVertexShader9* pShader)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetVertexShader(IDirect3DVertexShader9** ppShader)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetVertexShaderConstantF(UINT StartRegister, CONST float* pConstantData, UINT Vector4fCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetVertexShaderConstantF(UINT StartRegister, float* pConstantData, UINT Vector4fCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetVertexShaderConstantI(UINT StartRegister, CONST int* pConstantData, UINT Vector4iCount)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetVertexShaderConstantI(UINT StartRegister, int* pConstantData, UINT Vector4iCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetVertexShaderConstantB(UINT StartRegister, CONST BOOL* pConstantData, UINT BoolCount)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetVertexShaderConstantB(UINT StartRegister, BOOL* pConstantData, UINT BoolCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetStreamSource(UINT StreamNumber, IDirect3DVertexBuffer9* pStreamData, UINT OffsetInBytes, UINT Stride)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetStreamSource(UINT StreamNumber, IDirect3DVertexBuffer9** ppStreamData, UINT* pOffsetInBytes, UINT* pStride)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetStreamSourceFreq(UINT StreamNumber, UINT Setting)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetStreamSourceFreq(UINT StreamNumber, UINT* pSetting)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetIndices(IDirect3DIndexBuffer9* pIndexData)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetIndices(IDirect3DIndexBuffer9** ppIndexData)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreatePixelShader(CONST DWORD* pFunction, IDirect3DPixelShader9** ppShader)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetPixelShader(IDirect3DPixelShader9* pShader)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetPixelShader(IDirect3DPixelShader9** ppShader)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetPixelShaderConstantF(UINT StartRegister, CONST float* pConstantData, UINT Vector4fCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetPixelShaderConstantF(UINT StartRegister, float* pConstantData, UINT Vector4fCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetPixelShaderConstantI(UINT StartRegister, CONST int* pConstantData, UINT Vector4iCount)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetPixelShaderConstantI(UINT StartRegister, int* pConstantData, UINT Vector4iCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetPixelShaderConstantB(UINT StartRegister, CONST BOOL* pConstantData, UINT BoolCount)
{
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetPixelShaderConstantB(UINT StartRegister, BOOL* pConstantData, UINT BoolCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::DrawRectPatch(UINT Handle, CONST float* pNumSegs, CONST D3DRECTPATCH_INFO* pRectPatchInfo)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::DrawTriPatch(UINT Handle, CONST float* pNumSegs, CONST D3DTRIPATCH_INFO* pTriPatchInfo)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::DeletePatch(UINT Handle)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateQuery(D3DQUERYTYPE Type, IDirect3DQuery9** ppQuery)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetConvolutionMonoKernel(UINT width, UINT height, float* rows, float* columns)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::ComposeRects(IDirect3DSurface9* pSrc, IDirect3DSurface9* pDst, IDirect3DVertexBuffer9* pSrcRectDescs, UINT NumRects, IDirect3DVertexBuffer9* pDstRectDescs, D3DCOMPOSERECTSOP Operation, int Xoffset, int Yoffset)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::PresentEx(CONST RECT* pSourceRect, CONST RECT* pDestRect, HWND hDestWindowOverride, CONST RGNDATA* pDirtyRegion, DWORD dwFlags)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetGPUThreadPriority(INT* pPriority)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetGPUThreadPriority(INT Priority)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::WaitForVBlank(UINT iSwapChain)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CheckResourceResidency(IDirect3DResource9** pResourceArray, UINT32 NumResources)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::SetMaximumFrameLatency(UINT MaxLatency)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetMaximumFrameLatency(UINT* pMaxLatency)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CheckDeviceState(HWND hDestinationWindow)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateRenderTargetEx(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, BOOL Lockable, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle, DWORD Usage)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateOffscreenPlainSurfaceEx(UINT Width, UINT Height, D3DFORMAT Format, D3DPOOL Pool, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle, DWORD Usage)
{
    return CreateRenderTargetEx(Width, Height, Format, D3DMULTISAMPLE_NONMASKABLE, 0, TRUE, ppSurface, pSharedHandle, Usage);
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::CreateDepthStencilSurfaceEx(UINT Width, UINT Height, D3DFORMAT Format, D3DMULTISAMPLE_TYPE MultiSample, DWORD MultisampleQuality, BOOL Discard, IDirect3DSurface9** ppSurface, HANDLE* pSharedHandle, DWORD Usage)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::ResetEx(D3DPRESENT_PARAMETERS* pPresentationParameters, D3DDISPLAYMODEEX* pFullscreenDisplayMode)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DDevice9::GetDisplayModeEx(UINT iSwapChain, D3DDISPLAYMODEEX* pMode, D3DDISPLAYROTATION* pRotation)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
}   // namespace base
//------------------------------------------------------------------------------
