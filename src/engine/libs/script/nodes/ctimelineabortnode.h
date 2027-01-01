#pragma once

#include "engine/libs/script/nodes/cscriptnode.h"
#include <stddef.h>
namespace NRadEngine { struct STimelineAbortNodeData; }
namespace NRadEngine {
struct STimelineAbortNodeData {
public:
    unsigned int abort = 1;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STimelineAbortNodeData) == 4, "sizeof NRadEngine::STimelineAbortNodeData");
static_assert(offsetof(::NRadEngine::STimelineAbortNodeData, abort) == 0, "offsetof NRadEngine::STimelineAbortNodeData::abort");
namespace NRadEngine {
class CTimelineAbortNode : public ::NRadEngine::CScriptNode {
public:
    void Enter(const ::NRadEngine::STimelineAbortNodeData &);
    void Exit(const ::NRadEngine::STimelineAbortNodeData &);
    __int64 Update(const ::NRadEngine::STimelineAbortNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CTimelineAbortNode) == 8, "sizeof NRadEngine::CTimelineAbortNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int STimelineAbortNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(abort);
    return 0;
}
}
