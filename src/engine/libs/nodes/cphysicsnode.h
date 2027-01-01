#pragma once

#include "engine/libs/nodes/cnode3d.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
#include "numerics/c4vector.h"
#include "numerics/cquaternion.h"
#include "engine/libs/scene/c3dscenegraph.h"
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CTaskKernel; }
namespace NRadEngine { struct STask; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class CNode; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CPhysicsNode; }
namespace NRadEngine {
class CPhysicsNode : public ::NRadEngine::CNode3D {
public:
    struct SBatchedPushData {
    public:
        ::NRadEngine::CPhysicsNode * node;
        ::NRadEngine::CNode * startchild;
        unsigned int dirty;
        unsigned int unitscale;
    };
    struct SBatchedPullData {
    public:
        ::NRadEngine::CPhysicsNode * node;
        ::NRadEngine::CNode * startchild;
    };
protected:
    static float initialzonegridsize;
public:
    ::NRadEngine::CPhTarget zone;
    ::NRadEngine::CPhTarget body;
    ::NRadEngine::C3Vector vel;
    ::NRadEngine::C3Vector angvel;
    ::NRadEngine::CTransfQ wtolocal;
    ::NRadEngine::CTransfQ ltoworld;
protected:
    const ::NRadEngine::CTransfQ & WorldToLocal() const;
    const ::NRadEngine::CTransfQ & LocalToWorld() const;
    static void PushTransformToPhysicsMT(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
    static void PullTransformFromPhysicsMT(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CNode3D::StaticIsA(category, identity); }
    virtual unsigned int IsA(CSymbol64 cat, CSymbol64 id) const { return StaticIsA(cat, id); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit &DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CPhysicsNode(const CPresenceTaggedInit &init)
        : CNode3D(init), zone(), body(), vel(0.0f), angvel(0.0f), wtolocal(C3Vector(0.0f), CQuaternion()), ltoworld(C3Vector(0.0f), CQuaternion()) {}
    virtual ~CPhysicsNode() {}
    virtual void LinkToParent(::NRadEngine::CNode *);
    void PushAllTransformsToPhysics();
    void PullAllTransformsFromPhysics();
    virtual void PushTransformToPhysics(const ::NRadEngine::CTransfQ &, unsigned int, unsigned int);
    void PullTransformFromPhysics();
    virtual void PullTransformFromPhysics(const ::NRadEngine::CTransfQ &);
    virtual void WakeDescendants();
    void SetBody(::NRadEngine::CPhTarget);
    void ClearBody();
    void DestroyPhysicsBody();
    static void SetInitialZoneGridSize(float);
    ::NRadEngine::CPhTarget CreatePhysicsZone(::NRadEngine::CAllocator *);
    void DestroyPhysicsZone();
    ::NRadEngine::CPhTarget Zone() const;
    ::NRadEngine::CPhTarget Body() const;
    const ::NRadEngine::C3Vector & Velocity() const;
    const ::NRadEngine::C3Vector & AngularVelocity() const;
    unsigned int NeverPullsFromPhysics() const;
    virtual void SetT(const C3Vector &t)
    {
        if (t.Compare(scenegraph->ctrs[nodeidx].T()) != 0)
            status.Set(0x80, 0);
        scenegraph->ctrs[nodeidx].SetT(t);
    }
    virtual void SetQ(const CQuaternion &q)
    {
        if (q != scenegraph->ctrs[nodeidx].R())
            status.Set(0x80, 0);
        scenegraph->ctrs[nodeidx].SetQ(q);
    }
    virtual void SetS(const ::NRadEngine::C3Vector &);
    virtual void Translate(const ::NRadEngine::C3Vector &);
    void SetVelocity(const ::NRadEngine::C3Vector &);
    void SetAngularVelocity(const ::NRadEngine::C3Vector &);
    void SetForceWarp(unsigned int);
    void SetRequireRigid(unsigned int);
    void ClearZoneMotion();
    void SetDirty();
    void ClearDirty();
    void SetNeverPulls(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CPhysicsNode) == 288, "sizeof NRadEngine::CPhysicsNode");
static_assert(offsetof(::NRadEngine::CPhysicsNode, zone) == 152, "offsetof NRadEngine::CPhysicsNode::zone");
static_assert(offsetof(::NRadEngine::CPhysicsNode, body) == 176, "offsetof NRadEngine::CPhysicsNode::body");
static_assert(offsetof(::NRadEngine::CPhysicsNode, vel) == 200, "offsetof NRadEngine::CPhysicsNode::vel");
static_assert(offsetof(::NRadEngine::CPhysicsNode, angvel) == 212, "offsetof NRadEngine::CPhysicsNode::angvel");
static_assert(offsetof(::NRadEngine::CPhysicsNode, wtolocal) == 224, "offsetof NRadEngine::CPhysicsNode::wtolocal");
static_assert(offsetof(::NRadEngine::CPhysicsNode, ltoworld) == 256, "offsetof NRadEngine::CPhysicsNode::ltoworld");
static_assert(sizeof(::NRadEngine::CPhysicsNode::SBatchedPullData) == 16, "sizeof NRadEngine::CPhysicsNode::SBatchedPullData");
static_assert(offsetof(::NRadEngine::CPhysicsNode::SBatchedPullData, node) == 0, "offsetof NRadEngine::CPhysicsNode::SBatchedPullData::node");
static_assert(offsetof(::NRadEngine::CPhysicsNode::SBatchedPullData, startchild) == 8, "offsetof NRadEngine::CPhysicsNode::SBatchedPullData::startchild");
static_assert(sizeof(::NRadEngine::CPhysicsNode::SBatchedPushData) == 24, "sizeof NRadEngine::CPhysicsNode::SBatchedPushData");
static_assert(offsetof(::NRadEngine::CPhysicsNode::SBatchedPushData, node) == 0, "offsetof NRadEngine::CPhysicsNode::SBatchedPushData::node");
static_assert(offsetof(::NRadEngine::CPhysicsNode::SBatchedPushData, startchild) == 8, "offsetof NRadEngine::CPhysicsNode::SBatchedPushData::startchild");
static_assert(offsetof(::NRadEngine::CPhysicsNode::SBatchedPushData, dirty) == 16, "offsetof NRadEngine::CPhysicsNode::SBatchedPushData::dirty");
static_assert(offsetof(::NRadEngine::CPhysicsNode::SBatchedPushData, unitscale) == 20, "offsetof NRadEngine::CPhysicsNode::SBatchedPushData::unitscale");

namespace NRadEngine {
}

namespace NRadEngine {
unsigned int operator!=(const C4Vector &, const C4Vector &);

}

namespace NRadEngine {
inline void CPhysicsNode::SetVelocity(const C3Vector &v) {
    if (vel != v) {
        status.Set(0x80);
        vel = v;
    }
}
inline void CPhysicsNode::SetAngularVelocity(const C3Vector &v) {
    if (angvel != v) {
        angvel = v;
        status.Set(0x80);
    }
}
}

namespace NRadEngine {
inline void CPhysicsNode::SetForceWarp(unsigned int on) { status.SetTo(0x1000, on); }
inline void CPhysicsNode::SetNeverPulls(unsigned int on) { status.SetTo(0x4000, on); }
}

inline void NRadEngine::CPhysicsNode::SetDirty() { status.Set(0x80); }
inline void NRadEngine::CPhysicsNode::ClearDirty() { status.Clear(0x80); }

inline void NRadEngine::CPhysicsNode::Translate(const C3Vector &v) { CNode3D::Translate(v); }

inline unsigned int NRadEngine::CPhysicsNode::NeverPullsFromPhysics() const { return status.True(0x4000); }

namespace NRadEngine {
}

namespace NRadEngine {
inline void CPhysicsNode::PushAllTransformsToPhysics()
{
    PushTransformToPhysics(CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f), 0, 1);
}
}

namespace NRadEngine {
inline void CPhysicsNode::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CPhysicsNode::SetS(const C3Vector &scale) { CNode3D::SetS(scale); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline const ::NRadEngine::C3Vector & NRadEngine::CPhysicsNode::AngularVelocity() const { return angvel; }
inline ::NRadEngine::CPhTarget NRadEngine::CPhysicsNode::Body() const { return body; }
inline ::NRadEngine::CSymbol64 NRadEngine::CPhysicsNode::Category_() { return ::NRadEngine::CNode3D::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CPhysicsNode::Identity_() { return RAD_SYM("CPhysicsNode"); }
inline const ::NRadEngine::CTransfQ & NRadEngine::CPhysicsNode::LocalToWorld() const { return ltoworld; }
inline void NRadEngine::CPhysicsNode::PullAllTransformsFromPhysics() { PullTransformFromPhysics(); }
inline void NRadEngine::CPhysicsNode::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CNode3D::Category_(); a1 = ::NRadEngine::CNode3D::Identity_(); } else ::NRadEngine::CNode3D::StaticParentInfo(a0, a1, a2 - 1); }
inline const ::NRadEngine::C3Vector & NRadEngine::CPhysicsNode::Velocity() const { return vel; }
inline const ::NRadEngine::CTransfQ & NRadEngine::CPhysicsNode::WorldToLocal() const { return wtolocal; }
inline ::NRadEngine::CPhTarget NRadEngine::CPhysicsNode::Zone() const { return zone; }
