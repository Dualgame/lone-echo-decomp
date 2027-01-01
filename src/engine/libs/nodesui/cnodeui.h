#pragma once

#include "engine/libs/nodes/cnode3d.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/ccolortransform.h"
#include <stddef.h>
namespace NRadEngine { class CNode; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { struct SRenderContext; }
namespace NRadEngine { class CColorTransform; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine {
class CNodeUI : public ::NRadEngine::CNode3D {
public:
    struct SChild {
    public:
        ::NRadEngine::CNode * child;
        __int64 priority;
        static __int64 Compare(const ::NRadEngine::CNodeUI::SChild &, const ::NRadEngine::CNodeUI::SChild &);
    };
    ::NRadEngine::C2Vector availsize;
    ::NRadEngine::C2Vector maxsize;
    ::NRadEngine::C2Vector cursize;
    __int64 priority;
    ::NRadEngine::CColorTransform lcol;
    ::NRadEngine::CColorTransform scol;
protected:
    void BeginColorTrans();
    void EndColorTrans();
    virtual void LinkChild(::NRadEngine::CNode *);
    void SortChildren();
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CNode3D::StaticIsA(category, identity); }
    virtual unsigned int IsA(CSymbol64 cat, CSymbol64 id) const { return StaticIsA(cat, id); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { CNodeUI::StaticParentInfo(category, identity, depth); }
    static const CPresenceTaggedInit &DefaultInit()
    {
        static CPresenceTaggedInit init(RAD_SYM("CNode3D"), RAD_SYM("CNodeUI"));
        return init;
    }
    CNodeUI(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CNodeUI() {}
    virtual void LinkToParent(::NRadEngine::CNode *);
    virtual void SetVisible(unsigned int);
    virtual void OnSimulationBefore(float);
    virtual void Render(const ::NRadEngine::SRenderContext &);
    virtual void UpdateCurrentSize();
    virtual void UpdateAvailableSize();
    virtual void UpdateChildrenAvailableSizes();
    const ::NRadEngine::CColorTransform & ColorTransform() const;
    ::NRadEngine::CColorTransform & ColorTransform();
    ::NRadEngine::C2Vector Position() const;
    const ::NRadEngine::C2Vector & AvailableSize() const;
    const ::NRadEngine::C2Vector & MaximumSize() const;
    const ::NRadEngine::C2Vector & CurrentSize() const;
    __int64 Priority() const;
    void SetPosition(const ::NRadEngine::C2Vector &);
    void SetScale(const ::NRadEngine::C2Vector &);
    void SetRotation(float);
    void SetMaximumSize(const ::NRadEngine::C2Vector &);
    void SetCurrentSize(const ::NRadEngine::C2Vector &);
    void SetPriority(__int64);
};
}
static_assert(sizeof(::NRadEngine::CNodeUI) == 192, "sizeof NRadEngine::CNodeUI");
static_assert(offsetof(::NRadEngine::CNodeUI, availsize) == 152, "offsetof NRadEngine::CNodeUI::availsize");
static_assert(offsetof(::NRadEngine::CNodeUI, maxsize) == 160, "offsetof NRadEngine::CNodeUI::maxsize");
static_assert(offsetof(::NRadEngine::CNodeUI, cursize) == 168, "offsetof NRadEngine::CNodeUI::cursize");
static_assert(offsetof(::NRadEngine::CNodeUI, priority) == 176, "offsetof NRadEngine::CNodeUI::priority");
static_assert(offsetof(::NRadEngine::CNodeUI, lcol) == 184, "offsetof NRadEngine::CNodeUI::lcol");
static_assert(offsetof(::NRadEngine::CNodeUI, scol) == 188, "offsetof NRadEngine::CNodeUI::scol");
static_assert(sizeof(::NRadEngine::CNodeUI::SChild) == 16, "sizeof NRadEngine::CNodeUI::SChild");
static_assert(offsetof(::NRadEngine::CNodeUI::SChild, child) == 0, "offsetof NRadEngine::CNodeUI::SChild::child");
static_assert(offsetof(::NRadEngine::CNodeUI::SChild, priority) == 8, "offsetof NRadEngine::CNodeUI::SChild::priority");
namespace NRadEngine {
inline CSymbol64 CNodeUI::Category_() {
    return CNode3D::Category_();
}
}

namespace NRadEngine {
inline CSymbol64 CNodeUI::Identity_() { return RAD_SYM("CNodeUI"); }
}

#include "engine/libs/presence/cpresencetagged.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CNodeUI::SetMaximumSize(const C2Vector &size) {
    maxsize = size;
    UpdateChildrenAvailableSizes();
}
inline void CNodeUI::SetCurrentSize(const C2Vector &size) { cursize = size; }
}

inline __int64 NRadEngine::CNodeUI::SChild::Compare(const SChild &a, const SChild &b) {
    if (a.priority == b.priority)
        return 0;
    else if (a.priority > b.priority)
        return 1;
    else
        return -1;
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CNodeUI::UpdateCurrentSize() {}
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline const ::NRadEngine::C2Vector & NRadEngine::CNodeUI::CurrentSize() const { return cursize; }
inline const ::NRadEngine::C2Vector & NRadEngine::CNodeUI::MaximumSize() const { return maxsize; }
inline __int64 NRadEngine::CNodeUI::Priority() const { return priority; }
inline void NRadEngine::CNodeUI::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CNode3D::Category_(); a1 = ::NRadEngine::CNode3D::Identity_(); } else ::NRadEngine::CNode3D::StaticParentInfo(a0, a1, a2 - 1); }
