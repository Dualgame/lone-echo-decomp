#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SAddCollisionExclusionNodeData; }
namespace NRadEngine {
struct SAddCollisionExclusionNodeData {
public:
    ::NRadEngine::CSymbol64 actornodeid;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 otheractornodeid;
    ::NRadEngine::CSymbol64 othercomponent;
    unsigned int recoverable;
    float distance;
    SAddCollisionExclusionNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actornodeid);
        RAD_INSPECT(component);
        RAD_INSPECT(otheractornodeid);
        RAD_INSPECT(othercomponent);
        RAD_INSPECT(recoverable);
        RAD_INSPECT(distance);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SAddCollisionExclusionNodeData) == 40, "sizeof NRadEngine::SAddCollisionExclusionNodeData");
static_assert(offsetof(::NRadEngine::SAddCollisionExclusionNodeData, actornodeid) == 0, "offsetof NRadEngine::SAddCollisionExclusionNodeData::actornodeid");
static_assert(offsetof(::NRadEngine::SAddCollisionExclusionNodeData, component) == 8, "offsetof NRadEngine::SAddCollisionExclusionNodeData::component");
static_assert(offsetof(::NRadEngine::SAddCollisionExclusionNodeData, otheractornodeid) == 16, "offsetof NRadEngine::SAddCollisionExclusionNodeData::otheractornodeid");
static_assert(offsetof(::NRadEngine::SAddCollisionExclusionNodeData, othercomponent) == 24, "offsetof NRadEngine::SAddCollisionExclusionNodeData::othercomponent");
static_assert(offsetof(::NRadEngine::SAddCollisionExclusionNodeData, recoverable) == 32, "offsetof NRadEngine::SAddCollisionExclusionNodeData::recoverable");
static_assert(offsetof(::NRadEngine::SAddCollisionExclusionNodeData, distance) == 36, "offsetof NRadEngine::SAddCollisionExclusionNodeData::distance");
namespace NRadEngine {
class CAddCollisionExclusionNode : public ::NRadEngine::CComponentScriptNode {
public:
    CAddCollisionExclusionNode();
    void Enter(const ::NRadEngine::SAddCollisionExclusionNodeData &);
    void Exit(const ::NRadEngine::SAddCollisionExclusionNodeData &);
    __int64 Update(const ::NRadEngine::SAddCollisionExclusionNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CAddCollisionExclusionNode) == 8, "sizeof NRadEngine::CAddCollisionExclusionNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SAddCollisionExclusionNodeData::SAddCollisionExclusionNodeData() { actornodeid = ::NRadEngine::kEmptySymbol; component = ::NRadEngine::kEmptySymbol; otheractornodeid = ::NRadEngine::kEmptySymbol; othercomponent = ::NRadEngine::kEmptySymbol; recoverable = 0; distance = 1.0f; }
}
