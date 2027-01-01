#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetAcknowledgementFlagNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetAcknowledgementFlagNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 flagname;
    unsigned int flagvalue;
    ::NRadEngine::SPad<4> _pad;
    SR14SetAcknowledgementFlagNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(flagname);
        RAD_INSPECT(flagvalue);
        RAD_INSPECT(_pad);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData) == 32, "sizeof NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData, flagname) == 16, "offsetof NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData::flagname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData, flagvalue) == 24, "offsetof NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData::flagvalue");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData, _pad) == 28, "offsetof NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData::_pad");
namespace NRadEngine { namespace NRadGame {
class CR14SetAcknowledgementFlagNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetAcknowledgementFlagNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetAcknowledgementFlagNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetAcknowledgementFlagNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetAcknowledgementFlagNodeData::SR14SetAcknowledgementFlagNodeData() : actorname(::NRadEngine::kEmptySymbol), componentname(::NRadEngine::kEmptySymbol), flagname(::NRadEngine::kEmptySymbol), flagvalue(0) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
