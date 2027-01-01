#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SEnableCollisionNodeData; }
namespace NRadEngine {
struct SEnableCollisionNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 model;
    unsigned int enable;
    unsigned int affectqueries;
    unsigned int dynamics;
    unsigned int statics;
    SEnableCollisionNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(model);
        RAD_INSPECT(enable);
        RAD_INSPECT(affectqueries);
        RAD_INSPECT(dynamics);
        RAD_INSPECT(statics);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SEnableCollisionNodeData) == 32, "sizeof NRadEngine::SEnableCollisionNodeData");
static_assert(offsetof(::NRadEngine::SEnableCollisionNodeData, actor) == 0, "offsetof NRadEngine::SEnableCollisionNodeData::actor");
static_assert(offsetof(::NRadEngine::SEnableCollisionNodeData, model) == 8, "offsetof NRadEngine::SEnableCollisionNodeData::model");
static_assert(offsetof(::NRadEngine::SEnableCollisionNodeData, enable) == 16, "offsetof NRadEngine::SEnableCollisionNodeData::enable");
static_assert(offsetof(::NRadEngine::SEnableCollisionNodeData, affectqueries) == 20, "offsetof NRadEngine::SEnableCollisionNodeData::affectqueries");
static_assert(offsetof(::NRadEngine::SEnableCollisionNodeData, dynamics) == 24, "offsetof NRadEngine::SEnableCollisionNodeData::dynamics");
static_assert(offsetof(::NRadEngine::SEnableCollisionNodeData, statics) == 28, "offsetof NRadEngine::SEnableCollisionNodeData::statics");
namespace NRadEngine {
class CEnableCollisionNode : public ::NRadEngine::CComponentScriptNode {
public:
    CEnableCollisionNode();
    void Enter(const ::NRadEngine::SEnableCollisionNodeData &);
    void Exit(const ::NRadEngine::SEnableCollisionNodeData &);
    unsigned int Update(const ::NRadEngine::SEnableCollisionNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CEnableCollisionNode) == 8, "sizeof NRadEngine::CEnableCollisionNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SEnableCollisionNodeData::SEnableCollisionNodeData() { actor = ::NRadEngine::kEmptySymbol; model = ::NRadEngine::kEmptySymbol; enable = 1; }
}
