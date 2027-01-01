#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetLightIntensityNodeData; }
namespace NRadEngine {
struct SSetLightIntensityNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 light;
    float intensity;
    ::NRadEngine::SPad<4> pad_;
    SSetLightIntensityNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(light);
        RAD_INSPECT(intensity);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetLightIntensityNodeData) == 24, "sizeof NRadEngine::SSetLightIntensityNodeData");
static_assert(offsetof(::NRadEngine::SSetLightIntensityNodeData, actor) == 0, "offsetof NRadEngine::SSetLightIntensityNodeData::actor");
static_assert(offsetof(::NRadEngine::SSetLightIntensityNodeData, light) == 8, "offsetof NRadEngine::SSetLightIntensityNodeData::light");
static_assert(offsetof(::NRadEngine::SSetLightIntensityNodeData, intensity) == 16, "offsetof NRadEngine::SSetLightIntensityNodeData::intensity");
static_assert(offsetof(::NRadEngine::SSetLightIntensityNodeData, pad_) == 20, "offsetof NRadEngine::SSetLightIntensityNodeData::pad_");
namespace NRadEngine {
class CSetLightIntensityNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetLightIntensityNode();
    void Enter(const ::NRadEngine::SSetLightIntensityNodeData &);
    void Exit(const ::NRadEngine::SSetLightIntensityNodeData &);
    unsigned int Update(const ::NRadEngine::SSetLightIntensityNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetLightIntensityNode) == 8, "sizeof NRadEngine::CSetLightIntensityNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSetLightIntensityNodeData::SSetLightIntensityNodeData() { actor = ::NRadEngine::kEmptySymbol; light = ::NRadEngine::kEmptySymbol; intensity = 1.0f; }
}
