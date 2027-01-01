#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
namespace NRadEngine { namespace NRadGame { struct SR14SetMultiplayerTutorialCompleteNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetMultiplayerTutorialCompleteNodeData {
public:
    SR14SetMultiplayerTutorialCompleteNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetMultiplayerTutorialCompleteNodeData) == 1, "sizeof NRadEngine::NRadGame::SR14SetMultiplayerTutorialCompleteNodeData");
namespace NRadEngine { namespace NRadGame {
class CR14SetMultiplayerTutorialCompleteNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetMultiplayerTutorialCompleteNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetMultiplayerTutorialCompleteNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetMultiplayerTutorialCompleteNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14SetMultiplayerTutorialCompleteNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetMultiplayerTutorialCompleteNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetMultiplayerTutorialCompleteNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetMultiplayerTutorialCompleteNodeData::SR14SetMultiplayerTutorialCompleteNodeData() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14SetMultiplayerTutorialCompleteNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}}
