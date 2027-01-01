#include "audio/csoundemitter.h"
#include "essentials/csymbol64.h"
#include "audio/csound.h"
#include "audio/csoundplayer.h"
#include "audio/symbols/csoundsymbol.h"
#include "engine/libs/audio/csound.h"
#include "engine/libs/audio/csoundplayer.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "audio/csoundobject.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"

#include "error/errormacros.h"
#include "engine/libs/audio/csoundlistenerlocator.h"
#include "engine/libs/audio/csoundportal.h"
#include "engine/libs/audio/csoundstructure.h"
#include "engine/libs/audio/csoundvolume.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/scene/cupdatelists.h"

namespace NRadEngine {
CSoundEmitter::CSoundEmitter(const CPresenceTaggedInit &init)
    : CSoundObject(init)
    , interpolatedpositions(CMemParmsT<unsigned __int64>(5, 0, CMemoryContext::CurrentPtr()))
    , sounds(CMemParmsT<unsigned __int64>(0x20, 0x20, CMemoryContext::CurrentPtr()))
    , overrideswitches(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    , switchvalues(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    , pad(0)
{
    soundplayer = 0;
    raycasthandle = 0;
    listenermask = 0xffffffff;
    pad = 0;
    flags.SetFlags(0);
    occlusion = 0.0f;
    obstruction = 0.0f;
    portalinfluence = 1.0f;
    reverbinfluence = 1.0f;
    objectid = 0xffffffff;
}
}

namespace NRadEngine {
CSoundEmitter::~CSoundEmitter()
{
    if (soundplayer)
        soundplayer->RemoveEmitter(this);
}
}

namespace NRadEngine {
void CSoundEmitter::Condemn() { Shutdown(); CSoundObject::Condemn(); }
}

namespace NRadEngine {
void CSoundEmitter::Initialize(const char *_name, unsigned int unmanaged, unsigned int _listenermask)
{
    CSoundObject::Initialize();

    flags.SetTo(4, unmanaged);
    flags.SetTo(8, 0);
    interpolate = 0;
    interpolated = 0;
    listenermask = _listenermask;
    if (_name)
        name = CSymbol64::CalculateSymbolValue(_name, kEmptySymbol, 0, -1, 1);
    portalinfluence = 1.0f;
    reverbinfluence = 1.0f;
}
}

namespace NRadEngine {
void CSoundEmitter::InitializeAs2D() { flags.SetFlags(0, 0); }
}

namespace NRadEngine {
void CSoundEmitter::Shutdown()
{
    CSoundObject::Shutdown();
    LinkToParent(0);
    SetT(C3Vector::zero);
    SetQ(CQuaternion());
    SetS(C3Vector::one);
    DestroyAllSounds();
    overrideswitches.RemoveAll();
    if (soundplayer)
        soundplayer->RemoveEmitter(this);
}
}

namespace NRadEngine {
void CSoundEmitter::Update()
{
    UpdateNodePosition();
    unsigned int playing = 0;
    unsigned __int64 i = 0;
    while (i < sounds.Used()) {
        CSound *sound = sounds[i]->sound;
        playing |= sound->Playing();
        if (sound->KillOnFinish() && sound->Stopped() && sound->HasBeenPlayed()) {
            soundplayer->DestroySound(sounds[i]);
            sounds.Remove(i, 1);
        } else {
            ++i;
        }
    }
}
}

namespace NRadEngine {
void CSoundEmitter::LinkToParent(CNode* p) { CNode3D::LinkToParent(p); if (parent) OnAttach(); }
}

namespace NRadEngine {
SUpdateIdx CSoundEmitter::AddToUpdateList() { return UpdateLists().AddNode(this); }
}
namespace NRadEngine {
void CSoundEmitter::OnSimulationBefore(float elapsed)
{
    CSoundStructure *emitterstructure = GetSoundStructure();
    if (!emitterstructure)
        return;
    C3Vector emitterpos = GetPosition();
    const CTable<CSoundListenerLocator *> &locators = soundplayer->GetListenerLocators();
    for (unsigned __int64 i = 0; i < locators.Used(); ++i) {
        if (raycasthandle && raycasthandle->processed) {
            CSoundListenerLocator *locator = locators[i];
            CSoundStructure *locatorstructure = locator->GetSoundStructure();
            if (!locatorstructure)
                continue;
            if (locatorstructure->IsType<CSoundVolume>()) {
                CSoundVolume *locatorvolume = static_cast<CSoundVolume *>(locatorstructure);
                if (emitterstructure->IsType<CSoundVolume>()) {
                    CSoundVolume *emittervolume = static_cast<CSoundVolume *>(emitterstructure);
                    unsigned __int64 index = (unsigned __int64)-1;
                    if (locatorvolume->IsAdjacentVolume(emittervolume, index)) {
                        SSoundVolumeAdjacentInfo &adjacentinfo = locatorvolume->GetAdjacentInfo()[index];
                        C3Vector locatorpos = locator->GetPosition();
                        float angle = 3.14159274f;
                        for (unsigned __int64 j = 0; j < adjacentinfo.portals.Used(); ++j) {
                            CSoundPortal *portal = adjacentinfo.portals[j].Instance();
                            const COBB &obb = portal->GetOBB();
                            C3Vector portalpos = obb.Center() + portal->GetLevelOffset();
                            C3Vector emittertoportal = portalpos - emitterpos;
                            C3Vector emittertolocator = locatorpos - emitterpos;
                            float currentangle = C3Vector::AngleBetween(emittertoportal, emittertolocator);
                            if (currentangle < angle)
                                angle = currentangle;
                        }
                        SetObstructionOcclusion(obstruction, occlusion * angle / 3.14159274f);
                    }
                }
            } else if (locatorstructure->IsType<CSoundPortal>()) {
                CSoundPortal *portal = static_cast<CSoundPortal *>(locatorstructure);
                if (emitterstructure->IsType<CSoundVolume>()) {
                    CSoundVolume *emittervolume = static_cast<CSoundVolume *>(emitterstructure);
                    if (portal->GetVolume1() == emittervolume || portal->GetVolume2() == emittervolume) {
                        C3Vector locatorpos = locator->GetPosition();
                        const COBB &obb = portal->GetOBB();
                        C3Vector portalpos = obb.Center() + portal->GetLevelOffset();
                        C3Vector emittertoportal = portalpos - emitterpos;
                        C3Vector emittertolocator = locatorpos - emitterpos;
                        float angle = C3Vector::AngleBetween(emittertoportal, emittertolocator);
                        SetObstructionOcclusion(obstruction, occlusion * angle / 3.14159274f);
                    }
                }
            }
            raycasthandle = 0;
        }
    }
}
}

namespace NRadEngine {
void CSoundEmitter::OnSimulationAfter(float elapsed)
{
    Update();

    if (flags.True(4) && sounds.Used() == 0)
    {
        LinkToParent(0);
        flags.Set(1);
    }
}
}

namespace NRadEngine {
void CSoundEmitter::UpdateParameter(CSymbol64 a, CSoundSymbol b, float v) { SetParameter(b, v, 0.0f); CNode::UpdateParameter(a, b, v); }
}

namespace NRadEngine {
void CSoundEmitter::PauseAll(float rampout)
{
    for (unsigned __int64 i = 0; i < sounds.Used(); i++)
    {
        sounds[i]->sound->Pause(rampout, 0);
    }
}
}

namespace NRadEngine {
void CSoundEmitter::ResumeAll(float rampin)
{
    for (unsigned __int64 i = 0; i < sounds.Used(); ++i)
        sounds[i]->sound->Resume(rampin, 0);
}
}

namespace NRadEngine {
SSoundHandle *CSoundEmitter::CreateSound(CSoundSymbol name, unsigned int killonfinish)
{
    if (name == 0u)
        return 0;
    SSoundHandle *handle = soundplayer->CreateSound();
    SSoundInit soundinit;
    soundinit.name = name;
    soundinit.emitter = this;
    soundinit.killonfinish = killonfinish;
    int err = handle->sound->Initialize(soundinit);
    if (OutputError(err, NWriteLog::eError)) {
        soundplayer->DestroySound(handle);
        return 0;
    }
    sounds.Grow(handle);
    return handle;
}
}

namespace NRadEngine {
void CSoundEmitter::DestroySound(SSoundHandle *handle)
{
    for (unsigned __int64 i = 0; i < sounds.Used(); i++) {
        if (sounds[i] == handle)
            sounds.Remove(i, 1);
    }
    soundplayer->DestroySound(handle);
}
}

namespace NRadEngine {
void CSoundEmitter::DestroyAllSounds()
{
    unsigned __int64 numsounds = sounds.Used();
    for (unsigned __int64 i = 0; i < numsounds; i++)
        soundplayer->DestroySound(sounds[i]);
    sounds.RemoveAll();
}
}

namespace NRadEngine {
unsigned int CSoundEmitter::IsPlaying(CSoundSymbol name) const
{
    for (unsigned __int64 i = 0; i < sounds.Used(); ++i)
    {
        if (sounds[i]->sound->name.value == name.value)
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int NRadEngine::CSoundEmitter::StopPlaying(NRadEngine::CSoundSymbol name, float rampout)
{
    for (unsigned __int64 i = 0; i < sounds.Used(); i++)
    {
        if (sounds[i]->sound->name.value == name.value)
        {
            sounds[i]->sound->Stop(rampout, 0);
            return 1;
        }
    }
    return 0;
}
}

namespace NRadEngine {
void CSoundEmitter::SetFixedVolume(float v, unsigned int f) {
    SetVolume(v);
    if (f) flags.flags[0] |= 8; else flags.flags[0] &= ~8u;
}
}

namespace NRadEngine {
void CSoundEmitter::SetInterpolate(unsigned int a) { interpolate = a; }
}

namespace NRadEngine {
void CSoundEmitter::SetInterpolated(unsigned int a) { interpolated = a; }
}

namespace NRadEngine {
void CSoundEmitter::SetInterpolatedPosition(const C3Vector &info) {
    interpolatedpositions.iused = 0;
    interpolatedpositions.Grow(&info);
}
}

namespace NRadEngine {
void CSoundEmitter::SetInterpolatedPositions(const CTable<C3Vector> & positions) {
    interpolatedpositions = positions;
}
}

namespace NRadEngine {
void CSoundEmitter::AddInterpolatedPosition(const C3Vector &info) {
    if (interpolatedpositions.Used() < 5)
        interpolatedpositions.Grow(info);
    else
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "CSoundEmitter: kMaxInterpolatedPositions is too low"); } while (0);
}
}

namespace NRadEngine {
void CSoundEmitter::ClearInterpolatedPositions() { interpolatedpositions.iused = 0; }
}

namespace NRadEngine {
void CSoundEmitter::AddOverrideSwitch(CSoundSymbol switchsym)
{
    overrideswitches.Grow(switchsym);
}
}

namespace NRadEngine {
void CSoundEmitter::ClearOverrideSwitches() { overrideswitches.iused = 0; }
}

namespace NRadEngine {
unsigned int CSoundEmitter::NeedsToOverride(CSoundSymbol sym) const
{
    for (unsigned __int64 i = 0; i < overrideswitches.Used(); i++) {
        if (overrideswitches[i] == sym)
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
void CSoundEmitter::SetUnmanaged(unsigned int value)
{
    flags.SetTo(4, value);
}
}

namespace NRadEngine {
void CSoundEmitter::ResetSoundObject(unsigned int savestate)
{
    CSoundObject::ResetSoundObject(savestate);
    SetInterpolated(0);
    ClearInterpolatedPositions();
}
}

namespace NRadEngine {
unsigned int CSoundEmitter::IsParameterValid(TParamRequestHandle h) const { return soundplayer->IsParameterValid(h); }
}

namespace NRadEngine {
TParamRequestHandle CSoundEmitter::RegisterParameterRequest(CSoundSymbol symbol) {
    return soundplayer->RegisterParameterRequest(symbol, objectid);
}
}

namespace NRadEngine {
void CSoundEmitter::UnregisterParameterRequest(TParamRequestHandle h) { soundplayer->UnregisterParameterRequest(h); }
}

namespace NRadEngine {
unsigned int CSoundEmitter::RetrieveParameter(TParamRequestHandle h, float &v) const { return soundplayer->RetrieveParameter(h, v); }
}
