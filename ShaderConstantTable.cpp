//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include <stdio.h>
#include <d3d10.h>
#include "ShaderConstantTable.h"

interface DECLSPEC_UUID("D40E20B6-F8F7-42ad-AB20-4BAF8F15DFAA") ID3D10ShaderReflection;
interface DECLSPEC_UUID("8D536CA1-0CCA-4956-A837-786963755584") ID3D11ShaderReflection;

//------------------------------------------------------------------------------
CConstantTable::CConstantTable()
    :m_lpBufferPointer(nullptr)
    ,m_dwBufferSize(0)
    ,m_pShaderReflection(nullptr)
{
    ZeroMemory(&m_ConstantTableDesc, sizeof(D3DXCONSTANTTABLE_DESC));
}
//------------------------------------------------------------------------------
CConstantTable::~CConstantTable()
{
    if (m_pShaderReflection) 
        m_pShaderReflection->Release();
    delete[] m_lpBufferPointer;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::QueryInterface(REFIID riid, LPVOID* ppv)
{
    if (riid == __uuidof(ID3DXConstantTable) ||
        riid == __uuidof(ID3DXBuffer) ||
        riid == __uuidof(IUnknown))
    {
        this->AddRef();
        *ppv = this;
        return D3D_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
LPVOID CConstantTable::GetBufferPointer()
{
    return m_lpBufferPointer;
}
//------------------------------------------------------------------------------
DWORD CConstantTable::GetBufferSize()
{
    return m_dwBufferSize;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::GetDesc(D3DXCONSTANTTABLE_DESC* pDesc)
{
    if (!pDesc)
        return D3DERR_INVALIDCALL;
    *pDesc = m_ConstantTableDesc;
    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::GetConstantDesc(D3DXHANDLE hConstant, D3DXCONSTANT_DESC* pConstantDesc, UINT* pCount)
{
    if (pCount)
        *pCount = 1;
    if (pConstantDesc)
    {
        D3DXCONSTANT_DESC& Desc = *pConstantDesc;
        UINT_PTR ElementIndex = (UINT_PTR)hConstant;

        if (ElementIndex >> 16)
        {
            Desc = *(D3DXCONSTANT_DESC*)hConstant;
            return D3D_OK;
        }
        else if (ElementIndex--)
        {
            for (size_t i = 0; i < m_ConstantTableDesc.Constants; ++i)
            {
                D3DXCONSTANT_DESC* pConstantDesc = (D3DXCONSTANT_DESC*)m_lpBufferPointer;
                D3DXCONSTANT_DESC& SrcDesc = pConstantDesc[i];
                if (ElementIndex >= SrcDesc.RegisterIndex && ElementIndex < SrcDesc.RegisterIndex + SrcDesc.RegisterCount)
                {
                    Desc = SrcDesc;
                    if (Desc.Class == D3DXPC_MATRIX_ROWS)
                        Desc.RegisterCount = Desc.Rows;
                    else
                        Desc.RegisterCount = Desc.Columns;
                    Desc.RegisterIndex = (UINT)ElementIndex * Desc.RegisterCount - SrcDesc.RegisterIndex;
                    return D3D_OK;
                }
            }
        }
        return D3DERR_INVALIDCALL;
    }
    return D3D_OK;
}
//------------------------------------------------------------------------------
UINT CConstantTable::GetSamplerIndex(D3DXHANDLE hConstant)
{
    return -1;
}
//------------------------------------------------------------------------------
D3DXHANDLE CConstantTable::GetConstant(D3DXHANDLE hConstant, UINT Index)
{
    D3DXCONSTANT_DESC* pConstantDesc = (D3DXCONSTANT_DESC*)m_lpBufferPointer;
    if (Index < m_ConstantTableDesc.Constants)
        return (D3DXHANDLE)&pConstantDesc[Index];
    return NULL;
}
//------------------------------------------------------------------------------
D3DXHANDLE CConstantTable::GetConstantByName(D3DXHANDLE hConstant, LPCSTR pName)
{
    D3DXCONSTANT_DESC* pConstantDesc = (D3DXCONSTANT_DESC*)m_lpBufferPointer;
    for (size_t i = 0; i < m_ConstantTableDesc.Constants; ++i)
        if (strcmp(pConstantDesc[i].Name, pName) == 0)
            return (D3DXHANDLE)&pConstantDesc[i];
    return NULL;
}
//------------------------------------------------------------------------------
D3DXHANDLE CConstantTable::GetConstantElement(D3DXHANDLE hConstant, UINT Index)
{
    return (D3DXHANDLE)(UINT_PTR)(Index + 1);
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::SetDefaults(LPDIRECT3DDEVICE9 pDevice)
{
    return D3DERR_INVALIDCALL;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::SetValue(LPDIRECT3DDEVICE9 pDevice, D3DXHANDLE hConstant, LPCVOID pData, UINT Bytes)
{
    return D3DERR_INVALIDCALL;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::SetBool(LPDIRECT3DDEVICE9 pDevice, D3DXHANDLE hConstant, BOOL b)
{
    return D3DERR_INVALIDCALL;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::SetBoolArray(LPDIRECT3DDEVICE9 pDevice, D3DXHANDLE hConstant, const BOOL* pb, UINT Count)
{
    return D3DERR_INVALIDCALL;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::SetInt(LPDIRECT3DDEVICE9 pDevice, D3DXHANDLE hConstant, INT n)
{
    return D3DERR_INVALIDCALL;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::SetIntArray(LPDIRECT3DDEVICE9 pDevice, D3DXHANDLE hConstant, const INT* pn, UINT Count)
{
    return D3DERR_INVALIDCALL;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::SetFloat(LPDIRECT3DDEVICE9 pDevice, D3DXHANDLE hConstant, float f)
{
    return D3DERR_INVALIDCALL;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::SetFloatArray(LPDIRECT3DDEVICE9 pDevice, D3DXHANDLE hConstant, const float* pf, UINT Count)
{
    return D3DERR_INVALIDCALL;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::SetVector(LPDIRECT3DDEVICE9 pDevice, D3DXHANDLE hConstant, const D3DXVECTOR4* pVector)
{
    return D3DERR_INVALIDCALL;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::SetVectorArray(LPDIRECT3DDEVICE9 pDevice, D3DXHANDLE hConstant, const D3DXVECTOR4* pVector, UINT Count)
{
    return D3DERR_INVALIDCALL;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::SetMatrix(LPDIRECT3DDEVICE9 pDevice, D3DXHANDLE hConstant, const D3DXMATRIX* pMatrix)
{
    return D3DERR_INVALIDCALL;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::SetMatrixArray(LPDIRECT3DDEVICE9 pDevice, D3DXHANDLE hConstant, const D3DXMATRIX* pMatrix, UINT Count)
{
    return D3DERR_INVALIDCALL;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::SetMatrixPointerArray(LPDIRECT3DDEVICE9 pDevice, D3DXHANDLE hConstant, const D3DXMATRIX** ppMatrix, UINT Count)
{
    return D3DERR_INVALIDCALL;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::SetMatrixTranspose(LPDIRECT3DDEVICE9 pDevice, D3DXHANDLE hConstant, const D3DXMATRIX* pMatrix)
{
    return D3DERR_INVALIDCALL;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::SetMatrixTransposeArray(LPDIRECT3DDEVICE9 pDevice, D3DXHANDLE hConstant, const D3DXMATRIX* pMatrix, UINT Count)
{
    return D3DERR_INVALIDCALL;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::SetMatrixTransposePointerArray(LPDIRECT3DDEVICE9 pDevice, D3DXHANDLE hConstant, const D3DXMATRIX** ppMatrix, UINT Count)
{
    return D3DERR_INVALIDCALL;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::Initialize(const DWORD* pFunction)
{
    if (!pFunction)
        return D3DERR_INVALIDCALL;

    if (pFunction[0] != MAKEFOURCC('D','X','B','C'))
        return D3DERR_INVALIDCALL;

    static HRESULT(WINAPI* D3DReflect)(LPCVOID pSrcData, SIZE_T SrcDataSize, REFIID pInterface, void** ppReflector);
    if (D3DReflect == nullptr)
    {
        char acBuffer[20] = "D3DCompiler_40.DLL";
        for (char i = '9'; i >= '0'; --i)
        {
            acBuffer[13] = i;
            (void*&)D3DReflect = GetProcAddress(LoadLibraryA(acBuffer), "D3DReflect");
            if (D3DReflect)
                break;
        }
    }
    if (D3DReflect == nullptr)
    {
        static HRESULT(WINAPI* D3D10ReflectShader)(LPCVOID, SIZE_T, void**);
        (void*&)D3D10ReflectShader = GetProcAddress(LoadLibraryA("D3D10.DLL"), "D3D10ReflectShader");
        D3DReflect = [](LPCVOID pSrcData, SIZE_T SrcDataSize, REFIID pInterface, void** ppReflector) -> HRESULT
        {
            if (D3D10ReflectShader == nullptr)
                return D3DERR_NOTAVAILABLE;

            return D3D10ReflectShader(pSrcData, SrcDataSize, ppReflector);
        };
    }

    if (m_pShaderReflection == nullptr)
        D3DReflect(pFunction, pFunction[6], __uuidof(ID3D11ShaderReflection), (void**)&m_pShaderReflection);
    if (m_pShaderReflection == nullptr)
        D3DReflect(pFunction, pFunction[6], __uuidof(ID3D10ShaderReflection), (void**)&m_pShaderReflection);
    if (m_pShaderReflection == nullptr)
        return D3DERR_INVALIDCALL;
    ID3D10ShaderReflectionConstantBuffer* pShaderReflectionConstantBuffer = m_pShaderReflection->GetConstantBufferByIndex(0);
    if (pShaderReflectionConstantBuffer == nullptr)
        return D3DERR_INVALIDCALL;

    D3D10_SHADER_DESC kShaderDesc[2] = {};
    m_pShaderReflection->GetDesc(kShaderDesc);

    D3D10_SHADER_BUFFER_DESC kShaderBufferDesc[2] = {};
    pShaderReflectionConstantBuffer->GetDesc(kShaderBufferDesc);

    m_ConstantTableDesc.Creator = kShaderDesc[0].Creator;
    m_ConstantTableDesc.Version = kShaderDesc[0].Version;
    m_ConstantTableDesc.Constants = 0;

    m_lpBufferPointer = new D3DXCONSTANT_DESC[kShaderDesc[0].BoundResources + kShaderBufferDesc[0].Variables];
    m_dwBufferSize = 0;

    D3DXCONSTANT_DESC* pConstantDesc = m_lpBufferPointer;
    for (UINT i = 0; i < kShaderBufferDesc[0].Variables; ++i)
    {
        ID3D10ShaderReflectionVariable* pkShaderReflectionVariable = pShaderReflectionConstantBuffer->GetVariableByIndex(i);
        if (pkShaderReflectionVariable == nullptr)
            continue;
        ID3D10ShaderReflectionType* pkShaderReflectionType = pkShaderReflectionVariable->GetType();
        if (pkShaderReflectionType == nullptr)
            continue;

        D3D10_SHADER_VARIABLE_DESC kShaderVariableDesc[2] = {};
        pkShaderReflectionVariable->GetDesc(kShaderVariableDesc);

        D3D10_SHADER_TYPE_DESC kShaderTypeDesc[2] = {};
        pkShaderReflectionType->GetDesc(kShaderTypeDesc);

        D3DXCONSTANT_DESC& Desc = pConstantDesc[m_ConstantTableDesc.Constants++];
        Desc.Name = kShaderVariableDesc[0].Name;
        Desc.RegisterSet = D3DXRS_FLOAT4;
        Desc.RegisterIndex = kShaderVariableDesc[0].StartOffset / sizeof(__m128);
        Desc.RegisterCount = 0;
        Desc.Class = D3DXPC_VECTOR;
        Desc.Type = D3DXPT_FLOAT;
        Desc.Rows = kShaderTypeDesc[0].Rows;
        Desc.Columns = kShaderTypeDesc[0].Columns;
        Desc.Elements = kShaderTypeDesc[0].Elements;
        Desc.StructMembers = kShaderTypeDesc[0].Members;
        Desc.Bytes = kShaderVariableDesc[0].Size;
        Desc.DefaultValue = kShaderVariableDesc[0].DefaultValue;

        switch (kShaderTypeDesc[0].Class)
        {
        case D3D10_SVC_SCALAR:          Desc.Class = D3DXPC_SCALAR;         break;
        case D3D10_SVC_VECTOR:          Desc.Class = D3DXPC_VECTOR;         break;
        case D3D10_SVC_MATRIX_ROWS:     Desc.Class = D3DXPC_MATRIX_ROWS;    break;
        case D3D10_SVC_MATRIX_COLUMNS:  Desc.Class = D3DXPC_MATRIX_COLUMNS; break;
        case D3D10_SVC_OBJECT:          Desc.Class = D3DXPC_OBJECT;         break;
        case D3D10_SVC_STRUCT:          Desc.Class = D3DXPC_STRUCT;         break;
        }

        switch (kShaderTypeDesc[0].Type)
        {
        case D3D10_SVT_VOID:            Desc.Type = D3DXPT_VOID;            break;
        case D3D10_SVT_BOOL:            Desc.Type = D3DXPT_BOOL;            break;
        case D3D10_SVT_INT:             Desc.Type = D3DXPT_INT;             break;
        case D3D10_SVT_FLOAT:           Desc.Type = D3DXPT_FLOAT;           break;
        case D3D10_SVT_STRING:          Desc.Type = D3DXPT_STRING;          break;
        case D3D10_SVT_TEXTURE:         Desc.Type = D3DXPT_TEXTURE;         break;
        case D3D10_SVT_TEXTURE1D:       Desc.Type = D3DXPT_TEXTURE1D;       break;
        case D3D10_SVT_TEXTURE2D:       Desc.Type = D3DXPT_TEXTURE2D;       break;
        case D3D10_SVT_TEXTURE3D:       Desc.Type = D3DXPT_TEXTURE3D;       break;
        case D3D10_SVT_TEXTURECUBE:     Desc.Type = D3DXPT_TEXTURECUBE;     break;
        case D3D10_SVT_SAMPLER:         Desc.Type = D3DXPT_SAMPLER;         break;
        case D3D10_SVT_SAMPLER1D:       Desc.Type = D3DXPT_SAMPLER1D;       break;
        case D3D10_SVT_SAMPLER2D:       Desc.Type = D3DXPT_SAMPLER2D;       break;
        case D3D10_SVT_SAMPLER3D:       Desc.Type = D3DXPT_SAMPLER3D;       break;
        case D3D10_SVT_SAMPLERCUBE:     Desc.Type = D3DXPT_SAMPLERCUBE;     break;
        case D3D10_SVT_PIXELSHADER:     Desc.Type = D3DXPT_PIXELSHADER;     break;
        case D3D10_SVT_VERTEXSHADER:    Desc.Type = D3DXPT_VERTEXSHADER;    break;
        case D3D10_SVT_PIXELFRAGMENT:   Desc.Type = D3DXPT_PIXELFRAGMENT;   break;
        case D3D10_SVT_VERTEXFRAGMENT:  Desc.Type = D3DXPT_VERTEXFRAGMENT;  break;
        }

        switch (Desc.Class)
        {
        case D3DXPC_SCALAR:             Desc.RegisterCount = Desc.Rows;     break;
        case D3DXPC_VECTOR:             Desc.RegisterCount = Desc.Rows;     break;
        case D3DXPC_MATRIX_ROWS:        Desc.RegisterCount = Desc.Rows;     break;
        case D3DXPC_MATRIX_COLUMNS:     Desc.RegisterCount = Desc.Columns;  break;
        }

        if (Desc.Elements)
        {
            Desc.RegisterCount *= Desc.Elements;
        }
    }

    for (UINT i = 0; i < kShaderDesc[0].BoundResources; ++i)
    {
        D3D10_SHADER_INPUT_BIND_DESC kShaderInputBindDesc[2] = {};
        m_pShaderReflection->GetResourceBindingDesc(i, kShaderInputBindDesc);

        if (kShaderInputBindDesc[0].Type != D3D10_SIT_SAMPLER)
            continue;

        D3DXCONSTANT_DESC& Desc = pConstantDesc[m_ConstantTableDesc.Constants++];
        Desc.Name = kShaderInputBindDesc[0].Name;
        Desc.RegisterSet = D3DXRS_SAMPLER;
        Desc.RegisterIndex = kShaderInputBindDesc[0].BindPoint;
        Desc.RegisterCount = kShaderInputBindDesc[0].BindCount;
        Desc.Class = D3DXPC_OBJECT;
        Desc.Type = D3DXPT_SAMPLER;
        Desc.Rows = 0;
        Desc.Columns = 0;
        Desc.Elements = 0;
        Desc.StructMembers = 0;
        Desc.Bytes = 0;
        Desc.DefaultValue = 0;
    }

    m_dwBufferSize = sizeof(D3DXCONSTANT_DESC) * m_ConstantTableDesc.Constants;

    return S_OK;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::ConstantAutoAllocation(DWORD* pFunction)
{
    if (!pFunction)
        return D3DERR_INVALIDCALL;

    if (pFunction[0] != MAKEFOURCC('D','X','B','C'))
        return D3DERR_INVALIDCALL;

    struct MoveRegister
    {
        DWORD dwBeforeOffset;
        DWORD dwBefore;
        DWORD dwAfter;
        DWORD dwSize;
    };

    MoveRegister kMoveRegisters[256];
    DWORD dwMoveRegisterCount = 0;
    DWORD dwLength = pFunction[6] / sizeof(DWORD);
    for (DWORD i = 0; i < dwLength; ++i)
    {
        if (pFunction[i] != MAKEFOURCC('R','D','E','F'))
            continue;
        DWORD dwConstantBuffers = pFunction[i + 2];
        DWORD dwConstBufferOffset = pFunction[i + 3];
        DWORD dwBinaryConstBufferOffset = i + 2 + dwConstBufferOffset / sizeof(DWORD);
        if (dwBinaryConstBufferOffset >= dwLength)
            break;
        DWORD dwVariables = pFunction[dwBinaryConstBufferOffset + 1];
        DWORD dwOffset = pFunction[dwBinaryConstBufferOffset + 2];
        DWORD dwBinaryOffset = i + 2 + dwOffset / sizeof(DWORD);
        DWORD dwRegisterOffset = 0;
        for (DWORD i = 0; i < dwVariables; ++i)
        {
            DWORD dwName = pFunction[dwBinaryOffset++];
            DWORD& dwStartOffset = pFunction[dwBinaryOffset++];
            DWORD dwSize = pFunction[dwBinaryOffset++];
            DWORD dwFlags = pFunction[dwBinaryOffset++];
            DWORD dwDefaultValue = pFunction[dwBinaryOffset++];
            DWORD dwUnknown = pFunction[dwBinaryOffset++];

            if (dwStartOffset != dwRegisterOffset)
            {
                for (DWORD i = 0; i < 64; i += 16)
                {
                    kMoveRegisters[dwMoveRegisterCount].dwBeforeOffset = dwStartOffset % 16;
                    kMoveRegisters[dwMoveRegisterCount].dwBefore = i / 16 + dwStartOffset / 16;
                    kMoveRegisters[dwMoveRegisterCount].dwAfter = i / 16 + dwRegisterOffset / 16;
                    kMoveRegisters[dwMoveRegisterCount].dwSize = dwSize;
                    dwMoveRegisterCount++;
                }
                dwStartOffset = dwRegisterOffset;
            }
            dwRegisterOffset += (dwSize + 15) & ~15;
        }
        break;
    }

    if (dwMoveRegisterCount == 0)
        return D3D_OK;

    for (DWORD i = 0; i < dwLength; ++i)
    {
        if (pFunction[i] != MAKEFOURCC('S','H','D','R'))
            continue;
        DWORD dwShaderCount = pFunction[i + 3];
        DWORD dwShader = i + 2;
        for (DWORD i = 0; i < dwShaderCount; ++i)
        {
            DWORD& dwOpcode = pFunction[dwShader++];
            if ((dwOpcode & 0x7FFFF003) != 0x00208002 &&
                (dwOpcode & 0x7FFFF003) != 0x06208002)
                continue;
            if (dwOpcode & 0x80000000)
            {
                DWORD dwExtOpcode = pFunction[dwShader++];
                i += 1;
            }
            DWORD dwSlot = pFunction[dwShader++];
            DWORD& dwRegister = pFunction[dwShader++];
            i += 2;
            if (dwSlot != 0)
                continue;

            for (DWORD i = 0; i < dwMoveRegisterCount; ++i)
            {
                const MoveRegister& kMoveRegister = kMoveRegisters[dwMoveRegisterCount - i - 1];
                if (kMoveRegister.dwBefore != dwRegister)
                    continue;
                DWORD dwBeforeOffset = kMoveRegister.dwBeforeOffset;
                DWORD dwAfter = kMoveRegister.dwAfter;
                DWORD dwSize = kMoveRegister.dwSize;
                switch (dwOpcode & 0x7FFFFFFF)
                {
                case 0x00208006:    // cb[].xxxx
                case 0x00208906:    // cb[].xxyz
                case 0x00208246:    // cb[].xyzx
                case 0x00208E46:    // cb[].xyzw
                case 0x0020800A:    // cb[].x
                case 0x06208006:    // cb[r].xxxx
                case 0x06208906:    // cb[r].xxyz
                case 0x06208246:    // cb[r].xyzx
                case 0x06208E46:    // cb[r].xyzw
                case 0x0620800A:    // cb[r].x
                    if (dwBeforeOffset > 0)
                        continue;
                    dwRegister = dwAfter;
                    break;
                case 0x00208556:    // cb[].yyyy
                case 0x0020801A:    // cb[].y
                case 0x06208556:    // cb[r].yyyy
                case 0x0620801A:    // cb[r].y
                    if (dwBeforeOffset > 4)
                        continue;
                    dwRegister = dwAfter;
                    if (dwBeforeOffset == 4 && dwSize == 4)     dwOpcode &= 0xFFFFF00F; // cb[].x
                    if (dwBeforeOffset == 4 && dwSize == 8)     dwOpcode &= 0xFFFFF00F; // cb[].x
                    if (dwBeforeOffset == 4 && dwSize == 12)    dwOpcode &= 0xFFFFF00F; // cb[].x
                    break;
                case 0x00208E56:    // cb[].yyzw
                case 0x06208E56:    // cb[r].yyzw
                    if (dwBeforeOffset > 4)
                        continue;
                    dwRegister = dwAfter;
                    if (dwBeforeOffset == 4 && dwSize == 12)    dwOpcode = (0xFFFFF00F & dwOpcode) | 0x00000900; // cb[].xxyz
                    break;
                case 0x00208AA6:    // cb[].zzzz
                case 0x06208AA6:    // cb[r].zzzz
                    if (dwBeforeOffset > 8)
                        continue;
                    dwRegister = dwAfter;
                    if (dwBeforeOffset == 4 && dwSize == 8)     dwOpcode = (0xFFFFF00F & dwOpcode) | 0x00000550; // cb[].yyyy
                    if (dwBeforeOffset == 4 && dwSize == 12)    dwOpcode = (0xFFFFF00F & dwOpcode) | 0x00000550; // cb[].yyyy
                    if (dwBeforeOffset == 8 && dwSize == 4)     dwOpcode &= 0xFFFFF00F; // cb[].xxxx
                    if (dwBeforeOffset == 8 && dwSize == 8)     dwOpcode &= 0xFFFFF00F; // cb[].xxxx
                    break;
                case 0x0020802A:    // cb[].z
                case 0x0620802A:    // cb[r].z
                    if (dwBeforeOffset > 8)
                        continue;
                    dwRegister = dwAfter;
                    if (dwBeforeOffset == 4 && dwSize == 8)     dwOpcode = (0xFFFFF00F & dwOpcode) | 0x00000050; // cb[].y
                    if (dwBeforeOffset == 4 && dwSize == 12)    dwOpcode = (0xFFFFF00F & dwOpcode) | 0x00000050; // cb[].y
                    if (dwBeforeOffset == 8 && dwSize == 4)     dwOpcode &= 0xFFFFF00F; // cb[].x
                    if (dwBeforeOffset == 8 && dwSize == 8)     dwOpcode &= 0xFFFFF00F; // cb[].x
                    break;
                case 0x00208FF6:    // cb[].wwww
                case 0x0020803A:    // cb[].w
                case 0x06208FF6:    // cb[r].wwww
                case 0x0620803A:    // cb[r].w
                    if (dwBeforeOffset > 12)
                        continue;
                    dwRegister = dwAfter;
                    if (dwBeforeOffset == 4 && dwSize == 12)    dwOpcode &= 0xFFFFFAAF; // cb[].z
                    if (dwBeforeOffset == 8 && dwSize == 8)     dwOpcode &= 0xFFFFF55F; // cb[].y
                    if (dwBeforeOffset == 8 && dwSize == 12)    dwOpcode &= 0xFFFFF55F; // cb[].y
                    if (dwBeforeOffset == 12 && dwSize == 4)    dwOpcode &= 0xFFFFF00F; // cb[].x
                    break;
                default:
#if defined(_DEBUG)
                    char debug[256];
                    snprintf(debug, 256, "%d : %08x Unfinished\n", dwShader, dwOpcode);
                    OutputDebugStringA(debug);
#endif
                    break;
                }
                break;
            }
        }
        break;
    }
    CalculateDXBCChecksum(pFunction, pFunction[6], &pFunction[1]);

    return D3D_OK;
}
//------------------------------------------------------------------------------
HRESULT CConstantTable::TextureReorderFromSampler(DWORD* pFunction)
{
    if (!pFunction)
        return D3DERR_INVALIDCALL;

    if (pFunction[0] != MAKEFOURCC('D','X','B','C'))
        return D3DERR_INVALIDCALL;

    const char* apcSamplers[16] = {};
    DWORD adwReorder[16] = {};
    bool bReorder = false;

    DWORD dwLength = pFunction[6] / sizeof(DWORD);
    for (DWORD i = 0; i < dwLength; ++i)
    {
        if (pFunction[i] != MAKEFOURCC('R','D','E','F'))
            continue;
        DWORD dwBoundResources = pFunction[i + 4];
        DWORD dwBoundResourceOffset = pFunction[i + 5];
        DWORD dwBinaryBoundResourceOffset = i + 2 + dwBoundResourceOffset / sizeof(DWORD);
        if (dwBinaryBoundResourceOffset >= dwLength)
            break;

        // Sampler
        dwBinaryBoundResourceOffset = i + 2 + dwBoundResourceOffset / sizeof(DWORD);
        for (DWORD j = 0; j < dwBoundResources; ++j)
        {
            DWORD dwNameOffset = pFunction[dwBinaryBoundResourceOffset++];
            DWORD dwType = pFunction[dwBinaryBoundResourceOffset++];
            DWORD dwReturnType = pFunction[dwBinaryBoundResourceOffset++];
            DWORD dwDimension = pFunction[dwBinaryBoundResourceOffset++];
            DWORD dwNumSamples = pFunction[dwBinaryBoundResourceOffset++];
            DWORD dwBindPoint = pFunction[dwBinaryBoundResourceOffset++];
            DWORD dwBindCount = pFunction[dwBinaryBoundResourceOffset++];
            DWORD dwFlags = pFunction[dwBinaryBoundResourceOffset++];

            if (dwType != D3D10_SIT_SAMPLER)
                continue;
            if (dwBindPoint >= 16)
                continue;
            const char* pcName = (char*)&pFunction[i + 2] + dwNameOffset;
            apcSamplers[dwBindPoint] = pcName;
        }

        // Texture
        dwBinaryBoundResourceOffset = i + 2 + dwBoundResourceOffset / sizeof(DWORD);
        for (DWORD j = 0; j < dwBoundResources; ++j)
        {
            DWORD dwNameOffset = pFunction[dwBinaryBoundResourceOffset++];
            DWORD dwType = pFunction[dwBinaryBoundResourceOffset++];
            DWORD dwReturnType = pFunction[dwBinaryBoundResourceOffset++];
            DWORD dwDimension = pFunction[dwBinaryBoundResourceOffset++];
            DWORD dwNumSamples = pFunction[dwBinaryBoundResourceOffset++];
            DWORD& dwBindPoint = pFunction[dwBinaryBoundResourceOffset++];
            DWORD dwBindCount = pFunction[dwBinaryBoundResourceOffset++];
            DWORD dwFlags = pFunction[dwBinaryBoundResourceOffset++];

            if (dwType != D3D10_SIT_TEXTURE)
                continue;
            if (dwBindPoint >= 16)
                continue;
            const char* pcName = (char*)&pFunction[i + 2] + dwNameOffset;
            for (DWORD i = 0; i < 16; ++i)
            {
                if (apcSamplers[i] == nullptr)
                    continue;
                if (strcmp(apcSamplers[i], pcName) != 0)
                    continue;
                if (dwBindPoint != i)
                    bReorder = true;
                adwReorder[dwBindPoint] = i;
                dwBindPoint = i;
                break;
            }
        }
    }

    if (bReorder == false)
        return D3D_OK;

    for (DWORD i = 0; i < dwLength; ++i)
    {
        if (pFunction[i] != MAKEFOURCC('S','H','D','R'))
            continue;
        DWORD dwShaderCount = pFunction[i + 3];
        DWORD dwShader = i + 2;
        for (DWORD i = 0; i < dwShaderCount; ++i)
        {
            DWORD dwOpcode = pFunction[dwShader++];
            switch (dwOpcode)
            {
            case 0x00107000:
            case 0x00107E46:
                DWORD& dwBindPount = pFunction[dwShader++];
                if (dwBindPount < 16)
                {
                    dwBindPount = adwReorder[dwBindPount];
                }
                ++i;
                break;
            }
        }
        break;
    }
    CalculateDXBCChecksum(pFunction, pFunction[6], &pFunction[1]);

    return D3D_OK;
}
//------------------------------------------------------------------------------
extern "C" __declspec(dllexport)
HRESULT STDMETHODCALLTYPE D3D9On11GetShaderConstantTable(DWORD* pFunction, LPD3DXCONSTANTTABLE* ppConstantTable)
{
    if (!pFunction)
        return D3DERR_INVALIDCALL;

    if (!ppConstantTable)
        return D3DERR_INVALIDCALL;

    ComPtr<CConstantTable> pTable = new CConstantTable;
    if (!pTable)
        return E_OUTOFMEMORY;

    if (FAILED(pTable->ConstantAutoAllocation(pFunction)))
        return D3DERR_INVALIDCALL;

    if (FAILED(pTable->TextureReorderFromSampler(pFunction)))
        return D3DERR_INVALIDCALL;

    if (FAILED(pTable->Initialize(pFunction)))
        return D3DERR_INVALIDCALL;

    pTable->AddRef();
    (*ppConstantTable) = (LPD3DXCONSTANTTABLE)pTable.ref();

    return D3D_OK;
}
//------------------------------------------------------------------------------
