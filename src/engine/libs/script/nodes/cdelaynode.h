#pragma once

#include "engine/libs/script/nodes/cscriptnode.h"
#include <stddef.h>
namespace NRadEngine { struct SDelayNodeData; }
namespace NRadEngine {
struct SDelayNodeData {
public:
    float time;
    SDelayNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SDelayNodeData) == 4, "sizeof NRadEngine::SDelayNodeData");
static_assert(offsetof(::NRadEngine::SDelayNodeData, time) == 0, "offsetof NRadEngine::SDelayNodeData::time");
namespace NRadEngine {
class CDelayNode : public ::NRadEngine::CScriptNode {
public:
    CDelayNode();
    void Enter(const ::NRadEngine::SDelayNodeData &);
    void Exit(const ::NRadEngine::SDelayNodeData &);
    unsigned int Update(const ::NRadEngine::SDelayNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDelayNode) == 8, "sizeof NRadEngine::CDelayNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline SDelayNodeData::SDelayNodeData() : time(1.0f) {}
}
namespace NRadEngine {
template <class I> int SDelayNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(time);
    return 0;
}
}
