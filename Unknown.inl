//------------------------------------------------------------------------------
// Copyright © 2023 X-LEGEND Entertainment Co., Ltd. All Rights Reserved.
//
// Use of this source code is governed by an MIT-style
// license that can be found in the LICENSE file or at
// https://opensource.org/licenses/MIT.
//------------------------------------------------------------------------------
#include "pch.h"
#include "Unknown.h"

//------------------------------------------------------------------------------
template<class T>
HRESULT Unknown<T>::QueryInterface(REFIID riid, void** ppvObj)
{
    if (riid == __uuidof(IUnknown))
    {
        this->AddRef();
        (*ppvObj) = this;
        return S_OK;
    }

    return E_NOINTERFACE;
}
//------------------------------------------------------------------------------
template<class T>
ULONG Unknown<T>::AddRef()
{
    ULONG ref = _InterlockedIncrement(&this->ref);
    return ref;
}
//------------------------------------------------------------------------------
template<class T>
ULONG Unknown<T>::Release()
{
    ULONG ref = _InterlockedDecrement(&this->ref);
    if (ref == 0)
        delete this;
    return ref;
}
//------------------------------------------------------------------------------
