#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SShowLightNodeData; }
namespace NRadEngine {
struct SShowLightNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 light;
    unsigned int show;
    ::NRadEngine::SPad<4> pad_;
    SShowLightNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(light);
        RAD_INSPECT(show);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SShowLightNodeData) == 24, "sizeof NRadEngine::SShowLightNodeData");
static_assert(offsetof(::NRadEngine::SShowLightNodeData, actor) == 0, "offsetof NRadEngine::SShowLightNodeData::actor");
static_assert(offsetof(::NRadEngine::SShowLightNodeData, light) == 8, "offsetof NRadEngine::SShowLightNodeData::light");
static_assert(offsetof(::NRadEngine::SShowLightNodeData, show) == 16, "offsetof NRadEngine::SShowLightNodeData::show");
static_assert(offsetof(::NRadEngine::SShowLightNodeData, pad_) == 20, "offsetof NRadEngine::SShowLightNodeData::pad_");
namespace NRadEngine {
class CShowLightNode : public ::NRadEngine::CComponentScriptNode {
public:
    CShowLightNode();
    void Enter(const ::NRadEngine::SShowLightNodeData &);
    void Exit(const ::NRadEngine::SShowLightNodeData &);
    unsigned int Update(const ::NRadEngine::SShowLightNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CShowLightNode) == 8, "sizeof NRadEngine::CShowLightNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SShowLightNodeData::SShowLightNodeData() { actor = ::NRadEngine::kEmptySymbol; light = ::NRadEngine::kEmptySymbol; show = 1; }
}
