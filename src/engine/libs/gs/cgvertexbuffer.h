#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgvbbinding.h"
#include "engine/libs/gs/data/cgvertexformat.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { class CGVertexFormat; }
namespace NRadEngine { class CGRawVertexBuffer; }
namespace NRadEngine { struct SGVertexBuffer; }
namespace NRadEngine { class CGVBBinding; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine {
class CGVertexBuffer {
public:
    ::NRadEngine::CGVertexFormat format;
    ::NRadEngine::SGVertexBuffer buffers[4];
    ::NRadEngine::CGVBBinding binding;
    unsigned int offsets[4];
    unsigned int counts[4];
    unsigned int start;
    ::NRadEngine::SPad<4> padding;
    CGVertexBuffer();
    CGVertexBuffer(unsigned int);
    void Bind(const ::NRadEngine::CGVertexFormat &, const ::NRadEngine::CGRawVertexBuffer *, unsigned __int64, unsigned __int64, unsigned __int64);
    void Bind(const ::NRadEngine::CGVertexFormat &, const ::NRadEngine::CGRawVertexBuffer * *, unsigned __int64 *, unsigned __int64 *, unsigned __int64);
    void Bind(const ::NRadEngine::CGVertexFormat &, ::NRadEngine::SGVertexBuffer *, unsigned __int64 *, unsigned __int64 *, unsigned __int64);
    void Bind(unsigned __int64);
    void Unbind();
    unsigned __int64 Offset(unsigned __int64) const;
    unsigned __int64 Count(unsigned __int64) const;
    unsigned __int64 StartVertex() const;
    const ::NRadEngine::CGVertexFormat & Format() const;
    ::NRadEngine::SGVertexBuffer RawBuffer(unsigned __int64) const;
    const ::NRadEngine::CGVBBinding & Binding() const;
    void SetOffset(unsigned __int64, unsigned __int64);
    void SetStartVertex(unsigned __int64);
    void SetRawBuffer(const ::NRadEngine::CGRawVertexBuffer *, unsigned __int64);
    void SetRawBuffer(::NRadEngine::SGVertexBuffer, unsigned __int64);
    void SetFormat(const ::NRadEngine::CGVertexFormat &);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CGVertexBuffer) == 376, "sizeof NRadEngine::CGVertexBuffer");
static_assert(offsetof(::NRadEngine::CGVertexBuffer, format) == 0, "offsetof NRadEngine::CGVertexBuffer::format");
static_assert(offsetof(::NRadEngine::CGVertexBuffer, buffers) == 296, "offsetof NRadEngine::CGVertexBuffer::buffers");
static_assert(offsetof(::NRadEngine::CGVertexBuffer, binding) == 328, "offsetof NRadEngine::CGVertexBuffer::binding");
static_assert(offsetof(::NRadEngine::CGVertexBuffer, offsets) == 336, "offsetof NRadEngine::CGVertexBuffer::offsets");
static_assert(offsetof(::NRadEngine::CGVertexBuffer, counts) == 352, "offsetof NRadEngine::CGVertexBuffer::counts");
static_assert(offsetof(::NRadEngine::CGVertexBuffer, start) == 368, "offsetof NRadEngine::CGVertexBuffer::start");
static_assert(offsetof(::NRadEngine::CGVertexBuffer, padding) == 372, "offsetof NRadEngine::CGVertexBuffer::padding");
namespace NRadEngine {
inline CGVertexBuffer::CGVertexBuffer() {
    Unbind();
}
}

namespace NRadEngine {
inline void CGVertexBuffer::Unbind() {
    format.Reset();
    for (unsigned __int64 i = 0; i < 4; ++i) {
        buffers[i] = SGVertexBuffer();
        offsets[i] = 0;
        counts[i] = 0;
    }
}
}

inline NRadEngine::CGVertexBuffer::CGVertexBuffer(unsigned int uninitialized) : format(uninitialized), padding(0) { counts[0] = 0; }

inline const NRadEngine::CGVertexFormat &NRadEngine::CGVertexBuffer::Format() const { return format; }
inline NRadEngine::SGVertexBuffer NRadEngine::CGVertexBuffer::RawBuffer(unsigned __int64 slot) const { RAD_ASSERT(slot < 4); return buffers[slot]; }
inline unsigned __int64 NRadEngine::CGVertexBuffer::Offset(unsigned __int64 slot) const { RAD_ASSERT(slot < 4); return offsets[slot]; }
inline unsigned __int64 NRadEngine::CGVertexBuffer::Count(unsigned __int64 slot) const { RAD_ASSERT(slot < 4); return counts[slot]; }

#include "gs/cgrawvertexbuffer.h"
namespace NRadEngine {
inline void CGVertexBuffer::Bind(const CGVertexFormat &fmt, const CGRawVertexBuffer *vbuffer, unsigned __int64 voffset, unsigned __int64 vertcount, unsigned __int64 startvertex) {
    SGVertexBuffer vbuffers[4];
    vbuffers[0] = vbuffer->Internal();
    unsigned __int64 offsets[4] = { voffset, 0, 0, 0 };
    unsigned __int64 counts[4] = { vertcount, 0, 0, 0 };
    Bind(fmt, vbuffers, offsets, counts, startvertex);
}
}

namespace NRadEngine {
inline void CGVertexBuffer::Bind(const CGVertexFormat &fmt, SGVertexBuffer *buffers_, unsigned __int64 *offsets_, unsigned __int64 *counts_, unsigned __int64 first) {
    format = fmt;
    start = (unsigned int)first;
    for (unsigned __int64 i = 0; i < 4; ++i) {
        buffers[i] = buffers_[i];
        offsets[i] = (unsigned int)offsets_[i];
        counts[i] = (unsigned int)counts_[i];
    }
    binding.Bind(format, buffers, offsets_, counts_);
}
}

inline void NRadEngine::CGVertexBuffer::SetFormat(const ::NRadEngine::CGVertexFormat &a0) { format = a0; }
inline unsigned __int64 NRadEngine::CGVertexBuffer::StartVertex() const { return start; }
