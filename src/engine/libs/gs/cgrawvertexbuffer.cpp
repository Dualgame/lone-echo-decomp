#include "engine/libs/gs/cgrawvertexbuffer.h"

namespace NRadEngine {
CGRawVertexBuffer::~CGRawVertexBuffer() {}
}

namespace NRadEngine {
void CGRawVertexBuffer::Initialize(unsigned __int64 size, unsigned int dynamic, unsigned int streamout, CSymbol64 name, void *initdata, unsigned int attach, CAllocator &allocator)
{
    SGVertexBufferInit init;
    init.size = size;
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
void CGRawVertexBuffer::Shutdown(CSymbol64 name)
{
    if (buffer.NumElements() != 0)
        buffer.Shutdown();
}
}

namespace NRadEngine {
void *CGRawVertexBuffer::Map(unsigned __int64 offset)
{
    return buffer.Map<char>() + offset;
}
}

void NRadEngine::CGRawVertexBuffer::Unmap() { buffer.Unmap(); }
