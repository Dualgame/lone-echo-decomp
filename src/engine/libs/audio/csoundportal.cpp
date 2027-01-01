#include "audio/csoundportal.h"
#include "gs/cgsceneresource.h"
#include "error/errormacros.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/audio/csoundportal.h"
#include "engine/libs/audio/csoundvolume.h"
#include "engine/libs/presence/cpresencereg.h"
#include "engine/libs/audio/csoundlistenerlocator.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/audio/csoundemitter.h"
#include "engine/libs/audio/csoundplayer.h"
#include "engine/libs/audio/soundgamesyncs.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/logging/writelog.h"
#include "engine/libs/numerics/cmath.h"

namespace NRadEngine {
CSoundPortal::CSoundPortal(const CPresenceTaggedInit &data)
    : CSoundStructure(data) {
    percentage1 = 0.0f;
    percentage2 = 0.0f;
    volume1name = kEmptySymbol;
    volume2name = kEmptySymbol;
    volume1 = CCachedTarget<CSoundVolume>(0);
    volume2 = CCachedTarget<CSoundVolume>(0);
}
}

namespace NRadEngine {
CSoundPortal::~CSoundPortal()
{
}
}

namespace NRadEngine {
inline CSoundStructure *CSoundObject::GetSoundStructurePrev() { return soundstructureprev.Instance(); }
void CSoundPortal::Update() {
    CalculateLevelOffset();
    const C3Vector &leveloffset = GetLevelOffset();
    C3Vector portalstart = C3Vector::unitz * obb.HalfDims().z * obb.Orientation() + (obb.Center() + leveloffset);
    C3Vector portalend = -C3Vector::unitz * obb.HalfDims().z * obb.Orientation() + (obb.Center() + leveloffset);
    C3Vector portaldir = portalend - portalstart;
    const unsigned __int64 numsoundobjects = soundobjects.Used();
    unsigned int volume1valid = volume1.Valid();
    unsigned int volume2valid = volume2.Valid();
    for (unsigned __int64 i = 0; i < numsoundobjects; ++i) {
        CSoundObject *object = soundobjects[i].Instance();
        object->UpdateNodePosition();
        float progression = CalculatePortalProgression(portaldir, portalstart, object->GetPosition());
        if (object->IsType<CSoundListenerLocator>()) {
            if (object->EnteredPortal()) {
                if (!object->InPortalPrev()) {
                    CSoundVolume *objprevvol = static_cast<CSoundVolume *>(object->GetSoundStructurePrev());
                    CSoundVolume *vol1 = volume1.Instance();
                    CSoundVolume *vol2 = volume2.Instance();
                    if (objprevvol && objprevvol != vol1 && objprevvol != vol2) {
                        objprevvol->StopAmbientSounds();
                    }
                    if (volume1valid && volume2valid) {
                        if (objprevvol == vol1) {
                            volume2->PlayAmbientSounds();
                        } else if (objprevvol == vol2) {
                            volume1->PlayAmbientSounds();
                        } else {
                            volume1->PlayAmbientSounds();
                            volume2->PlayAmbientSounds();
                        }
                    } else {
                        if (volume1valid) {
                            volume1->PlayAmbientSounds();
                        }
                        if (volume2valid) {
                            volume2->PlayAmbientSounds();
                        }
                    }
                } else {
                    CSoundPortal *objprevportal = static_cast<CSoundPortal *>(object->GetSoundStructurePrev());
                    if (!InPortalGroup(objprevportal)) {
                        CSoundVolume *othervolume1 = objprevportal->GetVolume1();
                        if (othervolume1) {
                            othervolume1->StopAmbientSounds();
                        }
                        CSoundVolume *othervolume2 = objprevportal->GetVolume2();
                        if (othervolume2) {
                            othervolume2->StopAmbientSounds();
                        }
                        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Entered a portal from a non-grouped portal... Please alert the sound team."); } while (0);
                    }
                    if (volume1valid) {
                        volume1->PlayAmbientSounds();
                    }
                    if (volume2valid) {
                        volume2->PlayAmbientSounds();
                    }
                }
            }
            if (volume1valid) {
                volume1->BlendAmbientSounds(BlendWithQuantizer(1.0f - progression, volume1ambienttransition));
            }
            if (volume2valid) {
                volume2->BlendAmbientSounds(BlendWithQuantizer(progression, volume2ambienttransition));
            }
            InterpolatePortalVolume(progression);
            unsigned __int64 numportals = portals.Used();
            for (unsigned __int64 j = 0; j < numportals; ++j) {
                if (!portals[j].Valid()) {
                    continue;
                }
                CSoundPortal *portal = portals[j].Instance();
                COBB &portalobb = portal->GetOBB();
                const C3Vector &portaloffset = GetLevelOffset();
                C3Vector mid = portalobb.Center() + portaloffset;
                C3Vector portaldir1(0.0f, 0.0f, portalobb.HalfDims().z);
                C3Vector portaldir2(0.0f, 0.0f, -portalobb.HalfDims().z);
                portaldir1 = portaldir1 * portalobb.Orientation();
                portaldir2 = portaldir2 * portalobb.Orientation();
                if (portal->GetVolume1()) {
                    portal->GetVolume1()->InterpolateEmitters(mid, portaldir1, BlendWithQuantizer(1.0f - progression, volume13dtransition));
                }
                if (portal->GetVolume2()) {
                    portal->GetVolume2()->InterpolateEmitters(mid, portaldir2, BlendWithQuantizer(progression, volume23dtransition));
                }
            }
            CSoundPlayer *soundplayer = CGlobal<CEngine, 0>::Instance()->SoundSystem();
            if (soundplayer) {
                if (progression < 0.5f) {
                    soundplayer->SetOverrideSwitchesOnEmitters(volume1.Instance());
                } else {
                    soundplayer->SetOverrideSwitchesOnEmitters(volume2.Instance());
                }
                if (volume1valid && volume2valid) {
                    float portalprogression = progression * volume2->GetPortalProgression() + (1.0f - progression) * volume1->GetPortalProgression();
                    soundplayer->SetPortalProgressionOnEmitters(portalprogression);
                }
            }
        } else if (object->IsType<CSoundEmitter>()) {
            CSoundEmitter *emitter = static_cast<CSoundEmitter *>(object);
            if (progression < 0.5f && volume1valid) {
                volume1->SetSwitches(emitter, 0);
            } else if (volume2valid) {
                volume2->SetSwitches(emitter, 0);
            }
            if (!emitter->NeedsToOverride(SSoundGameSyncs::kEnvironmentSwitch)) {
                if (volume1valid && volume2valid) {
                    float portalprogression = progression * volume2->GetPortalProgression() + (1.0f - progression) * volume1->GetPortalProgression();
                    emitter->SetParameter(SSoundGameSyncs::kPortalProgression, portalprogression, 0.0f);
                }
            }
            if (volume1valid && volume2valid && volume1->ReverbInfoCount() + volume2->ReverbInfoCount() == 0) {
                emitter->ResetAuxSendValues();
            } else {
                if (volume1valid) {
                    volume1->SetReverbBusses(emitter, 1, BlendWithQuantizer(progression, volume13dtransition));
                }
                if (volume2valid) {
                    volume2->SetReverbBusses(emitter, 1, BlendWithQuantizer(1.0f - progression, volume23dtransition));
                }
            }
        }
    }
}
}

