//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <d3d12.h>
#include "Direct3D9.h"
#include "Direct3DDevice9.h"
#include "Direct3DVolume9.h"

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
Direct3DVolume9::Direct3DVolume9(Direct3DDevice9* pDevice, ID3D12Resource* pD3D12Resource, D3D12_RESOURCE_STATES States, UINT MipSlice, UINT ArraySlice, UINT MipLevels)
{
    device = pDevice;

    mipSlice = MipSlice;
    arraySlice = ArraySlice;
    mipLevels = MipLevels;

    d3d12Resource = pD3D12Resource;
    d3d12ResourceDesc = pD3D12Resource->GetDesc();
    d3d12ResourceBarrier =
    {
        .Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION,
        .Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE,
        .Transition =
        {
            .pResource = d3d12Resource,
            .Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES,
            .StateBefore = States,
            .StateAfter = States,
        },
    };

    if (mipSlice != 0 || arraySlice != 0)
        return;

    if ((d3d12ResourceDesc.Flags & D3D12_RESOURCE_FLAG_DENY_SHADER_RESOURCE) == 0)
    {
        D3D12_SHADER_RESOURCE_VIEW_DESC shaderResourceViewDesc =
        {
            .Format = d3d12ResourceDesc.Format,
            .ViewDimension = D3D12_SRV_DIMENSION_TEXTURE3D,
            .Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING,
            .Texture3D =
            {
                .MipLevels = d3d12ResourceDesc.MipLevels,
            },
        };

        device->HeapAlloc(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, d3d12ShaderResourceView);
        device->d3d12Device->CreateShaderResourceView(d3d12Resource, &shaderResourceViewDesc, d3d12ShaderResourceView.left);
    }
}
//------------------------------------------------------------------------------
Direct3DVolume9::~Direct3DVolume9()
{
    device->HeapFree(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, d3d12ShaderResourceView);
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DVolume9) ||
        riid == __uuidof(IUnknown))
    {
        this->AddRef();
        (*ppvObj) = this;
        return S_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::GetDevice(IDirect3DDevice9** ppDevice)
{
    device->AddRef();
    (*ppDevice) = device;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::SetPrivateData(REFGUID refguid, CONST void* pData, DWORD SizeOfData, DWORD Flags)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::GetPrivateData(REFGUID refguid, void* pData, DWORD* pSizeOfData)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::FreePrivateData(REFGUID refguid)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::GetContainer(REFIID riid, void** ppContainer)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::GetDesc(D3DVOLUME_DESC* pDesc)
{
    D3D12_HEAP_PROPERTIES prop = {};
    d3d12Resource->GetHeapProperties(&prop, nullptr);

    pDesc->Format = to<D3DFORMAT>(d3d12ResourceDesc.Format);
    pDesc->Type = D3DRTYPE_VOLUME;
    pDesc->Usage = to<DWORD>(d3d12ResourceDesc.Flags, prop.CPUPageProperty);
    pDesc->Pool = to<D3DPOOL>(prop.Type);
    pDesc->Width = UINT(d3d12ResourceDesc.Width >> mipSlice);
    pDesc->Height = d3d12ResourceDesc.Height >> mipSlice;
    pDesc->Depth = d3d12ResourceDesc.DepthOrArraySize >> mipSlice;

    if (pDesc->Width == 0)
        pDesc->Width = 1;
    if (pDesc->Height == 0)
        pDesc->Height = 1;
    if (pDesc->Depth == 0)
        pDesc->Depth = 1;

    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::LockBox(D3DLOCKED_BOX* pLockedVolume, CONST D3DBOX* pBox, DWORD Flags)
{
    UINT subresource = D3D12CalcSubresource(mipSlice, arraySlice, 1, mipLevels, 1);
    void* data = nullptr;
    if (device->Enter() != D3D_OK)
        return D3DERR_NOTAVAILABLE;
    if (d3d12Resource->Map(subresource, nullptr, &data) == S_OK)
    {
        device->Leave();
        D3D12ComputePitch(d3d12ResourceDesc.Format, d3d12ResourceDesc.Width, d3d12ResourceDesc.Height, &pLockedVolume->RowPitch, &pLockedVolume->SlicePitch);
        pLockedVolume->pBits = data;
        return D3D_OK;
    }
    device->Leave();
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::UnlockBox()
{
    UINT subresource = D3D12CalcSubresource(mipSlice, arraySlice, 1, mipLevels, 1);
    device->Enter();
    d3d12Resource->Unmap(subresource, nullptr);
    device->Leave();
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVolume9::Barrier(ID3D12GraphicsCommandList* pD3D12CommandList, D3D12_RESOURCE_STATES State)
{
    if (d3d12ResourceBarrier.Transition.StateAfter != State)
    {
        d3d12ResourceBarrier.Transition.StateBefore = d3d12ResourceBarrier.Transition.StateAfter;
        d3d12ResourceBarrier.Transition.StateAfter = State;
        pD3D12CommandList->ResourceBarrier(1, &d3d12ResourceBarrier);
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
