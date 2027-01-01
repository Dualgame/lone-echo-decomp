#include <stddef.h>
#include "components/csoundcs.h"
#include "engine/cengine.h"
#include "audio/csoundplayer.h"
#include "essentials/cglobal.h"
#include "error/cerrmsg.h"
#include "game/cncagame.h"
#include "game/cncagamespace.h"
#include "components/ctransformcs.h"
#include "containers/ccompactpool.h"
#include "components/ccomponentsystem.h"
#include "audio/csoundemitter.h"
#include "audio/csound.h"
#include "containers/csimplekeytable.h"
#include "components/ccomponenthandle.h"
#include "components/canimationcs.h"
#include "components/ccharacteranimationcs.h"
#include "components/cmodelcs.h"
#include "nodes/cphysicsnode.h"
#include "numerics/c3vector.h"
namespace NRadEngine { class CSoundPlayer; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace  {
struct SInitSoundCI {
public:
    ::NRadEngine::CSoundPlayer * soundplayer;
    ::NRadEngine::CTransformCS * tcs;
};
}}
static_assert(sizeof(::NRadEngine::SInitSoundCI) == 16, "sizeof NRadEngine::SInitSoundCI");
static_assert(offsetof(::NRadEngine::SInitSoundCI, soundplayer) == 0, "offsetof NRadEngine::SInitSoundCI::soundplayer");
static_assert(offsetof(::NRadEngine::SInitSoundCI, tcs) == 8, "offsetof NRadEngine::SInitSoundCI::tcs");

#include "error/cerrordb.h"
#include "error/errormacros.h"
#include "audio/symbols/csoundsymbol.h"
#include "containers/cmap.h"
#include "containers/csimpletable.h"
#include "game/cgamesavestream.h"
#include "numerics/ctransf.h"
#include "nodes/cnode3d.h"

namespace NRadEngine {
int CSoundCS::InitSoundCI(SSoundCI &ci, const SSoundCD::SProperties &cd, SComponentID compid, SCompactPoolHandle, unsigned __int64, void *userdata)
{
    SInitSoundCI *init = static_cast<SInitSoundCI *>(userdata);
    ci.attachedemitters.Setup(CMemParmsT<unsigned __int64>(8, 0, mspace));
    ci.rtpclookup.Setup(CMemParmsT<unsigned __int64>(4, 0, mspace));
    ci.defaultemitter = init->soundplayer->CreateEmitter();
    RAD_ASSERT(ci.defaultemitter != nullptr);
    const char *emittername = nullptr;
    ci.defaultemitter->emitter->Initialize(emittername, 0, 1);
    SCompactPoolHandle tranf = init->tcs->Component(compid.actor, kEmptySymbol);
    init->tcs->Attach(tranf, ci.defaultemitter->emitter);
    ci.defaultemitter->emitter->ToLocal() = CTransfQS(cd.soundtransform);
    return 0;
}
}

namespace NRadEngine {
void CSoundCS::OnComponentEnabled(SCompactPoolHandle hcomp)
{
    SSoundCI &ci = components.Get(hcomp);
    if (ci.defaultemitter && ci.defaultemitter->alive)
        ci.defaultemitter->emitter->ResumeAll(0.0f);
    for (unsigned __int64 i = 0; i < ci.rtpclookup.Used(); ++i) {
        CSoundEmitter *emitter = ci.defaultemitter->emitter;
        if (emitter->ObjectID() != 0xffffffff)
            ci.rtpclookup.GetValue(i) = emitter->RegisterParameterRequest(ci.rtpclookup.GetKeyID(i));
    }
}
}

namespace NRadEngine {
void CSoundCS::OnComponentDisabled(SCompactPoolHandle hcomp)
{
    const SSoundCI &ci = components.Get(hcomp);
    if (ci.defaultemitter && ci.defaultemitter->alive)
        ci.defaultemitter->emitter->PauseAll(0.0f);
    for (unsigned __int64 i = 0; i < ci.rtpclookup.Used(); ++i) {
        CSoundEmitter *emitter = ci.defaultemitter->emitter;
        if (emitter->ObjectID() != 0xffffffff)
            emitter->UnregisterParameterRequest(ci.rtpclookup.GetValue(i));
    }
}
}

namespace NRadEngine {
CSoundCS::CSoundCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(nullptr) {}
}

namespace NRadEngine {
CSoundCS::~CSoundCS() {}
}

