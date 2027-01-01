#pragma once

#include "engine/libs/gs/cgparticlesysteminstance.h"
#include "engine/libs/nodes/cnode3d.h"
#include <stddef.h>
namespace NRadEngine { class CLevel; }
namespace NRadEngine { struct SUpdateIdx; }
namespace NRadEngine { struct SRenderContext; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class CGParticleSystemInstance; }
namespace NRadEngine {
class CParticleSystemNode : public ::NRadEngine::CNode3D {
public:
    ::NRadEngine::CGParticleSystemInstance particlesystem;
    ::NRadEngine::CLevel * currentlevel;
    virtual ::NRadEngine::SUpdateIdx AddToUpdateList();
    void OnSimulationAfter(float);
    void Render(const ::NRadEngine::SRenderContext &);
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit();
    CParticleSystemNode(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CParticleSystemNode();
    int Load(::NRadEngine::CSymbol64);
    int Unload();
    ::NRadEngine::CGParticleSystemInstance & ParticleSystem();
    const ::NRadEngine::CGParticleSystemInstance & ParticleSystem() const;
};
}
static_assert(sizeof(::NRadEngine::CParticleSystemNode) == 2264, "sizeof NRadEngine::CParticleSystemNode");
static_assert(offsetof(::NRadEngine::CParticleSystemNode, particlesystem) == 152, "offsetof NRadEngine::CParticleSystemNode::particlesystem");
static_assert(offsetof(::NRadEngine::CParticleSystemNode, currentlevel) == 2256, "offsetof NRadEngine::CParticleSystemNode::currentlevel");

inline const ::NRadEngine::CGParticleSystemInstance & NRadEngine::CParticleSystemNode::ParticleSystem() const { return particlesystem; }
