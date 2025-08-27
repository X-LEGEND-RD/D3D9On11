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

typedef HRESULT(WINAPI* PFN_CREATE_DXGI_FACTORY1)(REFIID, void**);
typedef HRESULT(WINAPI* PFN_CREATE_DXGI_FACTORY2)(UINT, REFIID, void**);

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
Direct3D9::Direct3D9()
{
    d3d12 = LoadLibraryA("D3D12.DLL");
    dxgi = LoadLibraryA("DXGI.DLL");
    if (d3d12 == nullptr || dxgi == nullptr)
        return;

    PFN_CREATE_DXGI_FACTORY1 CreateDXGIFactory1;
    (void*&)CreateDXGIFactory1 = GetProcAddress(dxgi, "CreateDXGIFactory1");
    if (CreateDXGIFactory1 == nullptr)
        return;

    PFN_D3D12_CREATE_DEVICE D3D12CreateDevice;
    (void*&)D3D12CreateDevice = GetProcAddress(d3d12, "D3D12CreateDevice");
    if (D3D12CreateDevice == nullptr)
        return;

    PFN_D3D12_SERIALIZE_ROOT_SIGNATURE D3D12SerializeRootSignature;
    (void*&)D3D12SerializeRootSignature = GetProcAddress(d3d12, "D3D12SerializeRootSignature");
    if (D3D12SerializeRootSignature == nullptr)
        return;

#if defined(_DEBUG)
    ID3D12Debug1* debug = nullptr;
    if (debug == nullptr)
    {
        PFN_D3D12_GET_DEBUG_INTERFACE D3D12GetDebugInterface;
        (void*&)D3D12GetDebugInterface = GetProcAddress(d3d12, "D3D12GetDebugInterface");
        if (D3D12GetDebugInterface)
        {
            HRESULT hResult = D3D12GetDebugInterface(IID_PPV_ARGS(&debug));
            if (hResult == S_OK)
            {
                debug->EnableDebugLayer();
                debug->SetEnableGPUBasedValidation(TRUE);
                debug->SetEnableSynchronizedCommandQueueValidation(TRUE);
                debug->Release();
            }
        }
    }
#endif

    CreateDXGIFactory1(IID_PPV_ARGS(&dxgiFactory.ref()));
    if (dxgiFactory == nullptr)
        return;

    for (UINT i = 0; dxgiFactory->EnumAdapters1(i, &dxgiAdapter.ref()) != DXGI_ERROR_NOT_FOUND; ++i)
    {
        DXGI_ADAPTER_DESC1 desc = {};
        dxgiAdapter->GetDesc1(&desc);

        if ((desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE) == 0)
        {
            D3D12CreateDevice(dxgiAdapter.ref(), D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&d3d12Device.ref()));
            if (d3d12Device)
            {
                dxgiAdapter->EnumOutputs(0, &dxgiOutput.ref());
                break;
            }
        }

        dxgiAdapter = nullptr;
    }
    if (d3d12Device == nullptr)
        return;

#if defined(_DEBUG)
    ComPtr<ID3D12DebugDevice> d3d12DebugDevice;
    d3d12Device->QueryInterface(IID_PPV_ARGS(&d3d12DebugDevice.ref()));
    if (d3d12DebugDevice)
    {
//      d3d12DebugDevice->SetFeatureMask(D3D12_DEBUG_FEATURE_NONE);
    }

    ComPtr<ID3D12InfoQueue> d3d12InfoQueue;
    d3d12Device->QueryInterface(IID_PPV_ARGS(&d3d12InfoQueue.ref()));
    if (d3d12InfoQueue)
    {
        D3D12_MESSAGE_SEVERITY severities[] = { D3D12_MESSAGE_SEVERITY_INFO };
        D3D12_MESSAGE_ID denyIds[] =
        {
            D3D12_MESSAGE_ID_CLEARRENDERTARGETVIEW_MISMATCHINGCLEARVALUE
        };

        D3D12_INFO_QUEUE_FILTER filter =
        {
            .DenyList =
            {
                .NumSeverities = ARRAYSIZE(severities),
                .pSeverityList = severities,
                .NumIDs = ARRAYSIZE(denyIds),
                .pIDList = denyIds,
            }
        };

        d3d12InfoQueue->AddStorageFilterEntries(&filter);
    }
