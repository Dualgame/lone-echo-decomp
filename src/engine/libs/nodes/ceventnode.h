#pragma once

#include "engine/libs/nodes/cnode3d.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CNode; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
class CEventNode : public ::NRadEngine::CNode3D {
public:
    ::NRadEngine::CPhTarget evt;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CNode3D::StaticIsA(category, identity); }
    virtual unsigned int IsA(CSymbol64 cat, CSymbol64 id) const { return StaticIsA(cat, id); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit();
    ::NRadEngine::CPhTarget Event() const;
    void SetEvent(::NRadEngine::CPhTarget);
    void ClearEvent();
    virtual void LinkToParent(::NRadEngine::CNode *);
    virtual void PushTransformToPhysics(const ::NRadEngine::CTransfQ &, unsigned int, unsigned int);
    virtual void PullTransformFromPhysics(const ::NRadEngine::CTransfQ &);
};
}
static_assert(sizeof(::NRadEngine::CEventNode) == 176, "sizeof NRadEngine::CEventNode");
static_assert(offsetof(::NRadEngine::CEventNode, evt) == 152, "offsetof NRadEngine::CEventNode::evt");

namespace NRadEngine {
inline void CEventNode::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CEventNode::Category_() { return ::NRadEngine::CNode3D::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CEventNode::Identity_() { return RAD_SYM("CEventNode"); }
inline void NRadEngine::CEventNode::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CNode3D::Category_(); a1 = ::NRadEngine::CNode3D::Identity_(); } else ::NRadEngine::CNode3D::StaticParentInfo(a0, a1, a2 - 1); }
