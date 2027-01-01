#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SSetCanvasPositionNodeData; }
namespace NRadEngine {
struct SSetCanvasPositionNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::C3Vector position;
    ::NRadEngine::SPad<4> pad;
    SSetCanvasPositionNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(position);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetCanvasPositionNodeData) == 32, "sizeof NRadEngine::SSetCanvasPositionNodeData");
static_assert(offsetof(::NRadEngine::SSetCanvasPositionNodeData, actorname) == 0, "offsetof NRadEngine::SSetCanvasPositionNodeData::actorname");
static_assert(offsetof(::NRadEngine::SSetCanvasPositionNodeData, componentname) == 8, "offsetof NRadEngine::SSetCanvasPositionNodeData::componentname");
static_assert(offsetof(::NRadEngine::SSetCanvasPositionNodeData, position) == 16, "offsetof NRadEngine::SSetCanvasPositionNodeData::position");
static_assert(offsetof(::NRadEngine::SSetCanvasPositionNodeData, pad) == 28, "offsetof NRadEngine::SSetCanvasPositionNodeData::pad");
namespace NRadEngine {
class CSetCanvasPositionNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetCanvasPositionNode();
    void Enter(const ::NRadEngine::SSetCanvasPositionNodeData &);
    void Exit(const ::NRadEngine::SSetCanvasPositionNodeData &);
    unsigned int Update(const ::NRadEngine::SSetCanvasPositionNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetCanvasPositionNode) == 8, "sizeof NRadEngine::CSetCanvasPositionNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSetCanvasPositionNodeData::SSetCanvasPositionNodeData() : actorname(::NRadEngine::kEmptySymbol), componentname(::NRadEngine::kEmptySymbol) {}
}
