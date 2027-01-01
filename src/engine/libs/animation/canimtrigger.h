#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "animation/data/canimtriggerdata.h"

#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/presence/cpresence.h"
#include <stddef.h>
namespace NRadEngine { class CAnimTriggerData; }
namespace NRadEngine { class CAnimBindings; }
namespace NRadEngine { class CGScene; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CAnimTriggerInit; }
namespace NRadEngine { class CAnimTrigger; }
namespace NRadEngine { struct SAnimTrigger; }
namespace NRadEngine {
class CAnimTriggerInit : public ::NRadEngine::CPresenceInit {
public:
    const ::NRadEngine::CAnimTriggerData * animtriggerdata;
    ::NRadEngine::CAnimBindings * animbindings;
    ::NRadEngine::CGScene * scene;
    CAnimTriggerInit(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CAnimTriggerInit) == 48, "sizeof NRadEngine::CAnimTriggerInit");
static_assert(offsetof(::NRadEngine::CAnimTriggerInit, animtriggerdata) == 24, "offsetof NRadEngine::CAnimTriggerInit::animtriggerdata");
static_assert(offsetof(::NRadEngine::CAnimTriggerInit, animbindings) == 32, "offsetof NRadEngine::CAnimTriggerInit::animbindings");
static_assert(offsetof(::NRadEngine::CAnimTriggerInit, scene) == 40, "offsetof NRadEngine::CAnimTriggerInit::scene");
namespace NRadEngine {
class CAnimTrigger : public ::NRadEngine::CPresence {
public:
    unsigned __int64 ucur;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int pad;
    ::NRadEngine::CAnimEvaluator * anim;
    const ::NRadEngine::CAnimTriggerData * animtriggerdata;
    ::NRadEngine::CAnimBindings * animbindings;
protected:
    const ::NRadEngine::CAnimTriggerData & Data() const;
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const CAnimTriggerInit &DefaultInit()
    {
        static CAnimTriggerInit init(Identity_(), Identity_());
        return init;
    }
    CAnimTrigger(const ::NRadEngine::CAnimTriggerInit &);
    virtual ~CAnimTrigger();
    static ::NRadEngine::CSymbol64 ID();
    virtual void Initialize(unsigned __int64);
    virtual void ShutDown();
    void AdvanceUTime(unsigned __int64);
    void JumpToUTime(unsigned __int64, unsigned int);
    unsigned int JustStarted() const;
    unsigned int JustFinished() const;
    unsigned int JustChanged() const;
    unsigned int IsActive() const;
    unsigned int HasFired() const;
    unsigned __int64 UDuration() const;
    unsigned __int64 UElapsed() const;
    unsigned __int64 UStartTime() const;
    unsigned __int64 UCurTime() const;
    ::NRadEngine::CSymbol64 Name() const;
    ::NRadEngine::CAnimEvaluator * Anim() const;
    void SetAnimation(::NRadEngine::CAnimEvaluator *);
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void UpdateStatus(unsigned int &, unsigned int &, unsigned int &);
};
}
static_assert(sizeof(::NRadEngine::CAnimTrigger) == 96, "sizeof NRadEngine::CAnimTrigger");
static_assert(offsetof(::NRadEngine::CAnimTrigger, ucur) == 56, "offsetof NRadEngine::CAnimTrigger::ucur");
static_assert(offsetof(::NRadEngine::CAnimTrigger, flags) == 64, "offsetof NRadEngine::CAnimTrigger::flags");
static_assert(offsetof(::NRadEngine::CAnimTrigger, pad) == 68, "offsetof NRadEngine::CAnimTrigger::pad");
static_assert(offsetof(::NRadEngine::CAnimTrigger, anim) == 72, "offsetof NRadEngine::CAnimTrigger::anim");
static_assert(offsetof(::NRadEngine::CAnimTrigger, animtriggerdata) == 80, "offsetof NRadEngine::CAnimTrigger::animtriggerdata");
static_assert(offsetof(::NRadEngine::CAnimTrigger, animbindings) == 88, "offsetof NRadEngine::CAnimTrigger::animbindings");
namespace NRadEngine {
struct SAnimTrigger {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 parentnode;
    ::NRadEngine::CAnimTrigger * trigger;
    SAnimTrigger();
    SAnimTrigger(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CAnimTrigger *);
    static __int64 Compare(const ::NRadEngine::SAnimTrigger &, const ::NRadEngine::SAnimTrigger &);
    static __int64 Compare(const ::NRadEngine::SAnimTrigger &, const ::NRadEngine::CSymbol64 &);
    static __int64 SortFunc(const ::NRadEngine::SAnimTrigger &, const ::NRadEngine::SAnimTrigger &);
};
}
static_assert(sizeof(::NRadEngine::SAnimTrigger) == 24, "sizeof NRadEngine::SAnimTrigger");
static_assert(offsetof(::NRadEngine::SAnimTrigger, name) == 0, "offsetof NRadEngine::SAnimTrigger::name");
static_assert(offsetof(::NRadEngine::SAnimTrigger, parentnode) == 8, "offsetof NRadEngine::SAnimTrigger::parentnode");
static_assert(offsetof(::NRadEngine::SAnimTrigger, trigger) == 16, "offsetof NRadEngine::SAnimTrigger::trigger");
namespace NRadEngine {

}
namespace NRadEngine {

inline CSymbol64 CAnimTrigger::Identity_() { return CAnimTriggerData::Type(); }

inline CAnimTriggerInit::CAnimTriggerInit(CSymbol64 c, CSymbol64 i)
    : CPresenceInit(c, i), animtriggerdata(0), animbindings(0) {}

}
namespace NRadEngine {
inline void CAnimTrigger::ShutDown() {
    if (flags.flags[0] & 8)
    {
        flags.Clear(0xA);
        flags.Set(0x4);
        Exit();
    }
    flags.Clear(0x1);
}
}
namespace NRadEngine {
inline void CAnimTrigger::JumpToUTime(unsigned __int64 utime, unsigned int wrap)
{
    const CAnimTriggerData &data = *animtriggerdata;
    unsigned int active = data.ustart <= utime && utime < data.uend;
    if (ucur != utime)
    {
        bool const instart = data.ustart <= utime;
        bool const wasinstart = ucur < data.ustart;
        bool const inend = data.uend <= utime;
        bool const wasinend = ucur < data.uend;
        unsigned int entered = (wrap && (instart || wasinstart) &&
                                (data.ustart != 0 || data.uend != (unsigned __int64)-1)) ||
                               (instart && wasinstart) || (!wasinend && !inend);
        unsigned int exited = (wrap && (inend || wasinend) &&
                               (data.ustart != 0 || data.uend != (unsigned __int64)-1)) ||
                              (inend && wasinend) || (!wasinstart && !instart);
        UpdateStatus(active, entered, exited);
        flags.SetTo(8, active);
        flags.SetTo(2, entered);
        flags.SetTo(4, exited);
        if (active || entered)
            flags.Set(0x10);
        ucur = utime;
        if (!active && entered)
            Enter();
        if (exited)
            Exit();
        if (active && entered)
            Enter();
    }
    if (active)
        Update();
}
}
namespace NRadEngine {

}

namespace NRadEngine {
inline void CAnimTrigger::SetAnimation(CAnimEvaluator *eval) { RAD_ASSERT(a != 0); anim = eval; }
}

namespace NRadEngine {
inline unsigned int CAnimTrigger::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CAnimTrigger::Enter() {}
inline void CAnimTrigger::Exit() {}
inline void CAnimTrigger::Update() {}
inline void CAnimTrigger::UpdateStatus(unsigned int &, unsigned int &, unsigned int &) {}
}

namespace NRadEngine {
inline void CAnimTrigger::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CAnimEvaluator * NRadEngine::CAnimTrigger::Anim() const { return anim; }
inline NRadEngine::SAnimTrigger::SAnimTrigger(::NRadEngine::CSymbol64 name_, ::NRadEngine::CSymbol64 parentnode_, ::NRadEngine::CAnimTrigger *trigger_) : name(name_), parentnode(parentnode_), trigger(trigger_) {}
inline ::NRadEngine::CSymbol64 NRadEngine::CAnimTrigger::Category_() { return ::NRadEngine::CAnimTriggerData::Type(); }
inline unsigned int NRadEngine::CAnimTrigger::IsActive() const { return flags.True(8); }
inline unsigned int NRadEngine::CAnimTrigger::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CAnimTrigger::Category_() && a1 == ::NRadEngine::CAnimTrigger::Identity_()) return 1; return ::NRadEngine::CPresence::StaticIsA(a0, a1); }
inline void NRadEngine::CAnimTrigger::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CPresence::Category_(); a1 = ::NRadEngine::CPresence::Identity_(); } else ::NRadEngine::CPresence::StaticParentInfo(a0, a1, a2 - 1); }
