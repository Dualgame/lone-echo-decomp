#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14EnableKillVolumeNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14EnableKillVolumeNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    unsigned int enable;
    ::NRadEngine::SPad<4> pad_;
    SR14EnableKillVolumeNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(component);
        RAD_INSPECT(enable);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14EnableKillVolumeNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14EnableKillVolumeNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableKillVolumeNodeData, actor) == 0, "offsetof NRadEngine::NRadGame::SR14EnableKillVolumeNodeData::actor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableKillVolumeNodeData, component) == 8, "offsetof NRadEngine::NRadGame::SR14EnableKillVolumeNodeData::component");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableKillVolumeNodeData, enable) == 16, "offsetof NRadEngine::NRadGame::SR14EnableKillVolumeNodeData::enable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableKillVolumeNodeData, pad_) == 20, "offsetof NRadEngine::NRadGame::SR14EnableKillVolumeNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14EnableKillVolumeNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14EnableKillVolumeNode();
    void Enter(const ::NRadEngine::NRadGame::SR14EnableKillVolumeNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14EnableKillVolumeNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14EnableKillVolumeNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14EnableKillVolumeNode) == 8, "sizeof NRadEngine::NRadGame::CR14EnableKillVolumeNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14EnableKillVolumeNodeData::SR14EnableKillVolumeNodeData() { actor = ::NRadEngine::kEmptySymbol; component = ::NRadEngine::kEmptySymbol; enable = 1; }
}}
namespace NRadEngine { namespace NRadGame {
}}