namespace NRadEngine {
int CSoundCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval)
        return erval;

    SInitSoundCI compinit;
    compinit.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    if (!compinit.tcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/csoundcs.cpp", 138,
                                          RAD_SYM("RAD:CODE ERROR"), "CTransformCS not found in game space during CSoundCS::Initialize");
    compinit.soundplayer = CGlobal<CEngine>::Instance()->SoundSystem();

    return InitializeComponentsFromData(datatable, components, &CSoundCS::InitSoundCI, &compinit);
}
}

namespace NRadEngine {
int CSoundCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SEmitterHandle *&defaultemitter = components.entries[i].defaultemitter;
        if (defaultemitter) {
            if (defaultemitter->alive)
                defaultemitter->emitter->MarkForDeath();
            defaultemitter = nullptr;
        }
        for (unsigned __int64 j = 0, n = components.entries[i].attachedemitters.Used(); j < n; ++j) {
            SEmitterHandle *handle = components.entries[i].attachedemitters.GetValue(j);
            if (handle && handle->alive)
                handle->emitter->MarkForDeath();
        }
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
int CSoundCS::SaveLoadGlobal(CGameSaveStream &s)
{
    CSymbol64 saveblockname = RAD_SYM("CSoundCS::SaveLoadGlobal");
    CSoundPlayer *soundsystem = CGlobal<CEngine>::Instance()->SoundSystem();
    if (!soundsystem)
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/csoundcs.cpp", 0xbf, RAD_SYM("RAD:SAVE ERROR"),
                                    "Sound system not found in CSoundCS::SaveLoadGlobal"));
    s.BeginBlock(saveblockname, 0);
    CSoundSymbol atmosphere = RAD_SOUND_SYM("Atmosphere");
    CSoundSymbol atmospherestate = soundsystem->GetState(atmosphere);
    s.Copy(atmospherestate);
    CSoundSymbol helmet = RAD_SOUND_SYM("PLR_Helmet");
    CSoundSymbol helmetstate = soundsystem->GetState(helmet);
    s.Copy(helmetstate);
    CSoundSymbol conduit = RAD_SOUND_SYM("aln_rs2_int_conduit");
    CSoundSymbol conduitstate = soundsystem->GetState(conduit);
    s.Copy(conduitstate);
    if (s.Loading()) {
        soundsystem->SetState(atmosphere, atmospherestate);
        soundsystem->SetState(helmet, helmetstate);
        soundsystem->SetState(conduit, conduitstate);
    }
    s.EndBlock(saveblockname);
    return 0;
}
}

namespace NRadEngine {
CSoundSymbol CSoundCS::GetSwitch(SCompactPoolHandle component, CSoundSymbol switchgroup) {
    CSoundSymbol value(0);
    SEmitterHandle *emitterhandle = components.Get(component).defaultemitter;
    if (emitterhandle->emitter)
        value = emitterhandle->emitter->GetSwitch(switchgroup);
    return value;
}
SEmitterHandle *CSoundCS::GetSoundEmitterHandle(SCompactPoolHandle component) { return components.Get(component).defaultemitter; }
}

namespace NRadEngine {
SSoundHandle *CSoundCS::PlaySound(SCompactPoolHandle component, CSoundSymbol soundname, float rampin, float starttime)
{
    SEmitterHandle *emitter = components.Get(component).defaultemitter;
    SSoundHandle *handle = emitter->emitter->CreateSound(soundname, 1);
    if (!handle)
        return handle;
    if (!handle->sound->Play(rampin, 1, static_cast<unsigned int>(starttime * 1000.0f), 0)) {
        emitter->emitter->DestroySound(handle);
        handle = nullptr;
    }
    return handle;
}
}

