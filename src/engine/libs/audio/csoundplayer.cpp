#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/numerics/cobb.h"
#include <stddef.h>
#include "numerics/cobb.h"
#include "engine/libs/audio/csoundplayer.h"
#include "engine/libs/audio/caudioshape.h"
#include "engine/libs/audio/csound.h"
#include "engine/libs/audio/csoundemitter.h"
#include "engine/libs/audio/csoundlistenerlocator.h"
#include "engine/libs/audio/csoundlistener.h"
#include "engine/libs/audio/csoundvolume.h"
#include "engine/libs/audio/csoundportal.h"
#include "engine/libs/audio/soundgamesyncs.h"
#include "engine/libs/audio/caudioinputcallbackregistry.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/gs/cgscene.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/nodes/cmodel.h"
#include "engine/libs/presence/cfactoryinstaller.h"
namespace NRadEngine { class CSoundStructure; }
namespace NRadEngine {
struct SStructureShape {
public:
    ::NRadEngine::COBB obb;
    ::NRadEngine::CSoundStructure * structure;
    float radius2;
    unsigned int type;
};
}
static_assert(sizeof(::NRadEngine::SStructureShape) == 56, "sizeof NRadEngine::SStructureShape");
static_assert(offsetof(::NRadEngine::SStructureShape, obb) == 0, "offsetof NRadEngine::SStructureShape::obb");
static_assert(offsetof(::NRadEngine::SStructureShape, structure) == 40, "offsetof NRadEngine::SStructureShape::structure");
static_assert(offsetof(::NRadEngine::SStructureShape, radius2) == 48, "offsetof NRadEngine::SStructureShape::radius2");
static_assert(offsetof(::NRadEngine::SStructureShape, type) == 52, "offsetof NRadEngine::SStructureShape::type");
#include "engine/libs/threading/cfiber.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/presence/cpresencereg.h"
#include "engine/libs/gs/cgmaterialfx.h"
#include "engine/libs/gs/cgsceneresource.h"
#include "engine/libs/gs/data/cgmaterialfxdata.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/simulation/cbvhtree.h"
#include <float.h>

namespace NRadEngine {
static __declspec(align(64)) CSpinLock gEmitterLock;
}

namespace NRadEngine {
SSoundHandle* CSoundPlayer::CreateSound() {
    CSpinLocker _l(gEmitterLock, 0, 1);
    if (!deadsounds) {
        _l.Lock().Unlock();
        DestroySound(lowestprioritysound);
        _l.Lock().Lock();
    }
    SSoundHandle* handle = deadsounds;
    deadsounds = handle->next;
    if (deadsounds)
        deadsounds->prev = nullptr;
    handle->next = livesounds;
    if (livesounds)
        livesounds->prev = handle;
    livesounds = handle;
    if (!lowestprioritysound)
        lowestprioritysound = handle;
    handle->alive = 1;
    return handle;
}
}

namespace NRadEngine {
void CSoundPlayer::DestroySound(SSoundHandle* handle) {
    CSpinLocker _l(gEmitterLock, 0, 1);
    if (handle) {
        handle->sound->Stop(0.0f, 0);
        SSoundHandle* prev = handle->prev;
        SSoundHandle* next = handle->next;
        if (handle == livesounds) {
            livesounds = next;
            if (livesounds)
                livesounds->prev = nullptr;
        }
        if (handle == lowestprioritysound) {
            lowestprioritysound = prev;
            if (lowestprioritysound)
                lowestprioritysound->next = nullptr;
        }
        if (prev && next) {
            prev->next = next;
            next->prev = prev;
        }
        handle->prev = nullptr;
        handle->next = nullptr;
        if (deadsounds) {
            handle->next = deadsounds;
            deadsounds->prev = handle;
        }
        deadsounds = handle;
        handle->alive = 0;
    }
}
}

namespace NRadEngine {
void CSoundPlayer::DestroyAllSounds() {
    CSpinLocker _l(gEmitterLock, 0, 1);
    SSoundHandle *handle = livesounds;
    SSoundHandle *last = livesounds;
    while (handle) {
        last = handle;
        handle->sound->Stop(0.0f, 0);
        handle->alive = 0;
        handle = handle->next;
    }
    if (last) {
        if (deadsounds) {
            last->next = deadsounds;
            deadsounds->prev = last;
        }
        deadsounds = livesounds;
        livesounds = nullptr;
        lowestprioritysound = nullptr;
    }
}
}

namespace NRadEngine {
SEmitterHandle* CSoundPlayer::CreateEmitter() {
    CSpinLocker _l(gEmitterLock, 0, 1);
    if (!deademitters) {
        _l.Lock().Unlock();
        DestroyEmitter(lowestpriorityemitter);
        _l.Lock().Lock();
    }
    SEmitterHandle* handle = deademitters;
    deademitters = handle->next;
    if (deademitters)
        deademitters->prev = nullptr;
    handle->next = liveemitters;
    if (liveemitters)
        liveemitters->prev = handle;
    liveemitters = handle;
    if (!lowestpriorityemitter)
        lowestpriorityemitter = handle;
    handle->alive = 1;
    emitters.Grow(handle->emitter);
    handle->emitter->SetNoParentDelete(1);
    return handle;
}
}

namespace NRadEngine {
void CSoundPlayer::DestroyEmitter(SEmitterHandle* handle) {
    CSpinLocker _l(gEmitterLock, 0, 1);
    RAD_ASSERT(handle);
    if (handle) {
        _l.Lock().Unlock();
        handle->emitter->Shutdown();
        _l.Lock().Lock();
        SEmitterHandle* prev = handle->prev;
        SEmitterHandle* next = handle->next;
        if (handle == liveemitters) {
            liveemitters = next;
            if (liveemitters)
                liveemitters->prev = nullptr;
        }
        if (handle == lowestpriorityemitter) {
            lowestpriorityemitter = prev;
            if (lowestpriorityemitter)
                lowestpriorityemitter->next = nullptr;
        }
        if (prev && next) {
            prev->next = next;
            next->prev = prev;
        }
        handle->prev = nullptr;
        handle->next = nullptr;
        if (deademitters) {
            handle->next = deademitters;
            deademitters->prev = handle;
        }
        deademitters = handle;
        handle->alive = 0;
    }
}
}

namespace NRadEngine {
void CSoundPlayer::DestroyEmitter(CSoundEmitter* emitter) {
    CSpinLocker _l(gEmitterLock, 0, 1);
    RAD_ASSERT(emitter);
    if (emitter) {
        for (SEmitterHandle* handle = liveemitters; handle; handle = handle->next) {
            if (handle->emitter == emitter) {
                _l.Lock().Unlock();
                DestroyEmitter(handle);
                _l.Lock().Lock();
                break;
            }
        }
    }
}
}

