#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/presence/cpresence.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class CPresenceTagged; }
namespace NRadEngine {
class CPresenceTaggedInit : public ::NRadEngine::CPresenceInit {
public:
    CPresenceTaggedInit(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CPresenceTaggedInit) == 24, "sizeof NRadEngine::CPresenceTaggedInit");
namespace NRadEngine {
class CPresenceTagged : public ::NRadEngine::CPresence {
public:
    unsigned int tag;
    unsigned int btag;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 cat, CSymbol64 id) const {
        return (cat == RAD_SYM("CPresenceTagged") && id == RAD_SYM("CPresenceTagged")) || cat == RAD_SYM("CPresence") && id == RAD_SYM("CPresence");
    }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const NRadEngine::CPresenceTaggedInit& DefaultInit()
    {
        static CPresenceTaggedInit init(RAD_SYM("CPresenceTagged"), RAD_SYM("CPresenceTagged"));
        return init;
    }
    CPresenceTagged(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CPresenceTagged();
    unsigned int Tag() const;
    unsigned int BirthTag() const;
    void TouchBirthTag();
    static ::NRadEngine::CPresenceTagged * TagsToPresence(unsigned int, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CPresenceTagged) == 64, "sizeof NRadEngine::CPresenceTagged");
static_assert(offsetof(::NRadEngine::CPresenceTagged, tag) == 56, "offsetof NRadEngine::CPresenceTagged::tag");
static_assert(offsetof(::NRadEngine::CPresenceTagged, btag) == 60, "offsetof NRadEngine::CPresenceTagged::btag");

namespace NRadEngine {
inline unsigned int CPresenceTagged::Tag() const { return tag; }
inline unsigned int CPresenceTagged::BirthTag() const { RAD_ASSERT(btag != (unsigned int)-1); return btag; }
}

namespace NRadEngine {
inline CSymbol64 CPresenceTagged::Category_() { return RAD_SYM("CPresenceTagged"); }
}

namespace NRadEngine {
inline CPresenceTaggedInit::CPresenceTaggedInit(CSymbol64 category, CSymbol64 identity) : CPresenceInit(category, identity) {}
}

namespace NRadEngine {
inline void CPresenceTagged::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CPresenceTagged::Identity_() { return RAD_SYM("CPresenceTagged"); }
inline unsigned int NRadEngine::CPresenceTagged::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CPresenceTagged::Category_() && a1 == ::NRadEngine::CPresenceTagged::Identity_()) return 1; return ::NRadEngine::CPresence::StaticIsA(a0, a1); }
inline void NRadEngine::CPresenceTagged::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CPresence::Category_(); a1 = ::NRadEngine::CPresence::Identity_(); } else ::NRadEngine::CPresence::StaticParentInfo(a0, a1, a2 - 1); }

namespace NRadEngine {
}
