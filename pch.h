//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#pragma once

#if defined(__clang__)
#pragma clang diagnostic ignored "-Wswitch"
#endif

#define _CRT_SECURE_NO_WARNINGS
#define WIN32_LEAN_AND_MEAN
#define Direct3DCreate9 Direct3DCreate9_unused
#define Direct3DCreate9Ex Direct3DCreate9Ex_unused
#include <d3d9.h>
#undef Direct3DCreate9
#undef Direct3DCreate9Ex

typedef struct D3D11_TIMESTAMP_DISJOINT {
    UINT64 Frequency;
    BOOL Disjoint;
} D3D11_TIMESTAMP_DISJOINT;

#include <intrin.h>
#include <xmmintrin.h>
#define _mm_loadu_ps(a) _mm_loadu_ps((float*)a)
#define _mm_storeu_ps(a, b) _mm_storeu_ps((float*)a, b)

#include "draft/retain_ptr"

template<class T>
struct retain_traits
{
    static void increment(T* ptr) { if (ptr) ptr->AddRef(); }
    static void decrement(T* ptr) { if (ptr) ptr->Release(); }
    static long use_count(T* ptr) { return 0; }
};

template<class T>
using ComPtr = std::retain_ptr<T, retain_traits<T> >;

template<class A, class B>
struct Duo { A left; B right; };

template<class A, class B, class C>
struct Trio : public Duo<A, C> { B middle; };

interface DECLSPEC_UUID("1bc6ea02-ef36-464f-bf0c-21ca39e5168a") IDXGIFactory4;
interface DECLSPEC_UUID("b1ea4862-778a-4a1d-956a-26d3cc1f8516") IDirect3DDevice9On11;

#define D3DFMT_INTZ D3DFORMAT(MAKEFOURCC('I','N','T','Z'))
#define D3DFMT_NULL D3DFORMAT(MAKEFOURCC('N','U','L','L'))

extern "C" void CalculateDXBCChecksum(const DWORD* pData, DWORD dwSize, DWORD dwHash[4]);
extern "C" const DWORD copyVertexShader[];
extern "C" const DWORD copyPixelShader[];

#undef IID_PPV_ARGS
#define IID_PPV_ARGS(ppType) __uuidof(decltype(**ppType)), IID_PPV_ARGS_Helper(ppType)

#pragma const_seg(".rdata$uuid")
template<class T> inline REFIID ___uuidof() { return __uuidof(T); }
#define __uuidof(v) ___uuidof<v>()
#pragma const_seg()