namespace NRadEngine {
void CSoundPlayer::DestroyAllEmitters() {
    CSpinLocker _l(gEmitterLock, 0, 1);
    SEmitterHandle *handle = liveemitters;
    SEmitterHandle *last = liveemitters;
    while (handle) {
        last = handle;
        _l.Lock().Unlock();
        handle->emitter->Shutdown();
        _l.Lock().Lock();
        handle->alive = 0;
        handle = handle->next;
    }
    if (last) {
        if (deademitters) {
            last->next = deademitters;
            deademitters->prev = last;
        }
        deademitters = liveemitters;
        liveemitters = nullptr;
        lowestpriorityemitter = nullptr;
    }
}
}

namespace NRadEngine {
SListenerHandle* CSoundPlayer::CreateListener() {
    CSpinLocker _l(gEmitterLock, 0, 1);
    if (!deadlisteners) {
        _l.Lock().Unlock();
        DestroyListener(lowestprioritylistener);
        _l.Lock().Lock();
    }
    SListenerHandle* handle = deadlisteners;
    deadlisteners = handle->next;
    if (deadlisteners)
        deadlisteners->prev = nullptr;
    handle->next = livelisteners;
    if (livelisteners)
        livelisteners->prev = handle;
    livelisteners = handle;
    if (!lowestprioritylistener)
        lowestprioritylistener = handle;
    handle->alive = 1;
    handle->listener->Initialize();
    listeners.Grow(handle->listener);
    handle->listener->SetNoParentDelete(1);
    for (unsigned __int64 i = 0; i < audioshapes.Used(); ++i)
        audioshapes[i]->AddListener(handle->listener);
    return handle;
}
}

namespace NRadEngine {
void CSoundPlayer::DestroyListener(SListenerHandle *handle) {
    CSpinLocker _l(gEmitterLock, 0, 1);
    RAD_ASSERT(handle);
    if (handle) {
        handle->listener->Shutdown();
        for (unsigned __int64 i = 0; i < audioshapes.Used(); ++i)
            audioshapes[i]->RemoveListener(handle->listener);
        SListenerHandle *prev = handle->prev;
        SListenerHandle *next = handle->next;
        if (handle == livelisteners) {
            livelisteners = next;
            if (livelisteners)
                livelisteners->prev = nullptr;
        }
        if (handle == lowestprioritylistener) {
            lowestprioritylistener = prev;
            if (lowestprioritylistener)
                lowestprioritylistener->next = nullptr;
        }
        if (prev && next) {
            prev->next = next;
            next->prev = prev;
        }
        handle->prev = nullptr;
        handle->next = nullptr;
        if (deadlisteners) {
            handle->next = deadlisteners;
            deadlisteners->prev = handle;
        }
        deadlisteners = handle;
        handle->alive = 0;
    }
}
}

namespace NRadEngine {
void CSoundPlayer::DestroyListener(CSoundListener *listener) {
    CSpinLocker _l(gEmitterLock, 0, 1);
    RAD_ASSERT(listener);
    if (listener) {
        SListenerHandle *handle = livelisteners;
        while (handle) {
            if (handle->listener == listener) {
                _l.Lock().Unlock();
                DestroyListener(handle);
                _l.Lock().Lock();
                return;
            }
            handle = handle->next;
        }
    }
}
}

namespace NRadEngine {
void CSoundPlayer::DestroyAllListeners() {
    CSpinLocker _l(gEmitterLock, 0, 1);
    SListenerHandle *handle = livelisteners;
    SListenerHandle *last = livelisteners;
    while (handle) {
        last = handle;
        handle->listener->Shutdown();
        for (unsigned __int64 i = 0; i < audioshapes.Used(); ++i)
            audioshapes[i]->RemoveListener(handle->listener);
        handle->alive = 0;
        handle = handle->next;
    }
    if (last) {
        if (deadlisteners) {
            last->next = deadlisteners;
            deadlisteners->prev = last;
        }
        deadlisteners = livelisteners;
        livelisteners = nullptr;
        lowestprioritylistener = nullptr;
    }
}
}

namespace NRadEngine {
SListenerLocatorHandle* CSoundPlayer::CreateListenerLocator() {
    CSpinLocker _l(gEmitterLock, 0, 1);
    if (!deadlistenerlocators) {
        _l.Lock().Unlock();
        DestroyListenerLocator(lowestprioritylistenerlocator);
        _l.Lock().Lock();
    }
    SListenerLocatorHandle* handle = deadlistenerlocators;
    deadlistenerlocators = handle->next;
    if (deadlistenerlocators)
        deadlistenerlocators->prev = nullptr;
    handle->next = livelistenerlocators;
    if (livelistenerlocators)
        livelistenerlocators->prev = handle;
    livelistenerlocators = handle;
    if (!lowestprioritylistenerlocator)
        lowestprioritylistenerlocator = handle;
    handle->alive = 1;
    handle->listenerlocator->Initialize();
    locators.Grow(handle->listenerlocator);
    handle->listenerlocator->SetNoParentDelete(1);
    return handle;
}
}

namespace NRadEngine {
void CSoundPlayer::DestroyListenerLocator(SListenerLocatorHandle *handle) {
    CSpinLocker _l(gEmitterLock, 0, 1);
    RAD_ASSERT(handle);
    if (handle) {
        handle->listenerlocator->Shutdown();
        SListenerLocatorHandle *prev = handle->prev;
        SListenerLocatorHandle *next = handle->next;
        if (handle == livelistenerlocators) {
            livelistenerlocators = next;
            if (livelistenerlocators)
                livelistenerlocators->prev = nullptr;
        }
        if (handle == lowestprioritylistenerlocator) {
            lowestprioritylistenerlocator = prev;
            if (lowestprioritylistenerlocator)
                lowestprioritylistenerlocator->next = nullptr;
        }
        if (prev && next) {
            prev->next = next;
            next->prev = prev;
        }
        handle->prev = nullptr;
        handle->next = nullptr;
        if (deadlistenerlocators) {
            handle->next = deadlistenerlocators;
            deadlistenerlocators->prev = handle;
        }
        deadlistenerlocators = handle;
        handle->alive = 0;
    }
}
}

