#pragma once
#include "scene/c3dscenegraph.h"

#include "engine/libs/essentials/padding.h"
#include "engine/libs/scene/cnode.h"
#include "engine/libs/scene/cupdatelists.h"
#include <stddef.h>
namespace NRadEngine { class C3DSceneGraph; }
namespace NRadEngine { struct SUpdateIdx; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class CNode; }
namespace NRadEngine { class C34Matrix; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class CUpdateLists; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CNode3D; }
namespace NRadEngine {
class CNode3D : public ::NRadEngine::CNode {
public:
    ::NRadEngine::C3DSceneGraph * scenegraph;
    unsigned short nodeidx;
    ::NRadEngine::SPad<6> pad1;
    ::NRadEngine::SUpdateIdx updateidx;
    ::NRadEngine::SPad<8> pad2;
protected:
    void RecursiveRemoveFromUpdateList(unsigned int);
    void RecursiveAddToUpdateList();
    virtual ::NRadEngine::SUpdateIdx AddToUpdateList();
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CNode::StaticIsA(category, identity); }
    virtual unsigned int IsA(CSymbol64 cat, CSymbol64 id) const { return StaticIsA(cat, id); }
    static void StaticParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) { if (!depth) { category = CNode::Category_(); identity = CNode::Identity_(); } else CNode::StaticParentInfo(category, identity, depth - 1); }
    virtual void ParentInfo(CSymbol64 &cat, CSymbol64 &id, unsigned __int64 depth) const { StaticParentInfo(cat, id, depth); }
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit();
    CNode3D(const ::NRadEngine::CPresenceTaggedInit & = DefaultInit());
    virtual ~CNode3D();
    virtual void LinkToParent(::NRadEngine::CNode *);
    virtual void SetVisible(unsigned int);
    void LinkToSceneGraphRoot();
    const ::NRadEngine::C34Matrix & FlattenedWorldTransform() const;
    ::NRadEngine::C34Matrix & FlattenedWorldTransform();
    const ::NRadEngine::CTransfQS & ToLocal() const;
    ::NRadEngine::CTransfQS & ToLocal();
    unsigned short NodeIdx() const;
    ::NRadEngine::SUpdateIdx UpdateIdx() const;
    ::NRadEngine::CUpdateLists & UpdateLists();
    const ::NRadEngine::CUpdateLists & UpdateLists() const;
    unsigned int AncestorTransformDirty() const;
    virtual void SetT(const C3Vector &t) {
        ToLocal().SetT(t);
    }
    virtual void SetQ(const CQuaternion &q) {
        ToLocal().SetQ(q);
    }
    virtual void SetS(const C3Vector &s) {
        ToLocal().SetS(s);
    }
    void SetTransformDirty();
    virtual void Translate(const C3Vector &v) {
        ToLocal().SetT(ToLocal().T() + v);
    }
    virtual void PushTransformToPhysics(const ::NRadEngine::CTransfQ &, unsigned int, unsigned int);
    virtual void PullTransformFromPhysics(const ::NRadEngine::CTransfQ &);
    virtual void WakeDescendants();
    void ComputeLocalToWorld(::NRadEngine::CTransfQ &) const;
    void ComputeLocalToWorld(::NRadEngine::C34Matrix &) const;
    void ComputeLocalToWorld(::NRadEngine::CQuaternion &) const;
    void ComputeWorldToLocal(::NRadEngine::CTransfQ &) const;
    void ComputeWorldToLocal(::NRadEngine::C34Matrix &) const;
    void ComputeWorldToLocal(::NRadEngine::CQuaternion &) const;
    void ComputeLocalToHigher(::NRadEngine::CNode *, ::NRadEngine::CTransfQS &);
    void ComputeLocalToHigher(::NRadEngine::CNode *, ::NRadEngine::C34Matrix &);
    void ComputeLocalToHigher(::NRadEngine::CSymbol64, ::NRadEngine::CTransfQS &);
    void ComputeLocalToHigher(::NRadEngine::CSymbol64, ::NRadEngine::C34Matrix &);
    static ::NRadEngine::C34Matrix ComputeHigherToLocalTransform(const ::NRadEngine::CNode3D *, const ::NRadEngine::CNode3D *);
    static ::NRadEngine::C34Matrix ComputeLocalToHigherTransform(const ::NRadEngine::CNode3D *, const ::NRadEngine::CNode3D *);
    static ::NRadEngine::C34Matrix ComputeHigherToParentTransform(const ::NRadEngine::CNode3D *, const ::NRadEngine::CNode3D *);
    static ::NRadEngine::C34Matrix ComputeParentToHigherTransform(const ::NRadEngine::CNode3D *, const ::NRadEngine::CNode3D *);
    static ::NRadEngine::CTransfQ ComputeHigherToLocalTransfQ(const ::NRadEngine::CNode3D *, const ::NRadEngine::CNode3D *);
    static ::NRadEngine::CTransfQ ComputeLocalToHigherTransfQ(const ::NRadEngine::CNode3D *, const ::NRadEngine::CNode3D *);
    static ::NRadEngine::CTransfQ ComputeHigherToParentTransfQ(const ::NRadEngine::CNode3D *, const ::NRadEngine::CNode3D *);
    static ::NRadEngine::CTransfQ ComputeParentToHigherTransfQ(const ::NRadEngine::CNode3D *, const ::NRadEngine::CNode3D *);
    static ::NRadEngine::C34Matrix ComputeLevelToLocalTransform(const ::NRadEngine::CNode3D *);
    static ::NRadEngine::C34Matrix ComputeLocalToLevelTransform(const ::NRadEngine::CNode3D *);
    static ::NRadEngine::C34Matrix ComputeLevelToParentTransform(const ::NRadEngine::CNode3D *);
    static ::NRadEngine::C34Matrix ComputeParentToLevelTransform(const ::NRadEngine::CNode3D *);
    static ::NRadEngine::CTransfQ ComputeLevelToLocalTransfQ(const ::NRadEngine::CNode3D *);
    static ::NRadEngine::CTransfQ ComputeLocalToLevelTransfQ(const ::NRadEngine::CNode3D *);
    static ::NRadEngine::CTransfQ ComputeLevelToParentTransfQ(const ::NRadEngine::CNode3D *);
    static ::NRadEngine::CTransfQ ComputeParentToLevelTransfQ(const ::NRadEngine::CNode3D *);
    static ::NRadEngine::C34Matrix ComputeWorldToLocalTransform(const ::NRadEngine::CNode3D *);
    static ::NRadEngine::C34Matrix ComputeLocalToWorldTransform(const ::NRadEngine::CNode3D *);
    static ::NRadEngine::C34Matrix ComputeWorldToParentTransform(const ::NRadEngine::CNode3D *);
    static ::NRadEngine::C34Matrix ComputeParentToWorldTransform(const ::NRadEngine::CNode3D *);
    static ::NRadEngine::CTransfQ ComputeWorldToLocalTransfQ(const ::NRadEngine::CNode3D *);
    static ::NRadEngine::CTransfQ ComputeLocalToWorldTransfQ(const ::NRadEngine::CNode3D *);
    static ::NRadEngine::CTransfQ ComputeWorldToParentTransfQ(const ::NRadEngine::CNode3D *);
    static ::NRadEngine::CTransfQ ComputeParentToWorldTransfQ(const ::NRadEngine::CNode3D *);
    virtual void ClearTransform() {
        scenegraph->ctrs[nodeidx].SetI();
    }
};
}
static_assert(sizeof(::NRadEngine::CNode3D) == 152, "sizeof NRadEngine::CNode3D");
static_assert(offsetof(::NRadEngine::CNode3D, scenegraph) == 112, "offsetof NRadEngine::CNode3D::scenegraph");
static_assert(offsetof(::NRadEngine::CNode3D, nodeidx) == 120, "offsetof NRadEngine::CNode3D::nodeidx");
static_assert(offsetof(::NRadEngine::CNode3D, pad1) == 122, "offsetof NRadEngine::CNode3D::pad1");
static_assert(offsetof(::NRadEngine::CNode3D, updateidx) == 128, "offsetof NRadEngine::CNode3D::updateidx");
static_assert(offsetof(::NRadEngine::CNode3D, pad2) == 144, "offsetof NRadEngine::CNode3D::pad2");

namespace NRadEngine {
}

namespace NRadEngine {
inline CSymbol64 CNode3D::Category_() { return RAD_SYM("CNode3D"); }
inline CSymbol64 CNode3D::Identity_() { return RAD_SYM("CNode3D"); }
}

#include "engine/libs/scene/c3dscenegraph.h"
namespace NRadEngine {
inline CTransfQS &CNode3D::ToLocal() { return scenegraph->Local(nodeidx); }
}

inline ::NRadEngine::C34Matrix &NRadEngine::CNode3D::FlattenedWorldTransform() { return scenegraph->Transform(nodeidx); }

inline void NRadEngine::CNode3D::SetTransformDirty() { status.Set(0x80); }

namespace NRadEngine {
inline const CPresenceTaggedInit &CNode3D::DefaultInit() {
    static CPresenceTaggedInit init(Category_(), Identity_());
    return init;
}
}

namespace NRadEngine {
}

inline unsigned short NRadEngine::CNode3D::NodeIdx() const { return nodeidx; }
