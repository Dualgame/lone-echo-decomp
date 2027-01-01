#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cggpuparticleeffectinstance.h"
#include "engine/libs/nodes/cnode3d.h"
#include <stddef.h>
namespace NRadEngine { class CParticleEffectNodeHandle; }
namespace NRadEngine { struct SUpdateIdx; }
namespace NRadEngine { struct SRenderContext; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CGGPUParticleEffectInstance; }
namespace NRadEngine { class CGPUParticleSystemNode; }
namespace NRadEngine {
class CGPUParticleSystemNode : public ::NRadEngine::CNode3D {
    friend class CParticleEffectNodeHandle;
public:
    ::NRadEngine::CParticleEffectNodeHandle * headref;
    ::NRadEngine::CGGPUParticleEffectInstance particleeffect;
    unsigned int ignoreparentrot;
    ::NRadEngine::SPad<4> _pad0;
protected:
    void AddRef(::NRadEngine::CParticleEffectNodeHandle *);
    void RemoveRef(::NRadEngine::CParticleEffectNodeHandle *);
    void ClearRefs();
public:
    virtual ::NRadEngine::SUpdateIdx AddToUpdateList();
    void OnSimulationAfter(float);
    void Render(const ::NRadEngine::SRenderContext &);
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CNode3D::StaticIsA(category, identity); }
    virtual unsigned int IsA(CSymbol64 cat, CSymbol64 id) const { return StaticIsA(cat, id); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit &DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CGPUParticleSystemNode(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CGPUParticleSystemNode();
    int Load(::NRadEngine::CSymbol64);
    int Initialize(const ::NRadEngine::CTransfQS &);
    int Shutdown();
    int Unload();
    int LoadAndInit(::NRadEngine::CSymbol64, const ::NRadEngine::CTransfQ &);
    int UnloadAndShutdown();
    void SetIgnoreParentRotation(unsigned int);
    unsigned int Loaded() const;
    unsigned int Initialized() const;
    ::NRadEngine::CGGPUParticleEffectInstance & ParticleEffect();
    const ::NRadEngine::CGGPUParticleEffectInstance & ParticleEffect() const;
    unsigned int HasActivity() const;
    unsigned int HasEmitted() const;
    unsigned int IgnoreParentRotation() const;
};
}
static_assert(sizeof(::NRadEngine::CGPUParticleSystemNode) == 568, "sizeof NRadEngine::CGPUParticleSystemNode");
static_assert(offsetof(::NRadEngine::CGPUParticleSystemNode, headref) == 152, "offsetof NRadEngine::CGPUParticleSystemNode::headref");
static_assert(offsetof(::NRadEngine::CGPUParticleSystemNode, particleeffect) == 160, "offsetof NRadEngine::CGPUParticleSystemNode::particleeffect");
static_assert(offsetof(::NRadEngine::CGPUParticleSystemNode, ignoreparentrot) == 560, "offsetof NRadEngine::CGPUParticleSystemNode::ignoreparentrot");
static_assert(offsetof(::NRadEngine::CGPUParticleSystemNode, _pad0) == 564, "offsetof NRadEngine::CGPUParticleSystemNode::_pad0");
namespace NRadEngine {
class CParticleEffectNodeHandle {
public:
    ::NRadEngine::CParticleEffectNodeHandle * next;
    ::NRadEngine::CGPUParticleSystemNode * node;
    CParticleEffectNodeHandle(::NRadEngine::CGPUParticleSystemNode * = 0);
    CParticleEffectNodeHandle(const ::NRadEngine::CParticleEffectNodeHandle &);
    ~CParticleEffectNodeHandle() {
        if (node)
            node->RemoveRef(this);
    }
    ::NRadEngine::CGPUParticleSystemNode * operator->();
    const ::NRadEngine::CGPUParticleSystemNode * operator->() const;
    ::NRadEngine::CGPUParticleSystemNode & operator*();
    const ::NRadEngine::CGPUParticleSystemNode & operator*() const;
    CParticleEffectNodeHandle &operator=(const CParticleEffectNodeHandle &rhs) {
        if (node)
            node->RemoveRef(this);
        if (rhs.node)
            rhs.node->AddRef(this);
        return *this;
    }
    unsigned int Valid() const;
    ::NRadEngine::CGPUParticleSystemNode * Get() const;
};
}
static_assert(sizeof(::NRadEngine::CParticleEffectNodeHandle) == 16, "sizeof NRadEngine::CParticleEffectNodeHandle");
static_assert(offsetof(::NRadEngine::CParticleEffectNodeHandle, next) == 0, "offsetof NRadEngine::CParticleEffectNodeHandle::next");
static_assert(offsetof(::NRadEngine::CParticleEffectNodeHandle, node) == 8, "offsetof NRadEngine::CParticleEffectNodeHandle::node");
namespace NRadEngine {
inline CParticleEffectNodeHandle::CParticleEffectNodeHandle(CGPUParticleSystemNode *node_) : next(0), node(0) {
    if (node_)
        node_->AddRef(this);
}
inline CParticleEffectNodeHandle::CParticleEffectNodeHandle(const CParticleEffectNodeHandle &rhs) : next(0), node(0) {
    if (rhs.node)
        rhs.node->AddRef(this);
}
inline const CGPUParticleSystemNode *CParticleEffectNodeHandle::operator->() const { return node; }
}
namespace NRadEngine {
inline unsigned int CParticleEffectNodeHandle::Valid() const { return node != 0; }
}
namespace NRadEngine {
inline CGPUParticleSystemNode::CGPUParticleSystemNode(const CPresenceTaggedInit &init) : CNode3D(init), headref(0), ignoreparentrot(0)
{
}
}

namespace NRadEngine {
inline CGGPUParticleEffectInstance & CGPUParticleSystemNode::ParticleEffect() { return particleeffect; }
}

namespace NRadEngine {
inline CGPUParticleSystemNode * CParticleEffectNodeHandle::operator->() { return node; }
}

namespace NRadEngine {
inline CGPUParticleSystemNode *CParticleEffectNodeHandle::Get() const { return node; }
inline void CGPUParticleSystemNode::SetIgnoreParentRotation(unsigned int ignore) { ignoreparentrot = ignore; }
}

namespace NRadEngine {
inline unsigned int CGPUParticleSystemNode::Initialized() const { return particleeffect.Initialized(); }
}

inline NRadEngine::CGPUParticleSystemNode::~CGPUParticleSystemNode() {}

namespace NRadEngine {
inline void CGPUParticleSystemNode::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CGPUParticleSystemNode::Category_() { return ::NRadEngine::CNode3D::Category_(); }
inline unsigned int NRadEngine::CGPUParticleSystemNode::HasActivity() const { return particleeffect.HasActivity(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGPUParticleSystemNode::Identity_() { return RAD_SYM("CGPUParticleSystemNode"); }
inline void NRadEngine::CGPUParticleSystemNode::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CNode3D::Category_(); a1 = ::NRadEngine::CNode3D::Identity_(); } else ::NRadEngine::CNode3D::StaticParentInfo(a0, a1, a2 - 1); }