namespace NRadEngine {
void CSoundPlayer::DestroyListenerLocator(CSoundListenerLocator *listenerlocator) {
    CSpinLocker _l(gEmitterLock, 0, 1);
    RAD_ASSERT(listenerlocator);
    if (listenerlocator) {
        SListenerLocatorHandle *handle = livelistenerlocators;
        while (handle) {
            if (handle->listenerlocator == listenerlocator) {
                _l.Lock().Unlock();
                DestroyListenerLocator(handle);
                _l.Lock().Lock();
                return;
            }
            handle = handle->next;
        }
    }
}
}

namespace NRadEngine {
void CSoundPlayer::DestroyAllListenerLocators() {
    CSpinLocker _l(gEmitterLock, 0, 1);
    SListenerLocatorHandle *handle = livelistenerlocators;
    SListenerLocatorHandle *last = livelistenerlocators;
    while (handle) {
        last = handle;
        handle->listenerlocator->Shutdown();
        handle->alive = 0;
        handle = handle->next;
    }
    if (last) {
        if (deadlistenerlocators) {
            last->next = deadlistenerlocators;
            deadlistenerlocators->prev = last;
        }
        deadlistenerlocators = livelistenerlocators;
        livelistenerlocators = nullptr;
        lowestprioritylistenerlocator = nullptr;
    }
}
}
namespace NRadEngine {
inline void CSoundPlayer::ProcessRaycasts() {
    unsigned __int64 numraycasts = 0;
    numraycasts += ProcessRaycasts(highpriorityraycastqueue, (unsigned __int64)-1);
    ProcessRaycasts(lowpriorityraycastqueue, 1 - numraycasts);
}
}

namespace NRadEngine {
unsigned __int64 CSoundPlayer::ProcessRaycasts(CSimpleQueue<SSoundRaycast> &raycastqueue, unsigned __int64 maxrays) {
    unsigned __int64 numraycasts = 0;
    while (!raycastqueue.IsEmpty()) {
        SSoundRaycast &raycastinfo = raycastqueue.GetFirst();
        RAD_ASSERT(raycastinfo.emitterhandle != 0);
        if (!raycastinfo.emitterhandle->Valid() || !raycastinfo.handle.valid) {
            raycastqueue.Dequeue();
            continue;
        }
        if (maxrays != (unsigned __int64)-1 && numraycasts >= maxrays)
            break;
        raycastqueue.Dequeue();
        float closestdistance = FLT_MAX;
        if (raycastinfo.raycasttype == 0) {
            for (unsigned __int64 j = 0; j < raycastinfo.numrays; ++j) {
                SBVHHit hitdata;
                CCachedTarget<CLevel> hitlevel;
                if (StaticRaycast(raycastinfo.rays[j], hitdata, hitlevel, raycastinfo.maxdist) && hitdata.userdata.Valid() && hitlevel.Valid()) {
                    CLevel *level = hitlevel.Instance();
                    RAD_ASSERT(level);
                    const unsigned int matfxid = level->Scene()->Data().FindContextID(hitdata.userdata, SGBVHUserData::eMaterialFX);
                    if (matfxid != (unsigned int)-1 && hitdata.t < closestdistance) {
                        closestdistance = hitdata.t;
                        raycastinfo.hitdata = hitdata;
                        raycastinfo.hitlevel = hitlevel;
                        raycastinfo.rayindex = j;
                        const CGMaterialFXData &fxdata = level->Scene()->GetMaterialFX(matfxid).Data();
                        unsigned int materialtype = (unsigned int)-1;
                        switch (raycastinfo.materialtype) {
                        case 0: materialtype = fxdata.effsound.footstep; break;
                        case 1: materialtype = fxdata.effsound.grenadeplant; break;
                        case 2: materialtype = fxdata.effsound.explosion; break;
                        case 3: materialtype = fxdata.effsound.bullet; break;
                        default: materialtype = fxdata.effsound.footstep; break;
                        }
                        const CGMaterialFXData::SSound &sound = fxdata.sounds[materialtype];
                        if (sound.key && sound.value)
                            raycastinfo.emitterhandle->emitter->SetSwitch(sound.key, sound.value);
                    }
                }
                ++numraycasts;
            }
        } else if (raycastinfo.raycasttype == 1) {
            RAD_ASSERT(raycastinfo.numrays == 2);
            float occlusion = 0.0f;
            SBVHHit hitdata;
            CCachedTarget<CLevel> hitlevel;
            const float maxdistance = (raycastinfo.rays[0].origin - raycastinfo.rays[1].origin).Mag();
            if (StaticRaycast(raycastinfo.rays[0], hitdata, hitlevel, maxdistance)) {
                if (StaticRaycast(raycastinfo.rays[1], hitdata, hitlevel, maxdistance))
                    occlusion = 1.0f;
                ++numraycasts;
            }
            raycastinfo.emitterhandle->emitter->SetObstructionOcclusion(0.0f, occlusion);
            ++numraycasts;
        }
        if (raycastinfo.callback && raycastinfo.context)
            raycastinfo.callback(raycastinfo.context, raycastinfo);
        if (raycastinfo.soundname) {
            SSoundHandle *soundhandle = raycastinfo.emitterhandle->emitter->CreateSound(raycastinfo.soundname, 1);
            RAD_ASSERT(soundhandle != 0 && soundhandle->Valid());
            soundhandle->sound->Play(0.0f, 1, 0, 0);
        }
        raycastinfo.handle.processed = 1;
    }
    return numraycasts;
}
}

namespace NRadEngine {
void CSoundPlayer::InstallFactories() {
    sound3dfactory = new (CMemoryContext::Current().Alloc(sizeof(CFactoryInstaller<CSound, CFactory>))) CFactoryInstaller<CSound, CFactory>;
    soundemitterfactory = new (CMemoryContext::Current().Alloc(sizeof(CFactoryInstaller<CSoundEmitter, CFactory>))) CFactoryInstaller<CSoundEmitter, CFactory>;
    soundlistenerfactory = new (CMemoryContext::Current().Alloc(sizeof(CFactoryInstaller<CSoundListener, CFactory>))) CFactoryInstaller<CSoundListener, CFactory>;
    soundlistenerlocatorfactory = new (CMemoryContext::Current().Alloc(sizeof(CFactoryInstaller<CSoundListenerLocator, CFactory>))) CFactoryInstaller<CSoundListenerLocator, CFactory>;
    soundvolumefactory = new (CMemoryContext::Current().Alloc(sizeof(CFactoryInstaller<CSoundVolume, CFactory>))) CFactoryInstaller<CSoundVolume, CFactory>;
    soundportalfactory = new (CMemoryContext::Current().Alloc(sizeof(CFactoryInstaller<CSoundPortal, CFactory>))) CFactoryInstaller<CSoundPortal, CFactory>;
    soundplayerfactory = new (CMemoryContext::Current().Alloc(sizeof(CFactoryInstaller<CSoundPlayer, CFactory>))) CFactoryInstaller<CSoundPlayer, CFactory>;
    audioinputcbregfactory = new (CMemoryContext::Current().Alloc(sizeof(CFactoryInstaller<CAudioInputCallbackRegistry, CFactory>))) CFactoryInstaller<CAudioInputCallbackRegistry, CFactory>;
    audioshapefactories = RAD_NEW(CAudioShapeFactories)();
}
}

