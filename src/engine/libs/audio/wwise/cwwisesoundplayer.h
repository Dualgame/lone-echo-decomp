#pragma once

#include "engine/libs/audio/csoundemitter.h"
#include "engine/libs/audio/csoundlistener.h"
#include "engine/libs/audio/csoundplayer.h"
#include "engine/libs/audio/csoundstructure.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/presence/cfactoryinstaller.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CWWiseSoundBankInstance; }
namespace NRadEngine { class CWwiseSound; }
namespace NRadEngine { class CSound; }
namespace NRadEngine { class CWwiseSoundEmitter; }
namespace NRadEngine { class CSoundEmitter; }
namespace NRadEngine { class CWwiseSoundPlayer; }
namespace NRadEngine { class CSoundPlayer; }
namespace NRadEngine { class CWwiseSoundListener; }
namespace NRadEngine { class CSoundListener; }
namespace NRadEngine { class CWwiseAudioInputCallbackRegistry; }
namespace NRadEngine { class CAudioInputCallbackRegistry; }
namespace NRadEngine { class CWWiseSoundBankResource; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { struct SSoundHandle; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { struct TParamRequestHandle; }
namespace NRadEngine {
class CWwiseSoundPlayer : public ::NRadEngine::CSoundPlayer {
protected:
    static ::NRadEngine::CFactoryOverrideInstaller<::NRadEngine::CWwiseSound,::NRadEngine::CSound,::NRadEngine::CFactory> * wwisesound3dfactory;
    static ::NRadEngine::CFactoryOverrideInstaller<::NRadEngine::CWwiseSoundEmitter,::NRadEngine::CSoundEmitter,::NRadEngine::CFactory> * wwisesoundemitterfactory;
    static ::NRadEngine::CFactoryOverrideInstaller<::NRadEngine::CWwiseSoundPlayer,::NRadEngine::CSoundPlayer,::NRadEngine::CFactory> * wwisesoundplayerfactory;
    static ::NRadEngine::CFactoryOverrideInstaller<::NRadEngine::CWwiseSoundListener,::NRadEngine::CSoundListener,::NRadEngine::CFactory> * wwisesoundlistenerfactory;
    static ::NRadEngine::CFactoryOverrideInstaller<::NRadEngine::CWwiseAudioInputCallbackRegistry,::NRadEngine::CAudioInputCallbackRegistry,::NRadEngine::CFactory> * wwiseaudioinputcbregfactory;
    static ::NRadEngine::CFactoryInstaller<::NRadEngine::CWWiseSoundBankResource,::NRadEngine::CFactory> * wwisebankresourcefactory;
public:
    ::NRadEngine::CCachedTarget<::NRadEngine::CSoundEmitter> emitter2d;
    ::NRadEngine::CCachedTarget<::NRadEngine::CSoundListener> listener2d;
    ::NRadEngine::CMapXT<::NRadEngine::CSymbol64,::NRadEngine::CWWiseSoundBankInstance> banks;
    unsigned int initbankloaded;
    float volume;
    float musicvolume;
    float sfxvolume;
    float voicevolume;
    float volumefade;
protected:
    static int NewBankCb(const ::NRadEngine::CTable<::NRadEngine::CSymbol64> &, ::NRadEngine::CSymbol64, void *);
    static int DeleteBankCb(const ::NRadEngine::CTable<::NRadEngine::CSymbol64> &, ::NRadEngine::CSymbol64, void *);
    int NewBank(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    int DeleteBank(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual void OnPanningModeChanged(::NRadEngine::CSoundPlayer::EPanningMode);
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 type) {
        if (category == ::NRadEngine::CWwiseSoundPlayer::Category_() && type == ::NRadEngine::CWwiseSoundPlayer::Identity_())
            return 1;
        return ::NRadEngine::CSoundPlayer::StaticIsA(category, type);
    }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit &DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    static void InstallFactories();
    static void UninstallFactories();
    CWwiseSoundPlayer(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CWwiseSoundPlayer();
    virtual void RestoreDefaultValues();
    virtual int Initialize(::NRadEngine::CFlagsT<unsigned int,1>);
    virtual int Shutdown();
    virtual int Update(float);
    virtual int ThreadUpdate();
    virtual void SetLanguage(unsigned int);
    virtual ::NRadEngine::SSoundHandle * Play2DSound(::NRadEngine::CSoundSymbol, float, unsigned int, unsigned int, unsigned int);
    virtual unsigned __int64 Count2DSounds() const {
        if (!emitter2d.Valid())
            return 0;
        return emitter2d->SoundCount();
    }
    virtual unsigned int SetState(::NRadEngine::CSoundSymbol, ::NRadEngine::CSoundSymbol);
    virtual ::NRadEngine::CSoundSymbol GetState(::NRadEngine::CSoundSymbol) const;
    virtual unsigned int SetParameter(::NRadEngine::CSoundSymbol, float, float);
    virtual unsigned int ResetParameter(::NRadEngine::CSoundSymbol, float);
    virtual unsigned int SendSoundEvent(::NRadEngine::CSoundSymbol, unsigned int);
    virtual unsigned int SetSwitch2D(::NRadEngine::CSoundSymbol, ::NRadEngine::CSoundSymbol);
    virtual ::NRadEngine::CSoundSymbol GetSwitch2D(::NRadEngine::CSoundSymbol) const;
    virtual unsigned int ResetSwitch2D(::NRadEngine::CSoundSymbol);
    virtual unsigned int SetParameter2D(::NRadEngine::CSoundSymbol, float, float);
    virtual unsigned int ResetParameter2D(::NRadEngine::CSoundSymbol, float);
    virtual unsigned int Trigger2D(::NRadEngine::CSoundSymbol);
    virtual unsigned int SendSoundEvent2D(::NRadEngine::CSoundSymbol, unsigned int);
    virtual void Pause(::NRadEngine::CSoundSymbol);
    virtual void Resume(::NRadEngine::CSoundSymbol);
    virtual void StopAll(::NRadEngine::CSoundSymbol, float);
    virtual void SetVolume(float);
    virtual float Volume() const;
    virtual void SetMusicVolume(float);
    virtual float MusicVolume() const;
    virtual void SetSFXVolume(float);
    virtual float SFXVolume() const;
    virtual void SetVoiceVolume(float);
    virtual float VoiceVolume() const;
    virtual void SetGlobalRampInVolume(float);
    virtual float GlobalRampInVolume() const;
    int LoadBank(::NRadEngine::CSymbol64);
    int UnloadBank(::NRadEngine::CSymbol64);
    virtual unsigned int IsParameterValid(::NRadEngine::TParamRequestHandle) const;
    virtual ::NRadEngine::TParamRequestHandle RegisterParameterRequest(::NRadEngine::CSoundSymbol, unsigned int);
    virtual void UnregisterParameterRequest(::NRadEngine::TParamRequestHandle);
    virtual unsigned int RetrieveParameter(::NRadEngine::TParamRequestHandle, float &) const;
};
}
static_assert(sizeof(::NRadEngine::CWwiseSoundPlayer) == 1176, "sizeof NRadEngine::CWwiseSoundPlayer");
static_assert(offsetof(::NRadEngine::CWwiseSoundPlayer, emitter2d) == 1056, "offsetof NRadEngine::CWwiseSoundPlayer::emitter2d");
static_assert(offsetof(::NRadEngine::CWwiseSoundPlayer, listener2d) == 1072, "offsetof NRadEngine::CWwiseSoundPlayer::listener2d");
static_assert(offsetof(::NRadEngine::CWwiseSoundPlayer, banks) == 1088, "offsetof NRadEngine::CWwiseSoundPlayer::banks");
static_assert(offsetof(::NRadEngine::CWwiseSoundPlayer, initbankloaded) == 1152, "offsetof NRadEngine::CWwiseSoundPlayer::initbankloaded");
static_assert(offsetof(::NRadEngine::CWwiseSoundPlayer, volume) == 1156, "offsetof NRadEngine::CWwiseSoundPlayer::volume");
static_assert(offsetof(::NRadEngine::CWwiseSoundPlayer, musicvolume) == 1160, "offsetof NRadEngine::CWwiseSoundPlayer::musicvolume");
static_assert(offsetof(::NRadEngine::CWwiseSoundPlayer, sfxvolume) == 1164, "offsetof NRadEngine::CWwiseSoundPlayer::sfxvolume");
static_assert(offsetof(::NRadEngine::CWwiseSoundPlayer, voicevolume) == 1168, "offsetof NRadEngine::CWwiseSoundPlayer::voicevolume");
static_assert(offsetof(::NRadEngine::CWwiseSoundPlayer, volumefade) == 1172, "offsetof NRadEngine::CWwiseSoundPlayer::volumefade");

namespace NRadEngine {
inline unsigned int CWwiseSoundPlayer::IsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 identity) const { return StaticIsA(category, identity); }
}

namespace NRadEngine {
inline void CWwiseSoundPlayer::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CWwiseSoundPlayer::Category_() { return ::NRadEngine::CSoundPlayer::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CWwiseSoundPlayer::Identity_() { return RAD_SYM("CWwiseSoundPlayer"); }