namespace NRadEngine {
SSoundHandle *CSoundCS::PlaySoundAtAttach(SCompactPoolHandle component, CComponentHandle<CModelCS> hmodel, CComponentHandle<CAnimationCS> hanim, CSoundSymbol soundname, CSymbol64 attachname, unsigned int isrefpoint, float rampin, float starttime)
{
    SSoundCI &sound = components.Get(component);
    SSoundHandle *soundhandle = nullptr;
    if (hmodel.Valid()) {
        CModelCS::MT *mcs = hmodel.ComponentSystem<CModelCS>();
        SCompactPoolHandle model = hmodel.Component();
        if (!mcs->Visible(model))
            return nullptr;
        unsigned __int64 attachidx = 0xffffffffffffffff;
        if (isrefpoint) {
            attachidx = mcs->RefPointIndex(hmodel.Component(), attachname);
            if (attachidx == 0xffffffffffffffff)
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "SoundCS couldn't find ref point '%s'", attachname.String()); } while (0);
        } else if (hanim.Valid()) {
            CAnimationCS::MT *acs = hanim.ComponentSystem<CAnimationCS>();
            attachidx = acs->JointIndex(hanim.Component(), attachname);
            if (attachidx == 0xffffffff) {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "SoundCS couldn't find joint '%s'", attachname.String()); } while (0);
                attachidx = 0xffffffffffffffff;
            }
        }
        if (attachidx != 0xffffffffffffffff) {
            SEmitterHandle *emitterhandle = nullptr;
            for (unsigned __int64 emitteritr = 0; emitteritr < sound.attachedemitters.Used(); ++emitteritr) {
                CSymbol64 emittername = sound.attachedemitters[emitteritr].ID();
                if (emittername == attachname) {
                    emitterhandle = sound.attachedemitters[emitteritr].Value();
                    break;
                }
            }
            if (!emitterhandle) {
                CSoundPlayer *soundplayer = CGlobal<CEngine>::Instance()->SoundSystem();
                RAD_ASSERT(soundplayer != nullptr);
                emitterhandle = soundplayer->CreateEmitter();
                RAD_ASSERT(emitterhandle && emitterhandle->Valid());
                CSoundEmitter *emitter = emitterhandle->emitter;
                emitter->Initialize(attachname.String(), 0, 1);
                if (isrefpoint)
                    mcs->DeferredAttachToRefPoint(emitter, hmodel.Component(), attachidx, 0);
                else
                    mcs->DeferredAttachToJoint(emitter, hmodel.Component(), static_cast<unsigned int>(attachidx));
                sound.attachedemitters.AddKey(attachname, emitterhandle);
            }
            RAD_ASSERT(emitterhandle && emitterhandle->Valid());
            CMap<CSoundSymbol, CSoundSymbol> parentswitchlist(sound.defaultemitter->emitter->GetSwitchList());
            for (unsigned __int64 i = 0, iused = parentswitchlist.Used(); i < iused; ++i) {
                CSoundSymbol switchgroup = parentswitchlist.GetKeyID(i);
                CSoundSymbol switchstate = parentswitchlist.GetValue(i);
                emitterhandle->emitter->SetSwitch(switchgroup, switchstate);
            }
            soundhandle = emitterhandle->emitter->CreateSound(soundname, 1);
            RAD_ASSERT(soundhandle && soundhandle->Valid());
            if (soundhandle) {
                const unsigned int starttimems = static_cast<unsigned int>(starttime * 1000.0f);
                if (!soundhandle->sound->Play(rampin, 1, starttimems, 0)) {
                    emitterhandle->emitter->DestroySound(soundhandle);
                    soundhandle = nullptr;
                }
            }
        }
    }
    return soundhandle;
}
}

namespace NRadEngine {
SSoundHandle *CSoundCS::PlaySoundAtAttachHead(SCompactPoolHandle component, CComponentHandle<CModelCS> hmodel, CComponentHandle<CCharacterAnimationCS> hcharanim, CSoundSymbol soundname, float rampin, float starttime)
{
    return PlaySoundAtAttach(component, hmodel, reinterpret_cast<const CComponentHandle<CAnimationCS> &>(hcharanim), soundname, RAD_SYM("EXP_C1_Head1"), 0, rampin, starttime);
}
}

namespace NRadEngine {
SSoundHandle *CSoundCS::PlayUnmanagedSound(CSoundSymbol soundname, const char *name, CPhysicsNode *parent, C3Vector position)
{
    SEmitterHandle *handle = CGlobal<CEngine>::Instance()->SoundSystem()->CreateEmitter();
    if (handle && handle->alive) {
        CSoundEmitter *emitter = handle->emitter;
        emitter->Initialize(name, 0, 1);
        emitter->LinkToParent(parent);
        emitter->SetT(position);
        emitter->SetUnmanaged(1);
        SSoundHandle *sound = emitter->CreateSound(soundname, 1);
        sound->sound->Play(0.0f, 1, 0, 0);
        return sound;
    }
    return nullptr;
}
}

namespace NRadEngine {
void CSoundCS::StopSound(SCompactPoolHandle component, CSoundSymbol soundname, float rampout)
{
    const SSoundCI &ci = components.Get(component);
    SEmitterHandle *defaultemitter = ci.defaultemitter;
    if (defaultemitter->emitter->IsPlaying(soundname)) {
        defaultemitter->emitter->StopPlaying(soundname, rampout);
        return;
    }
    for (unsigned __int64 i = 0, n = ci.attachedemitters.Used(); i < n; ++i) {
        SEmitterHandle *handle = ci.attachedemitters.GetValue(i);
        if (handle->emitter->IsPlaying(soundname)) {
            handle->emitter->StopPlaying(soundname, rampout);
            break;
        }
    }
}
}

