#pragma once

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SRegisterSoundRtpcQueryNodeData; }
namespace NRadEngine {
struct SRegisterSoundRtpcQueryNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    ::NRadEngine::CSoundSymbol rtpcid;
    ::NRadEngine::SPad<4> pad;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(component);
        RAD_INSPECT(rtpcid);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SRegisterSoundRtpcQueryNodeData) == 24, "sizeof NRadEngine::SRegisterSoundRtpcQueryNodeData");
static_assert(offsetof(::NRadEngine::SRegisterSoundRtpcQueryNodeData, actor) == 0, "offsetof NRadEngine::SRegisterSoundRtpcQueryNodeData::actor");
static_assert(offsetof(::NRadEngine::SRegisterSoundRtpcQueryNodeData, component) == 8, "offsetof NRadEngine::SRegisterSoundRtpcQueryNodeData::component");
static_assert(offsetof(::NRadEngine::SRegisterSoundRtpcQueryNodeData, rtpcid) == 16, "offsetof NRadEngine::SRegisterSoundRtpcQueryNodeData::rtpcid");
static_assert(offsetof(::NRadEngine::SRegisterSoundRtpcQueryNodeData, pad) == 20, "offsetof NRadEngine::SRegisterSoundRtpcQueryNodeData::pad");
namespace NRadEngine {
class CRegisterSoundRtpcQueryNode : public ::NRadEngine::CComponentScriptNode {
public:
    CRegisterSoundRtpcQueryNode();
    void Enter(const ::NRadEngine::SRegisterSoundRtpcQueryNodeData &);
    void Exit(const ::NRadEngine::SRegisterSoundRtpcQueryNodeData &);
    unsigned int Update(const ::NRadEngine::SRegisterSoundRtpcQueryNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CRegisterSoundRtpcQueryNode) == 8, "sizeof NRadEngine::CRegisterSoundRtpcQueryNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
