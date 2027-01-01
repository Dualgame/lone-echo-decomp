#include "gs/cgbuffer.h"
#include "essentials/callocator.h"
#include "essentials/cmemorycontext.h"
#include "gs/gstypes.h"

namespace NRadEngine {
void CGBuffer::BeforeResize() {
    CleanupResources();
    flags.Set(0x80);
}
}

namespace NRadEngine {
void CGBuffer::Resize(unsigned int numelements, const char *name)
{
    CAllocator &allocator = CMemoryContext::Gpu();

    if (buffertype == eStructuredBuffer) {
        SGStructuredBufferInit init;
        init.stride = stride;
        init.numelements = numelements;
        init.swizzlesize = (ESwizzleSize)swizzlesize;
        init.swizzlestride = (ESwizzleStride)swizzlestride;
        init.dynamic = flags.True(1);
        init.lifetime = flags.True(0x40) ? ePersistent : eTemporary;
        init.computetarget = flags.True(8);
        init.appendconsume = flags.True(0x10);
        init.usecounter = flags.True(0x20);
        init.gpuwritable = flags.True(4);
        init.attach = 0;
        init.name = name;
        Initialize(init, allocator);
    } else if (buffertype == eTypedBuffer) {
        SGTypedBufferInit init;
        init.numelements = numelements;
        init.swizzlesize = (ESwizzleSize)swizzlesize;
        init.swizzlestride = (ESwizzleStride)swizzlestride;
        init.format = (ETextureFormat)format;
        init.dynamic = flags.True(1);
        init.lifetime = flags.True(0x40) ? ePersistent : eTemporary;
        init.computetarget = flags.True(8);
        init.gpuwritable = flags.True(4);
        init.attach = 0;
        init.name = name;
        Initialize(init, allocator);
    } else if (buffertype == eByteAddressBuffer) {
        SGByteAddressBufferInit init;
        init.numelements = numelements;
        init.swizzlesize = (ESwizzleSize)swizzlesize;
        init.swizzlestride = (ESwizzleStride)swizzlestride;
        init.dynamic = flags.True(1);
        init.lifetime = flags.True(0x40) ? ePersistent : eTemporary;
        init.computetarget = flags.True(8);
        init.gpuwritable = flags.True(4);
        init.attach = 0;
        init.name = name;
        Initialize(init, allocator);
    }

    flags.Clear(0x80);
}
}
