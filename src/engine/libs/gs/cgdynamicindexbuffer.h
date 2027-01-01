#pragma once

#include "engine/libs/gs/cgindexbuffer.h"
#include "engine/libs/gs/cgrawindexbuffer.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CGIndexBuffer; }
namespace NRadEngine {
class CGDynamicIndexBuffer {
public:
    ::NRadEngine::CGRawIndexBuffer raw;
    ::NRadEngine::CGIndexBuffer ib;
    CGDynamicIndexBuffer() {}
    ~CGDynamicIndexBuffer() {}
    void Initialize(::NRadEngine::CGIndexBuffer::EIndexSize, unsigned __int64, unsigned int, ::NRadEngine::CSymbol64, ::NRadEngine::CAllocator &, void *);
    void Shutdown(::NRadEngine::CSymbol64);
    ::NRadEngine::CGIndexBuffer & IB();
    const ::NRadEngine::CGIndexBuffer & IB() const;
    void *Map();
    void Unmap();
};
}
static_assert(sizeof(::NRadEngine::CGDynamicIndexBuffer) == 72, "sizeof NRadEngine::CGDynamicIndexBuffer");
static_assert(offsetof(::NRadEngine::CGDynamicIndexBuffer, raw) == 0, "offsetof NRadEngine::CGDynamicIndexBuffer::raw");
static_assert(offsetof(::NRadEngine::CGDynamicIndexBuffer, ib) == 48, "offsetof NRadEngine::CGDynamicIndexBuffer::ib");

namespace NRadEngine {
inline void CGDynamicIndexBuffer::Initialize(CGIndexBuffer::EIndexSize size, unsigned __int64 numindices, unsigned int access, CSymbol64 name, CAllocator &allocator, void *data)
{
    raw.Initialize((CGRawIndexBuffer::EIndexSize)size, numindices, access, name, data, 0, allocator);
    ib.Bind(&raw, 0, numindices, 0);
}
inline void CGDynamicIndexBuffer::Shutdown(CSymbol64 name)
{
    ib.Unbind();
    raw.Shutdown(name);
}
}

inline ::NRadEngine::CGIndexBuffer & NRadEngine::CGDynamicIndexBuffer::IB() { return ib; }
inline const ::NRadEngine::CGIndexBuffer & NRadEngine::CGDynamicIndexBuffer::IB() const { return ib; }

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
