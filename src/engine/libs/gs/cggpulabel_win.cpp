#include "engine/libs/gs/cggpulabel.h"

namespace NRadEngine {
void CGGPULabel::Init(SGThreadContext &context, unsigned int initvalue) { label = (unsigned int *)0xffffffffffffffff; }
void CGGPULabel::Init(CGSComputeContext &context, unsigned int initvalue) { label = (unsigned int *)0xffffffffffffffff; }
void CGGPULabel::Init(CAllocator &allocator, unsigned int initvalue, const char *name) { label = (unsigned int *)0xffffffffffffffff; }
}
namespace NRadEngine {
void CGGPULabel::Reset() {
    label = nullptr;
    alloc = nullptr;
}
}
namespace NRadEngine {
void CGGPULabel::WriteGPU(::NRadEngine::SGThreadContext &, ::NRadEngine::CGGPULabel::EGPUWriteEvent, unsigned int) const {}
}
namespace NRadEngine {
void CGGPULabel::WriteGPU(::NRadEngine::CGSComputeContext &, ::NRadEngine::CGGPULabel::EGPUWriteEvent, unsigned int) const {}
}
namespace NRadEngine {
void CGGPULabel::WaitGPU(::NRadEngine::SGThreadContext &, unsigned int, ::NRadEngine::CGGPULabel::ECompareOp) const {}
}
namespace NRadEngine {
void CGGPULabel::WaitGPU(::NRadEngine::CGSComputeContext &, unsigned int, ::NRadEngine::CGGPULabel::ECompareOp) const {}
}
