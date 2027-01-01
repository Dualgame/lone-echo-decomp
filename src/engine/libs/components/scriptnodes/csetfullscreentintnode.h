#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SSetFullScreenTintNodeData; }
namespace NRadEngine {
struct SSetFullScreenTintNodeData {
public:
    ::NRadEngine::C3Vector tint;
    float saturation;
    unsigned int restore;
    ::NRadEngine::SPad<4> pad_;
    SSetFullScreenTintNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT_AS(tint.x, "tintr");
        RAD_INSPECT_AS(tint.y, "tintg");
        RAD_INSPECT_AS(tint.z, "tintb");
        RAD_INSPECT(saturation);
        RAD_INSPECT(restore);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetFullScreenTintNodeData) == 24, "sizeof NRadEngine::SSetFullScreenTintNodeData");
static_assert(offsetof(::NRadEngine::SSetFullScreenTintNodeData, tint) == 0, "offsetof NRadEngine::SSetFullScreenTintNodeData::tint");
static_assert(offsetof(::NRadEngine::SSetFullScreenTintNodeData, saturation) == 12, "offsetof NRadEngine::SSetFullScreenTintNodeData::saturation");
static_assert(offsetof(::NRadEngine::SSetFullScreenTintNodeData, restore) == 16, "offsetof NRadEngine::SSetFullScreenTintNodeData::restore");
static_assert(offsetof(::NRadEngine::SSetFullScreenTintNodeData, pad_) == 20, "offsetof NRadEngine::SSetFullScreenTintNodeData::pad_");
namespace NRadEngine {
class CSetFullScreenTintNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::C3Vector prevtint;
    float prevsaturation;
    CSetFullScreenTintNode();
    void Enter(const ::NRadEngine::SSetFullScreenTintNodeData &);
    void Exit(const ::NRadEngine::SSetFullScreenTintNodeData &);
    unsigned int Update(const ::NRadEngine::SSetFullScreenTintNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetFullScreenTintNode) == 24, "sizeof NRadEngine::CSetFullScreenTintNode");
static_assert(offsetof(::NRadEngine::CSetFullScreenTintNode, prevtint) == 8, "offsetof NRadEngine::CSetFullScreenTintNode::prevtint");
static_assert(offsetof(::NRadEngine::CSetFullScreenTintNode, prevsaturation) == 20, "offsetof NRadEngine::CSetFullScreenTintNode::prevsaturation");

namespace NRadEngine {
inline SSetFullScreenTintNodeData::SSetFullScreenTintNodeData() {}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
