#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14SocketCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14EnableSocketLinksNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14EnableSocketLinksNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    unsigned int link;
    unsigned int unlink;
    SR14EnableSocketLinksNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(component);
        RAD_INSPECT(link);
        RAD_INSPECT(unlink);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14EnableSocketLinksNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14EnableSocketLinksNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableSocketLinksNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SR14EnableSocketLinksNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableSocketLinksNodeData, component) == 8, "offsetof NRadEngine::NRadGame::SR14EnableSocketLinksNodeData::component");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableSocketLinksNodeData, link) == 16, "offsetof NRadEngine::NRadGame::SR14EnableSocketLinksNodeData::link");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableSocketLinksNodeData, unlink) == 20, "offsetof NRadEngine::NRadGame::SR14EnableSocketLinksNodeData::unlink");
namespace NRadEngine { namespace NRadGame {
class CR14EnableSocketLinksNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> hsocket;
    CR14EnableSocketLinksNode();
    void Enter(const ::NRadEngine::NRadGame::SR14EnableSocketLinksNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14EnableSocketLinksNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14EnableSocketLinksNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14EnableSocketLinksNode) == 56, "sizeof NRadEngine::NRadGame::CR14EnableSocketLinksNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14EnableSocketLinksNode, hsocket) == 8, "offsetof NRadEngine::NRadGame::CR14EnableSocketLinksNode::hsocket");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14EnableSocketLinksNodeData::SR14EnableSocketLinksNodeData() { actor = ::NRadEngine::kEmptySymbol; component = ::NRadEngine::kEmptySymbol; link = 2; unlink = 2; }
}}
namespace NRadEngine { namespace NRadGame {
}}
