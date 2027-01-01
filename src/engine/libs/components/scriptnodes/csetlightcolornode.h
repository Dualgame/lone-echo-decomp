#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetLightColorNodeData; }
namespace NRadEngine {
struct SSetLightColorNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 light;
    float red;
    float green;
    float blue;
    ::NRadEngine::SPad<4> pad_;
    SSetLightColorNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(light);
        RAD_INSPECT(red);
        RAD_INSPECT(green);
        RAD_INSPECT(blue);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetLightColorNodeData) == 32, "sizeof NRadEngine::SSetLightColorNodeData");
static_assert(offsetof(::NRadEngine::SSetLightColorNodeData, actor) == 0, "offsetof NRadEngine::SSetLightColorNodeData::actor");
static_assert(offsetof(::NRadEngine::SSetLightColorNodeData, light) == 8, "offsetof NRadEngine::SSetLightColorNodeData::light");
static_assert(offsetof(::NRadEngine::SSetLightColorNodeData, red) == 16, "offsetof NRadEngine::SSetLightColorNodeData::red");
static_assert(offsetof(::NRadEngine::SSetLightColorNodeData, green) == 20, "offsetof NRadEngine::SSetLightColorNodeData::green");
static_assert(offsetof(::NRadEngine::SSetLightColorNodeData, blue) == 24, "offsetof NRadEngine::SSetLightColorNodeData::blue");
static_assert(offsetof(::NRadEngine::SSetLightColorNodeData, pad_) == 28, "offsetof NRadEngine::SSetLightColorNodeData::pad_");
namespace NRadEngine {
class CSetLightColorNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetLightColorNode();
    void Enter(const ::NRadEngine::SSetLightColorNodeData &);
    void Exit(const ::NRadEngine::SSetLightColorNodeData &);
    unsigned int Update(const ::NRadEngine::SSetLightColorNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetLightColorNode) == 8, "sizeof NRadEngine::CSetLightColorNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSetLightColorNodeData::SSetLightColorNodeData() { actor = ::NRadEngine::kEmptySymbol; light = ::NRadEngine::kEmptySymbol; red = 1.0f; green = 1.0f; blue = 1.0f; }
}
