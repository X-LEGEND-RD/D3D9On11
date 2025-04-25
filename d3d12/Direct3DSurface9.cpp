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
Direct3DSurface9::Direct3DSurface9(Direct3DDevice9* pDevice, ID3D12Resource* pD3D12Resource, UINT MipSlice, UINT ArraySlice, UINT MipLevels) : Direct3DResource9<IDirect3DSurface9>(pDevice)
{
    mipSlice = MipSlice;
    arraySlice = ArraySlice;
    mipLevels = MipLevels;

    d3d12Resource = pD3D12Resource;
    d3d12ResourceDesc = pD3D12Resource->GetDesc();
    d3d12ResourceAddress = pD3D12Resource->GetGPUVirtualAddress();
    d3d12ResourceBarrier =
    {
        .Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION,
        .Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE,
        .Transition =
        {
            .pResource = d3d12Resource,
            .Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES,
            .StateBefore = D3D12_RESOURCE_STATE_COMMON,
            .StateAfter = D3D12_RESOURCE_STATE_COMMON,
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
        device->ViewAlloc(d3d12RenderTargetView);
        device->d3d12Device->CreateRenderTargetView(pD3D12Resource, nullptr, d3d12RenderTargetView.left);
    }
    if (d3d12ResourceDesc.Flags & D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL)
    {
        D3D12_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc = {};
        depthStencilViewDesc.Format = d3d12ResourceDesc.Format;
        depthStencilViewDesc.ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D;

        if (depthStencilViewDesc.Format == DXGI_FORMAT_R24G8_TYPELESS)
            depthStencilViewDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;

        device->ViewAlloc(d3d12DepthStencilView);
        device->d3d12Device->CreateDepthStencilView(pD3D12Resource, &depthStencilViewDesc, d3d12DepthStencilView.left);

        depthStencilViewDesc.Flags = D3D12_DSV_FLAG_READ_ONLY_DEPTH | D3D12_DSV_FLAG_READ_ONLY_STENCIL;

        device->ViewAlloc(d3d12DepthStencilViewReadOnly);
        device->d3d12Device->CreateDepthStencilView(pD3D12Resource, &depthStencilViewDesc, d3d12DepthStencilViewReadOnly.left);
    }
    if ((d3d12ResourceDesc.Flags & D3D12_RESOURCE_FLAG_DENY_SHADER_RESOURCE) == 0)
    {
        D3D12_SHADER_RESOURCE_VIEW_DESC shaderResourceViewDesc =
        {
            .Format = d3d12ResourceDesc.Format,
            .ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D,
            .Texture2D =
            {
                .MipLevels = d3d12ResourceDesc.MipLevels,
            },
        };

        if (shaderResourceViewDesc.Format == DXGI_FORMAT_R24G8_TYPELESS)
            shaderResourceViewDesc.Format = DXGI_FORMAT_R24_UNORM_X8_TYPELESS;

        device->ViewAlloc(d3d12ShaderResourceView);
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

        device->ViewAlloc(d3d12UnorderedAccessView);
        device->d3d12Device->CreateUnorderedAccessView(pD3D12Resource, nullptr, &unorderedAccessViewDesc, d3d12UnorderedAccessView.left);
    }
}
//------------------------------------------------------------------------------
Direct3DSurface9::~Direct3DSurface9()
{
    device->ViewFree(d3d12RenderTargetView);
    device->ViewFree(d3d12DepthStencilView);
    device->ViewFree(d3d12DepthStencilViewReadOnly);
    device->ViewFree(d3d12ShaderResourceView);
    device->ViewFree(d3d12UnorderedAccessView);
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
    pDesc->Usage = to<DWORD>(d3d12ResourceDesc.Flags);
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
}
//------------------------------------------------------------------------------
HRESULT Direct3DSurface9::UnlockRect()
{
    UINT subresource = D3D12CalcSubresource(mipSlice, arraySlice, 1, mipLevels, 1);
    device->Enter();
    d3d12Resource->Unmap(subresource, nullptr);
    device->Leave();
    return D3D_OK;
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
