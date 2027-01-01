#pragma once

#include "engine/libs/presence/ccachedtarget.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctablext.h"
#include <stddef.h>
namespace NRadEngine { class CInputContext; }
namespace NRadEngine { class CInputBinding; }
namespace NRadEngine {
class CInputContextStack {
public:
    ::NRadEngine::CTableXT<::NRadEngine::CCachedTarget<::NRadEngine::CInputContext> > contextstack;
protected:
    void InitializeContextAtDepth(__int64);
    void ButtonPassThroughToDepth(const ::NRadEngine::CFixedTable<::NRadEngine::CInputBinding,32> &, __int64, unsigned int &) const;
public:
    CInputContextStack() : contextstack(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())) {}
    ~CInputContextStack() { contextstack.Reset(); }
    void InitializeStack();
    void Setup(const ::NRadEngine::CMemParmsT<unsigned __int64> &);
    void PushContext(::NRadEngine::CInputContext *);
    void PopContext(::NRadEngine::CInputContext *);
    unsigned int CanReadValue(::NRadEngine::CInputContext *, const ::NRadEngine::CFixedTable<::NRadEngine::CInputBinding,32> &) const;
};
}
static_assert(sizeof(::NRadEngine::CInputContextStack) == 56, "sizeof NRadEngine::CInputContextStack");
static_assert(offsetof(::NRadEngine::CInputContextStack, contextstack) == 0, "offsetof NRadEngine::CInputContextStack::contextstack");

namespace NRadEngine {
}

namespace NRadEngine {
}
