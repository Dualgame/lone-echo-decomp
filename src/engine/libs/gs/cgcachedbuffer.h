#pragma once

#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/compute/cgcomputeblendshape.h"
namespace NRadEngine {
inline CGCachedBuffer<SBlendShapeWeightIndex>::CGCachedBuffer() : _pad(0) { dirty = 1; }
inline void CGCachedBuffer<SBlendShapeWeightIndex>::Initialize(unsigned __int64 numelements, const SBlendShapeWeightIndex &initvalue, CAllocator &allocator) {
    dirty = 1;
    elements.Init(numelements, 0, CMemoryContext::CurrentPtr());
    for (unsigned __int64 i = 0; i < numelements; ++i)
        elements.Grow(initvalue);
    SGStructuredBufferInit bufferinit(0, sizeof(SBlendShapeWeightIndex), numelements, 1, 0, 0, 0, 0, "Cached structured buffer");
    buffer.Initialize(bufferinit, allocator);
}
}
