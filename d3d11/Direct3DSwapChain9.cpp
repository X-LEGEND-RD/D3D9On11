//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <stdio.h>
#include <d3d11_1.h>
#include "Direct3D9.h"
#include "Direct3DDevice9.h"
#include "Direct3DSurface9.h"
#include "Direct3DSwapChain9.h"

//------------------------------------------------------------------------------
namespace d3d11
{
//------------------------------------------------------------------------------
Direct3DSwapChain9::Direct3DSwapChain9(Direct3DDevice9* pDevice, D3DPRESENT_PARAMETERS* pPresentationParameters)
{
    device = pDevice;

    presentationParameters = (*pPresentationParameters);

    DXGI_SWAP_CHAIN_DESC swapChainDesc =
    {
        .BufferDesc =
        {
            .Width = presentationParameters.BackBufferWidth,
            .Height = presentationParameters.BackBufferHeight,
            .RefreshRate = { .Denominator = 1 },
            .Format = DXGI_FORMAT_B8G8R8A8_UNORM,
            .ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_PROGRESSIVE,
            .Scaling = DXGI_MODE_SCALING_STRETCHED,
        },
        .SampleDesc = { .Count = 1 },
        .BufferUsage = DXGI_USAGE_SHADER_INPUT | DXGI_USAGE_RENDER_TARGET_OUTPUT,
        .BufferCount = presentationParameters.BackBufferCount,
        .OutputWindow = presentationParameters.hDeviceWindow,
        .Windowed = presentationParameters.Windowed,
        .SwapEffect = to<DXGI_SWAP_EFFECT>(presentationParameters.SwapEffect),
        .Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH,
    };

    device->d3d9->dxgiFactory->CreateSwapChain(device->d3d9->d3d11Device, &swapChainDesc, &dxgiSwapChain.ref());
    device->d3d9->dxgiFactory->MakeWindowAssociation(presentationParameters.hDeviceWindow, DXGI_MWA_NO_ALT_ENTER);
    if (dxgiSwapChain == nullptr)
        return;

    Reset(&presentationParameters);
}
//------------------------------------------------------------------------------
Direct3DSwapChain9::~Direct3DSwapChain9()
{
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DSwapChain9Ex) ||
        riid == __uuidof(IDirect3DSwapChain9) ||
        riid == __uuidof(IUnknown))
    {
        this->AddRef();
        (*ppvObj) = this;
        return S_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::Present(CONST RECT* pSourceRect, CONST RECT* pDestRect, HWND hDestWindowOverride, CONST RGNDATA* pDirtyRegion, DWORD dwFlags)
{
    device->d3d11VertexConstantOffset = 0;
    device->d3d11PixelConstantOffset = 0;

    d3d11ConstantIndex = (d3d11ConstantIndex + 1) % 4;

    HRESULT result = dxgiSwapChain->Present(0, 0);
    if (result == DXGI_ERROR_DEVICE_REMOVED)
    {
        if (device->presentDeviceRemoved == false)
        {
            device->presentDeviceRemoved = true;

            const char* text;
            HRESULT reason = device->d3d11Device->GetDeviceRemovedReason();
            switch (reason)
            {
            case S_OK:
                text = "S_OK";
                break;
            case DXGI_ERROR_DEVICE_HUNG:
                text = "DXGI_ERROR_DEVICE_HUNG";
                break;
            case DXGI_ERROR_DEVICE_REMOVED:
                text = "DXGI_ERROR_DEVICE_REMOVED";
                break;
            case DXGI_ERROR_DEVICE_RESET:
                text = "DXGI_ERROR_DEVICE_RESET";
                break;
            case DXGI_ERROR_DRIVER_INTERNAL_ERROR:
                text = "DXGI_ERROR_DRIVER_INTERNAL_ERROR";
                break;
            case DXGI_ERROR_INVALID_CALL:
                text = "DXGI_ERROR_INVALID_CALL";
                break;
            default:
                text = "Unknown";
                break;
            }

            D3DADAPTER_IDENTIFIER9 identifier = {};
            device->d3d9->GetAdapterIdentifier(0, 0, &identifier);

            char* message = new char[1024];
            snprintf(message, 1024,
                "Reason : %s (%08X)\n"
                "\n"
                "Description : %s\n"
                "Driver Version : %d.%d.%d.%d\n"
                "\n"
                "[Yes] is continue, [No] is quit",
                text,
                reason,
                identifier.Description,
                HIWORD(identifier.DriverVersion.HighPart),
                LOWORD(identifier.DriverVersion.HighPart),
                HIWORD(identifier.DriverVersion.LowPart),
                LOWORD(identifier.DriverVersion.LowPart));
            if (MessageBoxExA(nullptr, message, "D3D9On11", MB_YESNO, 0x0409) == IDNO)
            {
                PostQuitMessage(0);
            }
            delete[] message;
        }
    }
    return result;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetFrontBufferData(IDirect3DSurface9* pDestSurface)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetBackBuffer(UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface9** ppBackBuffer)
{
    backBuffer->AddRef();
    (*ppBackBuffer) = backBuffer;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetRasterStatus(D3DRASTER_STATUS* pRasterStatus)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetDisplayMode(D3DDISPLAYMODE* pMode)
{
    pMode->Width = presentationParameters.BackBufferWidth;
    pMode->Height = presentationParameters.BackBufferHeight;
    pMode->RefreshRate = presentationParameters.FullScreen_RefreshRateInHz;
    pMode->Format = presentationParameters.BackBufferFormat;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetDevice(IDirect3DDevice9** ppDevice)
{
    device->AddRef();
    (*ppDevice) = device;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetPresentParameters(D3DPRESENT_PARAMETERS* pPresentationParameters)
{
    (*pPresentationParameters) = presentationParameters;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetLastPresentCount(UINT* pLastPresentCount)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetPresentStats(D3DPRESENTSTATS* pPresentationStatistics)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetDisplayModeEx(D3DDISPLAYMODEEX* pMode, D3DDISPLAYROTATION* pRotation)
{
    pMode->Size = sizeof(D3DDISPLAYMODEEX);
    pMode->Width = presentationParameters.BackBufferWidth;
    pMode->Height = presentationParameters.BackBufferHeight;
    pMode->RefreshRate = presentationParameters.FullScreen_RefreshRateInHz;
    pMode->Format = presentationParameters.BackBufferFormat;
    pMode->ScanLineOrdering = D3DSCANLINEORDERING_PROGRESSIVE;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::Reset(D3DPRESENT_PARAMETERS* pPresentationParameters)
{
    presentationParameters = (*pPresentationParameters);

    backBuffer = nullptr;
    depthStencil = nullptr;

    UINT bufferCount = presentationParameters.BackBufferCount;
    UINT width = presentationParameters.BackBufferWidth;
    UINT height = presentationParameters.BackBufferHeight;
    DXGI_FORMAT format = DXGI_FORMAT_B8G8R8A8_UNORM;
    UINT flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    if (dxgiSwapChain->ResizeBuffers(bufferCount, width, height, format, flags) != S_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    ComPtr<ID3D11Texture2D> texture;
    dxgiSwapChain->GetBuffer(0, IID_PPV_ARGS(&texture.ref()));
    if (texture == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    backBuffer = new Direct3DSurface9(device, texture);
    backBuffer->swapChain = this;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetVertexConstantBuffer(ID3D11Buffer** pConstantBuffer, UINT* pSize, BOOL Expand)
{
    if (pConstantBuffer == nullptr || pSize == nullptr)
        return D3DERR_INVALIDCALL;

    if (d3d11VertexConstantSize == 0 || Expand)
    {
        d3d11VertexConstantSize = d3d11VertexConstantSize ? d3d11VertexConstantSize * 2 : 256;

        D3D11_BUFFER_DESC desc =
        {
            .ByteWidth = sizeof(__m128) * d3d11VertexConstantSize,
            .Usage = D3D11_USAGE_DYNAMIC,
            .BindFlags = D3D11_BIND_CONSTANT_BUFFER,
            .CPUAccessFlags = D3D11_CPU_ACCESS_WRITE,
        };

        for (UINT i = 0; i < 4; ++i)
        {
            d3d11VertexConstants[i] = nullptr;
            device->d3d11Device->CreateBuffer(&desc, nullptr, &d3d11VertexConstants[i].ref());
        }
    }

    UINT index = d3d11ConstantIndex;
    d3d11VertexConstants[index]->AddRef();
    (*pConstantBuffer) = d3d11VertexConstants[index];
    (*pSize) = d3d11VertexConstantSize;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetPixelConstantBuffer(ID3D11Buffer** pConstantBuffer, UINT* pSize, BOOL Expand)
{
    if (pConstantBuffer == nullptr || pSize == nullptr)
        return D3DERR_INVALIDCALL;

    if (d3d11PixelConstantSize == 0 || Expand)
    {
        d3d11PixelConstantSize = d3d11PixelConstantSize ? d3d11PixelConstantSize * 2 : 256;

        D3D11_BUFFER_DESC desc =
        {
            .ByteWidth = sizeof(__m128) * d3d11PixelConstantSize,
            .Usage = D3D11_USAGE_DYNAMIC,
            .BindFlags = D3D11_BIND_CONSTANT_BUFFER,
            .CPUAccessFlags = D3D11_CPU_ACCESS_WRITE,
        };

        for (UINT i = 0; i < 4; ++i)
        {
            d3d11PixelConstants[i] = nullptr;
            device->d3d11Device->CreateBuffer(&desc, nullptr, &d3d11PixelConstants[i].ref());
        }
    }

    UINT index = d3d11ConstantIndex;
    d3d11PixelConstants[index]->AddRef();
    (*pConstantBuffer) = d3d11PixelConstants[index];
    (*pSize) = d3d11PixelConstantSize;
    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d11
//------------------------------------------------------------------------------
