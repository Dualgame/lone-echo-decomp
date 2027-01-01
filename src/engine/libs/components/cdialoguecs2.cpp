#include "components/cdialoguecs2.h"
#include "components/ccomponentsystem.h"
#include "components/csoundcs.h"
#include "audio/symbols/csoundsymbol.h"
#include "components/cactorlodcs.h"
#include "containers/ccompactpool.h"
#include "essentials/cglobal.h"
#include "error/cerrmsg.h"
#include "game/cncagame.h"
#include "game/cncagamespace.h"
#include "components/ctransformcs.h"
#include "audio/csoundemitter.h"
#include "audio/csoundplayer.h"
#include "engine/libs/components/ccharacteranimationcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/simulation/cclock.h"
namespace NRadEngine {
int CDialogue2CS::InitDialogueCI(SDialogue2CI &ci, const SDialogue2CD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    ci.lasttime = 0;
    CSoundCS::MT *&soundcs = *static_cast<CSoundCS::MT **>(context);
    ci.hsound.Set(soundcs, soundcs->Component(compid.actor, kEmptySymbol));
    ci.htransf.Find(gamespace, compid.actor, kEmptySymbol);
    return 0;
}
}

namespace NRadEngine {
CDialogue2CS::CDialogue2CS(const CComponentSystemInit & init)
    : CComponentSystem(init), datatable(nullptr), components()
{
}
}

namespace NRadEngine {
CDialogue2CS::~CDialogue2CS() {}
}

namespace NRadEngine {
int CDialogue2CS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval)
        return erval;

    CSoundCS *compinit = gamespace->FindComponentSystemMT<CSoundCS>();
    if (!compinit)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cdialoguecs2.cpp", 76,
                                          RAD_SYM("RAD:CODE ERROR"), "CSoundCS not found in game space during CDialogue2CS::Initialize");

    return InitializeComponentsFromData(datatable, components, &CDialogue2CS::InitDialogueCI, &compinit);
}
}

namespace NRadEngine {
int CDialogue2CS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
unsigned int CDialogue2CS::IsPlaying(SCompactPoolHandle component, CSoundSymbol soundname)
{
    const SDialogue2CI &ci = components.Get(component);
    if (ci.hsound.Valid()) {
        SEmitterHandle *handle = ci.hsound.compsys->GetSoundEmitterHandle(ci.hsound.comp);
        if (handle && handle->emitter)
            return handle->emitter->IsPlaying(soundname);
    }
    return 0;
}
}

namespace NRadEngine {
unsigned __int64 CDialogue2CS::TimeSinceLastDialogue(SCompactPoolHandle component) { return components.Get(component).lasttime; }
}

namespace NRadEngine {
extern const unsigned __int64 kDbgDialogueOutputToConsole;
void CDialogue2CS::PlayDialogue(SCompactPoolHandle component, CSoundSymbol soundid, const char *text, float starttime)
{
    if (text && kDbgDialogueOutputToConsole)
        do { NWriteLog::WriteLog((NWriteLog::ELogLevel)2, 0, "[DIALOGUE] %s", text); } while (0);
    if (!soundid)
        return;
    SDialogue2CI &comp = components.Get(component);
    const SDialogue2CD::SProperties &cd = (*datatable)[comp.dataidx];
    if (!comp.hsound.Valid())
        return;
    CSoundCS::MT *speakerscs = comp.hsound.ComponentSystem<CSoundCS>();
    CComponentHandle<CModelCS> hmodel;
    CComponentHandle<CCharacterAnimationCS> hcharanim;
    unsigned int playonspeaker = 0;
    hmodel.Find(gamespace, cd.attachactor, cd.attachmodel);
    SCompactPoolHandle speakersndcomp = comp.hsound.Component();
    if (cd.distcheck) {
        SCompactPoolHandle speakerxfcomp = comp.htransf.Component();
        CComponentHandle<CTransformCS> hattachxf;
        hattachxf.Find(gamespace, cd.attachactor, kEmptySymbol);
        SCompactPoolHandle attachxfcomp = hattachxf.Component();
        CTransformCS::MT *attachtcs = hattachxf.ComponentSystem<CTransformCS>();
        CTransformCS::MT *speakertcs = comp.htransf.ComponentSystem<CTransformCS>();
        C3Vector attachpos = attachtcs->ComputeLocalToWorldTransfQ(attachxfcomp).T();
        C3Vector speakerpos = speakertcs->ComputeLocalToWorldTransfQ(speakerxfcomp).T();
        float distattachtospeaker = (attachpos - speakerpos).Mag();
        CComponentHandle<CSoundCS> hattachsnd;
        hattachsnd.Find(gamespace, cd.attachactor, kEmptySymbol);
        SCompactPoolHandle attachsndcomp = hattachsnd.Component();
        CSoundCS::MT *attachscs = hattachsnd.ComponentSystem<CSoundCS>();
        SEmitterHandle *attachemitterhandle = attachscs->GetSoundEmitterHandle(attachsndcomp);
        RAD_ASSERT(attachemitterhandle != 0 && attachemitterhandle->Valid());
        CSoundStructure *attachstructure = attachemitterhandle->emitter->GetSoundStructure();
        SEmitterHandle *speakeremitterhandle = speakerscs->GetSoundEmitterHandle(speakersndcomp);
        RAD_ASSERT(speakeremitterhandle != 0 && speakeremitterhandle->Valid());
        CSoundStructure *speakerstructure = speakeremitterhandle->emitter->GetSoundStructure();
        if (distattachtospeaker < 100.0f && attachstructure == speakerstructure) {
            playonspeaker = 1;
            SActor speakeractor = speakertcs->ComponentOwner(speakerxfcomp);
            hmodel.Find(gamespace, speakeractor, kEmptySymbol);
            hcharanim.Find(gamespace, speakeractor, kEmptySymbol);
        }
    } else if (cd.attachname == RAD_SYM("EXP_C1_Head1")) {
        playonspeaker = 1;
        hcharanim.Find(gamespace, cd.attachactor, kEmptySymbol);
    }
    if (hmodel.Valid()) {
        if (playonspeaker && hcharanim.Valid())
            speakerscs->DeferredPlaySoundAtAttachHead(speakersndcomp, hmodel, hcharanim, soundid, 0.0f, starttime);
        else if (!playonspeaker && cd.attachname != kEmptySymbol)
            speakerscs->DeferredPlaySoundAtAttach(speakersndcomp, hmodel, {0, kEmptySymbol, kEmptySymbol}, soundid, cd.attachname, cd.isrefpoint, 0.0f, starttime);
        else
            speakerscs->DeferredPlaySound(speakersndcomp, soundid, 0.0f, starttime);
    } else {
        speakerscs->DeferredPlaySound(speakersndcomp, soundid, 0.0f, starttime);
    }
    const CClock *clock = GameSpaceClock();
    if (clock)
        comp.lasttime = clock->TotalUnpausedTime();
}
}

namespace NRadEngine {
void NRadEngine::CDialogue2CS::StopDialogue(::NRadEngine::SCompactPoolHandle component, ::NRadEngine::CSoundSymbol soundid)
{
    if (soundid.value)
    {
        ::NRadEngine::SDialogue2CI& comp = components.Get(component);
        ::NRadEngine::CSoundCS::MT* scs = static_cast<::NRadEngine::CSoundCS::MT*>(comp.hsound.compsys);
        scs->DeferredStopSound(comp.hsound.Component(), soundid, 0.0f);
    }
}
}
