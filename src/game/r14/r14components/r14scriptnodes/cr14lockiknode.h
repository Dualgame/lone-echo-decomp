#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CIKCS; }
namespace NRadEngine { namespace NRadGame { struct SR14LockIKNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14LockIKJointData {
public:
    ::NRadEngine::CSymbol64 controlname;
    ::NRadEngine::CSymbol64 evaluatorname;
    float posweight;
    float oriweight;
    SR14LockIKJointData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14LockIKJointData) == 24, "sizeof NRadEngine::NRadGame::SR14LockIKJointData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LockIKJointData, controlname) == 0, "offsetof NRadEngine::NRadGame::SR14LockIKJointData::controlname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LockIKJointData, evaluatorname) == 8, "offsetof NRadEngine::NRadGame::SR14LockIKJointData::evaluatorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LockIKJointData, posweight) == 16, "offsetof NRadEngine::NRadGame::SR14LockIKJointData::posweight");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LockIKJointData, oriweight) == 20, "offsetof NRadEngine::NRadGame::SR14LockIKJointData::oriweight");
namespace NRadEngine { namespace NRadGame {
struct SR14LockIKNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    float blendintime;
    float blendouttime;
    ::NRadEngine::NRadGame::SR14LockIKJointData lh;
    ::NRadEngine::NRadGame::SR14LockIKJointData rh;
    ::NRadEngine::NRadGame::SR14LockIKJointData lf;
    ::NRadEngine::NRadGame::SR14LockIKJointData rf;
    SR14LockIKNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; blendintime = 0.0f; blendouttime = 0.0f; }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(blendintime);
        RAD_INSPECT(blendouttime);
        RAD_INSPECT(lh);
        RAD_INSPECT(rh);
        RAD_INSPECT(lf);
        RAD_INSPECT(rf);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14LockIKNodeData) == 120, "sizeof NRadEngine::NRadGame::SR14LockIKNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LockIKNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14LockIKNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LockIKNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14LockIKNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LockIKNodeData, blendintime) == 16, "offsetof NRadEngine::NRadGame::SR14LockIKNodeData::blendintime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LockIKNodeData, blendouttime) == 20, "offsetof NRadEngine::NRadGame::SR14LockIKNodeData::blendouttime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LockIKNodeData, lh) == 24, "offsetof NRadEngine::NRadGame::SR14LockIKNodeData::lh");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LockIKNodeData, rh) == 48, "offsetof NRadEngine::NRadGame::SR14LockIKNodeData::rh");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LockIKNodeData, lf) == 72, "offsetof NRadEngine::NRadGame::SR14LockIKNodeData::lf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LockIKNodeData, rf) == 96, "offsetof NRadEngine::NRadGame::SR14LockIKNodeData::rf");
namespace NRadEngine { namespace NRadGame {
class CR14LockIKNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::CIKCS> ik;
    CR14LockIKNode();
    void Enter(const ::NRadEngine::NRadGame::SR14LockIKNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14LockIKNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14LockIKNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LockIKNode) == 56, "sizeof NRadEngine::NRadGame::CR14LockIKNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LockIKNode, ik) == 8, "offsetof NRadEngine::NRadGame::CR14LockIKNode::ik");
namespace NRadEngine { namespace NRadGame {
inline SR14LockIKJointData::SR14LockIKJointData() { controlname = kEmptySymbol; evaluatorname = kEmptySymbol; posweight = 0.0f; oriweight = 0.0f; }
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14LockIKJointData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(controlname);
    RAD_INSPECT(evaluatorname);
    RAD_INSPECT(posweight);
    RAD_INSPECT(oriweight);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine { namespace NRadGame {
inline CR14LockIKNode::CR14LockIKNode() {}
}}
