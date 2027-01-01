#include "engine/libs/audio/csoundvolume.h"
#include "engine/libs/presence/cpresencereg.h"
#include "engine/libs/audio/csoundportal.h"
#include "audio/csoundvolume.h"
#include "essentials/cmemorycontext.h"
#include "presence/cpresencetagged.h"
#include "audio/csoundstructure.h"
#include "audio/soundtypes.h"
#include "gs/cgsceneresource.h"
#include "nodes/cnode3d.h"
#include "audio/csoundlistenerlocator.h"
#include "audio/csoundobject.h"
#include "audio/csoundemitter.h"
#include "audio/soundgamesyncs.h"
#include "engine/libs/audio/csoundemitter.h"
#include "engine/libs/audio/soundgamesyncs.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/audio/csoundplayer.h"
#include "engine/libs/audio/csound.h"
#include "engine/libs/engine/cengine.h"
namespace NRadEngine {
inline void CSoundObject::SetSoundStructure(CSoundStructure *structure) { soundstructure = structure; }
inline CSoundStructure *CSoundObject::GetSoundStructurePrev() { return soundstructureprev.Instance(); }
}

namespace NRadEngine {
NRadEngine::CSoundVolume::CSoundVolume(const NRadEngine::CPresenceTaggedInit &init)
    : NRadEngine::CSoundStructure(init)
    , ambientinfo(NRadEngine::CMemParmsT<unsigned __int64>(0, 0x20, NRadEngine::CMemoryContext::CurrentPtr()))
    , reverbinfo(NRadEngine::CMemParmsT<unsigned __int64>(0, 0x20, NRadEngine::CMemoryContext::CurrentPtr()))
    , switchinfo(NRadEngine::CMemParmsT<unsigned __int64>(0, 0x20, NRadEngine::CMemoryContext::CurrentPtr()))
    , shapeinfo(NRadEngine::CMemParmsT<unsigned __int64>(0, 0x20, NRadEngine::CMemoryContext::CurrentPtr()))
    , adjacentinfo(NRadEngine::CMemParmsT<unsigned __int64>(0, 0x20, NRadEngine::CMemoryContext::CurrentPtr()))
{
    priority = -1;
    portalprogression = 0.0f;
}
}

namespace NRadEngine {
CSoundVolume::~CSoundVolume()
{
}
}

namespace NRadEngine {
void CSoundVolume::Update() {
    CalculateLevelOffset();
    unsigned __int64 numsoundobjects = soundobjects.Used();
    for (unsigned __int64 i = 0; i < numsoundobjects; ++i) {
        CSoundObject *object = soundobjects[i].Instance();
        if (object->IsType<CSoundListenerLocator>()) {
            if (object->EnteredVolume()) {
                if (object->InPortalPrev()) {
                    CSoundPortal *objprevportal = static_cast<CSoundPortal *>(object->GetSoundStructurePrev());
                    CSoundVolume *prevvol1 = objprevportal ? objprevportal->GetVolume1() : 0;
                    CSoundVolume *prevvol2 = objprevportal ? objprevportal->GetVolume2() : 0;
                    unsigned __int64 volumeidx = (unsigned __int64)-1;
                    unsigned __int64 portalidx = (unsigned __int64)-1;
                    if (IsConnectingPortal(objprevportal, volumeidx, portalidx)) {
                        if (this == prevvol1) {
                            if (prevvol2)
                                prevvol2->StopAmbientSounds();
                            objprevportal->InterpolatePortalVolume(0.0f);
                        } else if (this == prevvol2) {
                            if (prevvol1)
                                prevvol1->StopAmbientSounds();
                            objprevportal->InterpolatePortalVolume(1.0f);
                        }
                    } else {
                        if (prevvol1)
                            prevvol1->StopAmbientSounds();
                        if (prevvol2)
                            prevvol2->StopAmbientSounds();
                        PlayAmbientSounds();
                    }
                } else {
                    CSoundVolume *objprevvol = static_cast<CSoundVolume *>(object->GetSoundStructurePrev());
                    if (objprevvol)
                        objprevvol->StopAmbientSounds();
                    PlayAmbientSounds();
                }
                BlendAmbientSounds(1.0f);
            }
            unsigned __int64 numadjacentinfo = adjacentinfo.Used();
            for (unsigned __int64 j = 0; j < numadjacentinfo; ++j) {
                SSoundVolumeAdjacentInfo &info = adjacentinfo[j];
                if (!info.volume.Valid())
                    continue;
                unsigned __int64 numportals = info.portals.Used();
                for (unsigned __int64 k = 0; k < numportals; ++k) {
                    if (!info.portals[k].Valid())
                        continue;
                    CSoundPortal *portal = info.portals[k].Instance();
                    C3Vector mid = portal->GetOBB().Center() + portal->GetLevelOffset();
                    C3Vector listenertomid = mid - object->GetPosition();
                    info.volume->RotateEmitters(mid, listenertomid);
                }
            }
            CSoundPlayer *soundplayer = CGlobal<CEngine>::Instance()->SoundSystem();
            if (soundplayer) {
                soundplayer->SetOverrideSwitchesOnEmitters(this);
                soundplayer->SetPortalProgressionOnEmitters(portalprogression);
            }
        } else if (object->IsType<CSoundEmitter>()) {
            CSoundEmitter *emitter = static_cast<CSoundEmitter *>(object);
            if (object->EnteredVolume()) {
                SetSwitches(emitter, 0);
                emitter->ResetAuxSendValues();
                SetReverbBusses(emitter, 0, 1.0f);
                emitter->SetParameter(SSoundGameSyncs::kPortalProgression, GetPortalProgression(), 0.0f);
            }
        }
    }
}
}

