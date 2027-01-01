#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetAlphaUINodeData; }
namespace NRadEngine {
struct SSetAlphaUINodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 itemname;
    float alpha;
    ::NRadEngine::SPad<4> pad_;
    SSetAlphaUINodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(itemname);
        RAD_INSPECT(alpha);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetAlphaUINodeData) == 32, "sizeof NRadEngine::SSetAlphaUINodeData");
static_assert(offsetof(::NRadEngine::SSetAlphaUINodeData, actorname) == 0, "offsetof NRadEngine::SSetAlphaUINodeData::actorname");
static_assert(offsetof(::NRadEngine::SSetAlphaUINodeData, componentname) == 8, "offsetof NRadEngine::SSetAlphaUINodeData::componentname");
static_assert(offsetof(::NRadEngine::SSetAlphaUINodeData, itemname) == 16, "offsetof NRadEngine::SSetAlphaUINodeData::itemname");
static_assert(offsetof(::NRadEngine::SSetAlphaUINodeData, alpha) == 24, "offsetof NRadEngine::SSetAlphaUINodeData::alpha");
static_assert(offsetof(::NRadEngine::SSetAlphaUINodeData, pad_) == 28, "offsetof NRadEngine::SSetAlphaUINodeData::pad_");
namespace NRadEngine {
class CSetAlphaUINode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetAlphaUINode();
    void Enter(const ::NRadEngine::SSetAlphaUINodeData &);
    void Exit(const ::NRadEngine::SSetAlphaUINodeData &);
    __int64 Update(const ::NRadEngine::SSetAlphaUINodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetAlphaUINode) == 8, "sizeof NRadEngine::CSetAlphaUINode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSetAlphaUINodeData::SSetAlphaUINodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; itemname = ::NRadEngine::kEmptySymbol; alpha = 1.0f; }
}
