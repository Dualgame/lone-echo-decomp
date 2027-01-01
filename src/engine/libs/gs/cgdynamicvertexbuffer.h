#pragma once

#include "engine/libs/gs/cgrawvertexbuffer.h"
#include "engine/libs/gs/cgvertexbuffer.h"
#include <stddef.h>
namespace NRadEngine { class CGVertexFormat; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CGVertexBuffer; }
namespace NRadEngine {
class CGDynamicVertexBuffer {
public:
    ::NRadEngine::CGRawVertexBuffer raw;
    ::NRadEngine::CGVertexBuffer vb;
    CGDynamicVertexBuffer() {}
    ~CGDynamicVertexBuffer();
    void Initialize(const CGVertexFormat &format, unsigned __int64 numverts, unsigned int access, CSymbol64 name, CAllocator &allocator, void *data)
    {
        raw.Initialize(format.VertexSize(0) * numverts, access, 0, name, data, 0, allocator);
        vb.Bind(format, &raw, 0, numverts, 0);
    }
    void Shutdown(CSymbol64 name)
    {
        vb.Unbind();
        raw.Shutdown(name);
    }
    ::NRadEngine::CGVertexBuffer & VB();
    const ::NRadEngine::CGVertexBuffer & VB() const;
    void *Map();
    void Unmap();
};
}
static_assert(sizeof(::NRadEngine::CGDynamicVertexBuffer) == 424, "sizeof NRadEngine::CGDynamicVertexBuffer");
static_assert(offsetof(::NRadEngine::CGDynamicVertexBuffer, raw) == 0, "offsetof NRadEngine::CGDynamicVertexBuffer::raw");
static_assert(offsetof(::NRadEngine::CGDynamicVertexBuffer, vb) == 48, "offsetof NRadEngine::CGDynamicVertexBuffer::vb");

namespace NRadEngine {
inline CGDynamicVertexBuffer::~CGDynamicVertexBuffer() {}
}

namespace NRadEngine {
}

namespace NRadEngine {
}

inline ::NRadEngine::CGVertexBuffer & NRadEngine::CGDynamicVertexBuffer::VB() { return vb; }
inline const ::NRadEngine::CGVertexBuffer & NRadEngine::CGDynamicVertexBuffer::VB() const { return vb; }

#include "engine/libs/essentials/csymbol64.h"
