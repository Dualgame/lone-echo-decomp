#pragma once

#include "engine/libs/audio/csound.h"
#include "engine/libs/audio/csoundstructure.h"
#include "engine/libs/audio/wwise/cwwisesoundemitter.h"
#include "engine/libs/containers/cflags.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { struct SSoundInit; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine {
class CWwiseSound : public ::NRadEngine::CSound {
public:
    unsigned int playid;
    unsigned int emitterid;
    ::NRadEngine::CFlagsT<unsigned int,1> eventflags;
    float durationinms;
    ::NRadEngine::CCachedTarget<::NRadEngine::CWwiseSoundEmitter> emitter;
protected:
    static void SoundEventCB(int, void *);
    virtual int PlayNotification(float, unsigned int, unsigned int);
    virtual int RestartNotification(float);
    virtual int StopNotification(float, unsigned int);
    virtual int PauseNotification(float, unsigned int);
    virtual int ResumeNotification(float, unsigned int);
    void CancelSoundEventCallback();
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 type) {
        if (category == ::NRadEngine::CWwiseSound::Category_() && type == ::NRadEngine::CWwiseSound::Identity_())
            return 1;
        return ::NRadEngine::CSound::StaticIsA(category, type);
    }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit &DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CWwiseSound(const ::NRadEngine::CPresenceTaggedInit &);
    virtual int Initialize(const ::NRadEngine::SSoundInit &);
    virtual unsigned int QueryPlayTime(float &, float &);
    virtual unsigned int QueryPlayTimeInMs(__int64 &, __int64 &);
    virtual unsigned int QueryDuration(float &);
    virtual unsigned int QueryDurationInMs(float &);
    virtual unsigned int SetParameter(::NRadEngine::CSoundSymbol, float, float);
    virtual unsigned int ResetParameter(::NRadEngine::CSoundSymbol, float);
    virtual unsigned int GetPlayID();
};
}
static_assert(sizeof(::NRadEngine::CWwiseSound) == 168, "sizeof NRadEngine::CWwiseSound");
static_assert(offsetof(::NRadEngine::CWwiseSound, playid) == 136, "offsetof NRadEngine::CWwiseSound::playid");
static_assert(offsetof(::NRadEngine::CWwiseSound, emitterid) == 140, "offsetof NRadEngine::CWwiseSound::emitterid");
static_assert(offsetof(::NRadEngine::CWwiseSound, eventflags) == 144, "offsetof NRadEngine::CWwiseSound::eventflags");
static_assert(offsetof(::NRadEngine::CWwiseSound, durationinms) == 148, "offsetof NRadEngine::CWwiseSound::durationinms");
static_assert(offsetof(::NRadEngine::CWwiseSound, emitter) == 152, "offsetof NRadEngine::CWwiseSound::emitter");

#include "engine/libs/essentials/csymbol64.h"
inline void NRadEngine::CWwiseSound::StaticParentInfo(::NRadEngine::CSymbol64 &category, ::NRadEngine::CSymbol64 &identity, unsigned __int64 depth) {
    if (!depth) {
        category = ::NRadEngine::CSound::Category_();
        identity = ::NRadEngine::CSound::Identity_();
    } else
        ::NRadEngine::CSound::StaticParentInfo(category, identity, depth - 1);
}

namespace NRadEngine {
inline unsigned int CWwiseSound::IsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 identity) const { return StaticIsA(category, identity); }
}

namespace NRadEngine {
inline void CWwiseSound::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CWwiseSound::Category_() { return ::NRadEngine::CSound::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CWwiseSound::Identity_() { return RAD_SYM("CWwiseSound"); }