namespace NRadEngine {
void CSoundCS::SetSwitchOnActor(SCompactPoolHandle component, CSoundSymbol group, CSoundSymbol value)
{
    CSoundEmitter *emitter = components.Get(component).defaultemitter->emitter;
    if (emitter)
        emitter->SetSwitch(group, value);
}
}

namespace NRadEngine {
void CSoundCS::SetSwitchOnAllEmitters(CSoundSymbol group, CSoundSymbol state)
{
    CSoundPlayer *soundplayer = CGlobal<CEngine>::Instance()->SoundSystem();
    CTable<CSoundEmitter *> emitters(soundplayer->GetEmitters());
    for (unsigned __int64 i = 0; i < emitters.Used(); ++i)
        emitters[i]->SetSwitch(group, state);
}
}

namespace NRadEngine {
void CSoundCS::SetGlobalParameter(CSoundSymbol name, float value)
{
    CGlobal<CEngine>::Instance()->SoundSystem()->SetParameter(name, value, 0.0f);
}
}

namespace NRadEngine {
void CSoundCS::SetActorParameter(SCompactPoolHandle component,CSoundSymbol rtpcname,float rtpcvalue) { auto emitterhandle=components.Get(component).defaultemitter; if(emitterhandle && emitterhandle->alive) emitterhandle->emitter->SetParameter(rtpcname,rtpcvalue,0.0f); }
}

namespace NRadEngine {
void CSoundCS::SetJointParameter(SCompactPoolHandle component, CComponentHandle<CAnimationCS> hanim, CSoundSymbol parameter, float value, CSymbol64 joint)
{
    const SSoundCI &ci = components.Get(component);
    if (hanim.Valid() && joint != kEmptySymbol) {
        CAnimationCS::MT *acs = hanim.ComponentSystem<CAnimationCS>();
        if (acs->JointIndex(hanim.Component(), joint) != 0xffffffff) {
            for (unsigned __int64 i = 0; i < ci.attachedemitters.Used(); ++i) {
                if (ci.attachedemitters.GetKeyID(i) == joint) {
                    SEmitterHandle *handle = ci.attachedemitters.GetValue(i);
                    if (handle && handle->alive)
                        handle->emitter->SetParameter(parameter, value, 0.0f);
                    break;
                }
            }
        }
    }
}
}

namespace NRadEngine {
void CSoundCS::RegisterParameter(SCompactPoolHandle component, CSoundSymbol paramname)
{
    SSoundCI &ci = components.Get(component);
    unsigned __int64 idx;
    if (ci.rtpclookup.FindKey(paramname, idx))
        return;
    if (SystemEnabled() && Enabled(component)) {
        TParamRequestHandle handle = ci.defaultemitter->emitter->RegisterParameterRequest(paramname);
        ci.rtpclookup.AddKeyAtIndex(paramname, handle, idx);
    } else {
        ci.rtpclookup.AddKeyAtIndex(paramname, TParamRequestHandle(), idx);
    }
}
}

namespace NRadEngine {
void CSoundCS::UnregisterParameter(SCompactPoolHandle component, CSoundSymbol paramname)
{
    SSoundCI &ci = components.Get(component);
    const unsigned __int64 idx = ci.rtpclookup.FindKey(paramname);
    if (idx == 0xffffffffffffffff)
        return;
    ci.defaultemitter->emitter->UnregisterParameterRequest(ci.rtpclookup.GetValue(idx));
    ci.rtpclookup.RemoveKeyAt(idx);
}
}

namespace NRadEngine {
unsigned int CSoundCS::Parameter(SCompactPoolHandle component, CSoundSymbol parameter, float &value) const
{
    const SSoundCI &ci = components.Get(component);
    unsigned __int64 index = ci.rtpclookup.FindKey(parameter);
    if (index != (unsigned __int64)-1)
        return ci.defaultemitter->emitter->RetrieveParameter(ci.rtpclookup.GetValue(index), value);
    return 0;
}
}

namespace NRadEngine {
SComponentID CSoundCS::ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
}
namespace NRadEngine {
unsigned int CSoundCS::Enabled(SCompactPoolHandle hcomp) const { return components.Enabled(hcomp); }
}
namespace NRadEngine {
int CSoundCS::SaveLoadComponent(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentT(s, components, compid); }
}
namespace NRadEngine {
void CSoundCS::Enable() { EnableT(components); }
}
namespace NRadEngine {
void CSoundCS::Disable() { DisableT(components); }
}
namespace NRadEngine {
void CSoundCS::ResetActorGenerations() { ResetActorGenerationsT(components); }
}