namespace NRadEngine {
void CSoundPlayer::UninstallFactories() {
    if (sound3dfactory) {
        RAD_DELETE(sound3dfactory);
        sound3dfactory = nullptr;
    }
    if (soundlistenerfactory) {
        RAD_DELETE(soundlistenerfactory);
        soundlistenerfactory = nullptr;
    }
    if (soundlistenerlocatorfactory) {
        RAD_DELETE(soundlistenerlocatorfactory);
        soundlistenerlocatorfactory = nullptr;
    }
    if (soundplayerfactory) {
        RAD_DELETE(soundplayerfactory);
        soundplayerfactory = nullptr;
    }
    if (soundemitterfactory) {
        RAD_DELETE(soundemitterfactory);
        soundemitterfactory = nullptr;
    }
    if (audioshapefactories) {
        RAD_DELETE(audioshapefactories);
        audioshapefactories = nullptr;
    }
    if (soundvolumefactory) {
        RAD_DELETE(soundvolumefactory);
        soundvolumefactory = nullptr;
    }
    if (soundportalfactory) {
        RAD_DELETE(soundportalfactory);
        soundportalfactory = nullptr;
    }
    if (audioinputcbregfactory) {
        RAD_DELETE(audioinputcbregfactory);
        audioinputcbregfactory = nullptr;
    }
}
}

namespace NRadEngine {
CSoundPlayer::CSoundPlayer(const CPresenceTaggedInit &data)
    : CPresenceTagged(data), flags(0), levelreadyframes((unsigned __int64)-1), panningmode(eSpeakers), framestointerpolate(0) {
    flags.SetFlags(0, 0);

    soundpool.Grow(SSoundHandle(), maxsounds);
    deadsounds = &soundpool[0];
    livesounds = nullptr;
    lowestprioritysound = nullptr;
    for (unsigned __int64 i = 0; i < maxsounds; ++i) {
        soundpool[i].sound = CreatePresence<CSound>(CSound::Identity_(), nullptr);
        if (i < maxsounds - 1) {
            SSoundHandle &handle1 = soundpool[i];
            SSoundHandle &handle2 = soundpool[i + 1];
            handle2.prev = &handle1;
            handle1.next = &handle2;
        }
    }

    emitterpool.Grow(SEmitterHandle(), maxemitters);
    deademitters = &emitterpool[0];
    liveemitters = nullptr;
    lowestpriorityemitter = nullptr;
    for (unsigned __int64 i = 0; i < maxemitters; ++i) {
        emitterpool[i].emitter = CreatePresence<CSoundEmitter>(CSoundEmitter::Identity_(), nullptr);
        emitterpool[i].emitter->SetSoundPlayer(this);
        emitterpool[i].emitter->SetHandle(&emitterpool[i]);
        if (i < maxemitters - 1) {
            SEmitterHandle &handle1 = emitterpool[i];
            SEmitterHandle &handle2 = emitterpool[i + 1];
            handle2.prev = &handle1;
            handle1.next = &handle2;
        }
    }

    listenerpool.Grow(SListenerHandle(), maxlisteners);
    deadlisteners = &listenerpool[0];
    livelisteners = nullptr;
    lowestprioritylistener = nullptr;
    for (unsigned __int64 i = 0; i < maxlisteners; ++i) {
        listenerpool[i].listener = CreatePresence<CSoundListener>(CSoundListener::Identity_(), nullptr);
        if (i < maxlisteners - 1) {
            SListenerHandle &handle1 = listenerpool[i];
            SListenerHandle &handle2 = listenerpool[i + 1];
            handle2.prev = &handle1;
            handle1.next = &handle2;
        }
    }

    listenerlocatorpool.Grow(SListenerLocatorHandle(), maxlistenerlocators);
    deadlistenerlocators = &listenerlocatorpool[0];
    livelistenerlocators = nullptr;
    lowestprioritylistenerlocator = nullptr;
    for (unsigned __int64 i = 0; i < maxlistenerlocators; ++i) {
        listenerlocatorpool[i].listenerlocator = CreatePresence<CSoundListenerLocator>(CSoundListenerLocator::Identity_(), nullptr);
        if (i < maxlistenerlocators - 1) {
            SListenerLocatorHandle &handle1 = listenerlocatorpool[i];
            SListenerLocatorHandle &handle2 = listenerlocatorpool[i + 1];
            handle2.prev = &handle1;
            handle1.next = &handle2;
        }
    }

    lowpriorityraycastqueue.Init(256, 0, CMemoryContext::CurrentPtr());
    highpriorityraycastqueue.Init(256, 0, CMemoryContext::CurrentPtr());
}
}

namespace NRadEngine {
CSoundPlayer::~CSoundPlayer() {
    for (unsigned __int64 i = 0; i < maxsounds; ++i) {
        CSound *sound = soundpool[i].sound;
        sound->Stop(0.0f, 0);
        ReleasePresence(sound);
    }
    for (unsigned __int64 i = 0; i < maxemitters; ++i) {
        CSoundEmitter *emitter = emitterpool[i].emitter;
        emitter->Shutdown();
        ReleasePresence(emitter);
    }
    for (unsigned __int64 i = 0; i < maxlisteners; ++i) {
        CSoundListener *listener = listenerpool[i].listener;
        listener->Shutdown();
        ReleasePresence(listener);
    }
    for (unsigned __int64 i = 0; i < maxlistenerlocators; ++i) {
        CSoundListenerLocator *listenerlocator = listenerlocatorpool[i].listenerlocator;
        listenerlocator->Shutdown();
        ReleasePresence(listenerlocator);
    }
}
}

namespace NRadEngine {
int CSoundPlayer::Initialize(CFlagsT<unsigned int, 1> f) {
    if (f.flags[0] & 4) { panningmode = eSpeakers; return 0; }
    if (f.flags[0] & 8) panningmode = eHeadphones;
    return 0;
}
}

