#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14ObjectiveNagConditionNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14ObjectiveNagConditionNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    unsigned int nagcondition;
    float initialdelay;
    float timebetweennags;
    float timebetweengrowth;
    unsigned __int64 maxnags;
    unsigned int requiretimesincedialogue;
    float timesincedialogue;
    ::NRadEngine::CSymbol64 dialogueactor;
    SR14ObjectiveNagConditionNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(objectivename);
        RAD_INSPECT(nagcondition);
        RAD_INSPECT(initialdelay);
        RAD_INSPECT(timebetweennags);
        RAD_INSPECT(timebetweengrowth);
        RAD_INSPECT(maxnags);
        RAD_INSPECT(requiretimesincedialogue);
        RAD_INSPECT(timesincedialogue);
        RAD_INSPECT(dialogueactor);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData) == 48, "sizeof NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData::objectivename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData, nagcondition) == 8, "offsetof NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData::nagcondition");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData, initialdelay) == 12, "offsetof NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData::initialdelay");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData, timebetweennags) == 16, "offsetof NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData::timebetweennags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData, timebetweengrowth) == 20, "offsetof NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData::timebetweengrowth");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData, maxnags) == 24, "offsetof NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData::maxnags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData, requiretimesincedialogue) == 32, "offsetof NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData::requiretimesincedialogue");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData, timesincedialogue) == 36, "offsetof NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData::timesincedialogue");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData, dialogueactor) == 40, "offsetof NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData::dialogueactor");
namespace NRadEngine { namespace NRadGame {
class CR14ObjectiveNagConditionNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14ObjectiveNagConditionNode();
    void Enter(const ::NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14ObjectiveNagConditionNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ObjectiveNagConditionNode) == 8, "sizeof NRadEngine::NRadGame::CR14ObjectiveNagConditionNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14ObjectiveNagConditionNodeData::SR14ObjectiveNagConditionNodeData() : objectivename(::NRadEngine::kEmptySymbol), initialdelay(1e+01f), timebetweennags(3e+01f), timebetweengrowth(15.0f), maxnags(0), requiretimesincedialogue(0), timesincedialogue(1e+01f), dialogueactor(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
