#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { struct SCenterWorldNodeData; }
namespace NRadEngine {
struct SCenterWorldNodeData {
public:
    unsigned __int64 mode;
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 level;
    SCenterWorldNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(mode);
        RAD_INSPECT(actor);
        RAD_INSPECT(level);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SCenterWorldNodeData) == 24, "sizeof NRadEngine::SCenterWorldNodeData");
static_assert(offsetof(::NRadEngine::SCenterWorldNodeData, mode) == 0, "offsetof NRadEngine::SCenterWorldNodeData::mode");
static_assert(offsetof(::NRadEngine::SCenterWorldNodeData, actor) == 8, "offsetof NRadEngine::SCenterWorldNodeData::actor");
static_assert(offsetof(::NRadEngine::SCenterWorldNodeData, level) == 16, "offsetof NRadEngine::SCenterWorldNodeData::level");
namespace NRadEngine {
class CCenterWorldNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> hxf;
    const ::NRadEngine::SCenterWorldNodeData * nodedata;
    unsigned __int64 executed;
    CCenterWorldNode();
    void Enter(const ::NRadEngine::SCenterWorldNodeData &);
    void Exit(const ::NRadEngine::SCenterWorldNodeData &);
    unsigned int Update(const ::NRadEngine::SCenterWorldNodeData &);
    void UpdateExclusive();
};
}
static_assert(sizeof(::NRadEngine::CCenterWorldNode) == 72, "sizeof NRadEngine::CCenterWorldNode");
static_assert(offsetof(::NRadEngine::CCenterWorldNode, hxf) == 8, "offsetof NRadEngine::CCenterWorldNode::hxf");
static_assert(offsetof(::NRadEngine::CCenterWorldNode, nodedata) == 56, "offsetof NRadEngine::CCenterWorldNode::nodedata");
static_assert(offsetof(::NRadEngine::CCenterWorldNode, executed) == 64, "offsetof NRadEngine::CCenterWorldNode::executed");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SCenterWorldNodeData::SCenterWorldNodeData() {}
}
