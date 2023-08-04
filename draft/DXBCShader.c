//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "dxsdk/d3d10TokenizedProgramFormat.hpp"

#define _DXBC                                   0x43425844
#define _ISGN                                   0x4e475349
#define _OSGN                                   0x4e47534f
#define _SHDR                                   0x52444853
#define _POSITION                               0x49534f50, 0x4e4f4954, 0x00000000
#define _TEXCOORD                               0x43584554, 0x44524f4f, 0x00000000
#define _SV_POSITION                            0x505f5653, 0x5449534f, 0x004e4f49
#define _SV_TARGET                              0x545f5653, 0x45475241, 0x00000054
#define _SV_VERTEXID                            0x565F5653, 0x45545245, 0x00444958
#define D3D10_SB_4_COMPONENT_XYXX               ((D3D10_SB_4_COMPONENT_X << 0) | (D3D10_SB_4_COMPONENT_Y << 2) | (D3D10_SB_4_COMPONENT_X << 4) | (D3D10_SB_4_COMPONENT_X << 6))
#define D3D10_SB_4_COMPONENT_XYZW               ((D3D10_SB_4_COMPONENT_X << 0) | (D3D10_SB_4_COMPONENT_Y << 2) | (D3D10_SB_4_COMPONENT_Z << 4) | (D3D10_SB_4_COMPONENT_W << 6))
#define D3D10_SB_4_COMPONENT_ZWZZ               ((D3D10_SB_4_COMPONENT_Z << 0) | (D3D10_SB_4_COMPONENT_W << 2) | (D3D10_SB_4_COMPONENT_Z << 4) | (D3D10_SB_4_COMPONENT_Z << 6))
#define D3D10_SB_OPERAND_4_COMPONENT_MASK_XY    (D3D10_SB_OPERAND_4_COMPONENT_MASK_X | D3D10_SB_OPERAND_4_COMPONENT_MASK_Y)
#define D3D10_SB_OPERAND_4_COMPONENT_MASK_XYZ   (D3D10_SB_OPERAND_4_COMPONENT_MASK_XY | D3D10_SB_OPERAND_4_COMPONENT_MASK_Z)
#define D3D10_SB_OPERAND_4_COMPONENT_MASK_XYZW  (D3D10_SB_OPERAND_4_COMPONENT_MASK_XYZ | D3D10_SB_OPERAND_4_COMPONENT_MASK_W)
#define D3D10_SB_OPERAND_4_COMPONENT_MASK_ZW    (D3D10_SB_OPERAND_4_COMPONENT_MASK_Z | D3D10_SB_OPERAND_4_COMPONENT_MASK_W)
#define D3D10_SB_RETURN_TYPE_FLOAT4             ((D3D10_SB_RETURN_TYPE_FLOAT << 0) | (D3D10_SB_RETURN_TYPE_FLOAT << 4) | (D3D10_SB_RETURN_TYPE_FLOAT << 8) | (D3D10_SB_RETURN_TYPE_FLOAT << 12))
#define _VER(type, major, minor)                ENCODE_D3D10_SB_TOKENIZED_PROGRAM_VERSION_TOKEN(D3D10_SB_ ## type, major, minor)
#define _OP(opcode, length)                     (D3D10_SB_OPCODE_ ## opcode | ENCODE_D3D10_SB_TOKENIZED_INSTRUCTION_LENGTH(length))
#define _OPDIM(opcode, length, dim)             (_OP(opcode, length) | ENCODE_D3D10_SB_RESOURCE_DIMENSION(D3D10_SB_RESOURCE_DIMENSION_ ## dim))
#define _OPINT(opcode, length, int)             (_OP(opcode, length) | ENCODE_D3D10_SB_INPUT_INTERPOLATION_MODE(D3D10_SB_INTERPOLATION_ ## int))
#define _0(index, reg)                          ENCODE_D3D10_SB_OPERAND_INDEX_DIMENSION(D3D10_SB_OPERAND_INDEX_ ## index) | \
                                                ENCODE_D3D10_SB_OPERAND_TYPE(D3D10_SB_OPERAND_TYPE_ ## reg) | \
                                                ENCODE_D3D10_SB_OPERAND_NUM_COMPONENTS(D3D10_SB_OPERAND_0_COMPONENT)
#define _1(index, reg)                          ENCODE_D3D10_SB_OPERAND_INDEX_DIMENSION(D3D10_SB_OPERAND_INDEX_ ## index) | \
                                                ENCODE_D3D10_SB_OPERAND_TYPE(D3D10_SB_OPERAND_TYPE_ ## reg) | \
                                                ENCODE_D3D10_SB_OPERAND_NUM_COMPONENTS(D3D10_SB_OPERAND_1_COMPONENT)
#define _4MM(index, reg, mask)                  ENCODE_D3D10_SB_OPERAND_INDEX_DIMENSION(D3D10_SB_OPERAND_INDEX_ ## index) | \
                                                ENCODE_D3D10_SB_OPERAND_TYPE(D3D10_SB_OPERAND_TYPE_ ## reg) | \
                                                D3D10_SB_OPERAND_4_COMPONENT_MASK_ ## mask | \
                                                ENCODE_D3D10_SB_OPERAND_4_COMPONENT_SELECTION_MODE(D3D10_SB_OPERAND_4_COMPONENT_MASK_MODE) | \
                                                ENCODE_D3D10_SB_OPERAND_NUM_COMPONENTS(D3D10_SB_OPERAND_4_COMPONENT)
#define _4M(index, reg)                         _4MM(index, reg, XYZW)
#define _4SS(index, reg, swizzle)               ENCODE_D3D10_SB_OPERAND_INDEX_DIMENSION(D3D10_SB_OPERAND_INDEX_ ## index) | \
                                                ENCODE_D3D10_SB_OPERAND_TYPE(D3D10_SB_OPERAND_TYPE_ ## reg) | \
                                                (D3D10_SB_4_COMPONENT_ ## swizzle << D3D10_SB_OPERAND_4_COMPONENT_SWIZZLE_SHIFT) | \
                                                ENCODE_D3D10_SB_OPERAND_4_COMPONENT_SELECTION_MODE(D3D10_SB_OPERAND_4_COMPONENT_SWIZZLE_MODE) | \
                                                ENCODE_D3D10_SB_OPERAND_NUM_COMPONENTS(D3D10_SB_OPERAND_4_COMPONENT)
#define _4SI(index, reg, swizzle)               ENCODE_D3D10_SB_OPERAND_INDEX_REPRESENTATION(D3D10_SB_OPERAND_INDEX_1D, D3D10_SB_OPERAND_INDEX_RELATIVE) | \
                                                _4SS(index, reg, swizzle)
#define _4S(index, reg)                         _4SS(index, reg, XYZW)


//------------------------------------------------------------------------------
const unsigned int copyVertexShader[] =
{
    _DXBC, 0x841ee680, 0x90cad3c5, 0xb1a31a95, 0xca6a37bc,
    0x00000001, 0x000001e8, 3,
    0x0000002c, 0x00000060, 0x00000b8,
    _ISGN, 0x0000002C, 1, 0x00000008,
    0x00000020, 0, 6, 1, 0, 0x0101,
    _SV_VERTEXID,
    _OSGN, 0x00000050, 2, 0x00000008,
    0x00000038, 0, 1, 3, 0, 0x000f,
    0x00000044, 0, 0, 3, 1, 0x0c03,
    _SV_POSITION,
    _TEXCOORD,
    _SHDR, 0x00000128, _VER(VERTEX_SHADER, 4, 0), 0x0000004A,
    _OP(DCL_INPUT_SGV, 4), _4MM(1D, INPUT, X), 0, 6,                                                                    // dcl_input_sgv v0.x
    _OP(DCL_OUTPUT_SIV, 4), _4M(1D, OUTPUT), 0, 1,                                                                      // dcl_output_siv o0.xyzw
    _OP(DCL_OUTPUT, 3), _4MM(1D, OUTPUT, XY), 1,                                                                        // dcl_output o1.xy
    _OP(DCL_TEMPS, 2), 1,                                                                                               // dcl_temps 1
    _OP(DCL_INDEXABLE_TEMP, 4), 0, 3, 4,                                                                                // dcl_indexableTemp x0[3], 4
    _OP(MOV, 9), _4M(2D, INDEXABLE_TEMP), 0, 0, _4M(0D, IMMEDIATE32), 0xbf800000, 0xc0400000, 0x00000000, 0x40000000,   // mov x0[0].xyzw, l(-1,-3,0,2)
    _OP(MOV, 9), _4M(2D, INDEXABLE_TEMP), 0, 1, _4M(0D, IMMEDIATE32), 0xbf800000, 0x3f800000, 0x00000000, 0x00000000,   // mov x0[1].xyzw, l(-1,1,0,0)
    _OP(MOV, 9), _4M(2D, INDEXABLE_TEMP), 0, 2, _4M(0D, IMMEDIATE32), 0x40400000, 0x3f800000, 0x40000000, 0x00000000,   // mov x0[2].xyzw, l(3,1,2,0)
    _OP(MOV, 5), _4MM(1D, TEMP, X), 0, _4SS(1D, INPUT, X), 0,                                                           // mov r0.x, v0.x
    _OP(MOV, 7), _4MM(1D, OUTPUT, XY), 0, _4SI(2D, INDEXABLE_TEMP, XYXX), 0, _4SS(1D, TEMP, X), 0,                      // mov o0.xy, x0[r0.x + 0].xyxx
    _OP(MOV, 7), _4MM(1D, OUTPUT, XY), 1, _4SI(2D, INDEXABLE_TEMP, ZWZZ), 0, _4SS(1D, TEMP, X), 0,                      // mov o1.xy, x0[r0.x + 0].zwzz
    _OP(MOV, 8), _4MM(1D, OUTPUT, ZW), 0, _4M(0D, IMMEDIATE32), 0x00000000, 0x00000000, 0x00000000, 0x3f800000,         // mov o0.zw, l(0,0,0,1)
    _OP(RET, 1)                                                                                                         // ret
};
//------------------------------------------------------------------------------
const unsigned int copyPixelShader[] =
{
    _DXBC, 0x01b5f06a, 0x8baffead, 0x6b892af2, 0xe7900ecd,
    0x00000001, 0x0000012c, 3,
    0x0000002c, 0x00000084, 0x000000b8,
    _ISGN, 0x00000050, 2, 0x00000008,
    0x00000038, 0, 1, 3, 0, 0x000f,
    0x00000044, 0, 0, 3, 1, 0x0303,
    _SV_POSITION,
    _TEXCOORD,
    _OSGN, 0x0000002c, 1, 0x00000008,
    0x00000020, 0, 0, 3, 0, 0x000f,
    _SV_TARGET,
    _SHDR, 0x0000006c, _VER(PIXEL_SHADER, 4, 0), 0x0000001b,
    _OP(DCL_SAMPLER, 3), _0(1D, SAMPLER), D3D10_SB_SAMPLER_MODE_DEFAULT,                                                                // dcl_sampler s0, mode_default
    _OPDIM(DCL_RESOURCE, 4, TEXTURE2D), _0(1D, RESOURCE), 0, D3D10_SB_RETURN_TYPE_FLOAT4,                                               // dcl_resource_texture2d(float,float,float,float) t0
    _OPINT(DCL_INPUT_PS, 3, LINEAR), _4MM(1D, INPUT, XY), 1,                                                                            // dcl_input_ps linear v1.xy
    _OP(DCL_OUTPUT, 3), _4M(1D, OUTPUT), 0,                                                                                             // dcl_output o0.xyzw
    _OP(SAMPLE_L, 11), _4M(1D, OUTPUT), 0, _4SS(1D, INPUT, XYXX), 1, _4S(1D, RESOURCE), 0, _0(1D, SAMPLER), 0, _1(0D, IMMEDIATE32), 0,  // sample o0.xyzw, v1.xyxx, t0.xyzw, s0, l(0)
    _OP(RET, 1)                                                                                                                         // ret
};
//------------------------------------------------------------------------------