namespace NRadEngine {
int CSoundPlayer::Finalize() {
    for (unsigned __int64 i = 0; i < 8; ++i) {
        ambientemitters.Grow();
        SEmitterHandle *&handle = ambientemitters.GetLast();
        handle = CreateEmitter();
        handle->emitter->InitializeAs2D();
    }
    return 0;
}
}

namespace NRadEngine {
int CSoundPlayer::Shutdown() {
    DestroyAllSounds();
    DestroyAllEmitters();
    DestroyAllListeners();
    DestroyAllListenerLocators();
    return 0;
}
}
namespace NRadEngine {
void CSoundPlayer::SetLanguage(unsigned int) {}
}

namespace NRadEngine {
void CSoundPlayer::CleanUpAndReset() {
    for (unsigned __int64 emitteriter = 0; emitteriter < emitters.Used(); ++emitteriter) {
        CSoundEmitter *emitter = emitters[emitteriter];
        if (emitter->MarkedForDeath()) {
            DestroyEmitter(emitter);
            --emitteriter;
        } else {
            emitter->ResetSoundObject(1);
        }
    }
    for (unsigned __int64 listeneriter = 0; listeneriter < listeners.Used(); ++listeneriter) {
        CSoundListener *listener = listeners[listeneriter];
        if (listener->MarkedForDeath()) {
            DestroyListener(listener);
            --listeneriter;
        }
    }
    for (unsigned __int64 locatoriter = 0; locatoriter < locators.Used(); ++locatoriter) {
        CSoundListenerLocator *locator = locators[locatoriter];
        if (locator->MarkedForDeath()) {
            DestroyListenerLocator(locator);
            --locatoriter;
        } else {
            locator->ResetSoundObject(1);
        }
    }
    ResetSoundStructures();
}
}

namespace NRadEngine {
int CSoundPlayer::Update(float) {
    CleanUpAndReset();
    CheckSoundStructuresCollision();
    RestoreSoundObjects(0);
    UpdateSoundStructures();
    ProcessRaycasts();
    return 0;
}
}

namespace NRadEngine {
int CSoundPlayer::ThreadUpdate() { return 0; }
}

namespace NRadEngine {
SSoundHandle *CSoundPlayer::Play3DSound(CSoundSymbol soundname, const CTransfQ &transform, CNode3D *attachnode, CSoundEmitter **emitter, unsigned int flags) {
    if (!attachnode)
        return nullptr;
    CSystemAllocatorSelect gms_;
    SEmitterHandle *emitterhandle = CreateEmitter();
    emitterhandle->emitter->Initialize(0, 1, flags);
    emitterhandle->emitter->SetT(transform.T());
    emitterhandle->emitter->SetQ(transform.R());
    emitterhandle->emitter->LinkToParent(attachnode);
    SSoundHandle *soundhandle = emitterhandle->emitter->CreateSound(soundname, 1);
    soundhandle->sound->Play(0.0f, 1, 0, 0);
    if (emitter)
        *emitter = emitterhandle->emitter;
    return soundhandle;
}
}

namespace NRadEngine {
void CSoundPlayer::Pause(CSoundSymbol) { flags.flags[0] |= 1; }
}

namespace NRadEngine {
void CSoundPlayer::Resume(CSoundSymbol) { flags.flags[0] &= ~1u; }
}

namespace NRadEngine {
void CSoundPlayer::RemoveListener(CSoundListener *listener) {
    if (!listener)
        return;
    for (unsigned __int64 i = 0; i < listeners.Used(); ++i) {
        if (listeners[i] == listener) {
            listeners.Remove(i, 1);
            break;
        }
    }
}
}

namespace NRadEngine {
void CSoundPlayer::RemoveListenerLocator(CSoundListenerLocator *locator) {
    if (!locator)
        return;
    for (unsigned __int64 i = 0; i < locators.Used(); ++i) {
        if (locators[i] == locator) {
            locators.Remove(i, 1);
            break;
        }
    }
}
}

namespace NRadEngine {
void CSoundPlayer::RemoveEmitter(CSoundEmitter* emitter) {
    if (!emitter)
        return;
    CSpinLocker _l(gEmitterLock, 0, 1);
    for (unsigned __int64 i = 0; i < emitters.Used(); ++i) {
        if (emitters[i] == emitter) {
            emitters.Remove(i, 1);
            break;
        }
    }
}
}

namespace NRadEngine {
void CSoundPlayer::AddLevel(CLevel *level) {
    SetupSoundStructures(level);
    SLevelSoundData levelsounddata;
    levelsounddata.level = level;
    PlayStaticSounds(levelsounddata);
    levels.Grow(levelsounddata);
}
}

namespace NRadEngine {
void CSoundPlayer::RemoveLevel(CLevel *level) {
    for (unsigned __int64 i = 0; i < levels.Used(); ++i) {
        if (levels[i].level.Instance() == level) {
            CleanupSoundStructures(level);
            StopStaticSounds(levels[i]);
            levels.Remove(i, 1);
            break;
        }
    }
}
}

namespace NRadEngine {
void CSoundPlayer::RestoreDefaultValues() { panningmode = eSpeakers; }
}

namespace NRadEngine {
void CSoundPlayer::PlayStaticSounds(SLevelSoundData &levelsounddata) {
    CLevel *level = levelsounddata.level.Instance();
    if (!level)
        return;
    const CGScene *scene = level->Scene();
    if (!scene || !scene->LoadedAndInitialized())
        return;
    if (!level->Model())
        return;

    const CGSceneData &data = scene->Data();
    CSystemAllocatorSelect gms_;
    const CTable<SGStaticSoundData> &staticsounds = data.StaticSoundList();
    const unsigned __int64 numstaticsounds = staticsounds.Used();
    for (unsigned __int64 i = 0; i < numstaticsounds; ++i) {
        const SGStaticSoundData &staticsounddata = staticsounds[i];
        SEmitterHandle *emitterhandle = CreateEmitter();
        emitterhandle->emitter->Initialize(0, 0, 1);
        emitterhandle->emitter->SetT(staticsounddata.transform.T());
        emitterhandle->emitter->SetQ(staticsounddata.transform.R());
        emitterhandle->emitter->LinkToParent(level);
        SSoundHandle *soundhandle = emitterhandle->emitter->CreateSound(staticsounddata.soundname, 1);
        soundhandle->sound->Play(0.0f, 1, 0, 0);
        levelsounddata.staticsounds.Grow(emitterhandle);
    }
}
}

