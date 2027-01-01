#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SSetColorUINodeData; }
namespace NRadEngine {
struct SSetColorUINodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 itemname;
    ::NRadEngine::C3Vector color = ::NRadEngine::C3Vector(1.0f, 1.0f, 1.0f);
    ::NRadEngine::SPad<4> pad;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(itemname);
        RAD_INSPECT(color);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetColorUINodeData) == 40, "sizeof NRadEngine::SSetColorUINodeData");
static_assert(offsetof(::NRadEngine::SSetColorUINodeData, actorname) == 0, "offsetof NRadEngine::SSetColorUINodeData::actorname");
static_assert(offsetof(::NRadEngine::SSetColorUINodeData, componentname) == 8, "offsetof NRadEngine::SSetColorUINodeData::componentname");
static_assert(offsetof(::NRadEngine::SSetColorUINodeData, itemname) == 16, "offsetof NRadEngine::SSetColorUINodeData::itemname");
static_assert(offsetof(::NRadEngine::SSetColorUINodeData, color) == 24, "offsetof NRadEngine::SSetColorUINodeData::color");
static_assert(offsetof(::NRadEngine::SSetColorUINodeData, pad) == 36, "offsetof NRadEngine::SSetColorUINodeData::pad");
namespace NRadEngine {
class CSetColorUINode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetColorUINode();
    void Enter(const ::NRadEngine::SSetColorUINodeData &);
    void Exit(const ::NRadEngine::SSetColorUINodeData &);
    __int64 Update(const ::NRadEngine::SSetColorUINodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetColorUINode) == 8, "sizeof NRadEngine::CSetColorUINode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
