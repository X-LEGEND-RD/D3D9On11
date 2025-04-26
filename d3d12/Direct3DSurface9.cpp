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
#include "Direct3DSurface9.h"

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
Direct3DSurface9::Direct3DSurface9(Direct3DDevice9* pDevice, ID3D12Resource* pD3D12Resource, D3D12_RESOURCE_STATES States, UINT MipSlice, UINT ArraySlice, UINT MipLevels) : Direct3DResource9<IDirect3DSurface9>(pDevice)
{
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

    if (d3d12ResourceDesc.Format == DXGI_FORMAT_R8_TYPELESS)
    {
        d3d12Resource = nullptr;
        return;
    }
    if (d3d12ResourceDesc.Flags & D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET)
    {
        D3D12_RENDER_TARGET_VIEW_DESC renderTargetViewDesc = {};
        renderTargetViewDesc.Format = d3d12ResourceDesc.Format;
        renderTargetViewDesc.ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2D;

        device->HeapAlloc(D3D12_DESCRIPTOR_HEAP_TYPE_RTV, d3d12RenderTargetView);
        device->d3d12Device->CreateRenderTargetView(pD3D12Resource, &renderTargetViewDesc, d3d12RenderTargetView.left);
    }
    if (d3d12ResourceDesc.Flags & D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL)
    {
        D3D12_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc = {};
        depthStencilViewDesc.Format = d3d12ResourceDesc.Format;
        depthStencilViewDesc.ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D;

        if (depthStencilViewDesc.Format == DXGI_FORMAT_R24G8_TYPELESS)
            depthStencilViewDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;

        device->HeapAlloc(D3D12_DESCRIPTOR_HEAP_TYPE_DSV, d3d12DepthStencilView);
        device->d3d12Device->CreateDepthStencilView(pD3D12Resource, &depthStencilViewDesc, d3d12DepthStencilView.left);

        depthStencilViewDesc.Flags = D3D12_DSV_FLAG_READ_ONLY_DEPTH | D3D12_DSV_FLAG_READ_ONLY_STENCIL;

        device->HeapAlloc(D3D12_DESCRIPTOR_HEAP_TYPE_DSV, d3d12DepthStencilViewReadOnly);
        device->d3d12Device->CreateDepthStencilView(pD3D12Resource, &depthStencilViewDesc, d3d12DepthStencilViewReadOnly.left);
    }
    if ((d3d12ResourceDesc.Flags & D3D12_RESOURCE_FLAG_DENY_SHADER_RESOURCE) == 0)
    {
        D3D12_SHADER_RESOURCE_VIEW_DESC shaderResourceViewDesc =
        {
            .Format = d3d12ResourceDesc.Format,
            .ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D,
            .Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING,
            .Texture2D =
            {
                .MipLevels = d3d12ResourceDesc.MipLevels,
            },
        };

        if (shaderResourceViewDesc.Format == DXGI_FORMAT_D24_UNORM_S8_UINT)
            shaderResourceViewDesc.Format = DXGI_FORMAT_R24_UNORM_X8_TYPELESS;
        if (shaderResourceViewDesc.Format == DXGI_FORMAT_R24G8_TYPELESS)
            shaderResourceViewDesc.Format = DXGI_FORMAT_R24_UNORM_X8_TYPELESS;

        device->HeapAlloc(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, d3d12ShaderResourceView);
        device->d3d12Device->CreateShaderResourceView(pD3D12Resource, &shaderResourceViewDesc, d3d12ShaderResourceView.left);
    }
    if (d3d12ResourceDesc.Flags & D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS)
    {
        D3D12_UNORDERED_ACCESS_VIEW_DESC unorderedAccessViewDesc =
        {
            .Format = d3d12ResourceDesc.Format,
            .ViewDimension = D3D12_UAV_DIMENSION_TEXTURE2D,
            .Texture2D = 
            {
                .MipSlice = 0,
            },
        };

        device->HeapAlloc(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, d3d12UnorderedAccessView);
        device->d3d12Device->CreateUnorderedAccessView(pD3D12Resource, nullptr, &unorderedAccessViewDesc, d3d12UnorderedAccessView.left);
    }
}
//------------------------------------------------------------------------------
Direct3DSurface9::Direct3DSurface9(Direct3DDevice9* pDevice) : Direct3DResource9<IDirect3DSurface9>(pDevice)
{
}
//------------------------------------------------------------------------------
Direct3DSurface9::~Direct3DSurface9()
{
    device->HeapFree(D3D12_DESCRIPTOR_HEAP_TYPE_RTV, d3d12RenderTargetView);
    device->HeapFree(D3D12_DESCRIPTOR_HEAP_TYPE_DSV, d3d12DepthStencilView);
    device->HeapFree(D3D12_DESCRIPTOR_HEAP_TYPE_DSV, d3d12DepthStencilViewReadOnly);
    device->HeapFree(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, d3d12ShaderResourceView);
    device->HeapFree(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, d3d12UnorderedAccessView);
}
//------------------------------------------------------------------------------
HRESULT Direct3DSurface9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DSurface9) ||
        riid == __uuidof(IDirect3DResource9) ||
        riid == __uuidof(IUnknown))
    {
        this->AddRef();
        (*ppvObj) = this;
        return S_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
D3DRESOURCETYPE Direct3DSurface9::GetType()
{
    return D3DRTYPE_SURFACE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSurface9::GetContainer(REFIID riid, void** ppContainer)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSurface9::GetDesc(D3DSURFACE_DESC* pDesc)
{
    D3D12_HEAP_PROPERTIES prop = {};
    d3d12Resource->GetHeapProperties(&prop, nullptr);

    pDesc->Format = to<D3DFORMAT>(d3d12ResourceDesc.Format);
    pDesc->Type = D3DRTYPE_SURFACE;
    pDesc->Usage = to<DWORD>(d3d12ResourceDesc.Flags, prop.CPUPageProperty);
    pDesc->Pool = to<D3DPOOL>(prop.Type);
    pDesc->MultiSampleType = D3DMULTISAMPLE_TYPE(d3d12ResourceDesc.SampleDesc.Count);
    pDesc->MultiSampleQuality = d3d12ResourceDesc.SampleDesc.Quality;
    pDesc->Width = UINT(d3d12ResourceDesc.Width >> mipSlice);
    pDesc->Height = d3d12ResourceDesc.Height >> mipSlice;

    if (pDesc->Width == 0)
        pDesc->Width = 1;
    if (pDesc->Height == 0)
        pDesc->Height = 1;

    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSurface9::LockRect(D3DLOCKED_RECT* pLockedRect, CONST RECT* pRect, DWORD Flags)
{
#if 1
    if (d3d12Upload)
        return D3DERR_INVALIDCALL;

    INT slicePitch = 0;
    D3D12ComputePitch(d3d12ResourceDesc.Format, d3d12ResourceDesc.Width, d3d12ResourceDesc.Height, &pLockedRect->Pitch, &slicePitch);

    D3D12_HEAP_PROPERTIES prop = { .Type = D3D12_HEAP_TYPE_UPLOAD };
    D3D12_RESOURCE_DESC desc =
    {
        .Dimension = D3D12_RESOURCE_DIMENSION_BUFFER,
        .Width = UINT64(slicePitch),
        .Height = 1,
        .DepthOrArraySize = 1,
        .MipLevels = 1,
        .SampleDesc = { .Count = 1 },
        .Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR,
    };

    device->d3d12Device->CreateCommittedResource(&prop, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_GENERIC_READ, nullptr, IID_PPV_ARGS(&d3d12Upload.ref()));
    if (d3d12Upload == nullptr)
        return D3DERR_OUTOFVIDEOMEMORY;

    d3d12Upload->Map(0, nullptr, &pLockedRect->pBits);
    return pLockedRect->pBits ? D3D_OK : D3DERR_OUTOFVIDEOMEMORY;
#else
    UINT subresource = D3D12CalcSubresource(mipSlice, arraySlice, 1, mipLevels, 1);
    void* data = nullptr;
    if (device->Enter() != D3D_OK)
        return D3DERR_NOTAVAILABLE;
    if (d3d12Resource->Map(subresource, nullptr, &data) == S_OK)
    {
        device->Leave();
        D3D12ComputePitch(d3d12ResourceDesc.Format, d3d12ResourceDesc.Width, d3d12ResourceDesc.Height, &pLockedRect->Pitch, nullptr);
        pLockedRect->pBits = data;
        return D3D_OK;
    }
    device->Leave();
    return D3DERR_NOTAVAILABLE;
#endif
}
//------------------------------------------------------------------------------
HRESULT Direct3DSurface9::UnlockRect()
{
#if 1
    if (d3d12Upload == nullptr)
        return D3DERR_INVALIDCALL;

    d3d12Upload->Unmap(0, nullptr);

    ComPtr<ID3D12CommandAllocator> commandAllocator;
    ComPtr<ID3D12GraphicsCommandList> commandList;
    device->d3d12Device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&commandAllocator.ref()));
    device->d3d12Device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, commandAllocator, nullptr, IID_PPV_ARGS(&commandList.ref()));
    if (commandList)
    {
        UINT width = UINT(d3d12ResourceDesc.Width >> mipSlice);
        UINT height = d3d12ResourceDesc.Height >> mipSlice;
        if (width == 0)
            width = 1;
        if (height == 0)
            height = 1;

//      UINT subresource = D3D12CalcSubresource(mipSlice, arraySlice, 1, mipLevels, 1);
        INT rowPitch = 0;
        INT slicePitch = 0;
        D3D12ComputePitch(d3d12ResourceDesc.Format, d3d12ResourceDesc.Width, d3d12ResourceDesc.Height, &rowPitch, &slicePitch);

        D3D12_TEXTURE_COPY_LOCATION textureLocation =
        {
            .pResource = d3d12Resource,
            .Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX,
            .SubresourceIndex = mipSlice,
        };
        D3D12_TEXTURE_COPY_LOCATION uploadLocation =
        {
            .pResource = d3d12Upload,
            .Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT,
            .PlacedFootprint = 
            {
                .Footprint =
                {
                    .Format = d3d12ResourceDesc.Format,
                    .Width = width,
                    .Height = height,
                    .Depth = 1,
                    .RowPitch = UINT(rowPitch),
                },
            },
        };
        commandList->CopyTextureRegion(&textureLocation, 0, 0, 0, &uploadLocation, nullptr);

        commandList->Close();
        device->d3d12CommandQueue->ExecuteCommandLists(1, (ID3D12CommandList**)&commandList.ref());
        device->Fence(TRUE);

        d3d12Upload = nullptr;
        return D3D_OK;
    }

    d3d12Upload = nullptr;
    return D3DERR_OUTOFVIDEOMEMORY;
#else
    UINT subresource = D3D12CalcSubresource(mipSlice, arraySlice, 1, mipLevels, 1);
    device->Enter();
    d3d12Resource->Unmap(subresource, nullptr);
    device->Leave();
    return D3D_OK;
#endif
}
//------------------------------------------------------------------------------
HRESULT Direct3DSurface9::GetDC(HDC* phdc)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSurface9::ReleaseDC(HDC hdc)
{
    return D3DERR_NOTAVAILABLE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DSurface9::Barrier(ID3D12GraphicsCommandList* pD3D12CommandList, D3D12_RESOURCE_STATES State)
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