namespace NRadEngine {
void CSoundPlayer::StopStaticSounds(SLevelSoundData& data) {
    for (unsigned __int64 i = 0; i < data.staticsounds.Used(); ++i)
        DestroyEmitter(data.staticsounds[i]->emitter);
}
}

namespace NRadEngine {
inline void CSoundPlayer::PrepareSoundStructures() {
    struct SSoundVolumeCompare {
        static __int64 Compare(const CSoundVolume *l, const CSoundVolume *r) {
            const int lpriority = l->GetPriority();
            const int rpriority = r->GetPriority();
            return lpriority > rpriority ? -1 : (lpriority < rpriority ? 1 : 0);
        }
    };
    soundvolumes.Sort<SSoundVolumeCompare>();
}
}

namespace NRadEngine {
void CSoundPlayer::CreateSoundStructures(CLevel *level) {
    if (!level)
        return;
    CGScene *scene = level->Scene();
    if (!scene)
        return;
    if (!level->Model())
        return;
    const CGSceneData &data = scene->Data();
    CSystemAllocatorSelect gms_;
    CTable<CSoundVolume *> &lvlsoundvolumes = level->SoundVolumes();
    const CTableXT<SGSoundVolumeData> &volumelist = data.SoundVolumeList();
    const unsigned __int64 numvolumes = volumelist.Used();
    lvlsoundvolumes.Setup(CMemParmsT<unsigned __int64>(numvolumes, 0, CMemoryContext::CurrentPtr()));
    for (unsigned __int64 i = 0; i < numvolumes; ++i) {
        const SGSoundVolumeData &volumedata = volumelist[i];
        CSoundVolume *volume = static_cast<CSoundVolume *>(CGlobal<CPresenceFactory>(nullptr)->CreateInstance(CSoundVolume::Category_(), CSoundVolume::Identity_(), nullptr));
        volume->SetLevel(level);
        volume->Setup(volumedata);
        lvlsoundvolumes.Grow(volume);
    }
    CFiber::Suspend(0);
    CTable<CSoundPortal *> &lvlsoundportals = level->SoundPortals();
    const CTable<SGSoundPortalData> &portallist = data.SoundPortalList();
    const unsigned __int64 numportals = portallist.Used();
    lvlsoundportals.Setup(CMemParmsT<unsigned __int64>(numportals, 0, CMemoryContext::CurrentPtr()));
    for (unsigned __int64 i = 0; i < numportals; ++i) {
        const SGSoundPortalData &portaldata = portallist[i];
        CSoundPortal *portal = static_cast<CSoundPortal *>(CGlobal<CPresenceFactory>(nullptr)->CreateInstance(CSoundPortal::Category_(), CSoundPortal::Identity_(), nullptr));
        portal->SetLevel(level);
        portal->Setup(portaldata);
        lvlsoundportals.Grow(portal);
    }
    CFiber::Suspend(0);
    const CTableXT<SGSoundPortalGroupData> &portalgroups = data.SoundPortalGroupList();
    for (unsigned __int64 i = 0; i < numvolumes; ++i) {
        const SGSoundVolumeData &volumedata = volumelist[i];
        CSoundVolume *volume = lvlsoundvolumes[i];
        const unsigned __int64 numconnections = volumedata.connectiondata.Used();
        for (unsigned __int64 j = 0; j < numconnections; ++j) {
            const SGSoundVolumeConnectionData &connection = volumedata.connectiondata[j];
            const SGSoundPortalGroupData &portalgroup = portalgroups[connection.connectingportalgroup];
            SSoundVolumeAdjacentInfo info;
            if (connection.connectedvolume != (unsigned __int64)-1) {
                info.volume = lvlsoundvolumes[connection.connectedvolume];
                const unsigned __int64 numgroupportals = portalgroup.portals.Used();
                for (unsigned __int64 k = 0; k < numgroupportals; ++k) {
                    const unsigned __int64 portalidx = portalgroup.portals[k];
                    CSoundPortal *portal = lvlsoundportals[portalidx];
                    info.portals.Grow(portal);
                }
                volume->AddAdjacentInfo(info);
            }
        }
    }
    CFiber::Suspend(0);
    for (unsigned __int64 i = 0; i < numportals; ++i) {
        const SGSoundPortalData &portaldata = portallist[i];
        const SGSoundPortalGroupData &portalgroup = portalgroups[portaldata.parentindex];
        CSoundPortal *portal = lvlsoundportals[i];
        if (portaldata.volume1index != (unsigned __int64)-1) {
            CSoundVolume *volume = lvlsoundvolumes[portaldata.volume1index];
            portal->ConnectVolume1(volume);
        }
        if (portaldata.volume2index != (unsigned __int64)-1) {
            CSoundVolume *volume = lvlsoundvolumes[portaldata.volume2index];
            portal->ConnectVolume2(volume);
        }
        const unsigned __int64 numgroupportals = portalgroup.portals.Used();
        for (unsigned __int64 j = 0; j < numgroupportals; ++j) {
            const unsigned __int64 portalidx = portalgroup.portals[j];
            CSoundPortal *adjacentportal = lvlsoundportals[portalidx];
            portal->AddPortal(adjacentportal);
        }
    }
    CFiber::Suspend(0);
}
}

namespace NRadEngine {
void CSoundPlayer::SetupSoundStructures(CLevel *level)
{
    RAD_ASSERT(level != 0);
    if (level == nullptr)
        return;
    CSystemAllocatorSelect allocselect;
    CTable<CSoundVolume *> &levelvolumes = level->SoundVolumes();
    const unsigned __int64 numlevelvolumes = levelvolumes.Used();
    for (unsigned __int64 i = 0; i < numlevelvolumes; ++i)
        soundvolumes.Grow(levelvolumes[i]);
    CTable<CSoundPortal *> &levelportals = level->SoundPortals();
    const unsigned __int64 numlevelportals = levelportals.Used();
    for (unsigned __int64 i = 0; i < numlevelportals; ++i)
        soundportals.Grow(levelportals[i]);

    const unsigned __int64 numvolumes = soundvolumes.Used();
    const unsigned __int64 numportals = soundportals.Used();
    for (unsigned __int64 i = 0; i < numportals; ++i) {
        CSoundPortal *portal = soundportals[i];
        if (portal->GetVolume1() == nullptr) {
            for (unsigned __int64 j = 0; j < numvolumes; ++j) {
                CSoundVolume *volume = soundvolumes[j];
                if (volume->GetName() == portal->GetVolume1Name()) {
                    portal->UpdateConnectionInPortalGroup(volume);
                    if (portal->GetVolume2() != nullptr) {
                        SSoundVolumeAdjacentInfo info;
                        portal->FillPortalGroup(info);
                        info.volume = portal->GetVolume2();
                        volume->AddAdjacentInfo(info);
                        info.volume = volume;
                        portal->GetVolume2()->AddAdjacentInfo(info);
                    }
                }
            }
        } else if (portal->GetVolume2() == nullptr) {
            for (unsigned __int64 j = 0; j < numvolumes; ++j) {
                CSoundVolume *volume = soundvolumes[j];
                if (volume->GetName() == portal->GetVolume2Name()) {
                    portal->UpdateConnectionInPortalGroup(volume);
                    if (portal->GetVolume1() != nullptr) {
                        SSoundVolumeAdjacentInfo info;
                        portal->FillPortalGroup(info);
                        info.volume = portal->GetVolume1();
                        volume->AddAdjacentInfo(info);
                        info.volume = volume;
                        portal->GetVolume1()->AddAdjacentInfo(info);
                    }
                }
            }
        }
    }
    PrepareSoundStructures();
}
}

