//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <d3d11_1.h>
#include "Direct3D9.h"
#include "Direct3DDevice9.h"

//------------------------------------------------------------------------------
namespace d3d11
{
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

#if defined(_DEBUG)
    ComPtr<ID3D11InfoQueue> d3d11InfoQueue;
    d3d11Device->QueryInterface(IID_PPV_ARGS(&d3d11InfoQueue.ref()));
    if (d3d11InfoQueue)
    {
        D3D11_MESSAGE_SEVERITY severities[] = { D3D11_MESSAGE_SEVERITY_INFO };
        D3D11_MESSAGE_ID denyIds[] =
        {
            D3D11_MESSAGE_ID_DEVICE_PSSETSHADERRESOURCES_HAZARD,
            D3D11_MESSAGE_ID_DEVICE_OMSETRENDERTARGETS_HAZARD,
            D3D11_MESSAGE_ID_DEVICE_CSSETSHADERRESOURCES_HAZARD,
            D3D11_MESSAGE_ID_DEVICE_DRAW_RENDERTARGETVIEW_NOT_SET,
        };

        D3D11_INFO_QUEUE_FILTER filter =
        {
            .DenyList =
            {
                .NumSeverities = ARRAYSIZE(severities),
                .pSeverityList = severities,
                .NumIDs = ARRAYSIZE(denyIds),
                .pIDList = denyIds,
            }
        };

        d3d11InfoQueue->AddStorageFilterEntries(&filter);
    }
#endif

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
HRESULT Direct3D9::GetAdapterIdentifier(UINT Adapter, DWORD Flags, D3DADAPTER_IDENTIFIER9* pIdentifier)
{
    if (dxgiAdapter == nullptr || dxgiOutput == nullptr)
        return D3DERR_NOTAVAILABLE;

    memset(pIdentifier, 0, sizeof(D3DADAPTER_IDENTIFIER9));
    strcpy(pIdentifier->Driver, "X-LEGEND D3D9On11");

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
HMONITOR Direct3D9::GetAdapterMonitor(UINT Adapter)
{
    if (dxgiOutput == nullptr)
        return NULL;

    DXGI_OUTPUT_DESC outputDesc = {};
    dxgiOutput->GetDesc(&outputDesc);
    return outputDesc.Monitor;
}
//------------------------------------------------------------------------------
UINT Direct3D9::GetAdapterModeCountEx(UINT Adapter, CONST D3DDISPLAYMODEFILTER* pFilter)
{
    if (dxgiOutput == nullptr)
        return 0;

    DXGI_FORMAT format = to<DXGI_FORMAT>(pFilter->Format);
    if (format == DXGI_FORMAT_B8G8R8X8_UNORM)
        format = DXGI_FORMAT_B8G8R8A8_UNORM;

    UINT modeCount = 0;
    dxgiOutput->GetDisplayModeList(format, 0, &modeCount, nullptr);
    return modeCount;
}
//------------------------------------------------------------------------------
HRESULT Direct3D9::EnumAdapterModesEx(UINT Adapter, CONST D3DDISPLAYMODEFILTER* pFilter, UINT Mode, D3DDISPLAYMODEEX* pMode)
{
    if (dxgiOutput == nullptr)
        return D3DERR_NOTAVAILABLE;

    DXGI_FORMAT format = to<DXGI_FORMAT>(pFilter->Format);
    if (format == DXGI_FORMAT_B8G8R8X8_UNORM)
        format = DXGI_FORMAT_B8G8R8A8_UNORM;

    UINT requestModeCount = 0;
    dxgiOutput->GetDisplayModeList(format, 0, &requestModeCount, nullptr);
    UINT currentModeCount = requestModeCount;
    DXGI_MODE_DESC* modeDescArray = new DXGI_MODE_DESC[requestModeCount];
    dxgiOutput->GetDisplayModeList(format, 0, &currentModeCount, modeDescArray);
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
    if (dxgiAdapter == nullptr)
        return D3DERR_NOTAVAILABLE;

    DXGI_ADAPTER_DESC adapterDesc = {};
    dxgiAdapter->GetDesc(&adapterDesc);
    (*pLUID) = adapterDesc.AdapterLuid;
    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d11
//------------------------------------------------------------------------------
