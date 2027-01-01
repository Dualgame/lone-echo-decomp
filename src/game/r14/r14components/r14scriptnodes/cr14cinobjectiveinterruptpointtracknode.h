#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14CinObjectiveInterruptPointTrackNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14CinObjectiveInterruptPointTrackNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    ::NRadEngine::CSymbol64 outputname;
    SR14CinObjectiveInterruptPointTrackNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(objectivename);
        RAD_INSPECT(outputname);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CinObjectiveInterruptPointTrackNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14CinObjectiveInterruptPointTrackNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CinObjectiveInterruptPointTrackNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14CinObjectiveInterruptPointTrackNodeData::objectivename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CinObjectiveInterruptPointTrackNodeData, outputname) == 8, "offsetof NRadEngine::NRadGame::SR14CinObjectiveInterruptPointTrackNodeData::outputname");
namespace NRadEngine { namespace NRadGame {
class CR14CinObjectiveInterruptPointTrackNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14CinObjectiveInterruptPointTrackNode();
    void Enter(const ::NRadEngine::NRadGame::SR14CinObjectiveInterruptPointTrackNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14CinObjectiveInterruptPointTrackNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14CinObjectiveInterruptPointTrackNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CinObjectiveInterruptPointTrackNode) == 8, "sizeof NRadEngine::NRadGame::CR14CinObjectiveInterruptPointTrackNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14CinObjectiveInterruptPointTrackNodeData::SR14CinObjectiveInterruptPointTrackNodeData() : objectivename(::NRadEngine::kEmptySymbol), outputname(::NRadEngine::kEmptySymbol) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
