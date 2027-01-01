#pragma once
#include "engine/libs/presence/cpresencetagged.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/padding.h"

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/presence/cpresencetagged.h"
#include <stddef.h>
#include "presence/cpresence.h"
#include "presence/cpresencetagged.h"
#include "essentials/csymbol64.h"
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { struct SInputContextData; }
namespace NRadEngine {
class CInputContext : public ::NRadEngine::CPresenceTagged {
public:
    struct SContextButtonStatus {
    public:
        unsigned __int64 deviceidx;
        unsigned __int64 inputid;
        unsigned int canreadvalue;
        ::NRadEngine::SPad<4> pad;
        SContextButtonStatus(unsigned __int64, unsigned __int64);
        static __int64 Compare(const ::NRadEngine::CInputContext::SContextButtonStatus &, const ::NRadEngine::CInputContext::SContextButtonStatus &);
    };
    ::NRadEngine::CTable<::NRadEngine::CInputContext::SContextButtonStatus> contextbuttons;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPad<4> pad;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const CPresenceTaggedInit &DefaultInit()
    {
        static CPresenceTaggedInit init(Identity_(), Identity_());
        return init;
    }
    CInputContext(const CPresenceTaggedInit &init)
        : CPresenceTagged(init)
        , contextbuttons(CMemParmsT<unsigned __int64>(0x20, 0))
        , flags(0)
        , pad(0)
    {
    }
    virtual ~CInputContext() { contextbuttons.Reset(); }
    void Initialize(const ::NRadEngine::SInputContextData &);
    void Reset();
    void SetButtonReadStatus(unsigned __int64, unsigned int);
    unsigned int CanRead(unsigned __int64, unsigned __int64);
    void SetInStack(unsigned int);
    unsigned int InStack() const;
    unsigned __int64 ButtonStatusCount() const;
    void ButtonStatusInfo(unsigned __int64, unsigned __int64 &, unsigned __int64 &) const;
    unsigned int IsInitialized() const;
    unsigned int IsPassThrough() const;
};
}
static_assert(sizeof(::NRadEngine::CInputContext) == 128, "sizeof NRadEngine::CInputContext");
static_assert(offsetof(::NRadEngine::CInputContext, contextbuttons) == 64, "offsetof NRadEngine::CInputContext::contextbuttons");
static_assert(offsetof(::NRadEngine::CInputContext, flags) == 120, "offsetof NRadEngine::CInputContext::flags");
static_assert(offsetof(::NRadEngine::CInputContext, pad) == 124, "offsetof NRadEngine::CInputContext::pad");
static_assert(sizeof(::NRadEngine::CInputContext::SContextButtonStatus) == 24, "sizeof NRadEngine::CInputContext::SContextButtonStatus");
static_assert(offsetof(::NRadEngine::CInputContext::SContextButtonStatus, deviceidx) == 0, "offsetof NRadEngine::CInputContext::SContextButtonStatus::deviceidx");
static_assert(offsetof(::NRadEngine::CInputContext::SContextButtonStatus, inputid) == 8, "offsetof NRadEngine::CInputContext::SContextButtonStatus::inputid");
static_assert(offsetof(::NRadEngine::CInputContext::SContextButtonStatus, canreadvalue) == 16, "offsetof NRadEngine::CInputContext::SContextButtonStatus::canreadvalue");
static_assert(offsetof(::NRadEngine::CInputContext::SContextButtonStatus, pad) == 20, "offsetof NRadEngine::CInputContext::SContextButtonStatus::pad");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CInputContext::Identity_() { return RAD_SYM("CInputContext"); }
}

namespace NRadEngine {
}

namespace NRadEngine {
}

inline void NRadEngine::CInputContext::ButtonStatusInfo(unsigned __int64 index, unsigned __int64 &deviceidx, unsigned __int64 &inputid) const {
    RAD_ASSERT(index < contextbuttons.Used());
    deviceidx = contextbuttons[index].deviceidx;
    inputid = contextbuttons[index].inputid;
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CInputContext::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned __int64 NRadEngine::CInputContext::ButtonStatusCount() const { return contextbuttons.Used(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CInputContext::Category_() { return RAD_SYM("CInputContext"); }
inline unsigned int NRadEngine::CInputContext::InStack() const { return flags.True(1); }
inline unsigned int NRadEngine::CInputContext::IsPassThrough() const { return flags.True(4); }
inline void NRadEngine::CInputContext::SetInStack(unsigned int a0) { flags.SetTo(1, a0); }
inline unsigned int NRadEngine::CInputContext::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CInputContext::Category_() && a1 == ::NRadEngine::CInputContext::Identity_()) return 1; return ::NRadEngine::CPresenceTagged::StaticIsA(a0, a1); }
inline void NRadEngine::CInputContext::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CPresenceTagged::Category_(); a1 = ::NRadEngine::CPresenceTagged::Identity_(); } else ::NRadEngine::CPresenceTagged::StaticParentInfo(a0, a1, a2 - 1); }
