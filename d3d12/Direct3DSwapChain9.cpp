//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <d3d12.h>
#include <dxgi1_4.h>
#include "Direct3D9.h"
#include "Direct3DDevice9.h"
#include "Direct3DSurface9.h"
#include "Direct3DSwapChain9.h"

//------------------------------------------------------------------------------
namespace d3d12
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

    ComPtr<IDXGISwapChain> swapChain;
    device->d3d9->dxgiFactory->CreateSwapChain(device->d3d12CommandQueue, &swapChainDesc, &swapChain.ref());
    device->d3d9->dxgiFactory->MakeWindowAssociation(presentationParameters.hDeviceWindow, DXGI_MWA_NO_ALT_ENTER);
    if (swapChain == nullptr)
        return;
    swapChain->QueryInterface(IID_PPV_ARGS(&dxgiSwapChain.ref()));
    if (dxgiSwapChain == nullptr)
        return;

    for (UINT i = 0; i < swapChainDesc.BufferCount && i < _ARRAYSIZE(backBuffers); ++i)
    {
        ComPtr<ID3D12Resource> resource;
        dxgiSwapChain->GetBuffer(i, IID_PPV_ARGS(&resource.ref()));
        if (resource == nullptr)
            continue;

        backBuffers[i] = new Direct3DSurface9(pDevice, resource);
        device->d3d12Device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, device->d3d12CommandAllocator, nullptr, IID_PPV_ARGS(&d3d12CommandLists[i].ref()));
        if (d3d12CommandLists[i] == nullptr)
            continue;
        d3d12CommandLists[i]->Close();
    }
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
    device->FlushShaderConstant();
    return dxgiSwapChain->Present(0, 0);
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetFrontBufferData(IDirect3DSurface9* pDestSurface)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSwapChain9::GetBackBuffer(UINT iBackBuffer, D3DBACKBUFFER_TYPE Type, IDirect3DSurface9** ppBackBuffer)
{
    if (iBackBuffer >= _ARRAYSIZE(backBuffers) || backBuffers[iBackBuffer] == nullptr)
        return D3DERR_NOTAVAILABLE;
    backBuffers[iBackBuffer]->AddRef();
    (*ppBackBuffer) = backBuffers[iBackBuffer];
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

    for (auto& backBuffer : backBuffers)
        backBuffer = nullptr;
    depthStencil = nullptr;
    for (auto& commandList : d3d12CommandLists)
        commandList = nullptr;

    UINT bufferCount = presentationParameters.BackBufferCount;
    UINT width = presentationParameters.BackBufferWidth;
    UINT height = presentationParameters.BackBufferHeight;
    DXGI_FORMAT format = DXGI_FORMAT_B8G8R8A8_UNORM;
    UINT flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    if (dxgiSwapChain->ResizeBuffers(bufferCount, width, height, format, flags) != S_OK)
        return D3DERR_OUTOFVIDEOMEMORY;

    for (UINT i = 0; i < bufferCount && i < _ARRAYSIZE(backBuffers); ++i)
    {
        ComPtr<ID3D12Resource> resource;
        dxgiSwapChain->GetBuffer(i, IID_PPV_ARGS(&resource.ref()));
        if (resource == nullptr)
            continue;

        backBuffers[i] = new Direct3DSurface9(device, resource);
        device->d3d12Device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, device->d3d12CommandAllocator, nullptr, IID_PPV_ARGS(&d3d12CommandLists[i].ref()));
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