namespace NRadEngine {
void CSoundVolume::Shutdown() {
    CSoundStructure::Shutdown();
    StopAmbientSounds();
    unsigned __int64 count = adjacentinfo.Used();
    for (unsigned __int64 i = 0; i < count; ++i) {
        SSoundVolumeAdjacentInfo &info = adjacentinfo[i];
        if (info.volume.Valid()) {
            info.volume->RemoveAdjacentInfo(this);
        }
        unsigned __int64 portalcount = info.portals.Used();
        for (unsigned __int64 j = 0; j < portalcount; ++j) {
            if (info.portals[j].Valid()) {
                CSoundPortal *portal = info.portals[j].Instance();
                if (portal->volume1.Instance() == this) {
                    portal->ConnectVolume1(0);
                } else if (portal->volume2.Instance() == this) {
                    portal->ConnectVolume2(0);
                }
            }
        }
    }
}
}

namespace NRadEngine {
void CSoundVolume::RemoveSoundObject(CSoundObject *object)
{
    unsigned __int64 numsoundobjects = soundobjects.Used();
    for (unsigned __int64 i = 0; i < numsoundobjects; i++) {
        if (soundobjects[i].Instance() == object) {
            void (CTableXT<CCachedTarget<CSoundObject>>::*remove)(unsigned __int64, unsigned __int64) =
                &CTableXT<CCachedTarget<CSoundObject>>::Remove;
            (soundobjects.*remove)(i, 1);
            if (object->IsA(RAD_SYM("CNode3D"), RAD_SYM("CSoundListenerLocator")))
                StopAmbientSounds();
            break;
        }
    }
}
}

