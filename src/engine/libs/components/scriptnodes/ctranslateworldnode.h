#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct STranslateWorldNodeData; }
namespace NRadEngine {
struct STranslateWorldNodeData {
public:
    ::NRadEngine::C3Vector offset;
    ::NRadEngine::SPad<4> pad_;
    STranslateWorldNodeData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STranslateWorldNodeData) == 16, "sizeof NRadEngine::STranslateWorldNodeData");
static_assert(offsetof(::NRadEngine::STranslateWorldNodeData, offset) == 0, "offsetof NRadEngine::STranslateWorldNodeData::offset");
static_assert(offsetof(::NRadEngine::STranslateWorldNodeData, pad_) == 12, "offsetof NRadEngine::STranslateWorldNodeData::pad_");
namespace NRadEngine {
class CTranslateWorldNode : public ::NRadEngine::CComponentScriptNode {
public:
    const ::NRadEngine::STranslateWorldNodeData * nodedata;
    unsigned __int64 executed;
    CTranslateWorldNode();
    void Enter(const ::NRadEngine::STranslateWorldNodeData &);
    void Exit(const ::NRadEngine::STranslateWorldNodeData &);
    unsigned int Update(const ::NRadEngine::STranslateWorldNodeData &);
    void UpdateExclusive();
};
}
static_assert(sizeof(::NRadEngine::CTranslateWorldNode) == 24, "sizeof NRadEngine::CTranslateWorldNode");
static_assert(offsetof(::NRadEngine::CTranslateWorldNode, nodedata) == 8, "offsetof NRadEngine::CTranslateWorldNode::nodedata");
static_assert(offsetof(::NRadEngine::CTranslateWorldNode, executed) == 16, "offsetof NRadEngine::CTranslateWorldNode::executed");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline STranslateWorldNodeData::STranslateWorldNodeData() {}
}
namespace NRadEngine {
template <class I> int STranslateWorldNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(offset);
    return 0;
}
}
