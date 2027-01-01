#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetTransferOwnershipNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetTransferOwnershipNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 toownerid;
    SR14NetTransferOwnershipNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(toownerid);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetTransferOwnershipNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14NetTransferOwnershipNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTransferOwnershipNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14NetTransferOwnershipNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTransferOwnershipNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14NetTransferOwnershipNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTransferOwnershipNodeData, toownerid) == 16, "offsetof NRadEngine::NRadGame::SR14NetTransferOwnershipNodeData::toownerid");
namespace NRadEngine { namespace NRadGame {
class CR14NetTransferOwnershipNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CDeferredMethodMarker marker;
    CR14NetTransferOwnershipNode();
    void Enter(const ::NRadEngine::NRadGame::SR14NetTransferOwnershipNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14NetTransferOwnershipNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14NetTransferOwnershipNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetTransferOwnershipNode) == 24, "sizeof NRadEngine::NRadGame::CR14NetTransferOwnershipNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetTransferOwnershipNode, marker) == 8, "offsetof NRadEngine::NRadGame::CR14NetTransferOwnershipNode::marker");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14NetTransferOwnershipNodeData::SR14NetTransferOwnershipNodeData() : actorname(::NRadEngine::kEmptySymbol), componentname(::NRadEngine::kEmptySymbol), toownerid(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
