#pragma once

#include "engine/libs/gs/cgbuffer.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SGVertexBuffer; }
namespace NRadEngine {
class CGRawVertexBuffer {
public:
    ::NRadEngine::CGBuffer buffer;
    CGRawVertexBuffer();
    ~CGRawVertexBuffer();
    void Initialize(unsigned __int64, unsigned int, unsigned int, ::NRadEngine::CSymbol64, void *, unsigned int, ::NRadEngine::CAllocator &);
    void Shutdown(::NRadEngine::CSymbol64);
    void *Map(unsigned __int64);
    void Unmap();
    unsigned __int64 Size() const;
    unsigned int Dynamic() const;
    ::NRadEngine::SGVertexBuffer Internal() const;
};
}
static_assert(sizeof(::NRadEngine::CGRawVertexBuffer) == 48, "sizeof NRadEngine::CGRawVertexBuffer");
static_assert(offsetof(::NRadEngine::CGRawVertexBuffer, buffer) == 0, "offsetof NRadEngine::CGRawVertexBuffer::buffer");

inline NRadEngine::CGRawVertexBuffer::CGRawVertexBuffer() {}

namespace NRadEngine {
inline SGVertexBuffer CGRawVertexBuffer::Internal() const { return buffer.VertexBuffer(); }
}

inline unsigned __int64 NRadEngine::CGRawVertexBuffer::Size() const { return buffer.Size(); }
