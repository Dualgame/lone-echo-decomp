#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/nodes/cgpuparticlesystemnode.h"
#include "engine/libs/script/nodes/cscriptnode.h"
#include <stddef.h>
namespace NRadEngine { struct SParticleEffectNodeData; }
namespace NRadEngine {
struct SParticleEffectNodeData {
public:
    ::NRadEngine::CSymbol64 asset;
    unsigned int endwheninactive = 1;
    unsigned int enableduration = 0;
    float duration = 5.0f;
    unsigned int killparticlesatend = 0;
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 attachment;
    unsigned int leavebehind = 0;
    unsigned int ignoreattachrot = 0;
    unsigned int origin = 0;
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
        RAD_INSPECT(actor);
        RAD_INSPECT(attachment);
        RAD_INSPECT(leavebehind);
        RAD_INSPECT(ignoreattachrot);
        RAD_INSPECT(origin);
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
static_assert(sizeof(::NRadEngine::SParticleEffectNodeData) == 168, "sizeof NRadEngine::SParticleEffectNodeData");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, asset) == 0, "offsetof NRadEngine::SParticleEffectNodeData::asset");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, endwheninactive) == 8, "offsetof NRadEngine::SParticleEffectNodeData::endwheninactive");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, enableduration) == 12, "offsetof NRadEngine::SParticleEffectNodeData::enableduration");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, duration) == 16, "offsetof NRadEngine::SParticleEffectNodeData::duration");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, killparticlesatend) == 20, "offsetof NRadEngine::SParticleEffectNodeData::killparticlesatend");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, actor) == 24, "offsetof NRadEngine::SParticleEffectNodeData::actor");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, attachment) == 32, "offsetof NRadEngine::SParticleEffectNodeData::attachment");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, leavebehind) == 40, "offsetof NRadEngine::SParticleEffectNodeData::leavebehind");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, ignoreattachrot) == 44, "offsetof NRadEngine::SParticleEffectNodeData::ignoreattachrot");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, origin) == 48, "offsetof NRadEngine::SParticleEffectNodeData::origin");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, emissionratescale) == 52, "offsetof NRadEngine::SParticleEffectNodeData::emissionratescale");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, particlelifescale) == 56, "offsetof NRadEngine::SParticleEffectNodeData::particlelifescale");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, colorscaler) == 60, "offsetof NRadEngine::SParticleEffectNodeData::colorscaler");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, colorscaleg) == 64, "offsetof NRadEngine::SParticleEffectNodeData::colorscaleg");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, colorscaleb) == 68, "offsetof NRadEngine::SParticleEffectNodeData::colorscaleb");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, alphascale) == 72, "offsetof NRadEngine::SParticleEffectNodeData::alphascale");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, spawncolorr) == 76, "offsetof NRadEngine::SParticleEffectNodeData::spawncolorr");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, spawncolorg) == 80, "offsetof NRadEngine::SParticleEffectNodeData::spawncolorg");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, spawncolorb) == 84, "offsetof NRadEngine::SParticleEffectNodeData::spawncolorb");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, spawnalpha) == 88, "offsetof NRadEngine::SParticleEffectNodeData::spawnalpha");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, emissionvolscalex) == 92, "offsetof NRadEngine::SParticleEffectNodeData::emissionvolscalex");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, emissionvolscaley) == 96, "offsetof NRadEngine::SParticleEffectNodeData::emissionvolscaley");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, emissionvolscalez) == 100, "offsetof NRadEngine::SParticleEffectNodeData::emissionvolscalez");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, particlescalex) == 104, "offsetof NRadEngine::SParticleEffectNodeData::particlescalex");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, particlescaley) == 108, "offsetof NRadEngine::SParticleEffectNodeData::particlescaley");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, particlescalez) == 112, "offsetof NRadEngine::SParticleEffectNodeData::particlescalez");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, forcescalex) == 116, "offsetof NRadEngine::SParticleEffectNodeData::forcescalex");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, forcescaley) == 120, "offsetof NRadEngine::SParticleEffectNodeData::forcescaley");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, forcescalez) == 124, "offsetof NRadEngine::SParticleEffectNodeData::forcescalez");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, offsetx) == 128, "offsetof NRadEngine::SParticleEffectNodeData::offsetx");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, offsety) == 132, "offsetof NRadEngine::SParticleEffectNodeData::offsety");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, offsetz) == 136, "offsetof NRadEngine::SParticleEffectNodeData::offsetz");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, rotx) == 140, "offsetof NRadEngine::SParticleEffectNodeData::rotx");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, roty) == 144, "offsetof NRadEngine::SParticleEffectNodeData::roty");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, rotz) == 148, "offsetof NRadEngine::SParticleEffectNodeData::rotz");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, scalex) == 152, "offsetof NRadEngine::SParticleEffectNodeData::scalex");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, scaley) == 156, "offsetof NRadEngine::SParticleEffectNodeData::scaley");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, scalez) == 160, "offsetof NRadEngine::SParticleEffectNodeData::scalez");
static_assert(offsetof(::NRadEngine::SParticleEffectNodeData, viewportmask) == 164, "offsetof NRadEngine::SParticleEffectNodeData::viewportmask");
namespace NRadEngine {
class CParticleEffectNode : public ::NRadEngine::CScriptNode {
public:
    ::NRadEngine::CParticleEffectNodeHandle effect;
protected:
    void UpdateParams(const ::NRadEngine::SParticleEffectNodeData &);
public:
    CParticleEffectNode();
    void Enter(const ::NRadEngine::SParticleEffectNodeData &);
    void Exit(const ::NRadEngine::SParticleEffectNodeData &);
    unsigned int Update(const ::NRadEngine::SParticleEffectNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CParticleEffectNode) == 24, "sizeof NRadEngine::CParticleEffectNode");
static_assert(offsetof(::NRadEngine::CParticleEffectNode, effect) == 8, "offsetof NRadEngine::CParticleEffectNode::effect");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
