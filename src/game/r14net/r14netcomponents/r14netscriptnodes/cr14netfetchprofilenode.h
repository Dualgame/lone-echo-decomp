#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetFetchProfileNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetFetchProfileNodeData {
public:
    ::NRadEngine::CSymbol64 accountid = ::NRadEngine::CSymbol64((__int64)0);
    float timeout = 10.0f;
    ::NRadEngine::SPad<4> pad;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(accountid);
        RAD_INSPECT(timeout);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetFetchProfileNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14NetFetchProfileNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetFetchProfileNodeData, accountid) == 0, "offsetof NRadEngine::NRadGame::SR14NetFetchProfileNodeData::accountid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetFetchProfileNodeData, timeout) == 8, "offsetof NRadEngine::NRadGame::SR14NetFetchProfileNodeData::timeout");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetFetchProfileNodeData, pad) == 12, "offsetof NRadEngine::NRadGame::SR14NetFetchProfileNodeData::pad");
namespace NRadEngine { namespace NRadGame {
class CR14NetFetchProfileNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CFuture<unsigned __int64> requestid;
    void Enter(const ::NRadEngine::NRadGame::SR14NetFetchProfileNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetFetchProfileNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14NetFetchProfileNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetFetchProfileNode) == 56, "sizeof NRadEngine::NRadGame::CR14NetFetchProfileNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetFetchProfileNode, requestid) == 8, "offsetof NRadEngine::NRadGame::CR14NetFetchProfileNode::requestid");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
