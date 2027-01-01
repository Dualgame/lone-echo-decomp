#pragma once

#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine {
class CGGPULabel {
public:
    unsigned int *label = nullptr;
    ::NRadEngine::CAllocator *alloc = nullptr;
    enum EGPUWriteEvent : int { ePostCS = 0, ePostPS = 1, ePostGfxWrites = 2, eImmediate = 3 };
    enum ECompareOp : int { eAlways = 0, eLess = 1, eLessEqual = 2, eEqual = 3, eNotEqual = 4, eGreaterEqual = 5, eGreater = 6 };
    ~CGGPULabel() { Reset(); }
    void Init(::NRadEngine::SGThreadContext &, unsigned int);
    void Init(::NRadEngine::CGSComputeContext &, unsigned int);
    void Init(::NRadEngine::CAllocator &, unsigned int, const char *);
    void Reset();
    void WriteGPU(::NRadEngine::SGThreadContext &, ::NRadEngine::CGGPULabel::EGPUWriteEvent, unsigned int) const;
    void WriteGPU(::NRadEngine::CGSComputeContext &, ::NRadEngine::CGGPULabel::EGPUWriteEvent, unsigned int) const;
    void WriteCPU(unsigned int) const;
    void WaitGPU(::NRadEngine::SGThreadContext &, unsigned int, ::NRadEngine::CGGPULabel::ECompareOp) const;
    void WaitGPU(::NRadEngine::CGSComputeContext &, unsigned int, ::NRadEngine::CGGPULabel::ECompareOp) const;
    static void WaitGPU(::NRadEngine::SGThreadContext &, unsigned int *, unsigned int, ::NRadEngine::CGGPULabel::ECompareOp);
    static void WaitGPU(::NRadEngine::CGSComputeContext &, unsigned int *, unsigned int, ::NRadEngine::CGGPULabel::ECompareOp);
    void WaitCPU(unsigned int, ::NRadEngine::CGGPULabel::ECompareOp) const;
    static void WaitCPU(volatile unsigned int *, unsigned int, ::NRadEngine::CGGPULabel::ECompareOp);
    unsigned int Value() const;
    unsigned int Valid() const;
};
}
static_assert(sizeof(::NRadEngine::CGGPULabel) == 16, "sizeof NRadEngine::CGGPULabel");
static_assert(offsetof(::NRadEngine::CGGPULabel, label) == 0, "offsetof NRadEngine::CGGPULabel::label");
static_assert(offsetof(::NRadEngine::CGGPULabel, alloc) == 8, "offsetof NRadEngine::CGGPULabel::alloc");
namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CGGPULabel::Valid() const { return label != nullptr; }
}

inline void NRadEngine::CGGPULabel::WaitCPU(volatile unsigned int *, unsigned int, ::NRadEngine::CGGPULabel::ECompareOp) {}
inline void NRadEngine::CGGPULabel::WaitCPU(unsigned int, ::NRadEngine::CGGPULabel::ECompareOp) const {}
inline void NRadEngine::CGGPULabel::WriteCPU(unsigned int) const {}
