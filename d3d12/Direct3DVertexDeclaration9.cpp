//------------------------------------------------------------------------------
// Copyright © 2025 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <algorithm>
#include <d3d12.h>
#include "Direct3DDevice9.h"
#include "Direct3DVertexDeclaration9.h"

//------------------------------------------------------------------------------
namespace d3d12
{
//------------------------------------------------------------------------------
Direct3DVertexDeclaration9::Direct3DVertexDeclaration9(Direct3DDevice9* pDevice, CONST D3DVERTEXELEMENT9* pElement)
{
    device = pDevice;

    for (UINT i = 0; i < MAXD3DDECLLENGTH; ++i)
    {
        CONST D3DVERTEXELEMENT9& vertexElement = pElement[i];
        elements[numElements] = vertexElement;
        if (vertexElement.Stream == 0xFF)
            break;

        numElements++;
    }

    std::sort(elements, elements + numElements, [](const D3DVERTEXELEMENT9& left, const D3DVERTEXELEMENT9& right) -> bool
    {
        if (left.Usage != right.Usage)
            return left.Usage < right.Usage;
        return left.UsageIndex < right.UsageIndex;
    });

    for (UINT i = 0; i < numElements; ++i)
    {
        CONST D3DVERTEXELEMENT9& vertexElement = elements[i];

        D3D12_INPUT_ELEMENT_DESC& inputElement = d3d12InputElements[i];
        inputElement.SemanticName = "";
        inputElement.SemanticIndex = vertexElement.UsageIndex;
        inputElement.Format = DXGI_FORMAT_UNKNOWN;
        inputElement.InputSlot = vertexElement.Stream;
        inputElement.AlignedByteOffset = vertexElement.Offset;
        inputElement.InputSlotClass = vertexElement.Stream ? D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA : D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA;
        inputElement.InstanceDataStepRate = vertexElement.Stream ? 1 : 0;

        switch (vertexElement.Type)
        {
        case D3DDECLTYPE_FLOAT1:        inputElement.Format = DXGI_FORMAT_R32_FLOAT;            break;
        case D3DDECLTYPE_FLOAT2:        inputElement.Format = DXGI_FORMAT_R32G32_FLOAT;         break;
        case D3DDECLTYPE_FLOAT3:        inputElement.Format = DXGI_FORMAT_R32G32B32_FLOAT;      break;
        case D3DDECLTYPE_FLOAT4:        inputElement.Format = DXGI_FORMAT_R32G32B32A32_FLOAT;   break;
        case D3DDECLTYPE_D3DCOLOR:      inputElement.Format = DXGI_FORMAT_B8G8R8A8_UNORM;       break;
        case D3DDECLTYPE_UBYTE4:        inputElement.Format = DXGI_FORMAT_R8G8B8A8_SINT;        break;
        }

        switch (vertexElement.Usage)
        {
        case D3DDECLUSAGE_POSITION:     inputElement.SemanticName = "POSITION";     break;
        case D3DDECLUSAGE_BLENDWEIGHT:  inputElement.SemanticName = "BLENDWEIGHT";  break;
        case D3DDECLUSAGE_BLENDINDICES: inputElement.SemanticName = "BLENDINDICES"; break;
        case D3DDECLUSAGE_NORMAL:       inputElement.SemanticName = "NORMAL";       break;
        case D3DDECLUSAGE_PSIZE:        inputElement.SemanticName = "PSIZE";        break;
        case D3DDECLUSAGE_TEXCOORD:     inputElement.SemanticName = "TEXCOORD";     break;
        case D3DDECLUSAGE_TANGENT:      inputElement.SemanticName = "TANGENT";      break;
        case D3DDECLUSAGE_BINORMAL:     inputElement.SemanticName = "BINORMAL";     break;
        case D3DDECLUSAGE_TESSFACTOR:   inputElement.SemanticName = "TESSFACTOR";   break;
        case D3DDECLUSAGE_POSITIONT:    inputElement.SemanticName = "POSITIONT";    break;
        case D3DDECLUSAGE_COLOR:        inputElement.SemanticName = "COLOR";        break;
        case D3DDECLUSAGE_FOG:          inputElement.SemanticName = "FOG";          break;
        case D3DDECLUSAGE_DEPTH:        inputElement.SemanticName = "DEPTH";        break;
        case D3DDECLUSAGE_SAMPLE:       inputElement.SemanticName = "SAMPLE";       break;
        }
    }
    d3d12InputElementCount = numElements;
    d3d12InputLayout = { d3d12InputElements, d3d12InputElementCount };

    numElements++;

    for (UINT i = 0; i < numElements; ++i)
    {
        CONST D3DVERTEXELEMENT9& vertexElement = pElement[i];
        elements[i] = vertexElement;
    }
}
//------------------------------------------------------------------------------
Direct3DVertexDeclaration9::~Direct3DVertexDeclaration9()
{
}
//------------------------------------------------------------------------------
HRESULT Direct3DVertexDeclaration9::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IDirect3DVertexDeclaration9) ||
        riid == __uuidof(IUnknown))
    {
        this->AddRef();
        (*ppvObj) = this;
        return S_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVertexDeclaration9::GetDevice(IDirect3DDevice9** ppDevice)
{
    device->AddRef();
    (*ppDevice) = device;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT Direct3DVertexDeclaration9::GetDeclaration(D3DVERTEXELEMENT9* pElement, UINT* pNumElements)
{
    memcpy(pElement, elements, sizeof(D3DVERTEXELEMENT9) * numElements);
    (*pNumElements) = numElements;
    return D3D_OK;
}
//------------------------------------------------------------------------------
}   // namespace d3d12
//------------------------------------------------------------------------------
