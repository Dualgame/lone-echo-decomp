#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14SocketCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SocketPlugCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14LinkSocketNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14LinkSocketNodeData {
public:
    ::NRadEngine::CSymbol64 socketactor;
    ::NRadEngine::CSymbol64 socketcomponent;
    ::NRadEngine::CSymbol64 socketplugactor;
    ::NRadEngine::CSymbol64 socketplugcomponent;
    unsigned int link;
    ::NRadEngine::SPad<4> pad_;
    SR14LinkSocketNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(socketactor);
        RAD_INSPECT(socketcomponent);
        RAD_INSPECT(socketplugactor);
        RAD_INSPECT(socketplugcomponent);
        RAD_INSPECT(link);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14LinkSocketNodeData) == 40, "sizeof NRadEngine::NRadGame::SR14LinkSocketNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinkSocketNodeData, socketactor) == 0, "offsetof NRadEngine::NRadGame::SR14LinkSocketNodeData::socketactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinkSocketNodeData, socketcomponent) == 8, "offsetof NRadEngine::NRadGame::SR14LinkSocketNodeData::socketcomponent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinkSocketNodeData, socketplugactor) == 16, "offsetof NRadEngine::NRadGame::SR14LinkSocketNodeData::socketplugactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinkSocketNodeData, socketplugcomponent) == 24, "offsetof NRadEngine::NRadGame::SR14LinkSocketNodeData::socketplugcomponent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinkSocketNodeData, link) == 32, "offsetof NRadEngine::NRadGame::SR14LinkSocketNodeData::link");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinkSocketNodeData, pad_) == 36, "offsetof NRadEngine::NRadGame::SR14LinkSocketNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14LinkSocketNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketCS> hsocket;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SocketPlugCS> hsocketplug;
    unsigned __int64 framecount;
    CR14LinkSocketNode();
    void Enter(const ::NRadEngine::NRadGame::SR14LinkSocketNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14LinkSocketNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14LinkSocketNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LinkSocketNode) == 112, "sizeof NRadEngine::NRadGame::CR14LinkSocketNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LinkSocketNode, hsocket) == 8, "offsetof NRadEngine::NRadGame::CR14LinkSocketNode::hsocket");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LinkSocketNode, hsocketplug) == 56, "offsetof NRadEngine::NRadGame::CR14LinkSocketNode::hsocketplug");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LinkSocketNode, framecount) == 104, "offsetof NRadEngine::NRadGame::CR14LinkSocketNode::framecount");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14LinkSocketNodeData::SR14LinkSocketNodeData() { socketactor = ::NRadEngine::kEmptySymbol; socketcomponent = ::NRadEngine::kEmptySymbol; socketplugactor = ::NRadEngine::kEmptySymbol; socketplugcomponent = ::NRadEngine::kEmptySymbol; link = 0; }
}}
namespace NRadEngine { namespace NRadGame {
}}
