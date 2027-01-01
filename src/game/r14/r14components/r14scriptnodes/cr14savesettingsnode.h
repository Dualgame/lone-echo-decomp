#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SaveSettingsNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SaveSettingsNodeData {
public:
    unsigned int multiplayer;
    ::NRadEngine::SPad<4> pad;
    SR14SaveSettingsNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SaveSettingsNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14SaveSettingsNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SaveSettingsNodeData, multiplayer) == 0, "offsetof NRadEngine::NRadGame::SR14SaveSettingsNodeData::multiplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SaveSettingsNodeData, pad) == 4, "offsetof NRadEngine::NRadGame::SR14SaveSettingsNodeData::pad");
namespace NRadEngine { namespace NRadGame {
class CR14SaveSettingsNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SaveSettingsNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SaveSettingsNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SaveSettingsNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14SaveSettingsNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SaveSettingsNode) == 8, "sizeof NRadEngine::NRadGame::CR14SaveSettingsNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14SaveSettingsNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(multiplayer);
    return 0;
}
}}

inline NRadEngine::NRadGame::SR14SaveSettingsNodeData::SR14SaveSettingsNodeData() { multiplayer = 0; }