namespace NRadEngine {
void CSoundVolume::Setup(const SGSoundVolumeData &data) {
    name = data.name;
    priority = data.priority;
    portalprogression = data.portalprogression;
    ambientinfo.Reset();
    unsigned __int64 ambientcount = data.ambient.Used();
    ambientinfo.Grow(SSoundAmbientInfo(), ambientcount);
    for (unsigned __int64 i = 0; i < ambientcount; ++i) {
        const SAmbientInfo &ambientdata = data.ambient[i];
        SSoundAmbientInfo &info = ambientinfo[i];
        info.ambient = ambientdata.sound;
        info.quadambientvolume = ambientdata.quadambientvolume;
        info.overrideswitches.Reset();
        unsigned __int64 overridecount = ambientdata.overrideswitches.Used();
        info.overrideswitches.Grow(SSoundSwitch(), overridecount);
        for (unsigned __int64 j = 0; j < overridecount; ++j) {
            CSoundSymbol dataoverrideinfo = ambientdata.overrideswitches[j];
            SSoundSwitch &overrideinfo = info.overrideswitches[j];
            overrideinfo.group = dataoverrideinfo;
        }
    }
    reverbinfo.Reset();
    unsigned __int64 reverbcount = data.reverb.Used();
    reverbinfo.Grow(SSoundAuxSend(), reverbcount);
    for (unsigned __int64 i = 0; i < reverbcount; ++i) {
        const SReverbBusInfo &reverbdata = data.reverb[i];
        SSoundAuxSend &info = reverbinfo[i];
        info.bus = reverbdata.bus;
        info.controlvalue = reverbdata.controlvalue;
    }
    switchinfo.Reset();
    unsigned __int64 switchcount = data.switches.Used();
    switchinfo.Grow(SSoundSwitch(), switchcount);
    for (unsigned __int64 i = 0; i < switchcount; ++i) {
        const SSoundSwitchData &switchdata = data.switches[i];
        SSoundSwitch &info = switchinfo[i];
        info.group = switchdata.switchname;
        info.value = switchdata.switchvalue;
    }
    shapeinfo.Reset();
    unsigned __int64 shapecount = data.volumes.Used();
    shapeinfo.Grow(SSoundShapeData(), shapecount);
    for (unsigned __int64 i = 0; i < shapecount; ++i) {
        const SSoundShapeData &shapedata = data.volumes[i];
        SSoundShapeData &info = shapeinfo[i];
        info = shapedata;
    }
}
}

void NRadEngine::CSoundVolume::AddAdjacentInfo(::NRadEngine::SSoundVolumeAdjacentInfo &a0) { adjacentinfo.Grow(a0); }

namespace NRadEngine {
void CSoundVolume::RemoveAdjacentInfo(CSoundVolume *volume) {
    unsigned __int64 count = adjacentinfo.Used();
    for (unsigned __int64 i = 0; i < count; ++i) {
        SSoundVolumeAdjacentInfo &info = adjacentinfo[i];
        if (info.volume.Valid() && info.volume.Instance() == volume) {
            adjacentinfo.Remove(i, 1);
            break;
        }
    }
}
}

namespace NRadEngine {
unsigned int CSoundVolume::IsConnectingPortal(CSoundPortal *portal, unsigned __int64 &volumeidx, unsigned __int64 &portalidx) {
    unsigned __int64 numadjacentinfo = adjacentinfo.Used();
    for (unsigned __int64 i = 0; i < numadjacentinfo; ++i) {
        SSoundVolumeAdjacentInfo &info = adjacentinfo[i];
        unsigned __int64 numportals = info.portals.Used();
        for (unsigned __int64 j = 0; j < numportals; ++j) {
            if (portal == info.portals[j].Instance()) {
                volumeidx = i;
                portalidx = j;
                return 1;
            }
        }
    }
    volumeidx = (unsigned __int64)-1;
    portalidx = (unsigned __int64)-1;
    return 0;
}
}

namespace NRadEngine {
unsigned int CSoundVolume::IsAdjacentVolume(CSoundVolume *volume, unsigned __int64 &infoindex)
{
    const unsigned __int64 numadjacent = adjacentinfo.Used();
    for (unsigned __int64 i = 0; i < numadjacent; ++i) {
        const SSoundVolumeAdjacentInfo &info = adjacentinfo[i];
        if (volume == info.volume.Instance()) {
            infoindex = i;
            return 1;
        }
    }
    infoindex = (unsigned __int64)-1;
    return 0;
}
}

namespace NRadEngine {
void CSoundVolume::PlayAmbientSounds() {
    CSoundPlayer *soundplayer = CGlobal<CEngine>::Instance()->SoundSystem();
    if (soundplayer) {
        unsigned __int64 numambientinfo = ambientinfo.Used();
        for (unsigned __int64 i = 0; i < numambientinfo; ++i) {
            SSoundAmbientInfo &info = ambientinfo[i];
            unsigned int playing = soundplayer->GetAmbientEmitter(info.ambient, info.emitter);
            if (info.emitter) {
                if (playing) {
                    info.emitter->SetFixedVolume(1.0f, 1);
                    continue;
                }
                SSoundHandle *handle = info.emitter->CreateSound(info.ambient, 1);
                handle->sound->Play(0.0f, 1, 0, 0);
                info.emitter->SetSoundStructure(this);
                info.emitter->ClearOverrideSwitches();
                info.emitter->SetParameter(SSoundGameSyncs::kQuadAmbientVolume, info.quadambientvolume, 0.0f);
                unsigned __int64 numoverrideswitches = info.overrideswitches.Used();
                for (unsigned __int64 j = 0; j < numoverrideswitches; ++j)
                    info.emitter->AddOverrideSwitch(info.overrideswitches[j].group);
            }
        }
    }
}
}

