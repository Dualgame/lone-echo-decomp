#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetGhostPlayerNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetGhostPlayerNodeData {
public:
    ::NRadEngine::CSymbol64 userid;
    unsigned int ghost = 0;
    ::NRadEngine::SPad<4> pad;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(userid);
        RAD_INSPECT(ghost);
        RAD_INSPECT(pad);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetGhostPlayerNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14NetGhostPlayerNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGhostPlayerNodeData, userid) == 0, "offsetof NRadEngine::NRadGame::SR14NetGhostPlayerNodeData::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGhostPlayerNodeData, ghost) == 8, "offsetof NRadEngine::NRadGame::SR14NetGhostPlayerNodeData::ghost");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetGhostPlayerNodeData, pad) == 12, "offsetof NRadEngine::NRadGame::SR14NetGhostPlayerNodeData::pad");
namespace NRadEngine { namespace NRadGame {
class CR14NetGhostPlayerNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14NetGhostPlayerNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetGhostPlayerNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetGhostPlayerNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetGhostPlayerNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetGhostPlayerNode) == 8, "sizeof NRadEngine::NRadGame::CR14NetGhostPlayerNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14NetGhostPlayerNode::CR14NetGhostPlayerNode() {}
