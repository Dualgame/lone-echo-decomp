#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SShowModelNodeData; }
namespace NRadEngine {
struct SShowModelNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 model;
    unsigned int show;
    ::NRadEngine::SPad<4> pad_;
    SShowModelNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(model);
        RAD_INSPECT(show);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SShowModelNodeData) == 24, "sizeof NRadEngine::SShowModelNodeData");
static_assert(offsetof(::NRadEngine::SShowModelNodeData, actor) == 0, "offsetof NRadEngine::SShowModelNodeData::actor");
static_assert(offsetof(::NRadEngine::SShowModelNodeData, model) == 8, "offsetof NRadEngine::SShowModelNodeData::model");
static_assert(offsetof(::NRadEngine::SShowModelNodeData, show) == 16, "offsetof NRadEngine::SShowModelNodeData::show");
static_assert(offsetof(::NRadEngine::SShowModelNodeData, pad_) == 20, "offsetof NRadEngine::SShowModelNodeData::pad_");
namespace NRadEngine {
class CShowModelNode : public ::NRadEngine::CComponentScriptNode {
public:
    CShowModelNode();
    void Enter(const ::NRadEngine::SShowModelNodeData &);
    void Exit(const ::NRadEngine::SShowModelNodeData &);
    unsigned int Update(const ::NRadEngine::SShowModelNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CShowModelNode) == 8, "sizeof NRadEngine::CShowModelNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SShowModelNodeData::SShowModelNodeData() { actor = ::NRadEngine::kEmptySymbol; model = ::NRadEngine::kEmptySymbol; show = 1; }
}
