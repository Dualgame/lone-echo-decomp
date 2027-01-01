#pragma once

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { struct SSoundHandle; }
namespace NRadEngine { struct SPlaySoundNodeData; }
namespace NRadEngine {
struct SPlaySoundNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 attach;
    ::NRadEngine::CSoundSymbol sound;
    unsigned int wait;
    unsigned int stoponexit;
    unsigned int isrefpoint;
    float rampin;
    float rampout;
    SPlaySoundNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(attach);
        RAD_INSPECT(sound);
        RAD_INSPECT(wait);
        RAD_INSPECT(stoponexit);
        RAD_INSPECT(isrefpoint);
        RAD_INSPECT(rampin);
        RAD_INSPECT(rampout);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SPlaySoundNodeData) == 40, "sizeof NRadEngine::SPlaySoundNodeData");
static_assert(offsetof(::NRadEngine::SPlaySoundNodeData, actor) == 0, "offsetof NRadEngine::SPlaySoundNodeData::actor");
static_assert(offsetof(::NRadEngine::SPlaySoundNodeData, attach) == 8, "offsetof NRadEngine::SPlaySoundNodeData::attach");
static_assert(offsetof(::NRadEngine::SPlaySoundNodeData, sound) == 16, "offsetof NRadEngine::SPlaySoundNodeData::sound");
static_assert(offsetof(::NRadEngine::SPlaySoundNodeData, wait) == 20, "offsetof NRadEngine::SPlaySoundNodeData::wait");
static_assert(offsetof(::NRadEngine::SPlaySoundNodeData, stoponexit) == 24, "offsetof NRadEngine::SPlaySoundNodeData::stoponexit");
static_assert(offsetof(::NRadEngine::SPlaySoundNodeData, isrefpoint) == 28, "offsetof NRadEngine::SPlaySoundNodeData::isrefpoint");
static_assert(offsetof(::NRadEngine::SPlaySoundNodeData, rampin) == 32, "offsetof NRadEngine::SPlaySoundNodeData::rampin");
static_assert(offsetof(::NRadEngine::SPlaySoundNodeData, rampout) == 36, "offsetof NRadEngine::SPlaySoundNodeData::rampout");
namespace NRadEngine {
class CPlaySoundNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CFuture<::NRadEngine::SSoundHandle *> handlefuture;
    CPlaySoundNode();
    void Enter(const ::NRadEngine::SPlaySoundNodeData &);
    void Exit(const ::NRadEngine::SPlaySoundNodeData &);
    unsigned int Update(const ::NRadEngine::SPlaySoundNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CPlaySoundNode) == 56, "sizeof NRadEngine::CPlaySoundNode");
static_assert(offsetof(::NRadEngine::CPlaySoundNode, handlefuture) == 8, "offsetof NRadEngine::CPlaySoundNode::handlefuture");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline SPlaySoundNodeData::SPlaySoundNodeData() { actor = kEmptySymbol; attach = kEmptySymbol; sound = CSoundSymbol(0u); wait = 0; stoponexit = 0; isrefpoint = 0; rampin = 0.0f; rampout = 0.0f; }
}
