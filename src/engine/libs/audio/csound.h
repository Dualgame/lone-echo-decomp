#pragma once
#include "engine/libs/gs/data/sgirradiancevolumedata.h"

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/presence/cpresencetagged.h"
#include <stddef.h>
namespace NRadEngine { class CSoundEmitter; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { struct SSoundInit; }
namespace NRadEngine { class CSound; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine {
struct SSoundInit {
public:
    ::NRadEngine::CSoundSymbol name;
    unsigned int killonfinish;
    ::NRadEngine::CSoundEmitter * emitter;
    SSoundInit();
};
}
static_assert(sizeof(::NRadEngine::SSoundInit) == 16, "sizeof NRadEngine::SSoundInit");
static_assert(offsetof(::NRadEngine::SSoundInit, name) == 0, "offsetof NRadEngine::SSoundInit::name");
static_assert(offsetof(::NRadEngine::SSoundInit, killonfinish) == 4, "offsetof NRadEngine::SSoundInit::killonfinish");
static_assert(offsetof(::NRadEngine::SSoundInit, emitter) == 8, "offsetof NRadEngine::SSoundInit::emitter");
namespace NRadEngine {
class CSound : public ::NRadEngine::CPresenceTagged {
public:
    struct SFinishedCB {
    public:
        void (* cb)(::NRadEngine::CSound *, void *);
        void *context;
        SFinishedCB(void (*)(::NRadEngine::CSound *, void *), void *);
        static int Compare(const ::NRadEngine::CSound::SFinishedCB &, const ::NRadEngine::CSound::SFinishedCB &);
    };
    ::NRadEngine::CTable<::NRadEngine::CSound::SFinishedCB> callbacks;
    ::NRadEngine::CSoundSymbol name;
    enum : int { ePaused = 0, ePlaying = 1, eStopped = 2 } state;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int _pad;
protected:
    virtual int PlayNotification(float, unsigned int, unsigned int);
    virtual int RestartNotification(float);
    virtual int StopNotification(float, unsigned int);
    virtual int PauseNotification(float, unsigned int);
    virtual int ResumeNotification(float, unsigned int);
    void FinishedNotification() {
        state = eStopped;
        for (unsigned __int64 i = callbacks.Used(); i-- > 0;)
            callbacks[i].cb(this, callbacks[i].context);
    }
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CSound(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CSound();
    virtual int Initialize(const ::NRadEngine::SSoundInit &);
    unsigned int Play(float, unsigned int, unsigned int, unsigned int);
    void Pause(float, unsigned int);
    void Resume(float, unsigned int);
    void Stop(float, unsigned int);
    virtual unsigned int QueryPlayTime(float &, float &);
    virtual unsigned int QueryPlayTimeInMs(__int64 &, __int64 &);
    virtual unsigned int QueryDuration(float &);
    virtual unsigned int QueryDurationInMs(float &);
    void RegisterFinishedCB(void (*)(::NRadEngine::CSound *, void *), void *);
    void UnregisterFinishedCB(void (*)(::NRadEngine::CSound *, void *), void *);
    virtual unsigned int SetParameter(::NRadEngine::CSoundSymbol, float, float);
    virtual unsigned int ResetParameter(::NRadEngine::CSoundSymbol, float);
    virtual unsigned int GetPlayID();
    ::NRadEngine::CSoundSymbol Name() const;
    unsigned int Paused() const;
    unsigned int Playing() const;
    unsigned int Stopped() const;
    unsigned int KillOnFinish() const;
    unsigned int HasBeenPlayed() const;
};
}
static_assert(sizeof(::NRadEngine::CSound) == 136, "sizeof NRadEngine::CSound");
static_assert(offsetof(::NRadEngine::CSound, callbacks) == 64, "offsetof NRadEngine::CSound::callbacks");
static_assert(offsetof(::NRadEngine::CSound, name) == 120, "offsetof NRadEngine::CSound::name");
static_assert(offsetof(::NRadEngine::CSound, state) == 124, "offsetof NRadEngine::CSound::state");
static_assert(offsetof(::NRadEngine::CSound, flags) == 128, "offsetof NRadEngine::CSound::flags");
static_assert(offsetof(::NRadEngine::CSound, _pad) == 132, "offsetof NRadEngine::CSound::_pad");
static_assert(sizeof(::NRadEngine::CSound::SFinishedCB) == 16, "sizeof NRadEngine::CSound::SFinishedCB");
static_assert(offsetof(::NRadEngine::CSound::SFinishedCB, cb) == 0, "offsetof NRadEngine::CSound::SFinishedCB::cb");
static_assert(offsetof(::NRadEngine::CSound::SFinishedCB, context) == 8, "offsetof NRadEngine::CSound::SFinishedCB::context");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CSound::Category_() { return ::NRadEngine::CPresenceTagged::Category_(); }
}

namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CSound::Identity_() { return RAD_SYM("CSound"); }
}
namespace NRadEngine {
inline void CSound::StaticParentInfo(::NRadEngine::CSymbol64 &category, ::NRadEngine::CSymbol64 &identity, unsigned __int64 depth) { if (!depth) { category = ::NRadEngine::CPresenceTagged::Category_(); identity = ::NRadEngine::CPresenceTagged::Identity_(); } else ::NRadEngine::CPresenceTagged::StaticParentInfo(category, identity, depth - 1); }
}

inline unsigned int NRadEngine::CSound::Playing() const { return state == ePlaying; }
inline unsigned int NRadEngine::CSound::Stopped() const { return state == eStopped; }

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CSound::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline unsigned int CSound::GetPlayID() { return 0; }
inline int CSound::PauseNotification(float, unsigned int) { return 0; }
inline int CSound::PlayNotification(float, unsigned int, unsigned int) { return 0; }
inline unsigned int CSound::QueryDuration(float &) { return 0; }
inline unsigned int CSound::QueryDurationInMs(float &) { return 0; }
inline unsigned int CSound::QueryPlayTime(float &, float &) { return 0; }
inline unsigned int CSound::QueryPlayTimeInMs(__int64 &, __int64 &) { return 0; }
inline unsigned int CSound::ResetParameter(::NRadEngine::CSoundSymbol, float) { return 0; }
inline int CSound::RestartNotification(float) { return 0; }
inline int CSound::ResumeNotification(float, unsigned int) { return 0; }
inline unsigned int CSound::SetParameter(::NRadEngine::CSoundSymbol, float, float) { return 0; }
inline int CSound::StopNotification(float, unsigned int) { return 0; }
}

namespace NRadEngine {
inline void CSound::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SSoundInit::SSoundInit() : name(0), killonfinish(1), emitter(nullptr) {}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned int NRadEngine::CSound::HasBeenPlayed() const { return flags.True(1); }
inline unsigned int NRadEngine::CSound::KillOnFinish() const { return flags.True(2); }
inline ::NRadEngine::CSoundSymbol NRadEngine::CSound::Name() const { return name; }
inline unsigned int NRadEngine::CSound::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CSound::Category_() && a1 == ::NRadEngine::CSound::Identity_()) return 1; return ::NRadEngine::CPresenceTagged::StaticIsA(a0, a1); }