namespace NRadEngine {
void CSoundVolume::StopAmbientSounds() {
    unsigned __int64 numambientinfo = ambientinfo.Used();
    for (unsigned __int64 i = 0; i < numambientinfo; ++i) {
        SSoundAmbientInfo &info = ambientinfo[i];
        if (!info.emitter)
            continue;
        if (info.emitter->FixedVolume()) {
            info.emitter->SetFixedVolume(1.0f, 0);
            info.emitter = 0;
            continue;
        }
        info.emitter->DestroyAllSounds();
        info.emitter->SetSoundStructure(0);
        info.emitter->ClearOverrideSwitches();
        info.emitter->SetVolume(0.0f);
        info.emitter = 0;
    }
}
}

namespace NRadEngine {
void NRadEngine::CSoundVolume::BlendAmbientSounds(float t)
{
    unsigned __int64 numambientinfo = ambientinfo.Used();
    for (unsigned __int64 i = 0; i < numambientinfo; ++i)
    {
        NRadEngine::SSoundAmbientInfo &info = ambientinfo[i];
        if (!info.emitter)
            continue;
        if (info.emitter->FixedVolume())
            continue;
        info.emitter->SetVolume(t);
    }
}
}

namespace NRadEngine {
void CSoundVolume::InterpolateEmitters(C3Vector &mid, C3Vector &portaldir, float t) {
    unsigned __int64 numsoundobjects = soundobjects.Used();
    for (unsigned __int64 i = 0; i < numsoundobjects; ++i) {
        CSoundObject *object = soundobjects[i].Instance();
        if (!object->IsType<CSoundEmitter>())
            continue;
        CSoundEmitter *emitter = static_cast<CSoundEmitter *>(object);
        if (!emitter->GetInterpolate())
            continue;
        if (emitter->CanSkipSoundStructureInterpolation())
            continue;
        const C3Vector &pos = emitter->GetPosition();
        C3Vector midtoemitter = pos - mid;
        float mag = midtoemitter.Mag();
        C3Vector interpolatestart = mid + portaldir.Normalized() * mag;
        float _t = (1.0f - emitter->GetPortalInfluence()) + emitter->GetPortalInfluence() * t;
        C3Vector simulatedpos = (1.0f - _t) * interpolatestart + _t * pos;
        C3Vector interpolatedpos = mid + (simulatedpos - mid).Normalized() * mag;
        C3Vector info;
        info = interpolatedpos;
        emitter->SetInterpolated(1);
        emitter->AddInterpolatedPosition(info);
    }
}
}

namespace NRadEngine {
void CSoundVolume::RotateEmitters(C3Vector &portalpos, C3Vector &dir) {
    dir.Normalize();
    unsigned __int64 numsoundobjects = soundobjects.Used();
    for (unsigned __int64 i = 0; i < numsoundobjects; ++i) {
        CSoundObject *object = soundobjects[i].Instance();
        if (!object->IsType<CSoundEmitter>())
            continue;
        CSoundEmitter *emitter = static_cast<CSoundEmitter *>(object);
        if (!emitter->GetInterpolate())
            continue;
        if (emitter->CanSkipSoundStructureInterpolation())
            continue;
        C3Vector pos = emitter->GetPosition();
        float mag = (pos - portalpos).Mag();
        float t = 1.0f - emitter->GetPortalInfluence();
        C3Vector projected = portalpos + dir * mag;
        C3Vector newpos = (1.0f - t) * projected + t * pos;
        C3Vector info = portalpos + (newpos - portalpos).Normalized() * mag;
        emitter->SetInterpolated(1);
        emitter->AddInterpolatedPosition(info);
    }
}
}