namespace NRadEngine {
void CSoundPortal::Shutdown() {
    CSoundStructure::Shutdown();
    if (volume1.Valid()) {
        volume1->RemoveAdjacentInfo(volume2.Instance());
    }
    if (volume2.Valid()) {
        volume2->RemoveAdjacentInfo(volume1.Instance());
    }
    volume1 = CCachedTarget<CSoundVolume>(0);
    volume2 = CCachedTarget<CSoundVolume>(0);
    unsigned __int64 count = portals.Used();
    for (unsigned __int64 i = 0; i < count; ++i) {
        if (portals[i].Valid()) {
            CSoundPortal *portal = portals[i].Instance();
            if (portal != this) {
                portal->RemovePortal(this);
            }
        }
    }
    OutputError(volume1ambienttransition.UnloadAndShutdown(), NWriteLog::eError);
    OutputError(volume2ambienttransition.UnloadAndShutdown(), NWriteLog::eError);
    OutputError(volume13dtransition.UnloadAndShutdown(), NWriteLog::eError);
    OutputError(volume23dtransition.UnloadAndShutdown(), NWriteLog::eError);
}
}

namespace NRadEngine {
void CSoundPortal::RemoveSoundObject(CSoundObject *object) {
    unsigned __int64 count = soundobjects.Used();
    for (unsigned __int64 i = 0; i < count; ++i) {
        if (soundobjects[i].Instance() == object) {
            soundobjects.Remove(i, 1);
            if (object->IsType<CSoundListenerLocator>()) {
                volume1->StopAmbientSounds();
                volume2->StopAmbientSounds();
            }
            break;
        }
    }
}
}

