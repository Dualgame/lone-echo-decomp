#pragma once

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SUnregisterSoundRtpcQueryNodeData; }
namespace NRadEngine {
struct SUnregisterSoundRtpcQueryNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSoundSymbol rtpcid;
    ::NRadEngine::SPad<4> pad;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SUnregisterSoundRtpcQueryNodeData) == 24, "sizeof NRadEngine::SUnregisterSoundRtpcQueryNodeData");
static_assert(offsetof(::NRadEngine::SUnregisterSoundRtpcQueryNodeData, actor) == 0, "offsetof NRadEngine::SUnregisterSoundRtpcQueryNodeData::actor");
static_assert(offsetof(::NRadEngine::SUnregisterSoundRtpcQueryNodeData, component) == 8, "offsetof NRadEngine::SUnregisterSoundRtpcQueryNodeData::component");
static_assert(offsetof(::NRadEngine::SUnregisterSoundRtpcQueryNodeData, rtpcid) == 16, "offsetof NRadEngine::SUnregisterSoundRtpcQueryNodeData::rtpcid");
static_assert(offsetof(::NRadEngine::SUnregisterSoundRtpcQueryNodeData, pad) == 20, "offsetof NRadEngine::SUnregisterSoundRtpcQueryNodeData::pad");
namespace NRadEngine {
class CUnregisterSoundRtpcQueryNode : public ::NRadEngine::CComponentScriptNode {
public:
    CUnregisterSoundRtpcQueryNode();
    void Enter(const ::NRadEngine::SUnregisterSoundRtpcQueryNodeData &);
    void Exit(const ::NRadEngine::SUnregisterSoundRtpcQueryNodeData &);
    unsigned int Update(const ::NRadEngine::SUnregisterSoundRtpcQueryNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CUnregisterSoundRtpcQueryNode) == 8, "sizeof NRadEngine::CUnregisterSoundRtpcQueryNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SUnregisterSoundRtpcQueryNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(actor);
    RAD_INSPECT(component);
    RAD_INSPECT(rtpcid);
    return 0;
}
}
