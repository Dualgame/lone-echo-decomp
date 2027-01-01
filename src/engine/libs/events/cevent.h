#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/ckeytable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/presence/cpresencetagged.h"
#include "engine/libs/presence/ctarget.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPhRegionEvent; }
namespace NRadEngine { struct SPhRegionEventRecord; }
namespace NRadEngine { class CEventData; }
namespace NRadEngine { class CLevel; }
namespace NRadEngine { class CPresenceTagged; }
namespace NRadEngine { class CTarget; }
namespace NRadEngine { class CEventTarget; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { class CEventParms; }
namespace NRadEngine { class CEvent; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine {
struct SPhRegionEventRecord {
    static const char * TypeName();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::CPhTarget region;
    ::NRadEngine::CPhTarget body;
    enum EEvent : int { eEnter = 0, eExit = 1 };
    ::NRadEngine::SPhRegionEventRecord::EEvent type;
    unsigned int pad0;
    static void MakeFilter(::NRadEngine::CFixedStringT<128> &, ::NRadEngine::CPhRegionEvent &, ::NRadEngine::SPhRegionEventRecord::EEvent);
    static void MakeFilter(::NRadEngine::CFixedStringT<128> &, ::NRadEngine::CPhRegionEvent &);
    static ::NRadEngine::CSymbol64 MakeFilter(::NRadEngine::CPhRegionEvent &, ::NRadEngine::SPhRegionEventRecord::EEvent);
    static ::NRadEngine::CSymbol64 MakeFilter(::NRadEngine::CPhRegionEvent &);
    void Send(::NRadEngine::SPhRegionEventRecord::EEvent, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhRegionEventRecord) == 56, "sizeof NRadEngine::SPhRegionEventRecord");
static_assert(offsetof(::NRadEngine::SPhRegionEventRecord, region) == 0, "offsetof NRadEngine::SPhRegionEventRecord::region");
static_assert(offsetof(::NRadEngine::SPhRegionEventRecord, body) == 24, "offsetof NRadEngine::SPhRegionEventRecord::body");
static_assert(offsetof(::NRadEngine::SPhRegionEventRecord, type) == 48, "offsetof NRadEngine::SPhRegionEventRecord::type");
static_assert(offsetof(::NRadEngine::SPhRegionEventRecord, pad0) == 52, "offsetof NRadEngine::SPhRegionEventRecord::pad0");
namespace NRadEngine {
class CEventParms {
public:
    enum EType : int { eGeneric = 0, eEnter = 1, eExit = 2 };
    ::NRadEngine::CTarget activator;
    const ::NRadEngine::SPhRegionEventRecord * physevent;
    const ::NRadEngine::CEventData * data;
    ::NRadEngine::CLevel * level;
    ::NRadEngine::CEventParms::EType type;
    unsigned int _pad;
    CEventParms(const ::NRadEngine::SPhRegionEventRecord *, const ::NRadEngine::CEventData *, ::NRadEngine::CPresenceTagged *, ::NRadEngine::CLevel *);
};
}
static_assert(sizeof(::NRadEngine::CEventParms) == 40, "sizeof NRadEngine::CEventParms");
static_assert(offsetof(::NRadEngine::CEventParms, activator) == 0, "offsetof NRadEngine::CEventParms::activator");
static_assert(offsetof(::NRadEngine::CEventParms, physevent) == 8, "offsetof NRadEngine::CEventParms::physevent");
static_assert(offsetof(::NRadEngine::CEventParms, data) == 16, "offsetof NRadEngine::CEventParms::data");
static_assert(offsetof(::NRadEngine::CEventParms, level) == 24, "offsetof NRadEngine::CEventParms::level");
static_assert(offsetof(::NRadEngine::CEventParms, type) == 32, "offsetof NRadEngine::CEventParms::type");
static_assert(offsetof(::NRadEngine::CEventParms, _pad) == 36, "offsetof NRadEngine::CEventParms::_pad");
namespace NRadEngine {
class CEventTarget {
public:
    CEventTarget(const ::NRadEngine::CTarget &, ::NRadEngine::CSymbol64);
    ::NRadEngine::CTarget target;
    ::NRadEngine::CSymbol64 context;
};
}
static_assert(sizeof(::NRadEngine::CEventTarget) == 16, "sizeof NRadEngine::CEventTarget");
static_assert(offsetof(::NRadEngine::CEventTarget, target) == 0, "offsetof NRadEngine::CEventTarget::target");
static_assert(offsetof(::NRadEngine::CEventTarget, context) == 8, "offsetof NRadEngine::CEventTarget::context");
namespace NRadEngine {
class CEvent : public ::NRadEngine::CKeyT<::NRadEngine::CSymbol64> {
public:
    ::NRadEngine::CTable<::NRadEngine::CEventTarget> targets;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CPresenceInit & DefaultInit()
    {
        static CPresenceInit init(Identity_(), Identity_());
        return init;
    }
    unsigned int HasTarget(const ::NRadEngine::CTarget &) const;
    unsigned int HasTarget(const ::NRadEngine::CTarget &, ::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CTable<::NRadEngine::CEventTarget> & Targets() const;
    void SetTargetsExpansion(unsigned __int64);
    void Optimize();
    void AddTarget(const ::NRadEngine::CTarget &, ::NRadEngine::CSymbol64);
    void AddTarget(const ::NRadEngine::CPresenceTagged *, ::NRadEngine::CSymbol64);
    void RemoveTarget(const ::NRadEngine::CTarget &, ::NRadEngine::CSymbol64);
    void RemoveTarget(const ::NRadEngine::CPresenceTagged *, ::NRadEngine::CSymbol64);
    void RemoveAllTargets();
    void RemoveDeadTargets();
    void Send();
    void Send(const ::NRadEngine::CEventParms &);
    CEvent(const ::NRadEngine::CPresenceInit &);
    virtual ~CEvent();
};
}
static_assert(sizeof(::NRadEngine::CEvent) == 136, "sizeof NRadEngine::CEvent");
static_assert(offsetof(::NRadEngine::CEvent, targets) == 80, "offsetof NRadEngine::CEvent::targets");
namespace NRadEngine {
class CEventProxy : public ::NRadEngine::CPresenceTagged {
public:
    void (* proc)(const ::NRadEngine::CEvent &, const ::NRadEngine::CEventParms &);
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit();
    CEventProxy(const ::NRadEngine::CPresenceTaggedInit &);
    void (* EventProc() const)(const ::NRadEngine::CEvent &, const ::NRadEngine::CEventParms &);
    void SetEventProc(void (*)(const ::NRadEngine::CEvent &, const ::NRadEngine::CEventParms &));
    virtual void Event(const ::NRadEngine::CEvent &, const ::NRadEngine::CEventParms &, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CEventProxy) == 72, "sizeof NRadEngine::CEventProxy");
static_assert(offsetof(::NRadEngine::CEventProxy, proc) == 64, "offsetof NRadEngine::CEventProxy::proc");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CEvent::Identity_() { return RAD_SYM("CEvent"); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::SPhRegionEventRecord::TypeId() { return RAD_SYM("SPhRegionEventRecord"); }
}

namespace NRadEngine {
inline CEventTarget::CEventTarget(const CTarget &t, CSymbol64 c) : target(t), context(c) {}
}

namespace NRadEngine {
inline unsigned int CEvent::StaticIsA(CSymbol64 category, CSymbol64 identity) {
    if (category == Category_() && identity == Identity_())
        return 1;
    return CKeyT<CSymbol64>::StaticIsA(category, identity);
}
}

namespace NRadEngine {
inline void CEvent::StaticParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) {
    if (!depth) {
        category = CKeyT<CSymbol64>::Category_();
        identity = CKeyT<CSymbol64>::Identity_();
    } else
        CKeyT<CSymbol64>::StaticParentInfo(category, identity, depth - 1);
}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CEvent::Category_() { return RAD_SYM("CEvent"); }
inline void NRadEngine::CEvent::Optimize() { targets.Optimize(); }
inline void NRadEngine::CEvent::RemoveAllTargets() { targets.RemoveAll(); }
inline void NRadEngine::CEvent::SetTargetsExpansion(unsigned __int64 a0) { targets.SetExpansion(a0); }
