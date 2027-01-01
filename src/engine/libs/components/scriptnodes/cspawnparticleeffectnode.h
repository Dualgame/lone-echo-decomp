#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/nodes/cgpuparticlesystemnode.h"
#include <stddef.h>
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { struct SSpawnParticleEffectNodeData; }
namespace NRadEngine {
struct SSpawnParticleEffectNodeData {
public:
    ::NRadEngine::CSymbol64 asset;
    unsigned int endwheninactive = 1;
    unsigned int enableduration = 0;
    float duration = 5.0f;
    unsigned int killparticlesatend = 0;
    unsigned int ignoreattachrot = 0;
    unsigned int leavebehind = 0;
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 model;
    ::NRadEngine::CSymbol64 attachment;
    unsigned int isrefpoint = 0;
    float emissionratescale = 1.0f;
    float particlelifescale = 1.0f;
    float colorscaler = 1.0f;
    float colorscaleg = 1.0f;
    float colorscaleb = 1.0f;
    float alphascale = 1.0f;
    float spawncolorr = 1.0f;
    float spawncolorg = 1.0f;
    float spawncolorb = 1.0f;
    float spawnalpha = 1.0f;
    float emissionvolscalex = 1.0f;
    float emissionvolscaley = 1.0f;
    float emissionvolscalez = 1.0f;
    float particlescalex = 1.0f;
    float particlescaley = 1.0f;
    float particlescalez = 1.0f;
    float forcescalex = 1.0f;
    float forcescaley = 1.0f;
    float forcescalez = 1.0f;
    float offsetx = 0.0f;
    float offsety = 0.0f;
    float offsetz = 0.0f;
    float rotx = 0.0f;
    float roty = 0.0f;
    float rotz = 0.0f;
    float scalex = 1.0f;
    float scaley = 1.0f;
    float scalez = 1.0f;
    unsigned int viewportmask = 0xffffffff;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(asset);
        RAD_INSPECT(endwheninactive);
        RAD_INSPECT(enableduration);
        RAD_INSPECT(duration);
        RAD_INSPECT(killparticlesatend);
        RAD_INSPECT(ignoreattachrot);
        RAD_INSPECT(leavebehind);
        RAD_INSPECT(actor);
        RAD_INSPECT(model);
        RAD_INSPECT(attachment);
        RAD_INSPECT(isrefpoint);
        RAD_INSPECT(emissionratescale);
        RAD_INSPECT(particlelifescale);
        RAD_INSPECT(colorscaler);
        RAD_INSPECT(colorscaleg);
        RAD_INSPECT(colorscaleb);
        RAD_INSPECT(alphascale);
        RAD_INSPECT(spawncolorr);
        RAD_INSPECT(spawncolorg);
        RAD_INSPECT(spawncolorb);
        RAD_INSPECT(spawnalpha);
        RAD_INSPECT(emissionvolscalex);
        RAD_INSPECT(emissionvolscaley);
        RAD_INSPECT(emissionvolscalez);
        RAD_INSPECT(particlescalex);
        RAD_INSPECT(particlescaley);
        RAD_INSPECT(particlescalez);
        RAD_INSPECT(forcescalex);
        RAD_INSPECT(forcescaley);
        RAD_INSPECT(forcescalez);
        RAD_INSPECT(offsetx);
        RAD_INSPECT(offsety);
        RAD_INSPECT(offsetz);
        RAD_INSPECT(rotx);
        RAD_INSPECT(roty);
        RAD_INSPECT(rotz);
        RAD_INSPECT(scalex);
        RAD_INSPECT(scaley);
        RAD_INSPECT(scalez);
        RAD_INSPECT(viewportmask);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSpawnParticleEffectNodeData) == 176, "sizeof NRadEngine::SSpawnParticleEffectNodeData");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, asset) == 0, "offsetof NRadEngine::SSpawnParticleEffectNodeData::asset");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, endwheninactive) == 8, "offsetof NRadEngine::SSpawnParticleEffectNodeData::endwheninactive");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, enableduration) == 12, "offsetof NRadEngine::SSpawnParticleEffectNodeData::enableduration");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, duration) == 16, "offsetof NRadEngine::SSpawnParticleEffectNodeData::duration");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, killparticlesatend) == 20, "offsetof NRadEngine::SSpawnParticleEffectNodeData::killparticlesatend");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, ignoreattachrot) == 24, "offsetof NRadEngine::SSpawnParticleEffectNodeData::ignoreattachrot");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, leavebehind) == 28, "offsetof NRadEngine::SSpawnParticleEffectNodeData::leavebehind");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, actor) == 32, "offsetof NRadEngine::SSpawnParticleEffectNodeData::actor");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, model) == 40, "offsetof NRadEngine::SSpawnParticleEffectNodeData::model");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, attachment) == 48, "offsetof NRadEngine::SSpawnParticleEffectNodeData::attachment");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, isrefpoint) == 56, "offsetof NRadEngine::SSpawnParticleEffectNodeData::isrefpoint");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, emissionratescale) == 60, "offsetof NRadEngine::SSpawnParticleEffectNodeData::emissionratescale");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, particlelifescale) == 64, "offsetof NRadEngine::SSpawnParticleEffectNodeData::particlelifescale");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, colorscaler) == 68, "offsetof NRadEngine::SSpawnParticleEffectNodeData::colorscaler");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, colorscaleg) == 72, "offsetof NRadEngine::SSpawnParticleEffectNodeData::colorscaleg");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, colorscaleb) == 76, "offsetof NRadEngine::SSpawnParticleEffectNodeData::colorscaleb");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, alphascale) == 80, "offsetof NRadEngine::SSpawnParticleEffectNodeData::alphascale");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, spawncolorr) == 84, "offsetof NRadEngine::SSpawnParticleEffectNodeData::spawncolorr");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, spawncolorg) == 88, "offsetof NRadEngine::SSpawnParticleEffectNodeData::spawncolorg");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, spawncolorb) == 92, "offsetof NRadEngine::SSpawnParticleEffectNodeData::spawncolorb");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, spawnalpha) == 96, "offsetof NRadEngine::SSpawnParticleEffectNodeData::spawnalpha");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, emissionvolscalex) == 100, "offsetof NRadEngine::SSpawnParticleEffectNodeData::emissionvolscalex");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, emissionvolscaley) == 104, "offsetof NRadEngine::SSpawnParticleEffectNodeData::emissionvolscaley");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, emissionvolscalez) == 108, "offsetof NRadEngine::SSpawnParticleEffectNodeData::emissionvolscalez");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, particlescalex) == 112, "offsetof NRadEngine::SSpawnParticleEffectNodeData::particlescalex");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, particlescaley) == 116, "offsetof NRadEngine::SSpawnParticleEffectNodeData::particlescaley");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, particlescalez) == 120, "offsetof NRadEngine::SSpawnParticleEffectNodeData::particlescalez");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, forcescalex) == 124, "offsetof NRadEngine::SSpawnParticleEffectNodeData::forcescalex");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, forcescaley) == 128, "offsetof NRadEngine::SSpawnParticleEffectNodeData::forcescaley");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, forcescalez) == 132, "offsetof NRadEngine::SSpawnParticleEffectNodeData::forcescalez");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, offsetx) == 136, "offsetof NRadEngine::SSpawnParticleEffectNodeData::offsetx");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, offsety) == 140, "offsetof NRadEngine::SSpawnParticleEffectNodeData::offsety");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, offsetz) == 144, "offsetof NRadEngine::SSpawnParticleEffectNodeData::offsetz");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, rotx) == 148, "offsetof NRadEngine::SSpawnParticleEffectNodeData::rotx");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, roty) == 152, "offsetof NRadEngine::SSpawnParticleEffectNodeData::roty");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, rotz) == 156, "offsetof NRadEngine::SSpawnParticleEffectNodeData::rotz");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, scalex) == 160, "offsetof NRadEngine::SSpawnParticleEffectNodeData::scalex");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, scaley) == 164, "offsetof NRadEngine::SSpawnParticleEffectNodeData::scaley");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, scalez) == 168, "offsetof NRadEngine::SSpawnParticleEffectNodeData::scalez");
