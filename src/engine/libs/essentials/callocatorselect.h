#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "essentials/cmemorycontext.h"

namespace NRadEngine {

class CAllocatorSelect {
public:
    CAllocator *previous;
    CAllocatorSelect(CAllocator *mspace) : previous(CMemoryContext::CurrentPtr()) {
        RAD_ASSERT(mspace);
        CMemoryContext::SetCurrent(mspace);
    }
    ~CAllocatorSelect() {
        CMemoryContext::SetCurrent(previous);
    }
    CAllocator *Previous() const { return previous; }
};
static_assert(sizeof(::NRadEngine::CAllocatorSelect) == 8, "sizeof NRadEngine::CAllocatorSelect");

class CSystemAllocatorSelect : public CAllocatorSelect {
public:
    CSystemAllocatorSelect() : CAllocatorSelect(&CMemoryContext::System()) {}
};
static_assert(sizeof(::NRadEngine::CSystemAllocatorSelect) == 8, "sizeof NRadEngine::CSystemAllocatorSelect");

}
