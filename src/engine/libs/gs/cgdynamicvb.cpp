#include "essentials/cmemorycontext.h"
#include "gs/cgdynamicvb.h"
#include "gs/cgvertexbuffer.h"
#include "gs/data/cgvertexformat.h"

namespace NRadEngine {
void CGDynamicVBManager::Initialize(unsigned __int64 size_, CAllocator& allocator)
{
    size = align<128>(size_);
    used = 0;
    for (unsigned __int64 i = 0; i < 4; ++i)
    {
        ptrs[i] = nullptr;
        buffers[i].Initialize(size / 4, 1, 0, RAD_SYM("Procedural_DynamicVB"), nullptr, 0, allocator);
    }
    shadowmem = (char*)CMemoryContext::System().Alloc(size);
}
}

namespace NRadEngine {
void CGDynamicVBManager::Shutdown()
{
    for (unsigned __int64 i = 0; i < 4; ++i) {
        buffers[i].Shutdown(RAD_SYM("Procedural_DynamicVB"));
        ptrs[i] = 0;
    }
    RAD_DELETE_IN_(CMemoryContext::System(), shadowmem);
    size = 0;
    used = 0;
    shadowmem = 0;
    currbuffer = 0;
}
}

namespace NRadEngine {
void *CGDynamicVBManager::RequestVB(const ::NRadEngine::CGVertexFormat &format, unsigned __int64 count, ::NRadEngine::CGVertexBuffer &vb, unsigned __int64 alignment)
{
    unsigned __int64 vertsize = format.VertexSize(0);
    unsigned __int64 vbsize = vertsize * count;
    unsigned __int64 buffersize = size / 4;
    unsigned __int64 align = alignment ? alignment : 1;
    while (alignment % vertsize)
        alignment += align;
    unsigned __int64 offset = used;
    unsigned __int64 rem = offset % alignment;
    if (rem)
        offset += alignment - rem;
    if (offset + vbsize > buffersize) {
        offset = 0;
        ++currbuffer;
    }
    if (currbuffer >= 4)
        return 0;
    vb.Bind(format, &buffers[currbuffer], offset, count, 0);
    used = offset + vbsize;
    return ptrs[currbuffer] + offset;
}
}

namespace NRadEngine {
void CGDynamicVBManager::Begin() {
    for (unsigned __int64 i = 0; i < 4; ++i) ptrs[i] = shadowmem + i * (size / 4);
    used = 0;
    currbuffer = 0;
}
}

namespace NRadEngine {
void CGDynamicVBManager::End() {
    for (unsigned __int64 i = 0; i <= currbuffer; ++i)
    {
        void* dst = buffers[i].Map(0);
        CMemory::Copy(dst, ptrs[i], i == currbuffer ? used : size / 4);
        buffers[i].Unmap();
    }
    for (unsigned __int64 i = 0; i < 4; ++i)
        ptrs[i] = nullptr;
    currbuffer = 0;
}
}