namespace NRadEngine {
void CSoundPortal::Setup(const SGSoundPortalData &data) {
    name = data.name;
    obb = data.obb;
    percentage1 = data.volume1percentage;
    percentage2 = data.volume2percentage;
    volume1name = data.volume1name;
    volume2name = data.volume2name;
    if (data.volume1ambienttransition != kEmptySymbol) {
        OutputError(volume1ambienttransition.LoadAndInit(data.volume1ambienttransition, 1), NWriteLog::eError);
    }
    if (data.volume2ambienttransition != kEmptySymbol) {
        OutputError(volume2ambienttransition.LoadAndInit(data.volume2ambienttransition, 1), NWriteLog::eError);
    }
    if (data.volume13dtransition != kEmptySymbol) {
        OutputError(volume13dtransition.LoadAndInit(data.volume13dtransition, 1), NWriteLog::eError);
    }
    if (data.volume23dtransition != kEmptySymbol) {
        OutputError(volume23dtransition.LoadAndInit(data.volume23dtransition, 1), NWriteLog::eError);
    }
}
}

namespace NRadEngine {
void CSoundPortal::ConnectVolume1(CSoundVolume *volume) { volume1 = CCachedTarget<CSoundVolume>(volume); }
void CSoundPortal::ConnectVolume2(CSoundVolume *volume) { volume2 = CCachedTarget<CSoundVolume>(volume); }
}

namespace NRadEngine {
void CSoundPortal::AddPortal(CSoundPortal *portal)
{
    portals.Grow(CCachedTarget<CSoundPortal>(portal));
}
}

namespace NRadEngine {
void CSoundPortal::RemovePortal(CSoundPortal *portal) {
    unsigned __int64 count = portals.Used();
    for (unsigned __int64 i = 0; i < count; ++i) {
        if (portals[i].Valid() && portals[i].Instance() == portal) {
            portals.Remove(i, 1);
            break;
        }
    }
}
}

namespace NRadEngine {
unsigned int CSoundPortal::InPortalGroup(CSoundPortal *portal) {
    unsigned __int64 numportals = portals.Used();
    for (unsigned __int64 i = 0; i < numportals; ++i) {
        if (portals[i].Instance() == portal) {
            return 1;
        }
    }
    return 0;
}
}

namespace NRadEngine {
void CSoundPortal::FillPortalGroup(SSoundVolumeAdjacentInfo &info) {
    unsigned __int64 count = portals.Used();
    for (unsigned __int64 i = 0; i < count; ++i) {
        CSoundPortal *portal = portals[i].Instance();
        info.portals.Grow(CCachedTarget<CSoundPortal>(portal));
    }
}
}

namespace NRadEngine {
void CSoundPortal::UpdateConnectionInPortalGroup(CSoundVolume *volume) {
    unsigned __int64 numportals = portals.Used();
    for (unsigned __int64 i = 0; i < numportals; ++i) {
        CSoundPortal *portal = portals[i].Instance();
        if (!portal->GetVolume1() && portal->GetVolume1Name() == volume->GetName()) {
            portal->ConnectVolume1(volume);
        } else if (!portal->GetVolume2() && portal->GetVolume2Name() == volume->GetName()) {
            portal->ConnectVolume2(volume);
        }
    }
}
}

namespace NRadEngine {
void CSoundPortal::InterpolatePortalVolume(float t) {
    float v1 = (1.0f - BlendWithQuantizer(t, volume1ambienttransition)) * 1.0f + BlendWithQuantizer(t, volume1ambienttransition) * percentage1;
    float v2 = BlendWithQuantizer(t, volume2ambienttransition) * 1.0f + (1.0f - BlendWithQuantizer(t, volume2ambienttransition)) * percentage2;
    if (volume1.Valid()) {
        volume1->SetPortalVolume(v1, 0.0f);
    }
    if (volume2.Valid()) {
        volume2->SetPortalVolume(v2, 0.0f);
    }
}
}

namespace NRadEngine {
float CSoundPortal::CalculatePortalProgression(const C3Vector &portaldir, const C3Vector &portalstart, const C3Vector &objectposition) {
    C3Vector objectdir = objectposition - portalstart;
    return CMath::Clamp<float>(objectdir.Dot(portaldir.Normalized()) / portaldir.Mag(), 0.0f, 1.0f);
}
}

namespace NRadEngine {
float CSoundPortal::BlendWithQuantizer(float t, CQuantizerInstance &quantizer) {
    if (quantizer.LoadedAndInitialized()) {
        return quantizer[t];
    }
    return t;
}
}
