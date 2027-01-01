#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetFullScreenFoliageAnimationIntensityNodeData; }
namespace NRadEngine {
struct SSetFullScreenFoliageAnimationIntensityNodeData {
public:
    float intensity;
    unsigned int restore;
    SSetFullScreenFoliageAnimationIntensityNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(intensity);
        RAD_INSPECT(restore);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetFullScreenFoliageAnimationIntensityNodeData) == 8, "sizeof NRadEngine::SSetFullScreenFoliageAnimationIntensityNodeData");
static_assert(offsetof(::NRadEngine::SSetFullScreenFoliageAnimationIntensityNodeData, intensity) == 0, "offsetof NRadEngine::SSetFullScreenFoliageAnimationIntensityNodeData::intensity");
static_assert(offsetof(::NRadEngine::SSetFullScreenFoliageAnimationIntensityNodeData, restore) == 4, "offsetof NRadEngine::SSetFullScreenFoliageAnimationIntensityNodeData::restore");
namespace NRadEngine {
class CSetFullScreenFoliageAnimationIntensityNode : public ::NRadEngine::CComponentScriptNode {
public:
    float previntensity;
    ::NRadEngine::SPad<4> pad_;
    CSetFullScreenFoliageAnimationIntensityNode();
    void Enter(const ::NRadEngine::SSetFullScreenFoliageAnimationIntensityNodeData &);
    void Exit(const ::NRadEngine::SSetFullScreenFoliageAnimationIntensityNodeData &);
    __int64 Update(const ::NRadEngine::SSetFullScreenFoliageAnimationIntensityNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetFullScreenFoliageAnimationIntensityNode) == 16, "sizeof NRadEngine::CSetFullScreenFoliageAnimationIntensityNode");
static_assert(offsetof(::NRadEngine::CSetFullScreenFoliageAnimationIntensityNode, previntensity) == 8, "offsetof NRadEngine::CSetFullScreenFoliageAnimationIntensityNode::previntensity");
static_assert(offsetof(::NRadEngine::CSetFullScreenFoliageAnimationIntensityNode, pad_) == 12, "offsetof NRadEngine::CSetFullScreenFoliageAnimationIntensityNode::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSetFullScreenFoliageAnimationIntensityNodeData::SSetFullScreenFoliageAnimationIntensityNodeData() {}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CSetFullScreenFoliageAnimationIntensityNode::CSetFullScreenFoliageAnimationIntensityNode() {}
