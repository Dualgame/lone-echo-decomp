#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SRemoveCollisionExclusionNodeData; }
namespace NRadEngine {
struct SRemoveCollisionExclusionNodeData {
public:
    ::NRadEngine::CSymbol64 actornodeid;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSymbol64 otheractornodeid;
    ::NRadEngine::CSymbol64 othercomponent;
    SRemoveCollisionExclusionNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actornodeid);
        RAD_INSPECT(component);
        RAD_INSPECT(otheractornodeid);
        RAD_INSPECT(othercomponent);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SRemoveCollisionExclusionNodeData) == 32, "sizeof NRadEngine::SRemoveCollisionExclusionNodeData");
static_assert(offsetof(::NRadEngine::SRemoveCollisionExclusionNodeData, actornodeid) == 0, "offsetof NRadEngine::SRemoveCollisionExclusionNodeData::actornodeid");
static_assert(offsetof(::NRadEngine::SRemoveCollisionExclusionNodeData, component) == 8, "offsetof NRadEngine::SRemoveCollisionExclusionNodeData::component");
static_assert(offsetof(::NRadEngine::SRemoveCollisionExclusionNodeData, otheractornodeid) == 16, "offsetof NRadEngine::SRemoveCollisionExclusionNodeData::otheractornodeid");
static_assert(offsetof(::NRadEngine::SRemoveCollisionExclusionNodeData, othercomponent) == 24, "offsetof NRadEngine::SRemoveCollisionExclusionNodeData::othercomponent");
namespace NRadEngine {
class CRemoveCollisionExclusionNode : public ::NRadEngine::CComponentScriptNode {
public:
    CRemoveCollisionExclusionNode();
    void Enter(const ::NRadEngine::SRemoveCollisionExclusionNodeData &);
    void Exit(const ::NRadEngine::SRemoveCollisionExclusionNodeData &);
    __int64 Update(const ::NRadEngine::SRemoveCollisionExclusionNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CRemoveCollisionExclusionNode) == 8, "sizeof NRadEngine::CRemoveCollisionExclusionNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SRemoveCollisionExclusionNodeData::SRemoveCollisionExclusionNodeData() { actornodeid = ::NRadEngine::kEmptySymbol; component = ::NRadEngine::kEmptySymbol; otheractornodeid = ::NRadEngine::kEmptySymbol; othercomponent = ::NRadEngine::kEmptySymbol; }
}
