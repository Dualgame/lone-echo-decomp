#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SShowUINodeData; }
namespace NRadEngine {
struct SShowUINodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 itemname;
    unsigned int show;
    ::NRadEngine::SPad<4> pad_;
    SShowUINodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(itemname);
        RAD_INSPECT(show);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SShowUINodeData) == 32, "sizeof NRadEngine::SShowUINodeData");
static_assert(offsetof(::NRadEngine::SShowUINodeData, actorname) == 0, "offsetof NRadEngine::SShowUINodeData::actorname");
static_assert(offsetof(::NRadEngine::SShowUINodeData, componentname) == 8, "offsetof NRadEngine::SShowUINodeData::componentname");
static_assert(offsetof(::NRadEngine::SShowUINodeData, itemname) == 16, "offsetof NRadEngine::SShowUINodeData::itemname");
static_assert(offsetof(::NRadEngine::SShowUINodeData, show) == 24, "offsetof NRadEngine::SShowUINodeData::show");
static_assert(offsetof(::NRadEngine::SShowUINodeData, pad_) == 28, "offsetof NRadEngine::SShowUINodeData::pad_");
namespace NRadEngine {
class CShowUINode : public ::NRadEngine::CComponentScriptNode {
public:
    CShowUINode();
    void Enter(const ::NRadEngine::SShowUINodeData &);
    void Exit(const ::NRadEngine::SShowUINodeData &);
    __int64 Update(const ::NRadEngine::SShowUINodeData &);
};
}
static_assert(sizeof(::NRadEngine::CShowUINode) == 8, "sizeof NRadEngine::CShowUINode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SShowUINodeData::SShowUINodeData() : actorname(::NRadEngine::kEmptySymbol), componentname(::NRadEngine::kEmptySymbol), itemname(::NRadEngine::kEmptySymbol), show(1) {}
}