static_assert(offsetof(::NRadEngine::SSpawnParticleEffectNodeData, viewportmask) == 172, "offsetof NRadEngine::SSpawnParticleEffectNodeData::viewportmask");
namespace NRadEngine {
class CSpawnParticleEffectNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CParticleEffectNodeHandle effect;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> htransf;
    ::NRadEngine::CComponentHandle<::NRadEngine::CModelCS> hmodel;
    unsigned __int64 attachmentidx;
protected:
    ::NRadEngine::CTransfQ ComputeAttachmentTransfQ(const ::NRadEngine::SSpawnParticleEffectNodeData &);
    void UpdateParams(const ::NRadEngine::SSpawnParticleEffectNodeData &);
public:
    CSpawnParticleEffectNode();
    void Enter(const ::NRadEngine::SSpawnParticleEffectNodeData &);
    void Exit(const ::NRadEngine::SSpawnParticleEffectNodeData &);
    unsigned int Update(const ::NRadEngine::SSpawnParticleEffectNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CSpawnParticleEffectNode) == 128, "sizeof NRadEngine::CSpawnParticleEffectNode");
static_assert(offsetof(::NRadEngine::CSpawnParticleEffectNode, effect) == 8, "offsetof NRadEngine::CSpawnParticleEffectNode::effect");
static_assert(offsetof(::NRadEngine::CSpawnParticleEffectNode, htransf) == 24, "offsetof NRadEngine::CSpawnParticleEffectNode::htransf");
static_assert(offsetof(::NRadEngine::CSpawnParticleEffectNode, hmodel) == 72, "offsetof NRadEngine::CSpawnParticleEffectNode::hmodel");
static_assert(offsetof(::NRadEngine::CSpawnParticleEffectNode, attachmentidx) == 120, "offsetof NRadEngine::CSpawnParticleEffectNode::attachmentidx");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