namespace NRadEngine {
void CSoundPlayer::CleanupSoundStructures(CLevel *level) {
    CSystemAllocatorSelect gms_;
    for (unsigned __int64 i = 0; i < soundvolumes.Used();) {
        CSoundVolume *volume = soundvolumes[i];
        if (volume->GetLevel() == level) {
            soundvolumes.SwapEntries(i, soundvolumes.Last());
            soundvolumes.RemoveLast();
        } else {
            ++i;
        }
    }
    for (unsigned __int64 i = 0; i < soundportals.Used();) {
        CSoundPortal *portal = soundportals[i];
        if (portal->GetLevel() == level) {
            soundportals.SwapEntries(i, soundportals.Last());
            soundportals.RemoveLast();
        } else {
            ++i;
        }
    }
    PrepareSoundStructures();
}
}

namespace NRadEngine {
void CSoundPlayer::DestroySoundStructures(CLevel *level) {
    CTable<CSoundVolume *> lvlsoundvolumes(level->SoundVolumes());
    for (unsigned __int64 i = 0; i < lvlsoundvolumes.Used(); ++i) {
        CSoundVolume *volume = lvlsoundvolumes[i];
        volume->Shutdown();
        CAllocatorSelect ms_(&volume->Allocator());
        ReleasePresence(volume);
    }
    CFiber::Suspend(0);
    CTable<CSoundPortal *> lvlsoundportals(level->SoundPortals());
    for (unsigned __int64 i = 0; i < lvlsoundportals.Used(); ++i) {
        CSoundPortal *portal = lvlsoundportals[i];
        portal->Shutdown();
        CAllocatorSelect ms_(&portal->Allocator());
        ReleasePresence(portal);
    }
    CFiber::Suspend(0);
}
}

namespace NRadEngine {
void CSoundPlayer::RestoreSoundObjects(unsigned int flags) {
    unsigned __int64 numlocators = locators.Used();
    for (unsigned __int64 i = 0; i < numlocators; ++i)
        locators[i]->RestorePrevious(flags);
    unsigned __int64 numemitters = emitters.Used();
    for (unsigned __int64 i = 0; i < numemitters; ++i)
        emitters[i]->RestorePrevious(flags);
}
}

namespace NRadEngine {
void CSoundPlayer::ResetSoundStructures()
{
    for (unsigned __int64 i = 0, count = soundportals.Used(); i < count; ++i) {
        CSoundPortal *portal = soundportals[i];
        portal->CleanupSoundStructure();
    }
    for (unsigned __int64 i = 0, count = soundvolumes.Used(); i < count; ++i) {
        CSoundVolume *volume = soundvolumes[i];
        volume->CleanupSoundStructure();
    }
}
}

namespace NRadEngine {
CSoundStructure* StructureQuery(const SStructureShape* shapes, unsigned __int64 count, const C3Vector& point) {
    for (unsigned __int64 i = 0; i < count; ++i) {
        const auto& shape = shapes[i];
        C3Vector v = shape.obb.center - point;
        if (v.x*v.x + v.y*v.y + v.z*v.z > shape.radius2) continue;
        if (shape.type == 1 || shape.obb.Encloses(point)) return shape.structure;
    }
    return nullptr;
}
}

namespace NRadEngine {
inline CSoundStructure *CSoundObject::GetSoundStructurePrev() { return soundstructureprev.Instance(); }
inline void CSoundObject::SetSoundStructure(CSoundStructure *structure) { soundstructure = structure; }
void CSoundPlayer::CheckSoundStructuresCollision() {
    const unsigned __int64 numemitters = emitters.Used();
    const unsigned __int64 numlocators = locators.Used();
    const unsigned __int64 numportals = soundportals.Used();
    const unsigned __int64 numvolumes = soundvolumes.Used();
    unsigned __int64 numshapes = numportals;
    for (unsigned __int64 i = 0; i < numvolumes; ++i)
        numshapes += soundvolumes[i]->ShapeInfo().Used();
    CThreadData<CStackAllocator, 0> alloc;
    SStructureShape *shapes = nullptr;
    if (numshapes > 0)
        shapes = (SStructureShape *)alloc->DirectAlloc(numshapes * sizeof(SStructureShape), 0);
    for (unsigned __int64 i = 0; i < numportals; ++i) {
        CSoundPortal *portal = soundportals[i];
        portal->CalculateLevelOffset();
        SStructureShape &shape = shapes[i];
        shape.obb = portal->GetOBB();
        shape.obb.Translate(portal->GetLevelOffset());
        shape.type = 0;
        shape.structure = portal;
        shape.radius2 = shape.obb.HalfDims().SquaredMag();
    }
    unsigned __int64 shapeidx = numportals;
    for (unsigned __int64 i = 0; i < numvolumes; ++i) {
        CSoundVolume *volume = soundvolumes[i];
        volume->CalculateLevelOffset();
        const CTable<SSoundShapeData> &shapeinfo = volume->ShapeInfo();
        for (unsigned __int64 j = 0, jused = shapeinfo.Used(); j < jused; ++j) {
            const SSoundShapeData &data = shapeinfo[j];
            SStructureShape &shape = shapes[shapeidx++];
            shape.structure = volume;
            shape.obb = COBB(data.position + volume->GetLevelOffset(), data.orientation, data.scale);
            shape.type = (unsigned int)data.shapetype;
            if (data.shapetype == 0)
                shape.radius2 = shape.obb.HalfDims().SquaredMag();
            else
                shape.radius2 = data.scale.z * data.scale.z;
        }
    }
    for (unsigned __int64 i = 0; i < numlocators; ++i) {
        CSoundListenerLocator *locator = locators[i];
        if (locator->IsStatic() && locator->GetSoundStructurePrev())
            continue;
        locator->UpdateNodePosition();
        CSoundStructure *structure = StructureQuery(shapes, numshapes, locator->GetPosition());
        if (structure) {
            locator->SetSoundStructure(structure);
            structure->AddSoundObject(locator);
        }
    }
    for (unsigned __int64 i = 0; i < numemitters; ++i) {
        CSoundEmitter *emitter = emitters[i];
        if (emitter->IsStatic() && emitter->GetSoundStructurePrev())
            continue;
        emitter->UpdateNodePosition();
        CSoundStructure *structure = StructureQuery(shapes, numshapes, emitter->GetPosition());
        if (structure) {
            emitter->SetSoundStructure(structure);
            structure->AddSoundObject(emitter);
        }
    }
    if (shapes)
        alloc->DirectFree((const char *)shapes, 0);
}
}