#endif

    D3D12_DESCRIPTOR_RANGE ranges[DESCRIPTOR_MAX] = {};
    D3D12_ROOT_PARAMETER parameters[DESCRIPTOR_MAX] = {};
    for (int i = 0; i < DESCRIPTOR_MAX; ++i)
    {
        parameters[i].ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
        parameters[i].DescriptorTable.NumDescriptorRanges = 1;
        parameters[i].DescriptorTable.pDescriptorRanges = &ranges[i];
        if (i >= DESCRIPTOR_CONSTANT_PIXEL)
        {
            parameters[i].ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
            parameters[i].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;
            parameters[i].Descriptor.ShaderRegister = i - DESCRIPTOR_CONSTANT_PIXEL;
            parameters[i].Descriptor.RegisterSpace = 0;
        }
        else if (i >= DESCRIPTOR_CONSTANT_VERTEX)
        {
            parameters[i].ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV;
            parameters[i].ShaderVisibility = D3D12_SHADER_VISIBILITY_VERTEX;
            parameters[i].Descriptor.ShaderRegister = i - DESCRIPTOR_CONSTANT_VERTEX;
            parameters[i].Descriptor.RegisterSpace = 0;
        }
        else if (i >= DESCRIPTOR_SAMPLE_PIXEL)
        {
            parameters[i].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;
            ranges[i].RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SAMPLER;
            ranges[i].BaseShaderRegister = i - DESCRIPTOR_SAMPLE_PIXEL;
        }
        else if (i >= DESCRIPTOR_TEXTURE_PIXEL)
        {
            parameters[i].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;
            ranges[i].RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV;
            ranges[i].BaseShaderRegister = i - DESCRIPTOR_TEXTURE_PIXEL;
        }
        ranges[i].NumDescriptors = 1;
    }

    D3D12_ROOT_SIGNATURE_DESC desc =
    {
        .NumParameters = DESCRIPTOR_MAX,
        .pParameters = parameters,
        .Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT |
            D3D12_ROOT_SIGNATURE_FLAG_DENY_HULL_SHADER_ROOT_ACCESS |
            D3D12_ROOT_SIGNATURE_FLAG_DENY_DOMAIN_SHADER_ROOT_ACCESS |
            D3D12_ROOT_SIGNATURE_FLAG_DENY_GEOMETRY_SHADER_ROOT_ACCESS,
    };

    ComPtr<ID3DBlob> blob;
    D3D12SerializeRootSignature(&desc, D3D_ROOT_SIGNATURE_VERSION_1, &blob.ref(), nullptr);
    if (blob == nullptr)
        return;
    d3d12Device->CreateRootSignature(0, blob->GetBufferPointer(), blob->GetBufferSize(), IID_PPV_ARGS(&d3d12RootSignature.ref()));
}
//------------------------------------------------------------------------------
Direct3D9::~Direct3D9()
{
    dxgiOutput = nullptr;
    dxgiFactory = nullptr;
    dxgiAdapter = nullptr;

    d3d12RootSignature = nullptr;

    if (d3d12Device)
    {
#if defined(_DEBUG)
        ComPtr<ID3D12DebugDevice1> debug;
        d3d12Device->QueryInterface(IID_PPV_ARGS(&debug.ref()));
        if (debug)
        {
            debug->ReportLiveDeviceObjects(D3D12_RLDO_DETAIL);
            debug = nullptr;
        }
#endif
        d3d12Device = nullptr;
    }

    if (d3d12)
    {
        FreeLibrary(d3d12);
        d3d12 = nullptr;
    }

    if (dxgi)
    {
        FreeLibrary(dxgi);
        dxgi = nullptr;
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
    strcpy(pIdentifier->Driver, "X-LEGEND D3D9On12");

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
    if (direct3DDevice9 == nullptr || direct3DDevice9->d3d12CommandQueue == nullptr)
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
}   // namespace d3d12
//------------------------------------------------------------------------------
