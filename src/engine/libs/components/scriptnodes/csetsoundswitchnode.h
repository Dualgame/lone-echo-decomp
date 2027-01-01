#pragma once

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SSetSoundSwitchNodeData; }
namespace NRadEngine {
struct SSetSoundSwitchNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSoundSymbol switchgroup;
    ::NRadEngine::CSoundSymbol switchvalue;
    unsigned int is2d;
    unsigned int setonallemitters;
    SSetSoundSwitchNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(switchgroup);
        RAD_INSPECT(switchvalue);
        RAD_INSPECT(is2d);
        RAD_INSPECT(setonallemitters);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetSoundSwitchNodeData) == 24, "sizeof NRadEngine::SSetSoundSwitchNodeData");
static_assert(offsetof(::NRadEngine::SSetSoundSwitchNodeData, actor) == 0, "offsetof NRadEngine::SSetSoundSwitchNodeData::actor");
static_assert(offsetof(::NRadEngine::SSetSoundSwitchNodeData, switchgroup) == 8, "offsetof NRadEngine::SSetSoundSwitchNodeData::switchgroup");
static_assert(offsetof(::NRadEngine::SSetSoundSwitchNodeData, switchvalue) == 12, "offsetof NRadEngine::SSetSoundSwitchNodeData::switchvalue");
static_assert(offsetof(::NRadEngine::SSetSoundSwitchNodeData, is2d) == 16, "offsetof NRadEngine::SSetSoundSwitchNodeData::is2d");
static_assert(offsetof(::NRadEngine::SSetSoundSwitchNodeData, setonallemitters) == 20, "offsetof NRadEngine::SSetSoundSwitchNodeData::setonallemitters");
namespace NRadEngine {
class CSetSoundSwitchNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetSoundSwitchNode();
    void Enter(const ::NRadEngine::SSetSoundSwitchNodeData &);
    void Exit(const ::NRadEngine::SSetSoundSwitchNodeData &);
    unsigned int Update(const ::NRadEngine::SSetSoundSwitchNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetSoundSwitchNode) == 8, "sizeof NRadEngine::CSetSoundSwitchNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
inline NRadEngine::SSetSoundSwitchNodeData::SSetSoundSwitchNodeData() {
    actor = ::NRadEngine::kEmptySymbol;
    switchgroup = ::NRadEngine::CSoundSymbol();
    switchvalue = ::NRadEngine::CSoundSymbol();
    is2d = 0;
    setonallemitters = 0;
}
