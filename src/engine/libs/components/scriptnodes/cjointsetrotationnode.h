#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SJointSetRotationNodeData; }
namespace NRadEngine {
struct SJointSetRotationNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 jointname;
    unsigned int mode;
    ::NRadEngine::C3Vector orientation;
    ::NRadEngine::C3Vector axis;
    float angle;
    ::NRadEngine::SPad<4> _pad;
    unsigned int applytochildren;
    SJointSetRotationNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(jointname);
        RAD_INSPECT(mode);
        RAD_INSPECT(orientation);
        RAD_INSPECT(axis);
        RAD_INSPECT(angle);
        RAD_INSPECT(applytochildren);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SJointSetRotationNodeData) == 64, "sizeof NRadEngine::SJointSetRotationNodeData");
static_assert(offsetof(::NRadEngine::SJointSetRotationNodeData, actorname) == 0, "offsetof NRadEngine::SJointSetRotationNodeData::actorname");
static_assert(offsetof(::NRadEngine::SJointSetRotationNodeData, componentname) == 8, "offsetof NRadEngine::SJointSetRotationNodeData::componentname");
static_assert(offsetof(::NRadEngine::SJointSetRotationNodeData, jointname) == 16, "offsetof NRadEngine::SJointSetRotationNodeData::jointname");
static_assert(offsetof(::NRadEngine::SJointSetRotationNodeData, mode) == 24, "offsetof NRadEngine::SJointSetRotationNodeData::mode");
static_assert(offsetof(::NRadEngine::SJointSetRotationNodeData, orientation) == 28, "offsetof NRadEngine::SJointSetRotationNodeData::orientation");
static_assert(offsetof(::NRadEngine::SJointSetRotationNodeData, axis) == 40, "offsetof NRadEngine::SJointSetRotationNodeData::axis");
static_assert(offsetof(::NRadEngine::SJointSetRotationNodeData, angle) == 52, "offsetof NRadEngine::SJointSetRotationNodeData::angle");
static_assert(offsetof(::NRadEngine::SJointSetRotationNodeData, _pad) == 56, "offsetof NRadEngine::SJointSetRotationNodeData::_pad");
static_assert(offsetof(::NRadEngine::SJointSetRotationNodeData, applytochildren) == 60, "offsetof NRadEngine::SJointSetRotationNodeData::applytochildren");
namespace NRadEngine {
class CJointSetRotationNode : public ::NRadEngine::CComponentScriptNode {
public:
    CJointSetRotationNode();
    void Enter(const ::NRadEngine::SJointSetRotationNodeData &);
    void Exit(const ::NRadEngine::SJointSetRotationNodeData &);
    __int64 Update(const ::NRadEngine::SJointSetRotationNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CJointSetRotationNode) == 8, "sizeof NRadEngine::CJointSetRotationNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline SJointSetRotationNodeData::SJointSetRotationNodeData() {
    actorname = kEmptySymbol;
    componentname = kEmptySymbol;
    jointname = kEmptySymbol;
    mode = 0;
    orientation = C3Vector::zero;
    axis = C3Vector::unity;
    angle = 0.0f;
    applytochildren = 0;
}
}
