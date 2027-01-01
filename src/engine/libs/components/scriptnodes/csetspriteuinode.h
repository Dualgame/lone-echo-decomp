#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SSetSpriteUINodeData; }
namespace NRadEngine {
struct SSetSpriteUINodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 itemname;
    ::NRadEngine::CSymbol64 spritename;
    SSetSpriteUINodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(itemname);
        RAD_INSPECT(spritename);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetSpriteUINodeData) == 32, "sizeof NRadEngine::SSetSpriteUINodeData");
static_assert(offsetof(::NRadEngine::SSetSpriteUINodeData, actorname) == 0, "offsetof NRadEngine::SSetSpriteUINodeData::actorname");
static_assert(offsetof(::NRadEngine::SSetSpriteUINodeData, componentname) == 8, "offsetof NRadEngine::SSetSpriteUINodeData::componentname");
static_assert(offsetof(::NRadEngine::SSetSpriteUINodeData, itemname) == 16, "offsetof NRadEngine::SSetSpriteUINodeData::itemname");
static_assert(offsetof(::NRadEngine::SSetSpriteUINodeData, spritename) == 24, "offsetof NRadEngine::SSetSpriteUINodeData::spritename");
namespace NRadEngine {
class CSetSpriteUINode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetSpriteUINode();
    void Enter(const ::NRadEngine::SSetSpriteUINodeData &);
    void Exit(const ::NRadEngine::SSetSpriteUINodeData &);
    __int64 Update(const ::NRadEngine::SSetSpriteUINodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetSpriteUINode) == 8, "sizeof NRadEngine::CSetSpriteUINode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSetSpriteUINodeData::SSetSpriteUINodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; itemname = ::NRadEngine::kEmptySymbol; spritename = ::NRadEngine::kEmptySymbol; }
}

inline NRadEngine::CSetSpriteUINode::CSetSpriteUINode() {}
