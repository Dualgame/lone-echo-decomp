#pragma once

#include "engine/libs/audio/csoundstructure.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/csimplequeue.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/presence/cfactoryinstaller.h"
#include "engine/libs/presence/cpresencetagged.h"
#include "engine/libs/simulation/cbvhtree.h"
#include <stddef.h>
namespace NRadEngine { class CSound; }
namespace NRadEngine { struct SSoundHandle; }
namespace NRadEngine { class CSoundEmitter; }
namespace NRadEngine { struct SEmitterHandle; }
namespace NRadEngine { class CSoundListener; }
namespace NRadEngine { struct SListenerHandle; }
namespace NRadEngine { class CSoundListenerLocator; }
namespace NRadEngine { struct SListenerLocatorHandle; }
namespace NRadEngine { struct SSoundRaycast; }
namespace NRadEngine { class CAudioShape; }
namespace NRadEngine { class CSoundVolume; }
namespace NRadEngine { class CSoundPortal; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SLevelSoundData; }
namespace NRadEngine { class CSoundPlayer; }
namespace NRadEngine { class CAudioInputCallbackRegistry; }
namespace NRadEngine { class CAudioShapeFactories; }
namespace NRadEngine { struct SSoundRaycastHandle; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { struct SAudioShapeSetupInfo; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class CsoundsymbolArray; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CNode3D; }
namespace NRadEngine { class CLevel; }
namespace NRadEngine { class CSoundStructure; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CRay; }
namespace NRadEngine { struct SBVHHit; }
namespace NRadEngine { struct TParamRequestHandle; }
namespace NRadEngine {
struct SSoundHandle {
public:
    ::NRadEngine::CSound * sound;
    unsigned int alive;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::SSoundHandle * prev;
    ::NRadEngine::SSoundHandle * next;
    SSoundHandle();
    unsigned int Valid();
};
}
static_assert(sizeof(::NRadEngine::SSoundHandle) == 32, "sizeof NRadEngine::SSoundHandle");
static_assert(offsetof(::NRadEngine::SSoundHandle, sound) == 0, "offsetof NRadEngine::SSoundHandle::sound");
static_assert(offsetof(::NRadEngine::SSoundHandle, alive) == 8, "offsetof NRadEngine::SSoundHandle::alive");
static_assert(offsetof(::NRadEngine::SSoundHandle, pad) == 12, "offsetof NRadEngine::SSoundHandle::pad");
static_assert(offsetof(::NRadEngine::SSoundHandle, prev) == 16, "offsetof NRadEngine::SSoundHandle::prev");
static_assert(offsetof(::NRadEngine::SSoundHandle, next) == 24, "offsetof NRadEngine::SSoundHandle::next");
namespace NRadEngine {
struct SEmitterHandle {
public:
    ::NRadEngine::CSoundEmitter * emitter;
    unsigned int alive;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::SEmitterHandle * prev;
    ::NRadEngine::SEmitterHandle * next;
    SEmitterHandle();
    unsigned int Valid();
};
}
static_assert(sizeof(::NRadEngine::SEmitterHandle) == 32, "sizeof NRadEngine::SEmitterHandle");
static_assert(offsetof(::NRadEngine::SEmitterHandle, emitter) == 0, "offsetof NRadEngine::SEmitterHandle::emitter");
static_assert(offsetof(::NRadEngine::SEmitterHandle, alive) == 8, "offsetof NRadEngine::SEmitterHandle::alive");
static_assert(offsetof(::NRadEngine::SEmitterHandle, pad) == 12, "offsetof NRadEngine::SEmitterHandle::pad");
static_assert(offsetof(::NRadEngine::SEmitterHandle, prev) == 16, "offsetof NRadEngine::SEmitterHandle::prev");
static_assert(offsetof(::NRadEngine::SEmitterHandle, next) == 24, "offsetof NRadEngine::SEmitterHandle::next");
namespace NRadEngine {
struct SListenerHandle {
public:
    ::NRadEngine::CSoundListener * listener;
    unsigned int alive;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::SListenerHandle * prev;
    ::NRadEngine::SListenerHandle * next;
    SListenerHandle();
    unsigned int Valid();
};
}
static_assert(sizeof(::NRadEngine::SListenerHandle) == 32, "sizeof NRadEngine::SListenerHandle");
static_assert(offsetof(::NRadEngine::SListenerHandle, listener) == 0, "offsetof NRadEngine::SListenerHandle::listener");
static_assert(offsetof(::NRadEngine::SListenerHandle, alive) == 8, "offsetof NRadEngine::SListenerHandle::alive");
static_assert(offsetof(::NRadEngine::SListenerHandle, pad) == 12, "offsetof NRadEngine::SListenerHandle::pad");
static_assert(offsetof(::NRadEngine::SListenerHandle, prev) == 16, "offsetof NRadEngine::SListenerHandle::prev");
static_assert(offsetof(::NRadEngine::SListenerHandle, next) == 24, "offsetof NRadEngine::SListenerHandle::next");
namespace NRadEngine {
struct SListenerLocatorHandle {
public:
    ::NRadEngine::CSoundListenerLocator * listenerlocator;
    unsigned int alive;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::SListenerLocatorHandle * prev;
    ::NRadEngine::SListenerLocatorHandle * next;
    SListenerLocatorHandle();
    unsigned int Valid();
};
}
static_assert(sizeof(::NRadEngine::SListenerLocatorHandle) == 32, "sizeof NRadEngine::SListenerLocatorHandle");
static_assert(offsetof(::NRadEngine::SListenerLocatorHandle, listenerlocator) == 0, "offsetof NRadEngine::SListenerLocatorHandle::listenerlocator");
static_assert(offsetof(::NRadEngine::SListenerLocatorHandle, alive) == 8, "offsetof NRadEngine::SListenerLocatorHandle::alive");
static_assert(offsetof(::NRadEngine::SListenerLocatorHandle, pad) == 12, "offsetof NRadEngine::SListenerLocatorHandle::pad");
static_assert(offsetof(::NRadEngine::SListenerLocatorHandle, prev) == 16, "offsetof NRadEngine::SListenerLocatorHandle::prev");
static_assert(offsetof(::NRadEngine::SListenerLocatorHandle, next) == 24, "offsetof NRadEngine::SListenerLocatorHandle::next");
namespace NRadEngine {
struct SSoundRaycastHandle {
public:
    ::NRadEngine::SSoundRaycast * raycast;
    unsigned int ready;
    unsigned int processed;
    unsigned int valid;
    ::NRadEngine::SPad<4> pad;
    SSoundRaycastHandle();
};
}
static_assert(sizeof(::NRadEngine::SSoundRaycastHandle) == 24, "sizeof NRadEngine::SSoundRaycastHandle");
static_assert(offsetof(::NRadEngine::SSoundRaycastHandle, raycast) == 0, "offsetof NRadEngine::SSoundRaycastHandle::raycast");
static_assert(offsetof(::NRadEngine::SSoundRaycastHandle, ready) == 8, "offsetof NRadEngine::SSoundRaycastHandle::ready");
static_assert(offsetof(::NRadEngine::SSoundRaycastHandle, processed) == 12, "offsetof NRadEngine::SSoundRaycastHandle::processed");
static_assert(offsetof(::NRadEngine::SSoundRaycastHandle, valid) == 16, "offsetof NRadEngine::SSoundRaycastHandle::valid");
static_assert(offsetof(::NRadEngine::SSoundRaycastHandle, pad) == 20, "offsetof NRadEngine::SSoundRaycastHandle::pad");
namespace NRadEngine {
struct SSoundRaycast {
public:
    ::NRadEngine::CRay rays[6];
    unsigned __int64 numrays;
    float maxdist;
    unsigned int priority;
    ::NRadEngine::SEmitterHandle * emitterhandle;
    ::NRadEngine::CSoundSymbol soundname;
    unsigned int raycasttype;
    unsigned int materialtype;
    ::NRadEngine::SPad<4> pad0;
    void (* callback)(void *, ::NRadEngine::SSoundRaycast);
    void *context;
    ::NRadEngine::SBVHHit hitdata;
    ::NRadEngine::SPad<4> pad1;
    ::NRadEngine::CCachedTarget<::NRadEngine::CLevel> hitlevel;
    unsigned __int64 rayindex;
    ::NRadEngine::SSoundRaycastHandle handle;
    SSoundRaycast();
};
}
static_assert(sizeof(::NRadEngine::SSoundRaycast) == 320, "sizeof NRadEngine::SSoundRaycast");
static_assert(offsetof(::NRadEngine::SSoundRaycast, rays) == 0, "offsetof NRadEngine::SSoundRaycast::rays");
static_assert(offsetof(::NRadEngine::SSoundRaycast, numrays) == 144, "offsetof NRadEngine::SSoundRaycast::numrays");
static_assert(offsetof(::NRadEngine::SSoundRaycast, maxdist) == 152, "offsetof NRadEngine::SSoundRaycast::maxdist");
static_assert(offsetof(::NRadEngine::SSoundRaycast, priority) == 156, "offsetof NRadEngine::SSoundRaycast::priority");
static_assert(offsetof(::NRadEngine::SSoundRaycast, emitterhandle) == 160, "offsetof NRadEngine::SSoundRaycast::emitterhandle");
static_assert(offsetof(::NRadEngine::SSoundRaycast, soundname) == 168, "offsetof NRadEngine::SSoundRaycast::soundname");
static_assert(offsetof(::NRadEngine::SSoundRaycast, raycasttype) == 172, "offsetof NRadEngine::SSoundRaycast::raycasttype");
static_assert(offsetof(::NRadEngine::SSoundRaycast, materialtype) == 176, "offsetof NRadEngine::SSoundRaycast::materialtype");
static_assert(offsetof(::NRadEngine::SSoundRaycast, pad0) == 180, "offsetof NRadEngine::SSoundRaycast::pad0");
static_assert(offsetof(::NRadEngine::SSoundRaycast, callback) == 184, "offsetof NRadEngine::SSoundRaycast::callback");
static_assert(offsetof(::NRadEngine::SSoundRaycast, context) == 192, "offsetof NRadEngine::SSoundRaycast::context");
static_assert(offsetof(::NRadEngine::SSoundRaycast, hitdata) == 200, "offsetof NRadEngine::SSoundRaycast::hitdata");
static_assert(offsetof(::NRadEngine::SSoundRaycast, pad1) == 268, "offsetof NRadEngine::SSoundRaycast::pad1");
static_assert(offsetof(::NRadEngine::SSoundRaycast, hitlevel) == 272, "offsetof NRadEngine::SSoundRaycast::hitlevel");
static_assert(offsetof(::NRadEngine::SSoundRaycast, rayindex) == 288, "offsetof NRadEngine::SSoundRaycast::rayindex");
static_assert(offsetof(::NRadEngine::SSoundRaycast, handle) == 296, "offsetof NRadEngine::SSoundRaycast::handle");
namespace NRadEngine {
struct SLevelSoundData {
public:
    ::NRadEngine::CCachedTarget<::NRadEngine::CLevel> level;
    ::NRadEngine::CTable<::NRadEngine::SEmitterHandle *> staticsounds;
};
}
static_assert(sizeof(::NRadEngine::SLevelSoundData) == 72, "sizeof NRadEngine::SLevelSoundData");
static_assert(offsetof(::NRadEngine::SLevelSoundData, level) == 0, "offsetof NRadEngine::SLevelSoundData::level");
static_assert(offsetof(::NRadEngine::SLevelSoundData, staticsounds) == 16, "offsetof NRadEngine::SLevelSoundData::staticsounds");
namespace NRadEngine {
class CSoundPlayer : public ::NRadEngine::CPresenceTagged {
public:
protected:
    static const unsigned __int64 maxsounds = 256;
public:
    ::NRadEngine::CTableXT<::NRadEngine::SSoundHandle> soundpool;
    ::NRadEngine::SSoundHandle * deadsounds;
    ::NRadEngine::SSoundHandle * livesounds;
    ::NRadEngine::SSoundHandle * lowestprioritysound;
protected:
    static const unsigned __int64 maxemitters = 1024;
public:
    ::NRadEngine::CTableXT<::NRadEngine::SEmitterHandle> emitterpool;
    ::NRadEngine::SEmitterHandle * deademitters;
    ::NRadEngine::SEmitterHandle * liveemitters;
    ::NRadEngine::SEmitterHandle * lowestpriorityemitter;
protected:
    static const unsigned __int64 maxlisteners = 8;
public:
    ::NRadEngine::CTableXT<::NRadEngine::SListenerHandle> listenerpool;
    ::NRadEngine::SListenerHandle * deadlisteners;
    ::NRadEngine::SListenerHandle * livelisteners;
    ::NRadEngine::SListenerHandle * lowestprioritylistener;
protected:
    static const unsigned __int64 maxlistenerlocators = 8;
public:
    ::NRadEngine::CTableXT<::NRadEngine::SListenerLocatorHandle> listenerlocatorpool;
    ::NRadEngine::SListenerLocatorHandle * deadlistenerlocators;
    ::NRadEngine::SListenerLocatorHandle * livelistenerlocators;
    ::NRadEngine::SListenerLocatorHandle * lowestprioritylistenerlocator;
protected:
    static const unsigned __int64 kMaxSoundRaysPerFrame;
public:
    ::NRadEngine::CSimpleQueue<::NRadEngine::SSoundRaycast> lowpriorityraycastqueue;
    ::NRadEngine::CSimpleQueue<::NRadEngine::SSoundRaycast> highpriorityraycastqueue;
    ::NRadEngine::SSoundHandle * CreateSound();
    void DestroySound(::NRadEngine::SSoundHandle *);
    void DestroySound(::NRadEngine::CSound *);
    void DestroyAllSounds();
    ::NRadEngine::SEmitterHandle * CreateEmitter();
    void DestroyEmitter(::NRadEngine::SEmitterHandle *);
    void DestroyEmitter(::NRadEngine::CSoundEmitter *);
    void DestroyAllEmitters();
    ::NRadEngine::SListenerHandle * CreateListener();
    void DestroyListener(::NRadEngine::SListenerHandle *);
    void DestroyListener(::NRadEngine::CSoundListener *);
    void DestroyAllListeners();
    ::NRadEngine::SListenerLocatorHandle * CreateListenerLocator();
    void DestroyListenerLocator(::NRadEngine::SListenerLocatorHandle *);
    void DestroyListenerLocator(::NRadEngine::CSoundListenerLocator *);
    void DestroyAllListenerLocators();
    ::NRadEngine::SSoundRaycastHandle * BatchRaycast(::NRadEngine::SSoundRaycast &);
    void ProcessRaycasts();
    unsigned __int64 ProcessRaycasts(::NRadEngine::CSimpleQueue<::NRadEngine::SSoundRaycast> &, unsigned __int64);
    enum EPanningMode : int { eHeadphones = 0, eSpeakers = 1, ePanningModeCount = 2 };
protected:
    static const unsigned __int64 kMaxAmbientSounds;
    static ::NRadEngine::CFactoryInstaller<::NRadEngine::CSound,::NRadEngine::CFactory> * sound3dfactory;
    static ::NRadEngine::CFactoryInstaller<::NRadEngine::CSoundEmitter,::NRadEngine::CFactory> * soundemitterfactory;
    static ::NRadEngine::CFactoryInstaller<::NRadEngine::CSoundListener,::NRadEngine::CFactory> * soundlistenerfactory;
    static ::NRadEngine::CFactoryInstaller<::NRadEngine::CSoundListenerLocator,::NRadEngine::CFactory> * soundlistenerlocatorfactory;
    static ::NRadEngine::CFactoryInstaller<::NRadEngine::CSoundVolume,::NRadEngine::CFactory> * soundvolumefactory;
    static ::NRadEngine::CFactoryInstaller<::NRadEngine::CSoundPortal,::NRadEngine::CFactory> * soundportalfactory;
    static ::NRadEngine::CFactoryInstaller<::NRadEngine::CSoundPlayer,::NRadEngine::CFactory> * soundplayerfactory;
    static ::NRadEngine::CFactoryInstaller<::NRadEngine::CAudioInputCallbackRegistry,::NRadEngine::CFactory> * audioinputcbregfactory;
    static ::NRadEngine::CAudioShapeFactories * audioshapefactories;
public:
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::CTable<::NRadEngine::CSoundListener *> listeners;
    ::NRadEngine::CTable<::NRadEngine::CSoundListenerLocator *> locators;
    ::NRadEngine::CTable<::NRadEngine::CAudioShape *> audioshapes;
    ::NRadEngine::CTable<::NRadEngine::CSoundEmitter *> emitters;
    ::NRadEngine::CTable<::NRadEngine::SEmitterHandle *> ambientemitters;
    ::NRadEngine::CTable<::NRadEngine::CSoundVolume *> soundvolumes;
    ::NRadEngine::CTable<::NRadEngine::CSoundPortal *> soundportals;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::SSoundHandle *> keys;
    unsigned __int64 levelreadyframes;
    struct SRandomSwitchValue {
    public:
        ::NRadEngine::CSoundSymbol switchvalue;
        ::NRadEngine::SPad<4> pad;
        unsigned __int64 currentcount;
        SRandomSwitchValue();
    };
    struct SRandomSwitch {
    public:
        ::NRadEngine::CSoundSymbol switchgroup;
        ::NRadEngine::SPad<4> pad;
        unsigned __int64 currentcount;
        ::NRadEngine::CTable<::NRadEngine::CSoundPlayer::SRandomSwitchValue> switchvalues;
        SRandomSwitch();
        static __int64 Compare(const ::NRadEngine::CSoundPlayer::SRandomSwitch &, const ::NRadEngine::CSoundSymbol &);
    };
    ::NRadEngine::CTableXT<::NRadEngine::CSoundPlayer::SRandomSwitch> randomswitches;
    ::NRadEngine::CTableXT<::NRadEngine::SLevelSoundData> levels;
    ::NRadEngine::CSoundPlayer::EPanningMode panningmode;
    unsigned int framestointerpolate;
protected:
    ::NRadEngine::SSoundHandle * FindKeyedSound(::NRadEngine::CSymbol64);
    virtual void OnPanningModeChanged(::NRadEngine::CSoundPlayer::EPanningMode);
    void DeleteListener(::NRadEngine::CSoundListener *);
    void DeleteListenerLocator(::NRadEngine::CSoundListenerLocator *);
    void DeleteEmitter(::NRadEngine::CSoundEmitter *);
    void CleanUpAndReset();
    void DisableVolumesPortals();
    void PrepareSoundStructures();
    unsigned int ProcessAmbientDelay();
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit() {
        static CPresenceTaggedInit init(Category_(), Identity_());
        return init;
    }
    static void InstallFactories();
    static void UninstallFactories();
    CSoundPlayer(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CSoundPlayer();
    virtual int Initialize(::NRadEngine::CFlagsT<unsigned int,1>);
    virtual int Finalize();
    virtual int Shutdown();
    virtual void SetLanguage(unsigned int);
    virtual int Update(float);
    virtual int ThreadUpdate();
    void RemoveListener(::NRadEngine::CSoundListener *);
    unsigned __int64 ListenerCount() const;
    const ::NRadEngine::CTable<::NRadEngine::CSoundListener *> & GetListeners() const;
    void RemoveListenerLocator(::NRadEngine::CSoundListenerLocator *);
    const ::NRadEngine::CTable<::NRadEngine::CSoundListenerLocator *> & GetListenerLocators() const;
    void RemoveEmitter(::NRadEngine::CSoundEmitter *);
    unsigned __int64 EmitterCount() const;
    const ::NRadEngine::CTable<::NRadEngine::CSoundEmitter *> & GetEmitters() const;
    ::NRadEngine::CAudioShape * CreateAudioShape(::NRadEngine::CSymbol64, ::NRadEngine::SAudioShapeSetupInfo &);
    void DestroyAudioShape(::NRadEngine::CAudioShape *);
    unsigned __int64 AudioShapeCount() const;
    void AddRandomSwitch(::NRadEngine::CSoundSymbol, const ::NRadEngine::CsoundsymbolArray &);
    void RemoveRandomSwitch(::NRadEngine::CSoundSymbol);
    ::NRadEngine::CSoundSymbol GetRandomSwitchValue(::NRadEngine::CSoundSymbol);
    virtual void StopAll(::NRadEngine::CSoundSymbol, float);
    virtual void Pause(::NRadEngine::CSoundSymbol);
    virtual void Resume(::NRadEngine::CSoundSymbol);
    unsigned int Paused() const;
    void SetFramesToInterpolate(unsigned int);
    unsigned int FramesToInterpolate() const;
    virtual ::NRadEngine::SSoundHandle * Play2DSound(::NRadEngine::CSoundSymbol, float, unsigned int, unsigned int, unsigned int);
    virtual unsigned __int64 Count2DSounds() const;
    ::NRadEngine::SSoundHandle * PlayKeyed2DSound(::NRadEngine::CSoundSymbol, ::NRadEngine::CSymbol64, unsigned int &, float, unsigned int, unsigned int, unsigned int);
    void PauseSound(::NRadEngine::CSymbol64, float, unsigned int);
    void ResumeSound(::NRadEngine::CSymbol64, float, unsigned int);
    void StopSound(::NRadEngine::CSymbol64, float, unsigned int);
    virtual ::NRadEngine::SSoundHandle * Play3DSound(::NRadEngine::CSoundSymbol, const ::NRadEngine::CTransfQ &, ::NRadEngine::CNode3D *, ::NRadEngine::CSoundEmitter * *, unsigned int);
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
    virtual unsigned int GetParameter2D(::NRadEngine::CSoundSymbol, float &) const;
    virtual unsigned int Trigger2D(::NRadEngine::CSoundSymbol);
    virtual unsigned int SendSoundEvent2D(::NRadEngine::CSoundSymbol, unsigned int);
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
    ::NRadEngine::CSoundPlayer::EPanningMode PanningMode() const;
    void SetPanningMode(::NRadEngine::CSoundPlayer::EPanningMode);
    void AddLevel(::NRadEngine::CLevel *);
    void RemoveLevel(::NRadEngine::CLevel *);
    void RemoveAllLevels();
    void InitForReset();
    void ShutdownForReset();
    virtual void RestoreDefaultValues();
    void PlayStaticSounds(::NRadEngine::SLevelSoundData &);
    void StopStaticSounds(::NRadEngine::SLevelSoundData &);
    static void CreateSoundStructures(::NRadEngine::CLevel *);
    void SetupSoundStructures(::NRadEngine::CLevel *);
    void CleanupSoundStructures(::NRadEngine::CLevel *);
    static void DestroySoundStructures(::NRadEngine::CLevel *);
    void ResetSoundObjects();
    void RestoreSoundObjects(unsigned int);
    void ResetSoundStructures();
    ::NRadEngine::CSoundStructure * FindSoundStructure(const ::NRadEngine::C3Vector &) const;
    void CheckSoundStructuresCollision();
    void UpdateSoundStructures();
    unsigned int GetAmbientEmitter(::NRadEngine::CSoundSymbol, ::NRadEngine::CSoundEmitter * &);
    void SetOverrideSwitchesOnEmitters(::NRadEngine::CSoundVolume *);
    void SetPortalProgressionOnEmitters(float);
    unsigned int StaticRaycast(const ::NRadEngine::CRay &, ::NRadEngine::SBVHHit &, ::NRadEngine::CCachedTarget<::NRadEngine::CLevel> &, float);
    virtual unsigned int IsParameterValid(::NRadEngine::TParamRequestHandle) const;
    virtual ::NRadEngine::TParamRequestHandle RegisterParameterRequest(::NRadEngine::CSoundSymbol, unsigned int);
    virtual void UnregisterParameterRequest(::NRadEngine::TParamRequestHandle);
    virtual unsigned int RetrieveParameter(::NRadEngine::TParamRequestHandle, float &) const;
    void PrintSoundStructureInfo();
    unsigned int PrintListenerPosition() const { return 0; }
    unsigned int PrintListenerOrientation() const { return 0; }
};
}
static_assert(sizeof(::NRadEngine::CSoundPlayer) == 1056, "sizeof NRadEngine::CSoundPlayer");
static_assert(offsetof(::NRadEngine::CSoundPlayer, soundpool) == 64, "offsetof NRadEngine::CSoundPlayer::soundpool");
static_assert(offsetof(::NRadEngine::CSoundPlayer, deadsounds) == 120, "offsetof NRadEngine::CSoundPlayer::deadsounds");
static_assert(offsetof(::NRadEngine::CSoundPlayer, livesounds) == 128, "offsetof NRadEngine::CSoundPlayer::livesounds");
static_assert(offsetof(::NRadEngine::CSoundPlayer, lowestprioritysound) == 136, "offsetof NRadEngine::CSoundPlayer::lowestprioritysound");
static_assert(offsetof(::NRadEngine::CSoundPlayer, emitterpool) == 144, "offsetof NRadEngine::CSoundPlayer::emitterpool");
static_assert(offsetof(::NRadEngine::CSoundPlayer, deademitters) == 200, "offsetof NRadEngine::CSoundPlayer::deademitters");
static_assert(offsetof(::NRadEngine::CSoundPlayer, liveemitters) == 208, "offsetof NRadEngine::CSoundPlayer::liveemitters");
static_assert(offsetof(::NRadEngine::CSoundPlayer, lowestpriorityemitter) == 216, "offsetof NRadEngine::CSoundPlayer::lowestpriorityemitter");
static_assert(offsetof(::NRadEngine::CSoundPlayer, listenerpool) == 224, "offsetof NRadEngine::CSoundPlayer::listenerpool");
static_assert(offsetof(::NRadEngine::CSoundPlayer, deadlisteners) == 280, "offsetof NRadEngine::CSoundPlayer::deadlisteners");
static_assert(offsetof(::NRadEngine::CSoundPlayer, livelisteners) == 288, "offsetof NRadEngine::CSoundPlayer::livelisteners");
static_assert(offsetof(::NRadEngine::CSoundPlayer, lowestprioritylistener) == 296, "offsetof NRadEngine::CSoundPlayer::lowestprioritylistener");
static_assert(offsetof(::NRadEngine::CSoundPlayer, listenerlocatorpool) == 304, "offsetof NRadEngine::CSoundPlayer::listenerlocatorpool");
static_assert(offsetof(::NRadEngine::CSoundPlayer, deadlistenerlocators) == 360, "offsetof NRadEngine::CSoundPlayer::deadlistenerlocators");
static_assert(offsetof(::NRadEngine::CSoundPlayer, livelistenerlocators) == 368, "offsetof NRadEngine::CSoundPlayer::livelistenerlocators");
static_assert(offsetof(::NRadEngine::CSoundPlayer, lowestprioritylistenerlocator) == 376, "offsetof NRadEngine::CSoundPlayer::lowestprioritylistenerlocator");
static_assert(offsetof(::NRadEngine::CSoundPlayer, lowpriorityraycastqueue) == 384, "offsetof NRadEngine::CSoundPlayer::lowpriorityraycastqueue");
static_assert(offsetof(::NRadEngine::CSoundPlayer, highpriorityraycastqueue) == 424, "offsetof NRadEngine::CSoundPlayer::highpriorityraycastqueue");
static_assert(offsetof(::NRadEngine::CSoundPlayer, flags) == 464, "offsetof NRadEngine::CSoundPlayer::flags");
static_assert(offsetof(::NRadEngine::CSoundPlayer, pad) == 468, "offsetof NRadEngine::CSoundPlayer::pad");
static_assert(offsetof(::NRadEngine::CSoundPlayer, listeners) == 472, "offsetof NRadEngine::CSoundPlayer::listeners");
static_assert(offsetof(::NRadEngine::CSoundPlayer, locators) == 528, "offsetof NRadEngine::CSoundPlayer::locators");
static_assert(offsetof(::NRadEngine::CSoundPlayer, audioshapes) == 584, "offsetof NRadEngine::CSoundPlayer::audioshapes");
static_assert(offsetof(::NRadEngine::CSoundPlayer, emitters) == 640, "offsetof NRadEngine::CSoundPlayer::emitters");
static_assert(offsetof(::NRadEngine::CSoundPlayer, ambientemitters) == 696, "offsetof NRadEngine::CSoundPlayer::ambientemitters");
static_assert(offsetof(::NRadEngine::CSoundPlayer, soundvolumes) == 752, "offsetof NRadEngine::CSoundPlayer::soundvolumes");
static_assert(offsetof(::NRadEngine::CSoundPlayer, soundportals) == 808, "offsetof NRadEngine::CSoundPlayer::soundportals");
static_assert(offsetof(::NRadEngine::CSoundPlayer, keys) == 864, "offsetof NRadEngine::CSoundPlayer::keys");
static_assert(offsetof(::NRadEngine::CSoundPlayer, levelreadyframes) == 928, "offsetof NRadEngine::CSoundPlayer::levelreadyframes");
static_assert(offsetof(::NRadEngine::CSoundPlayer, randomswitches) == 936, "offsetof NRadEngine::CSoundPlayer::randomswitches");
static_assert(offsetof(::NRadEngine::CSoundPlayer, levels) == 992, "offsetof NRadEngine::CSoundPlayer::levels");
static_assert(offsetof(::NRadEngine::CSoundPlayer, panningmode) == 1048, "offsetof NRadEngine::CSoundPlayer::panningmode");
static_assert(offsetof(::NRadEngine::CSoundPlayer, framestointerpolate) == 1052, "offsetof NRadEngine::CSoundPlayer::framestointerpolate");
static_assert(sizeof(::NRadEngine::CSoundPlayer::SRandomSwitchValue) == 16, "sizeof NRadEngine::CSoundPlayer::SRandomSwitchValue");
static_assert(offsetof(::NRadEngine::CSoundPlayer::SRandomSwitchValue, switchvalue) == 0, "offsetof NRadEngine::CSoundPlayer::SRandomSwitchValue::switchvalue");
static_assert(offsetof(::NRadEngine::CSoundPlayer::SRandomSwitchValue, pad) == 4, "offsetof NRadEngine::CSoundPlayer::SRandomSwitchValue::pad");
static_assert(offsetof(::NRadEngine::CSoundPlayer::SRandomSwitchValue, currentcount) == 8, "offsetof NRadEngine::CSoundPlayer::SRandomSwitchValue::currentcount");
static_assert(sizeof(::NRadEngine::CSoundPlayer::SRandomSwitch) == 72, "sizeof NRadEngine::CSoundPlayer::SRandomSwitch");
static_assert(offsetof(::NRadEngine::CSoundPlayer::SRandomSwitch, switchgroup) == 0, "offsetof NRadEngine::CSoundPlayer::SRandomSwitch::switchgroup");
static_assert(offsetof(::NRadEngine::CSoundPlayer::SRandomSwitch, pad) == 4, "offsetof NRadEngine::CSoundPlayer::SRandomSwitch::pad");
static_assert(offsetof(::NRadEngine::CSoundPlayer::SRandomSwitch, currentcount) == 8, "offsetof NRadEngine::CSoundPlayer::SRandomSwitch::currentcount");
static_assert(offsetof(::NRadEngine::CSoundPlayer::SRandomSwitch, switchvalues) == 16, "offsetof NRadEngine::CSoundPlayer::SRandomSwitch::switchvalues");
#include "engine/libs/threading/cspinlocker.h"

namespace NRadEngine {
inline SEmitterHandle::SEmitterHandle() { emitter = nullptr; prev = nullptr; next = nullptr; alive = 0; }
}

namespace NRadEngine {
inline SListenerHandle::SListenerHandle() { listener = nullptr; prev = nullptr; next = nullptr; alive = 0; }
}

namespace NRadEngine {
inline SSoundHandle::SSoundHandle() { sound = nullptr; prev = nullptr; next = nullptr; alive = 0; }
}

namespace NRadEngine {
inline CSymbol64 CSoundPlayer::Category_() { return Identity_(); }
inline CSymbol64 CSoundPlayer::Identity_() { return RAD_SYM("CSoundPlayer"); }
}

namespace NRadEngine {
inline unsigned int SListenerHandle::Valid() { return alive; }
inline unsigned int SEmitterHandle::Valid() { return alive != 0; }
inline unsigned int SListenerLocatorHandle::Valid() { return alive; }
}

namespace NRadEngine {
inline SListenerLocatorHandle::SListenerLocatorHandle() { listenerlocator = nullptr; prev = nullptr; next = nullptr; alive = 0; }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline float CSoundPlayer::GlobalRampInVolume() const { return 1.0f; }
}

namespace NRadEngine {
inline unsigned int CSoundPlayer::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline unsigned int SSoundHandle::Valid() { return alive != 0; }
}

#include "engine/libs/audio/soundtypes.h"
namespace NRadEngine {
inline unsigned __int64 CSoundPlayer::Count2DSounds() const { return 0; }
inline unsigned int CSoundPlayer::GetParameter2D(::NRadEngine::CSoundSymbol, float &) const { return 0; }
inline unsigned int CSoundPlayer::IsParameterValid(::NRadEngine::TParamRequestHandle) const { return 0; }
inline ::NRadEngine::SSoundHandle *CSoundPlayer::Play2DSound(::NRadEngine::CSoundSymbol, float, unsigned int, unsigned int, unsigned int) { return nullptr; }
inline unsigned int CSoundPlayer::ResetParameter2D(::NRadEngine::CSoundSymbol, float) { return 0; }
inline unsigned int CSoundPlayer::ResetParameter(::NRadEngine::CSoundSymbol, float) { return 0; }
inline unsigned int CSoundPlayer::ResetSwitch2D(::NRadEngine::CSoundSymbol) { return 0; }
inline unsigned int CSoundPlayer::RetrieveParameter(::NRadEngine::TParamRequestHandle, float &) const { return 0; }
inline unsigned int CSoundPlayer::SendSoundEvent2D(::NRadEngine::CSoundSymbol, unsigned int) { return 0; }
inline unsigned int CSoundPlayer::SendSoundEvent(::NRadEngine::CSoundSymbol, unsigned int) { return 0; }
inline unsigned int CSoundPlayer::SetParameter2D(::NRadEngine::CSoundSymbol, float, float) { return 0; }
inline unsigned int CSoundPlayer::SetParameter(::NRadEngine::CSoundSymbol, float, float) { return 0; }
inline unsigned int CSoundPlayer::SetState(::NRadEngine::CSoundSymbol, ::NRadEngine::CSoundSymbol) { return 0; }
inline unsigned int CSoundPlayer::SetSwitch2D(::NRadEngine::CSoundSymbol, ::NRadEngine::CSoundSymbol) { return 0; }
inline unsigned int CSoundPlayer::Trigger2D(::NRadEngine::CSoundSymbol) { return 0; }
inline void CSoundPlayer::OnPanningModeChanged(::NRadEngine::CSoundPlayer::EPanningMode) {}
inline void CSoundPlayer::SetGlobalRampInVolume(float) {}
inline void CSoundPlayer::SetMusicVolume(float) {}
inline void CSoundPlayer::SetSFXVolume(float) {}
inline void CSoundPlayer::SetVoiceVolume(float) {}
inline void CSoundPlayer::SetVolume(float) {}
inline void CSoundPlayer::StopAll(::NRadEngine::CSoundSymbol, float) {}
inline void CSoundPlayer::UnregisterParameterRequest(::NRadEngine::TParamRequestHandle) {}
inline float CSoundPlayer::MusicVolume() const { return 1.0f; }
inline float CSoundPlayer::SFXVolume() const { return 1.0f; }
inline float CSoundPlayer::VoiceVolume() const { return 1.0f; }
inline float CSoundPlayer::Volume() const { return 1.0f; }
inline CSoundSymbol CSoundPlayer::GetState(CSoundSymbol) const { return CSoundSymbol(0); }
inline CSoundSymbol CSoundPlayer::GetSwitch2D(CSoundSymbol) const { return CSoundSymbol(0); }
}

namespace NRadEngine {
inline void CSoundPlayer::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
inline TParamRequestHandle CSoundPlayer::RegisterParameterRequest(CSoundSymbol, unsigned int) {
    TParamRequestHandle result = {};
    result.gen = 0;
    result.index = ~0u;
    return result;
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CSoundPlayer::SRandomSwitch::SRandomSwitch() : switchgroup(0), currentcount(0) {}
inline NRadEngine::CSoundPlayer::SRandomSwitchValue::SRandomSwitchValue() : switchvalue(0), currentcount(0) {}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned int NRadEngine::CSoundPlayer::FramesToInterpolate() const { return framestointerpolate; }
inline const ::NRadEngine::CTable<::NRadEngine::CSoundEmitter *> & NRadEngine::CSoundPlayer::GetEmitters() const { return emitters; }
inline const ::NRadEngine::CTable<::NRadEngine::CSoundListenerLocator *> & NRadEngine::CSoundPlayer::GetListenerLocators() const { return locators; }
inline ::NRadEngine::CSoundPlayer::EPanningMode NRadEngine::CSoundPlayer::PanningMode() const { return panningmode; }
inline unsigned int NRadEngine::CSoundPlayer::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CSoundPlayer::Category_() && a1 == ::NRadEngine::CSoundPlayer::Identity_()) return 1; return ::NRadEngine::CPresenceTagged::StaticIsA(a0, a1); }
inline void NRadEngine::CSoundPlayer::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CPresenceTagged::Category_(); a1 = ::NRadEngine::CPresenceTagged::Identity_(); } else ::NRadEngine::CPresenceTagged::StaticParentInfo(a0, a1, a2 - 1); }
