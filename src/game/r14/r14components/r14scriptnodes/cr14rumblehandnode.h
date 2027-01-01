#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14RumbleCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14RumbleHandNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14RumbleHandNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    unsigned __int64 arm;
    ::NRadEngine::NRadGame::SR14RumbleData shakedata;
    SR14RumbleHandNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(arm);
        RAD_INSPECT(shakedata);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RumbleHandNodeData) == 64, "sizeof NRadEngine::NRadGame::SR14RumbleHandNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleHandNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14RumbleHandNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleHandNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14RumbleHandNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleHandNodeData, arm) == 16, "offsetof NRadEngine::NRadGame::SR14RumbleHandNodeData::arm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleHandNodeData, shakedata) == 24, "offsetof NRadEngine::NRadGame::SR14RumbleHandNodeData::shakedata");
namespace NRadEngine { namespace NRadGame {
class CR14RumbleHandNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::NRadGame::SR14RumbleData runtimedata;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14RumbleCS> rumble;
    ::NRadEngine::CFuture<unsigned __int64> shakeid;
    CR14RumbleHandNode() : runtimedata(), rumble(), shakeid() {}
    void Enter(const ::NRadEngine::NRadGame::SR14RumbleHandNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14RumbleHandNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14RumbleHandNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RumbleHandNode) == 144, "sizeof NRadEngine::NRadGame::CR14RumbleHandNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RumbleHandNode, runtimedata) == 8, "offsetof NRadEngine::NRadGame::CR14RumbleHandNode::runtimedata");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RumbleHandNode, rumble) == 48, "offsetof NRadEngine::NRadGame::CR14RumbleHandNode::rumble");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RumbleHandNode, shakeid) == 96, "offsetof NRadEngine::NRadGame::CR14RumbleHandNode::shakeid");

#include "engine/libs/input/data/scontrollershakedata.h"
namespace NRadEngine {

}

namespace NRadEngine { namespace NRadGame {

}}

namespace NRadEngine {

}

namespace NRadEngine { namespace NRadGame {

}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RumbleHandNodeData::SR14RumbleHandNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; arm = 0; }
}}
namespace NRadEngine { namespace NRadGame {
}}
