#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14EnableHeadlookNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14EnableHeadlookNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 targetactor;
    ::NRadEngine::CSymbol64 targetactorgs;
    ::NRadEngine::CSymbol64 targetjoint;
    unsigned int enable;
    unsigned int targetplayer;
    unsigned int playertargetposition;
    unsigned int useheadlook;
    unsigned int usesmoothpursuitmovement;
    unsigned int usesaccademovement;
    unsigned int usevergencemovement;
    unsigned int useblinks;
    unsigned int useadditiveheadanimations;
    unsigned int ignoremaxextent;
    SR14EnableHeadlookNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(targetactor);
        RAD_INSPECT(targetactorgs);
        RAD_INSPECT(targetjoint);
        RAD_INSPECT(enable);
        RAD_INSPECT(targetplayer);
        RAD_INSPECT(playertargetposition);
        RAD_INSPECT(useheadlook);
        RAD_INSPECT(usesmoothpursuitmovement);
        RAD_INSPECT(usesaccademovement);
        RAD_INSPECT(usevergencemovement);
        RAD_INSPECT(useblinks);
        RAD_INSPECT(useadditiveheadanimations);
        RAD_INSPECT(ignoremaxextent);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14EnableHeadlookNodeData) == 80, "sizeof NRadEngine::NRadGame::SR14EnableHeadlookNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableHeadlookNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14EnableHeadlookNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableHeadlookNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14EnableHeadlookNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableHeadlookNodeData, targetactor) == 16, "offsetof NRadEngine::NRadGame::SR14EnableHeadlookNodeData::targetactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableHeadlookNodeData, targetactorgs) == 24, "offsetof NRadEngine::NRadGame::SR14EnableHeadlookNodeData::targetactorgs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableHeadlookNodeData, targetjoint) == 32, "offsetof NRadEngine::NRadGame::SR14EnableHeadlookNodeData::targetjoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableHeadlookNodeData, enable) == 40, "offsetof NRadEngine::NRadGame::SR14EnableHeadlookNodeData::enable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableHeadlookNodeData, targetplayer) == 44, "offsetof NRadEngine::NRadGame::SR14EnableHeadlookNodeData::targetplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableHeadlookNodeData, playertargetposition) == 48, "offsetof NRadEngine::NRadGame::SR14EnableHeadlookNodeData::playertargetposition");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableHeadlookNodeData, useheadlook) == 52, "offsetof NRadEngine::NRadGame::SR14EnableHeadlookNodeData::useheadlook");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableHeadlookNodeData, usesmoothpursuitmovement) == 56, "offsetof NRadEngine::NRadGame::SR14EnableHeadlookNodeData::usesmoothpursuitmovement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableHeadlookNodeData, usesaccademovement) == 60, "offsetof NRadEngine::NRadGame::SR14EnableHeadlookNodeData::usesaccademovement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableHeadlookNodeData, usevergencemovement) == 64, "offsetof NRadEngine::NRadGame::SR14EnableHeadlookNodeData::usevergencemovement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableHeadlookNodeData, useblinks) == 68, "offsetof NRadEngine::NRadGame::SR14EnableHeadlookNodeData::useblinks");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableHeadlookNodeData, useadditiveheadanimations) == 72, "offsetof NRadEngine::NRadGame::SR14EnableHeadlookNodeData::useadditiveheadanimations");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableHeadlookNodeData, ignoremaxextent) == 76, "offsetof NRadEngine::NRadGame::SR14EnableHeadlookNodeData::ignoremaxextent");
namespace NRadEngine { namespace NRadGame {
class CR14EnableHeadlookNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14EnableHeadlookNode();
    void Enter(const ::NRadEngine::NRadGame::SR14EnableHeadlookNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14EnableHeadlookNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14EnableHeadlookNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14EnableHeadlookNode) == 8, "sizeof NRadEngine::NRadGame::CR14EnableHeadlookNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

inline NRadEngine::NRadGame::SR14EnableHeadlookNodeData::SR14EnableHeadlookNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; targetactor = ::NRadEngine::kEmptySymbol; targetactorgs = ::NRadEngine::kEmptySymbol; targetjoint = ::NRadEngine::kEmptySymbol; enable = 1; targetplayer = 1; useheadlook = 1; usesmoothpursuitmovement = 1; usesaccademovement = 1; usevergencemovement = 1; useblinks = 1; useadditiveheadanimations = 0; ignoremaxextent = 0; }
