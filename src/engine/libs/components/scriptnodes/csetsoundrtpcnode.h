#pragma once

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SSetSoundRtpcNodeData; }
namespace NRadEngine {
struct SSetSoundRtpcNodeData {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 attach;
    ::NRadEngine::CSoundSymbol rtpcname;
    float rtpcvalue;
    unsigned int isglobal;
    ::NRadEngine::SPad<4> pad;
    SSetSoundRtpcNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(attach);
        RAD_INSPECT(rtpcname);
        RAD_INSPECT(rtpcvalue);
        RAD_INSPECT(isglobal);
        RAD_INSPECT(pad);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSetSoundRtpcNodeData) == 32, "sizeof NRadEngine::SSetSoundRtpcNodeData");
static_assert(offsetof(::NRadEngine::SSetSoundRtpcNodeData, actor) == 0, "offsetof NRadEngine::SSetSoundRtpcNodeData::actor");
static_assert(offsetof(::NRadEngine::SSetSoundRtpcNodeData, attach) == 8, "offsetof NRadEngine::SSetSoundRtpcNodeData::attach");
static_assert(offsetof(::NRadEngine::SSetSoundRtpcNodeData, rtpcname) == 16, "offsetof NRadEngine::SSetSoundRtpcNodeData::rtpcname");
static_assert(offsetof(::NRadEngine::SSetSoundRtpcNodeData, rtpcvalue) == 20, "offsetof NRadEngine::SSetSoundRtpcNodeData::rtpcvalue");
static_assert(offsetof(::NRadEngine::SSetSoundRtpcNodeData, isglobal) == 24, "offsetof NRadEngine::SSetSoundRtpcNodeData::isglobal");
static_assert(offsetof(::NRadEngine::SSetSoundRtpcNodeData, pad) == 28, "offsetof NRadEngine::SSetSoundRtpcNodeData::pad");
namespace NRadEngine {
class CSetSoundRtpcNode : public ::NRadEngine::CComponentScriptNode {
public:
    CSetSoundRtpcNode();
    void Enter(const ::NRadEngine::SSetSoundRtpcNodeData &);
    void Exit(const ::NRadEngine::SSetSoundRtpcNodeData &);
    unsigned int Update(const ::NRadEngine::SSetSoundRtpcNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSetSoundRtpcNode) == 8, "sizeof NRadEngine::CSetSoundRtpcNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
inline NRadEngine::SSetSoundRtpcNodeData::SSetSoundRtpcNodeData() {
    actor = ::NRadEngine::kEmptySymbol;
    attach = ::NRadEngine::kEmptySymbol;
    rtpcname = ::NRadEngine::CSoundSymbol();
    rtpcvalue = 0.0f;
    isglobal = 0;
}