namespace NRadEngine {
void CSoundVolume::SetSwitches(CSoundEmitter *emitter, unsigned int overriding) {
    unsigned __int64 numswitchinfo = switchinfo.Used();
    for (unsigned __int64 i = 0; i < numswitchinfo; ++i) {
        SSoundSwitch &info = switchinfo[i];
        if (!overriding && !emitter->NeedsToOverride(info.group))
            emitter->SetSwitch(info.group, info.value);
        else if (overriding && emitter->NeedsToOverride(info.group))
            emitter->SetSwitch(info.group, info.value);
    }
}
}

namespace NRadEngine {
void CSoundVolume::SetReverbBusses(CSoundEmitter *emitter, unsigned int fading, float fade) {
    const unsigned __int64 numsends = reverbinfo.Used();
    if (!fading) {
        if (numsends > 0)
            emitter->SetAuxSendValues(reverbinfo, 0);
        else
            emitter->ResetAuxSendValues();
    } else {
        for (unsigned __int64 i = 0; i < numsends; ++i) {
            SSoundAuxSend &send = reverbinfo[i];
            send.blendedcontrolvalue = send.controlvalue * (1.0f - fade);
        }
        emitter->SetAuxSendValues(reverbinfo, 1);
    }
}
}

namespace NRadEngine {
void CSoundVolume::SetPortalVolume(float volume, float fadein) {
    unsigned __int64 numsoundobjects = soundobjects.Used();
    for (unsigned __int64 i = 0; i < numsoundobjects; ++i) {
        CSoundObject *object = soundobjects[i].cache;
        if (object->IsA(RAD_SYM("CNode3D"), RAD_SYM("CSoundEmitter"))) {
            static_cast<CSoundEmitter *>(object)->SetParameter(SSoundGameSyncs::kPortalVolume, volume, fadein);
        }
    }
}
}

namespace NRadEngine {
void CSoundVolume::PrintDebugInfo() {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "        Name: %s", name.String()); } while (0);
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "        Priority: %d", priority); } while (0);
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "        Ambient Info:"); } while (0);
    unsigned __int64 numambientinfo = ambientinfo.Used();
    for (unsigned __int64 i = 0; i < numambientinfo; ++i) {
        SSoundAmbientInfo &info = ambientinfo[i];
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "            Ambient %llu:", i); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "                Name: %s", info.ambient.String()); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "                Override Switches:"); } while (0);
        unsigned __int64 numoverrides = info.overrideswitches.Used();
        for (unsigned __int64 j = 0; j < numoverrides; ++j) {
            SSoundSwitch &overrideinfo = info.overrideswitches[j];
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "                    %s", overrideinfo.group.String()); } while (0);
        }
    }
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "        Reverb Info:"); } while (0);
    unsigned __int64 numreverbinfo = reverbinfo.Used();
    for (unsigned __int64 i = 0; i < numreverbinfo; ++i) {
        SSoundAuxSend &info = reverbinfo[i];
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "            Aux Send %llu:", i); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "                Bus: %s", info.bus.String()); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "                Control Value: %f", info.controlvalue); } while (0);
    }
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "        Sound Switch Info:"); } while (0);
    unsigned __int64 numswitchinfo = switchinfo.Used();
    for (unsigned __int64 i = 0; i < numswitchinfo; ++i) {
        SSoundSwitch &info = switchinfo[i];
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "            Switch %llu:", i); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "                Group: %s", info.group.String()); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "                Value: %s", info.value.String()); } while (0);
    }
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "        Adjacent Volumes:"); } while (0);
    unsigned __int64 numadjacentinfo = adjacentinfo.Used();
    for (unsigned __int64 i = 0; i < numadjacentinfo; ++i) {
        SSoundVolumeAdjacentInfo &info = adjacentinfo[i];
        if (info.volume.Valid()) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "            Volume %llu:", i); } while (0);
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "                Name: %s", info.volume->GetName().String()); } while (0);
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "                Connected By Portal(s):"); } while (0);
            unsigned __int64 numportals = info.portals.Used();
            for (unsigned __int64 j = 0; j < numportals; ++j) {
                if (info.portals[j].Valid()) {
                    CSoundPortal *portal = info.portals[j].Instance();
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "                    %s", portal->GetName().String()); } while (0);
                }
            }
        }
    }
    CSoundStructure::PrintDebugInfo();
}
}
