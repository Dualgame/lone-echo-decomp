#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CIKCS; }
namespace NRadEngine { namespace NRadGame { struct SR14AdvancedLockIKNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14AdvancedLockIKJointData {
public:
    ::NRadEngine::CSymbol64 controlname;
    ::NRadEngine::CSymbol64 evaluatorname;
    float posweight;
    float oriweight;
    SR14AdvancedLockIKJointData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(controlname);
        RAD_INSPECT(evaluatorname);
        RAD_INSPECT(posweight);
        RAD_INSPECT(oriweight);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14AdvancedLockIKJointData) == 24, "sizeof NRadEngine::NRadGame::SR14AdvancedLockIKJointData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AdvancedLockIKJointData, controlname) == 0, "offsetof NRadEngine::NRadGame::SR14AdvancedLockIKJointData::controlname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AdvancedLockIKJointData, evaluatorname) == 8, "offsetof NRadEngine::NRadGame::SR14AdvancedLockIKJointData::evaluatorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AdvancedLockIKJointData, posweight) == 16, "offsetof NRadEngine::NRadGame::SR14AdvancedLockIKJointData::posweight");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AdvancedLockIKJointData, oriweight) == 20, "offsetof NRadEngine::NRadGame::SR14AdvancedLockIKJointData::oriweight");
namespace NRadEngine { namespace NRadGame {
struct SR14AdvancedLockIKNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    unsigned int enable;
    float blendtime;
    ::NRadEngine::NRadGame::SR14AdvancedLockIKJointData lh;
    ::NRadEngine::NRadGame::SR14AdvancedLockIKJointData rh;
    ::NRadEngine::NRadGame::SR14AdvancedLockIKJointData lf;
    ::NRadEngine::NRadGame::SR14AdvancedLockIKJointData rf;
    SR14AdvancedLockIKNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; enable = 1; blendtime = 0.0f; }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(enable);
        RAD_INSPECT(blendtime);
        RAD_INSPECT(lh);
        RAD_INSPECT(rh);
        RAD_INSPECT(lf);
        RAD_INSPECT(rf);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14AdvancedLockIKNodeData) == 120, "sizeof NRadEngine::NRadGame::SR14AdvancedLockIKNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AdvancedLockIKNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14AdvancedLockIKNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AdvancedLockIKNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14AdvancedLockIKNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AdvancedLockIKNodeData, enable) == 16, "offsetof NRadEngine::NRadGame::SR14AdvancedLockIKNodeData::enable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AdvancedLockIKNodeData, blendtime) == 20, "offsetof NRadEngine::NRadGame::SR14AdvancedLockIKNodeData::blendtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AdvancedLockIKNodeData, lh) == 24, "offsetof NRadEngine::NRadGame::SR14AdvancedLockIKNodeData::lh");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AdvancedLockIKNodeData, rh) == 48, "offsetof NRadEngine::NRadGame::SR14AdvancedLockIKNodeData::rh");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AdvancedLockIKNodeData, lf) == 72, "offsetof NRadEngine::NRadGame::SR14AdvancedLockIKNodeData::lf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AdvancedLockIKNodeData, rf) == 96, "offsetof NRadEngine::NRadGame::SR14AdvancedLockIKNodeData::rf");
namespace NRadEngine { namespace NRadGame {
class CR14AdvancedLockIKNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::CIKCS> ik;
    CR14AdvancedLockIKNode();
    void Enter(const ::NRadEngine::NRadGame::SR14AdvancedLockIKNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14AdvancedLockIKNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14AdvancedLockIKNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14AdvancedLockIKNode) == 56, "sizeof NRadEngine::NRadGame::CR14AdvancedLockIKNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14AdvancedLockIKNode, ik) == 8, "offsetof NRadEngine::NRadGame::CR14AdvancedLockIKNode::ik");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14AdvancedLockIKJointData::SR14AdvancedLockIKJointData() { controlname = ::NRadEngine::kEmptySymbol; evaluatorname = ::NRadEngine::kEmptySymbol; posweight = 0.0f; oriweight = 0.0f; }
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine { namespace NRadGame {
inline CR14AdvancedLockIKNode::CR14AdvancedLockIKNode() {}
}}
