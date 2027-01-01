#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14LoadSettingsNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14LoadSettingsNodeData {
public:
    unsigned int multiplayer;
    ::NRadEngine::SPad<4> pad;
    SR14LoadSettingsNodeData();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14LoadSettingsNodeData) == 8, "sizeof NRadEngine::NRadGame::SR14LoadSettingsNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LoadSettingsNodeData, multiplayer) == 0, "offsetof NRadEngine::NRadGame::SR14LoadSettingsNodeData::multiplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LoadSettingsNodeData, pad) == 4, "offsetof NRadEngine::NRadGame::SR14LoadSettingsNodeData::pad");
namespace NRadEngine { namespace NRadGame {
class CR14LoadSettingsNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14LoadSettingsNode();
    void Enter(const ::NRadEngine::NRadGame::SR14LoadSettingsNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14LoadSettingsNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14LoadSettingsNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LoadSettingsNode) == 8, "sizeof NRadEngine::NRadGame::CR14LoadSettingsNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14LoadSettingsNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(multiplayer);
    return 0;
}
}}

inline NRadEngine::NRadGame::SR14LoadSettingsNodeData::SR14LoadSettingsNodeData() { multiplayer = 0; }
