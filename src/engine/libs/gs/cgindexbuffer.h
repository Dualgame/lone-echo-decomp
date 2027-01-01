#pragma once
#include "engine/libs/numerics/srbftypes.h"

#include "engine/libs/essentials/cpointer64.h"
#include "engine/libs/gs/cgrawindexbuffer.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> class CPointer64; }
namespace NRadEngine { class CGRawIndexBuffer; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine {
class CGIndexBuffer {
public:
    enum EIndexSize : int { eU16 = 2, eU32 = 4 };
    ::NRadEngine::CPointer64<::NRadEngine::CGRawIndexBuffer const> buffer;
    unsigned int start;
    unsigned int count;
    unsigned int offset;
    unsigned int _pad;
    CGIndexBuffer();
    ~CGIndexBuffer() {
        Unbind();
    }
    void Bind(const ::NRadEngine::CGRawIndexBuffer *, unsigned __int64, unsigned __int64, unsigned __int64);
    void Unbind();
    unsigned __int64 StartIndex() const;
    unsigned __int64 Size() const;
    unsigned __int64 Count() const;
    unsigned __int64 Offset() const;
    ::NRadEngine::CGRawIndexBuffer::EIndexSize ElemSize() const;
    const ::NRadEngine::CGRawIndexBuffer * RawBuffer() const;
    void SetStartIndex(unsigned __int64);
    void SetOffset(unsigned __int64);
    void SetCount(unsigned __int64);
    void SetRawBuffer(const ::NRadEngine::CGRawIndexBuffer *);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CGIndexBuffer) == 24, "sizeof NRadEngine::CGIndexBuffer");
static_assert(offsetof(::NRadEngine::CGIndexBuffer, buffer) == 0, "offsetof NRadEngine::CGIndexBuffer::buffer");
static_assert(offsetof(::NRadEngine::CGIndexBuffer, start) == 8, "offsetof NRadEngine::CGIndexBuffer::start");
static_assert(offsetof(::NRadEngine::CGIndexBuffer, count) == 12, "offsetof NRadEngine::CGIndexBuffer::count");
static_assert(offsetof(::NRadEngine::CGIndexBuffer, offset) == 16, "offsetof NRadEngine::CGIndexBuffer::offset");
static_assert(offsetof(::NRadEngine::CGIndexBuffer, _pad) == 20, "offsetof NRadEngine::CGIndexBuffer::_pad");
namespace NRadEngine {
inline void CGIndexBuffer::Bind(const CGRawIndexBuffer *buf, unsigned __int64 start_, unsigned __int64 count_, unsigned __int64)
{
    RAD_ASSERT(buf);
    buffer = buf;
    start = (unsigned int)start_;
    count = (unsigned int)count_;
    offset = offset;
}
inline void CGIndexBuffer::Unbind()
{
    buffer = nullptr;
    offset = 0;
    count = 0;
    start = 0;
}
}

namespace NRadEngine {
inline CGIndexBuffer::CGIndexBuffer() : buffer(nullptr) { Unbind(); }
}

#include "engine/libs/gs/cgrawindexbuffer.h"
inline const NRadEngine::CGRawIndexBuffer *NRadEngine::CGIndexBuffer::RawBuffer() const { RAD_ASSERT(buffer.Value()); return buffer.Value(); }
inline NRadEngine::CGRawIndexBuffer::EIndexSize NRadEngine::CGIndexBuffer::ElemSize() const { RAD_ASSERT(buffer.Value()); return buffer->ElemSize(); }

inline unsigned __int64 NRadEngine::CGIndexBuffer::Count() const { return count; }
inline void NRadEngine::CGIndexBuffer::SetCount(unsigned __int64 a0) { count = a0; }
inline void NRadEngine::CGIndexBuffer::SetStartIndex(unsigned __int64 a0) { start = a0; }
inline unsigned __int64 NRadEngine::CGIndexBuffer::StartIndex() const { return start; }
