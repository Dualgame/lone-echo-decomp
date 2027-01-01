#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetLightAttenuationNodeData; }
namespace NRadEngine {
struct SSetLightAttenuationNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 light;
    float atten;
    ::NRadEngine::SPad<4> pad_;
    SSetLightAttenuationNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(light);
        RAD_INSPECT(atten);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetLightAttenuationNodeData) == 24, "sizeof NRadEngine::SSetLightAttenuationNodeData");
static_assert(offsetof(::NRadEngine::SSetLightAttenuationNodeData, actor) == 0, "offsetof NRadEngine::SSetLightAttenuationNodeData::actor");
static_assert(offsetof(::NRadEngine::SSetLightAttenuationNodeData, light) == 8, "offsetof NRadEngine::SSetLightAttenuationNodeData::light");
static_assert(offsetof(::NRadEngine::SSetLightAttenuationNodeData, atten) == 16, "offsetof NRadEngine::SSetLightAttenuationNodeData::atten");
static_assert(offsetof(::NRadEngine::SSetLightAttenuationNodeData, pad_) == 20, "offsetof NRadEngine::SSetLightAttenuationNodeData::pad_");
namespace NRadEngine {
class CSetLightAttenuationNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetLightAttenuationNode();
    void Enter(const ::NRadEngine::SSetLightAttenuationNodeData &);
    void Exit(const ::NRadEngine::SSetLightAttenuationNodeData &);
    unsigned int Update(const ::NRadEngine::SSetLightAttenuationNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetLightAttenuationNode) == 8, "sizeof NRadEngine::CSetLightAttenuationNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSetLightAttenuationNodeData::SSetLightAttenuationNodeData() { actor = ::NRadEngine::kEmptySymbol; light = ::NRadEngine::kEmptySymbol; atten = 2.0f; }
}
