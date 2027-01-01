#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/clinkedlist.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/presence/cpresencetagged.h"
#include <stddef.h>
namespace NRadEngine { class CNode; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine {
class CNode : public ::NRadEngine::CPresenceTagged {
protected:
    static unsigned int ftag;
public:
    ::NRadEngine::CFlagsT<unsigned int,1> status;
    ::NRadEngine::SPad<4> padding;
    ::NRadEngine::CLinkedList<::NRadEngine::CNode> children;
    ::NRadEngine::CNode * parent;
    unsigned __int64 framenum;
protected:
    void RemoveAll();
    virtual void UnlinkChild(::NRadEngine::CNode *);
    virtual void LinkChild(::NRadEngine::CNode *);
public:
    virtual void UpdateParameter(::NRadEngine::CSymbol64, ::NRadEngine::CSoundSymbol, float);
    virtual void SetCurrentLevel(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { CNode::StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit();
    CNode(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CNode();
    static unsigned int FrameTag();
    static void IncrementFrameTag();
    ::NRadEngine::CNode * Parent() const;
    unsigned int Ancestor(::NRadEngine::CNode *) const;
    unsigned int HasChildren() const;
    unsigned int Visible() const;
    unsigned int InFrustum() const;
    unsigned int NoParentDelete() const;
    unsigned int HasPhysics() const;
    unsigned int ChildHasPhysics() const;
    unsigned int RealTimeSim() const;
    unsigned int IgnoreParentVisibility() const;
    const ::NRadEngine::CLinkedList<::NRadEngine::CNode> & Children() const;
    ::NRadEngine::CLinkedList<::NRadEngine::CNode> & Children();
    virtual void LinkToParent(::NRadEngine::CNode *);
    void Show();
    void Hide();
    virtual void SetVisible(unsigned int);
    void SetInFrustum(unsigned int);
    void SetNoParentDelete(unsigned int);
    void SetChildHasPhysics(unsigned int);
    void SetRealTimeSim(unsigned int);
    void SetIgnoreParentVisibility(unsigned int);
    virtual void Condemn();
};
}
static_assert(sizeof(::NRadEngine::CNode) == 112, "sizeof NRadEngine::CNode");
static_assert(offsetof(::NRadEngine::CNode, status) == 64, "offsetof NRadEngine::CNode::status");
static_assert(offsetof(::NRadEngine::CNode, padding) == 68, "offsetof NRadEngine::CNode::padding");
static_assert(offsetof(::NRadEngine::CNode, children) == 72, "offsetof NRadEngine::CNode::children");
static_assert(offsetof(::NRadEngine::CNode, parent) == 96, "offsetof NRadEngine::CNode::parent");
static_assert(offsetof(::NRadEngine::CNode, framenum) == 104, "offsetof NRadEngine::CNode::framenum");
namespace NRadEngine {
inline CNode * CNode::Parent() const { return parent; }
}

namespace NRadEngine {
inline void CNode::SetNoParentDelete(unsigned int b) { status.SetTo(4, b); }
}

namespace NRadEngine {
inline void CNode::SetChildHasPhysics(unsigned int b) {
    if (b)
        status.Set(0x10);
    else
        status.Clear(0x10);
}
}

namespace NRadEngine {
inline unsigned int CNode::Visible() const { return status.True(1); }
}
namespace NRadEngine {
inline CLinkedList<CNode> & CNode::Children() {
    return children;
}
inline const CLinkedList<CNode> & CNode::Children() const { return children; }
}

namespace NRadEngine {
inline void CNode::Hide() { SetVisible(0); }
inline void CNode::Show() { SetVisible(1); }
}

inline unsigned int NRadEngine::CNode::Ancestor(CNode *ancestor) const {
    for (CNode *node = Parent(); node; node = node->Parent()) {
        if (node == ancestor)
            return 1;
    }
    return 0;
}
inline unsigned int NRadEngine::CNode::HasChildren() const { return children.Head() != 0; }

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CNode::Category_() { return RAD_SYM("CNode"); }
inline unsigned int NRadEngine::CNode::ChildHasPhysics() const { return status.True(16); }
inline unsigned int NRadEngine::CNode::HasPhysics() const { return status.True(8); }
inline ::NRadEngine::CSymbol64 NRadEngine::CNode::Identity_() { return RAD_SYM("CNode"); }
inline unsigned int NRadEngine::CNode::IgnoreParentVisibility() const { return status.True(64); }
inline unsigned int NRadEngine::CNode::NoParentDelete() const { return status.True(4); }
inline unsigned int NRadEngine::CNode::RealTimeSim() const { return status.True(32); }
inline unsigned int NRadEngine::CNode::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CNode::Category_() && a1 == ::NRadEngine::CNode::Identity_()) return 1; return ::NRadEngine::CPresenceTagged::StaticIsA(a0, a1); }
inline void NRadEngine::CNode::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CPresenceTagged::Category_(); a1 = ::NRadEngine::CPresenceTagged::Identity_(); } else ::NRadEngine::CPresenceTagged::StaticParentInfo(a0, a1, a2 - 1); }
