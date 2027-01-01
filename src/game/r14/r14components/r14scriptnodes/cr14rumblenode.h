#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14RumbleCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14RumbleNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14RumbleNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::NRadGame::SR14RumbleData shakedata;
    unsigned int condition;
    ::NRadEngine::SPad<4> pad;
    SR14RumbleNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(shakedata);
        RAD_INSPECT(condition);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RumbleNodeData) == 64, "sizeof NRadEngine::NRadGame::SR14RumbleNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14RumbleNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14RumbleNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleNodeData, shakedata) == 16, "offsetof NRadEngine::NRadGame::SR14RumbleNodeData::shakedata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleNodeData, condition) == 56, "offsetof NRadEngine::NRadGame::SR14RumbleNodeData::condition");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleNodeData, pad) == 60, "offsetof NRadEngine::NRadGame::SR14RumbleNodeData::pad");
namespace NRadEngine { namespace NRadGame {
class CR14RumbleNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14RumbleCS> rumble;
    ::NRadEngine::CFuture<unsigned __int64> shakeid;
    CR14RumbleNode();
    void Enter(const ::NRadEngine::NRadGame::SR14RumbleNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14RumbleNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14RumbleNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RumbleNode) == 104, "sizeof NRadEngine::NRadGame::CR14RumbleNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RumbleNode, rumble) == 8, "offsetof NRadEngine::NRadGame::CR14RumbleNode::rumble");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RumbleNode, shakeid) == 56, "offsetof NRadEngine::NRadGame::CR14RumbleNode::shakeid");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RumbleNodeData::SR14RumbleNodeData() { condition = 1; }
}}
namespace NRadEngine { namespace NRadGame {
}}

inline NRadEngine::NRadGame::CR14RumbleNode::CR14RumbleNode() {}