namespace NRadEngine {
void CSoundPlayer::UpdateSoundStructures() {
    const unsigned __int64 numvolumes = soundvolumes.Used();
    for (unsigned __int64 i = 0; i < numvolumes; ++i) {
        CSoundVolume *volume = soundvolumes[i];
        volume->Update();
    }
    const unsigned __int64 numportals = soundportals.Used();
    for (unsigned __int64 i = 0; i < numportals; ++i) {
        CSoundPortal *portal = soundportals[i];
        portal->Update();
    }
}
}

namespace NRadEngine {
unsigned int CSoundPlayer::GetAmbientEmitter(CSoundSymbol soundname, CSoundEmitter *&emitter) {
    for (unsigned __int64 i = 0; i < 8; ++i) {
        CSoundEmitter *ambientemitter = ambientemitters[i]->emitter;
        if (ambientemitter->IsPlaying(soundname)) {
            emitter = ambientemitter;
            return 1;
        }
    }
    for (unsigned __int64 i = 0; i < 8; ++i) {
        CSoundEmitter *ambientemitter = ambientemitters[i]->emitter;
        if (!ambientemitter->SoundCount()) {
            emitter = ambientemitter;
            return 0;
        }
    }
    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Not enough ambient emitters... Please alert the sound team."); } while (0);
    emitter = nullptr;
    return 0;
}
}

namespace NRadEngine {
void CSoundPlayer::SetOverrideSwitchesOnEmitters(CSoundVolume* volume) {
    if (!volume)
        return;
    const unsigned __int64 emittercount = emitters.Used();
    for (unsigned __int64 i = 0; i < emittercount; ++i)
        volume->SetSwitches(emitters[i], 1);
    const unsigned __int64 ambientemittercount = ambientemitters.Used();
    for (unsigned __int64 i = 0; i < ambientemittercount; ++i)
        volume->SetSwitches(ambientemitters[i]->emitter, 1);
}
}

namespace NRadEngine {
void CSoundPlayer::SetPortalProgressionOnEmitters(float progression) {
    const unsigned __int64 emittercount = emitters.Used();
    for (unsigned __int64 i = 0; i < emittercount; ++i) {
        CSoundEmitter* emitter = emitters[i];
        if (emitter->NeedsToOverride(SSoundGameSyncs::kEnvironmentSwitch))
            emitter->SetParameter(SSoundGameSyncs::kPortalProgression, progression, 0.0f);
    }
    const unsigned __int64 ambientemittercount = ambientemitters.Used();
    for (unsigned __int64 i = 0; i < ambientemittercount; ++i) {
        CSoundEmitter* emitter = ambientemitters[i]->emitter;
        if (emitter->NeedsToOverride(SSoundGameSyncs::kEnvironmentSwitch))
            emitter->SetParameter(SSoundGameSyncs::kPortalProgression, progression, 0.0f);
    }
}
}

namespace NRadEngine {
unsigned int CSoundPlayer::StaticRaycast(const CRay &ray, SBVHHit &hitdata, CCachedTarget<CLevel> &hitlevel, float maxdist) {
    RAD_ASSERT(ray.dir.IsUnit());
    float closest = maxdist;
    SBVHHit localhitdata;
    for (unsigned __int64 i = 0; i < levels.Used(); ++i) {
        if (!levels[i].level.Valid())
            continue;
        CLevel *level = levels[i].level.Instance();
        CRay localray = ray;
        const CTransfQ leveltrans = CNode3D::ComputeWorldToLocalTransfQ(level);
        localray.origin = localray.origin * leveltrans;
        localray.dir = localray.dir * leveltrans.R();
        if (level->Scene()->BVHTree().Intersect(localray, localhitdata) && localhitdata.t < closest) {
            hitdata = localhitdata;
            hitlevel = CCachedTarget<CLevel>(level);
            closest = localhitdata.t;
        }
    }
    if (closest < maxdist)
        return 1;
    hitdata.userdata.Invalidate();
    return 0;
}
}

namespace NRadEngine {
::NRadEngine::CFactoryInstaller<::NRadEngine::CSound,::NRadEngine::CFactory> * CSoundPlayer::sound3dfactory;
::NRadEngine::CFactoryInstaller<::NRadEngine::CSoundEmitter,::NRadEngine::CFactory> * CSoundPlayer::soundemitterfactory;
::NRadEngine::CFactoryInstaller<::NRadEngine::CSoundListener,::NRadEngine::CFactory> * CSoundPlayer::soundlistenerfactory;
::NRadEngine::CFactoryInstaller<::NRadEngine::CSoundListenerLocator,::NRadEngine::CFactory> * CSoundPlayer::soundlistenerlocatorfactory;
::NRadEngine::CFactoryInstaller<::NRadEngine::CSoundVolume,::NRadEngine::CFactory> * CSoundPlayer::soundvolumefactory;
::NRadEngine::CFactoryInstaller<::NRadEngine::CSoundPortal,::NRadEngine::CFactory> * CSoundPlayer::soundportalfactory;
::NRadEngine::CFactoryInstaller<::NRadEngine::CSoundPlayer,::NRadEngine::CFactory> * CSoundPlayer::soundplayerfactory;
::NRadEngine::CFactoryInstaller<::NRadEngine::CAudioInputCallbackRegistry,::NRadEngine::CFactory> * CSoundPlayer::audioinputcbregfactory;
::NRadEngine::CAudioShapeFactories * CSoundPlayer::audioshapefactories;
}
