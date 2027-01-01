#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/animation/canimtree.h"
#include "engine/libs/audio/csoundstructure.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/presence/cpresencetagged.h"
#include <stddef.h>
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class CAnimTreeHandle; }
namespace NRadEngine { struct SPlayAnimSpec; }
namespace NRadEngine { class CAnimTree; }
namespace NRadEngine {
class CAnimTreeHandle : public ::NRadEngine::CPresenceTagged {
public:
    struct SKey;
    struct SKey {
    public:
        ::NRadEngine::CSymbol64 name;
        ::NRadEngine::CSymbol64 parentnode;
    };
    ::NRadEngine::CAnimTreeHandle::SKey key;
    ::NRadEngine::CCachedTarget<::NRadEngine::CAnimTree> tree;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> anim;
    volatile __int64 refcount;
    unsigned __int64 poolidx;
    unsigned int condemned;
    ::NRadEngine::SPad<4> padding;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const CPresenceTaggedInit &DefaultInit() {
        static CPresenceTaggedInit init(Category_(), Identity_());
        return init;
    }
    CAnimTreeHandle(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CAnimTreeHandle() {
        if (refcount)
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "AnimTreeHandle (name = %s, layer = %s) is being destroyed, but still has refcounts (%llu)!",
                                key.name.String(), key.parentnode.String(), refcount); } while (0);
    }
    static __int64 Compare(const ::NRadEngine::CAnimTreeHandle * const &, const ::NRadEngine::CAnimTreeHandle * const &);
    static __int64 Compare(const ::NRadEngine::CAnimTreeHandle * const &, const ::NRadEngine::SPlayAnimSpec &);
    static __int64 Compare(const ::NRadEngine::CAnimTreeHandle * const &, const ::NRadEngine::CAnimTreeHandle::SKey &);
    void Refresh() const;
    unsigned int Valid() const;
    void AddReference();
    void RemoveReference();
    ::NRadEngine::CAnimTree * Instance() const;
    unsigned int Condemned() const;
};
}
static_assert(sizeof(::NRadEngine::CAnimTreeHandle) == 136, "sizeof NRadEngine::CAnimTreeHandle");
static_assert(offsetof(::NRadEngine::CAnimTreeHandle, key) == 64, "offsetof NRadEngine::CAnimTreeHandle::key");
static_assert(offsetof(::NRadEngine::CAnimTreeHandle, tree) == 80, "offsetof NRadEngine::CAnimTreeHandle::tree");
static_assert(offsetof(::NRadEngine::CAnimTreeHandle, anim) == 96, "offsetof NRadEngine::CAnimTreeHandle::anim");
static_assert(offsetof(::NRadEngine::CAnimTreeHandle, refcount) == 112, "offsetof NRadEngine::CAnimTreeHandle::refcount");
static_assert(offsetof(::NRadEngine::CAnimTreeHandle, poolidx) == 120, "offsetof NRadEngine::CAnimTreeHandle::poolidx");
static_assert(offsetof(::NRadEngine::CAnimTreeHandle, condemned) == 128, "offsetof NRadEngine::CAnimTreeHandle::condemned");
static_assert(offsetof(::NRadEngine::CAnimTreeHandle, padding) == 132, "offsetof NRadEngine::CAnimTreeHandle::padding");
static_assert(sizeof(::NRadEngine::CAnimTreeHandle::SKey) == 16, "sizeof NRadEngine::CAnimTreeHandle::SKey");
static_assert(offsetof(::NRadEngine::CAnimTreeHandle::SKey, name) == 0, "offsetof NRadEngine::CAnimTreeHandle::SKey::name");
static_assert(offsetof(::NRadEngine::CAnimTreeHandle::SKey, parentnode) == 8, "offsetof NRadEngine::CAnimTreeHandle::SKey::parentnode");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CAnimTreeHandle::Identity_() { return RAD_SYM("CAnimTreeHandle"); }
}

#include "engine/libs/animation/splayanimspec.h"
namespace NRadEngine {
extern const unsigned __int64 kMaxAnimTreeHandleCount;
inline __int64 CAnimTreeHandle::Compare(const CAnimTreeHandle *const &l, const SKey &r) {
    RAD_ASSERT(l != 0);
    const __int64 result = CSymbol64::Compare(l->key.name, r.name);
    if (result != 0)
        return result;
    return CSymbol64::Compare(l->key.parentnode, r.parentnode);
}
inline __int64 CAnimTreeHandle::Compare(const CAnimTreeHandle *const &l, const SPlayAnimSpec &r) {
    RAD_ASSERT(l != 0);
    SKey key;
    key.name = r.name;
    key.parentnode = r.parentnode;
    return Compare(l, key);
}
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CAnimTreeHandle::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CAnimTreeHandle::Category_() { return RAD_SYM("CAnimTreeHandle"); }
inline unsigned int NRadEngine::CAnimTreeHandle::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CAnimTreeHandle::Category_() && a1 == ::NRadEngine::CAnimTreeHandle::Identity_()) return 1; return ::NRadEngine::CPresenceTagged::StaticIsA(a0, a1); }
inline void NRadEngine::CAnimTreeHandle::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CPresenceTagged::Category_(); a1 = ::NRadEngine::CPresenceTagged::Identity_(); } else ::NRadEngine::CPresenceTagged::StaticParentInfo(a0, a1, a2 - 1); }
