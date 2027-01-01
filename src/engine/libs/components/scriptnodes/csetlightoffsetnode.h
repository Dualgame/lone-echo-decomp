#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetLightOffsetNodeData; }
namespace NRadEngine {
struct SSetLightOffsetNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 light;
    float x;
    float y;
    float z;
    ::NRadEngine::SPad<4> pad_;
    SSetLightOffsetNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(light);
        RAD_INSPECT(x);
        RAD_INSPECT(y);
        RAD_INSPECT(z);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetLightOffsetNodeData) == 32, "sizeof NRadEngine::SSetLightOffsetNodeData");
static_assert(offsetof(::NRadEngine::SSetLightOffsetNodeData, actor) == 0, "offsetof NRadEngine::SSetLightOffsetNodeData::actor");
static_assert(offsetof(::NRadEngine::SSetLightOffsetNodeData, light) == 8, "offsetof NRadEngine::SSetLightOffsetNodeData::light");
static_assert(offsetof(::NRadEngine::SSetLightOffsetNodeData, x) == 16, "offsetof NRadEngine::SSetLightOffsetNodeData::x");
static_assert(offsetof(::NRadEngine::SSetLightOffsetNodeData, y) == 20, "offsetof NRadEngine::SSetLightOffsetNodeData::y");
static_assert(offsetof(::NRadEngine::SSetLightOffsetNodeData, z) == 24, "offsetof NRadEngine::SSetLightOffsetNodeData::z");
static_assert(offsetof(::NRadEngine::SSetLightOffsetNodeData, pad_) == 28, "offsetof NRadEngine::SSetLightOffsetNodeData::pad_");
namespace NRadEngine {
class CSetLightOffsetNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetLightOffsetNode();
    void Enter(const ::NRadEngine::SSetLightOffsetNodeData &);
    void Exit(const ::NRadEngine::SSetLightOffsetNodeData &);
    unsigned int Update(const ::NRadEngine::SSetLightOffsetNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetLightOffsetNode) == 8, "sizeof NRadEngine::CSetLightOffsetNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSetLightOffsetNodeData::SSetLightOffsetNodeData() { actor = ::NRadEngine::kEmptySymbol; light = ::NRadEngine::kEmptySymbol; x = 0.0f; y = 0.0f; z = 0.0f; }
}
