#include "engine/libs/gs/cgrawindexbuffer.h"

namespace NRadEngine {
CGRawIndexBuffer::~CGRawIndexBuffer() {}
}

namespace NRadEngine {
void CGRawIndexBuffer::Initialize(EIndexSize type, unsigned __int64 count, unsigned int dynamic, CSymbol64 name, void *initdata, unsigned int attach, CAllocator &allocator)
{
    SGIndexBufferInit init;
    init.numelements = count;
    init.ibtype = (EIndexBufferType)type;
    init.dynamic = dynamic;
    init.lifetime = ePersistent;
    init.computetarget = 0;
    init.gpuwritable = 0;
    init.attach = attach;
    init.data = initdata;
    buffer.Initialize(init, allocator);
}
}

namespace NRadEngine {
void CGRawIndexBuffer::Shutdown(CSymbol64 name)
{
    if (buffer.NumElements() > 0)
        buffer.Shutdown();
}
}

namespace NRadEngine {
void *CGRawIndexBuffer::Map(unsigned __int64 firstindex)
{
    unsigned __int64 offset = firstindex * buffer.Stride();
    unsigned char *mem = buffer.Map<unsigned char>();
    return mem + offset;
}
}
namespace NRadEngine {
void CGRawIndexBuffer::Unmap() { buffer.Unmap(); }
}
