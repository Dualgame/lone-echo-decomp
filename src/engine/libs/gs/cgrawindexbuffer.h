#pragma once

#include "engine/libs/gs/cgbuffer.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SGIndexBuffer; }
namespace NRadEngine {
class CGRawIndexBuffer {
public:
    enum EIndexSize : int { eU16 = 2, eU32 = 4 };
    ::NRadEngine::CGBuffer buffer;
    CGRawIndexBuffer();
    ~CGRawIndexBuffer();
    void Initialize(::NRadEngine::CGRawIndexBuffer::EIndexSize, unsigned __int64, unsigned int, ::NRadEngine::CSymbol64, void *, unsigned int, ::NRadEngine::CAllocator &);
    void Shutdown(::NRadEngine::CSymbol64);
    void *Map(unsigned __int64);
    void Unmap();
    unsigned __int64 Count() const;
    unsigned __int64 Size() const;
    ::NRadEngine::CGRawIndexBuffer::EIndexSize ElemSize() const;
    unsigned int Dynamic() const;
    ::NRadEngine::SGIndexBuffer Internal() const;
};
}
static_assert(sizeof(::NRadEngine::CGRawIndexBuffer) == 48, "sizeof NRadEngine::CGRawIndexBuffer");
static_assert(offsetof(::NRadEngine::CGRawIndexBuffer, buffer) == 0, "offsetof NRadEngine::CGRawIndexBuffer::buffer");

namespace NRadEngine {
inline SGIndexBuffer CGRawIndexBuffer::Internal() const { return buffer.IndexBuffer(); }
}

#include "engine/libs/gs/cgbuffer.h"
namespace NRadEngine { inline CGRawIndexBuffer::EIndexSize CGRawIndexBuffer::ElemSize() const { return (EIndexSize)buffer.IndexBufferType(); } }

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CGRawIndexBuffer::CGRawIndexBuffer() {}

inline unsigned __int64 NRadEngine::CGRawIndexBuffer::Count() const { return buffer.NumElements(); }
inline unsigned __int64 NRadEngine::CGRawIndexBuffer::Size() const { return buffer.Size(); }
