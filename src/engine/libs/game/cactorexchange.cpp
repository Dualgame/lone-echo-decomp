#include "archive/carchiveresource.h"
#include "components/ccomponentdatafactory.h"
#include "components/ccomponentdataregistry.h"
#include "containers/cmemblock.h"
#include "error/cerrmsg.h"
#include "error/errormacros.h"
#include "essentials/callocatorselect.h"
#include "essentials/cmemorycontext.h"
#include "game/cgamesavestream.h"
#include "game/cgamesavestreaminspector.h"
#include "game/clevelloadset.h"
#include "engine/libs/io/cbinarystreaminspectorwrite.h"

#include "engine/libs/essentials/csymbol64.h"
#include "game/cactorexchange.h"
#include "game/data/snodegraph.h"
#include "components/ccomponentsystem.h"
#include "essentials/csymbol64.h"
#include "game/cncagamespace.h"
#include "components/sactor.h"
#include "components/scomponentid.h"
#include "game/cncagame.h"
#include "archive/carchiveinstance.h"
namespace NRadEngine {
const CSymbol64 CActorExchange::kDynamicGameSpaceName = RAD_SYM("__dynamic");
}
#include "engine/libs/essentials/ccomputesizestream.h"
#include "engine/libs/io/cbinarystreaminspectorread.h"
#include "engine/libs/io/cmemstream.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/threading/cthreaddata.h"

namespace NRadEngine {
CSymbol64 CActorExchange::CorrectOwner(const SActorGUID &guid) const {
    unsigned __int64 idx = (unsigned __int64)-1;
    if (!actors.BinarySearch<SActor>(guid, idx))
        return guid.gamespace;
    const SActor &actor = actors[idx];
    if (actor.entered.Used())
        return gamespaces[actor.entered.GetLast()];
    unsigned __int64 i = actor.inside.NextTrue(0);
    if (i == (unsigned __int64)-1)
        return guid.gamespace;
    CSymbol64 gsname = gamespaces[i];
    float minvol = 3.402823466e+38f;
    for (; i != (unsigned __int64)-1; i = actor.inside.NextTrue(i + 1)) {
        CncaGameSpace *gs = game->GameSpace(gamespaces[i]);
        if (gs && gs->LevelVolume() < minvol) {
            gsname = gamespaces[i];
            minvol = gs->LevelVolume();
        }
    }
    return gsname;
}
}

namespace NRadEngine {
void CActorExchange::TransferActor(const SActorGUID &guid) {
    CSymbol64 curgsname = Owner(guid);
    CSymbol64 correctgsname = CorrectOwner(guid);
    if (correctgsname != curgsname) {
        unsigned __int64 actoridx = AddActor(guid);
        SActor &actor = actors[actoridx];
        actor.to.gamespace = correctgsname;
        if (!actor.transferred) {
            AddActorToDynamicGameSpace(actor);
        } else if (correctgsname == actor.from.gamespace) {
            if (actorstoremove.Empty())
                game->RegisterExclusiveUpdate<CActorExchange, &CActorExchange::ExclusiveUpdateRemoveActors>(this);
            actorstoremove.Grow(guid);
        }
    }
}
}

namespace NRadEngine {
enum { eSaveStateForTransfer = 1, eLoadStateForTransfer = 2 };
void CActorExchange::AddActorToDynamicGameSpace(SActor &actor) {
    CSystemAllocatorSelect as_;
    CMemParmsT<unsigned __int64> mp(0x40, 0x40, &CMemoryContext::System());
    SGameSpaceData *newgsdata = RAD_NEW(SGameSpaceData)();
    newgsdata->actordata.Setup(mp);
    if (gsdata) {
        CncaGameSpace *dyngs = game->GameSpace(dyngsname);
        RAD_ASSERT(dyngs);
        prevdyngsnames.Grow(dyngsname);
        prevgsdata.Grow(gsdata);
        newgsdata->actordata.Append(gsdata->actordata);
        newgsdata->cs.Append(gsdata->cs);
        newgsdata->csdatacloners.Append(gsdata->csdatacloners);
        newgsdata->csdatadestructors.Append(gsdata->csdatadestructors);
        for (unsigned __int64 i = 0; i < gsdata->csdata.Used(); ++i) {
            void *newcsdata = gsdata->csdatacloners[i](gsdata->csdata[i]);
            newgsdata->csdata.Grow(newcsdata);
        }
        for (unsigned __int64 i = 0; i < newgsdata->actordata.nodeids.Used(); ++i) {
            SActorData::SResource &actordata = newgsdata->actordata;
            if (actordata.nodeids[i] == kEmptySymbol) {
                NRadEngine::SActor actortoremove((unsigned short)i);
                actortoremove.poolidx = 0xffff;
                actortoremove.genidx = 0xffff;
                for (unsigned __int64 j = 0; j < actordata.lookup.Used(); ++j) {
                    unsigned short &actoridx = actordata.lookup.GetValue(j);
                    if (actoridx == i) {
                        actordata.lookup.RemoveKeyAt(j);
                        --j;
                    } else if (actoridx > i) {
                        --actoridx;
                    }
                }
                actordata.nodeids.Remove(i, 1);
                actordata.names.Remove(i, 1);
                actordata.actorarchives.Remove(i, 1);
                actordata.numpooled.Remove(i, 1);
                actordata.save.Remove(i);
                actordata.disabled.Remove(i);
                actordata.transferable.Remove(i);
                for (unsigned __int64 j = 0; j < newgsdata->cs.Used(); ++j) {
                    CComponentSystem *cs = dyngs->FindComponentSystem(newgsdata->cs[j]);
                    if (cs)
                        cs->RemoveActorData(newgsdata->csdata[j], actortoremove);
                }
                SActor *exchangeactortoremove = 0;
                for (unsigned __int64 j = 0; j < actors.Used(); ++j) {
                    if (actors[j].transferred && actors[j].to.actor.idx >= i)
                        --actors[j].to.actor.idx;
                    else if (actors[j].prevactoridx == actortoremove.idx)
                        exchangeactortoremove = &actors[j];
                }
                if (exchangeactortoremove && exchangeactortoremove->archive) {
                    CSymbol64 archivename = exchangeactortoremove->archive->Archive().Name();
                    unsigned int lastuse = 1;
                    for (unsigned __int64 j = 0; j < actors.Used(); ++j) {
                        if (&actors[j] != exchangeactortoremove && actors[j].archive && actors[j].archive->Archive().Name() == archivename) {
                            lastuse = 0;
                            break;
                        }
                    }
                    if (lastuse) {
                        CTable<CArchiveResource *> &dynparents = dynarchive->Archive().Parents();
                        for (unsigned __int64 j = 0; j < dynparents.Used(); ++j) {
                            if (dynparents[j]->Archive().Name() == archivename) {
                                dynparents.Remove(i, 1);
                                break;
                            }
                        }
                    }
                    if (exchangeactortoremove->archive) {
                        OutputError(exchangeactortoremove->archive->UnloadAndShutdown(), NWriteLog::eError);
                        RAD_DELETE(exchangeactortoremove->archive);
                        exchangeactortoremove->archive = 0;
                    }
                }
                --i;
            }
        }
    }
    gsdata = newgsdata;
    unsigned int assignedname = 0;
    int namecheckitr = 0;
    while (!assignedname) {
        dyngsname = CSymbol64::Append(kDynamicGameSpaceName, MakeTStrPrintF<512>("%d", namecheckitr).Ascii(), 1);
        ++namecheckitr;
        assignedname = 1;
        for (unsigned __int64 i = 0; assignedname && i < prevdyngsnames.Used(); ++i)
            assignedname = prevdyngsnames[i] != dyngsname;
    }
    CncaGameSpace *origgs = game->GameSpace(actor.from.gamespace);
    RAD_ASSERT(origgs);
    unsigned short dynamicactoridx = (unsigned short)gsdata->actordata.nodeids.Used();
    actor.to.actor.idx = dynamicactoridx;
    actor.prevactoridx = dynamicactoridx;
    CSymbol64 actornodeid = origgs->ActorNodeID(actor.from.actor);
    CSymbol64 actorname = origgs->ActorName(actor.from.actor);
    CSymbol64 actorprefabid = origgs->ActorPrefabID(actor.from.actor);
    CSymbol64 actorarchive = origgs->ActorArchive(actor.from.actor);
    gsdata->actordata.lookup.AddKeySorted(actornodeid, dynamicactoridx);
    if (actorname != kEmptySymbol && actorname != actornodeid)
        gsdata->actordata.lookup.AddKeySorted(actorname, dynamicactoridx);
    gsdata->actordata.prefablookup.AddKeySorted(actorprefabid);
    unsigned __int64 prefabsidx = gsdata->actordata.prefablookup.FindKey(actorprefabid);
    gsdata->actordata.prefablookup.GetValue(prefabsidx).Grow(dynamicactoridx);
    gsdata->actordata.lookup.Prepare();
    gsdata->actordata.prefablookup.Prepare();
    gsdata->actordata.nodeids.Grow(actornodeid);
    gsdata->actordata.names.Grow(actorname);
    gsdata->actordata.prefabids.Grow(actorprefabid);
    gsdata->actordata.actorarchives.Grow(actorarchive);
    gsdata->actordata.numpooled.Grow(0xffff);
    CBitMap tempbitmap;
    tempbitmap.Setup(CThreadData<CStackAllocator, 0>::Instance(), 1);
    tempbitmap.SetTo(0, origgs->ActorSaves(actor.from.actor));
    gsdata->actordata.save.Append(tempbitmap);
    tempbitmap.SetTo(0, origgs->ActorDisabled(actor.from.actor));
    gsdata->actordata.disabled.Append(tempbitmap);
    tempbitmap.SetTo(0, origgs->ActorTransferable(actor.from.actor));
    gsdata->actordata.transferable.Append(tempbitmap);
    unsigned __int64 numcs = origgs->NumComponentSystems();
    for (unsigned __int64 i = 0; i < numcs; ++i) {
        CComponentSystem *compsys = origgs->ComponentSystemByIndex(i);
        unsigned __int64 csdataidx = (unsigned __int64)-1;
        CSymbol64 csname = compsys->Identity();
        for (unsigned __int64 csnameitr = 0; csnameitr < gsdata->cs.Used(); ++csnameitr) {
            if (gsdata->cs[csnameitr] == csname) {
                csdataidx = csnameitr;
                break;
            }
        }
        SComponentID compid;
        for (compsys->FirstActorComponent(actor.from.actor, compid); compid.actor.Valid(); compsys->NextActorComponent(compid)) {
            if (csdataidx == (unsigned __int64)-1) {
                csdataidx = gsdata->cs.Used();
                gsdata->cs.Grow(csname);
                gsdata->csdata.Grow((void *)0);
                gsdata->csdatacloners.Grow((void *(*)(void *))0);
                gsdata->csdatadestructors.Grow((void (*)(void *))0);
            }
            if (gsdata->csdata[csdataidx] == 0) {
                gsdata->csdata[csdataidx] = compsys->CreateData();
                gsdata->csdatacloners[csdataidx] = compsys->GetCloneDataFunction();
                gsdata->csdatadestructors[csdataidx] = compsys->GetDestroyDataFunction();
            }
            compsys->CopyComponentData(gsdata->csdata[csdataidx], actor.to.actor, compid);
        }
        if (csdataidx != (unsigned __int64)-1)
            compsys->FinalizeData(gsdata->csdata[csdataidx]);
    }
    CSymbol64 actorarchivename = origgs->ActorArchive(actor.from.actor);
    if (actorarchivename == kEmptySymbol)
        actorarchivename = origgs->LevelName();
    actor.archive = RAD_NEW(CArchiveInstance)();
    OutputError(actor.archive->LoadAndInit(actorarchivename, 0), NWriteLog::eError);
    CTable<CArchiveResource *> &dynparents = dynarchive->Archive().Parents();
    unsigned int newparent = 1;
    for (unsigned __int64 i = 0; i < dynparents.Used(); ++i) {
        if (dynparents[i]->Name() == actor.archive->Archive().Name()) {
            newparent = 0;
            break;
        }
    }
    if (newparent)
        dynparents.Grow(actor.archive->Resource());
    SLevelLoad levelload(dyngsname, 0, C3Vector::realmax);
    CncaGameSpace *dyngs = game->CreateDynamicGameSpace(levelload, &nodegraphs, gsdata->actordata, gsdata->cs, gsdata->csdata, dynarchive, 1, -1.0f);
    game->RequireGameSpace(dyngsname, 1);
    game->RegisterGameSpaceLoadCallback(dyngs, &OnGameSpaceLoadedCB, this);
}
}

namespace NRadEngine {
void CActorExchange::RemoveActorFromDynamicGameSpace(SActor &actor) {
    CSystemAllocatorSelect as_;
    CncaGameSpace *dyngs = game->GameSpace(dyngsname);
    CncaGameSpace *gs = game->GameSpace(actor.from.gamespace);
    RAD_ASSERT(dyngs);
    RAD_ASSERT(gs);
    CMemBlock savebuffer(0x20000, CThreadData<CStackAllocator, 0>::Instance());
    CMemStream savebufferstream;
    savebufferstream.SetReadWriteMemory(savebuffer.GetString(), savebuffer.Size());
    CGameSaveStream s;
    unsigned __int64 numcs = dyngs->NumComponentSystems();
    for (unsigned __int64 i = 0; i < numcs; ++i) {
        CComponentSystem *dyncompsys = dyngs->ComponentSystemByIndex(i);
        CComponentSystem *compsys = gs->FindComponentSystem(dyncompsys->Identity());
        if (!compsys)
            continue;
        SComponentID dyncompid;
        SComponentID compid;
        for (dyncompsys->FirstActorComponent(actor.to.actor, dyncompid); dyncompid.actor.Valid(); dyncompsys->NextActorComponent(dyncompid)) {
            compid = dyncompid;
            compid.actor = actor.from.actor;
            OutputError(savebufferstream.SetPos(CStream::eFromStart, 0), NWriteLog::eError);
            s.BeginSave(savebufferstream);
            OutputError(dyncompsys->SaveLoadComponent(s, dyncompid), NWriteLog::eError);
            s.End();
            OutputError(savebufferstream.SetPos(CStream::eFromStart, 0), NWriteLog::eError);
            s.BeginLoad(savebufferstream);
            OutputError(compsys->SaveLoadComponent(s, compid), NWriteLog::eError);
            s.End();
        }
    }
    for (unsigned __int64 i = 0; i < numcs; ++i) {
        CComponentSystem *dyncompsys = dyngs->ComponentSystemByIndex(i);
        SComponentID dyncompid;
        for (dyncompsys->FirstActorComponent(actor.to.actor, dyncompid); dyncompid.actor.Valid(); dyncompsys->NextActorComponent(dyncompid))
            dyncompsys->DisableComponent(dyncompsys->Component(dyncompid), eEnableTransfer);
    }
    const unsigned short dynamicactoridx = actor.to.actor.idx;
    gsdata->actordata.nodeids[dynamicactoridx] = kEmptySymbol;
    gsdata->actordata.names[dynamicactoridx] = kEmptySymbol;
    gsdata->actordata.actorarchives[dynamicactoridx] = kEmptySymbol;
    actor.to = actor.from;
    actor.transferred = 0;
}
}

namespace NRadEngine {
void CActorExchange::RemoveUnusedRecords() {
    for (__int64 i = actors.Used() - 1; i >= 0; --i) {
        SActor &actor = actors[i];
        unsigned __int64 gsidx = GamespaceIdx(actor.from.gamespace);
        if (!actor.transferred && actor.to == actor.from && gsidx != (unsigned __int64)-1
            && (actor.inside.NextTrue(0) == gsidx || actor.inside.NextTrue(0) == (unsigned __int64)-1)
            && actor.inside.NextTrue(gsidx + 1) == (unsigned __int64)-1
            && (actor.entered.Used() == 0 || (actor.entered.Used() == 1 && actor.entered[0] == gsidx)))
            RemoveActor(actor.from);
    }
    CFlagsN<32> usedgs;
    for (unsigned __int64 i = 0; i < actors.Used(); ++i) {
        SActor &actor = actors[i];
        unsigned __int64 gsidx = GamespaceIdx(actor.from.gamespace);
        if (gsidx != (unsigned __int64)-1)
            usedgs.Set_(gsidx);
        gsidx = GamespaceIdx(actor.to.gamespace);
        if (gsidx != (unsigned __int64)-1)
            usedgs.Set_(gsidx);
        for (gsidx = 0; gsidx < 32; ++gsidx) {
            if (actor.inside.True_(gsidx))
                usedgs.Set_(gsidx);
        }
        for (unsigned __int64 j = 0; j < actor.entered.Used(); ++j)
            usedgs.Set_(actor.entered[j]);
    }
    for (unsigned __int64 i = 0; i < 32; ++i) {
        CSymbol64 gsname = gamespaces[i];
        if (gsname != kEmptySymbol && usedgs.False_(i))
            RemoveGamespace(gsname);
    }
}
}

namespace NRadEngine {
void CActorExchange::OnGameSpaceLoadedCB(void *context, CncaGameSpace *gs, unsigned int success) {
    static_cast<CActorExchange *>(context)->OnGameSpaceLoaded(gs, success);
}
}

namespace NRadEngine {
void CActorExchange::OnGameSpaceLoaded(CncaGameSpace *gs, unsigned int success) {
    RAD_ASSERT(success);
    if (gs->LevelName() != dyngsname)
        return;
    CncaGameSpace *prevdyngs = 0;
    if (prevdyngsnames.Used()) {
        prevdyngs = game->GameSpace(prevdyngsnames[0]);
        RAD_ASSERT(prevdyngs && prevdyngs->Initialized() && prevdyngs->Enabled());
    }
    CMemBlock savebuffer(0x20000, CThreadData<CStackAllocator, 0>::Instance());
    CMemStream savebufferstream;
    savebufferstream.SetReadWriteMemory(savebuffer.GetString(), savebuffer.Size());
    CGameSaveStream s;
    for (unsigned __int64 actoridx = 0; actoridx < actors.Used(); ++actoridx) {
        SActor &actor = actors[actoridx];
        if (actor.to.gamespace != actor.from.gamespace) {
            CncaGameSpace *fromgs = game->GameSpace(actor.from.gamespace);
            CncaGameSpace *srcgs = 0;
            NRadEngine::SActor srcactor((unsigned short)0xffff);
            if (actor.transferred) {
                srcgs = prevdyngs;
                srcactor = actor.to.actor;
                srcactor.idx = actor.prevactoridx;
            } else {
                srcgs = fromgs;
                srcactor = actor.from.actor;
            }
            if (!srcgs)
                continue;
            unsigned __int64 numcs = srcgs->NumComponentSystems();
            for (unsigned __int64 i = 0; i < numcs; ++i) {
                CComponentSystem *compsys = srcgs->ComponentSystemByIndex(i);
                CComponentSystem *dyncompsys = gs->FindComponentSystem(compsys->Identity());
                if (!dyncompsys)
                    continue;
                OutputError(dyncompsys->PrepareForLoad(), NWriteLog::eError);
                SComponentID compid;
                SComponentID dyncompid;
                for (compsys->FirstActorComponent(srcactor, compid); compid.actor.Valid(); compsys->NextActorComponent(compid)) {
                    dyncompid = compid;
                    dyncompid.actor = actor.to.actor;
                    flags.Set(eSaveStateForTransfer);
                    OutputError(savebufferstream.SetPos(CStream::eFromStart, 0), NWriteLog::eError);
                    s.BeginSave(savebufferstream);
                    OutputError(compsys->SaveLoadComponent(s, compid), NWriteLog::eError);
                    s.End();
                    flags.Clear(eSaveStateForTransfer);
                    flags.Set(eLoadStateForTransfer);
                    OutputError(savebufferstream.SetPos(CStream::eFromStart, 0), NWriteLog::eError);
                    s.BeginLoad(savebufferstream);
                    OutputError(dyncompsys->SaveLoadComponent(s, dyncompid), NWriteLog::eError);
                    s.End();
                    flags.Clear(eLoadStateForTransfer);
                }
            }
        }
    }
    for (unsigned __int64 actoridx = 0; actoridx < actors.Used(); ++actoridx) {
        SActor &actor = actors[actoridx];
        if (actor.to.gamespace != actor.from.gamespace && !actor.transferred) {
            CncaGameSpace *origgs = game->GameSpace(actor.from.gamespace);
            if (!origgs)
                continue;
            unsigned __int64 numcs = origgs->NumComponentSystems();
            for (unsigned __int64 i = 0; i < numcs; ++i) {
                CComponentSystem *compsys = origgs->ComponentSystemByIndex(i);
                SComponentID compid;
                for (compsys->FirstActorComponent(actor.from.actor, compid); compid.actor.Valid(); compsys->NextActorComponent(compid))
                    compsys->DisableComponent(compsys->Component(compid), eEnableTransfer);
            }
        }
    }
    for (unsigned __int64 actoridx = 0; actoridx < actors.Used(); ++actoridx) {
        SActor &actor = actors[actoridx];
        if (actor.to.gamespace != actor.from.gamespace) {
            actor.transferred = 1;
            actor.prevactoridx = actor.to.actor.idx;
        }
    }
    for (unsigned __int64 prevdyngsidx = 0; prevdyngsidx < prevdyngsnames.Used(); ++prevdyngsidx) {
        game->RequireGameSpace(prevdyngsnames[prevdyngsidx], 0);
        CncaGameSpace *prevgs = game->GameSpace(prevdyngsnames[prevdyngsidx]);
        if (prevgs) {
            game->DestroyGameSpace(prevgs, 1);
            game->RegisterGameSpaceUnloadCallback(prevgs, &OnGameSpaceUnloadedCB, this);
        }
    }
}
}

namespace NRadEngine {
void CActorExchange::OnGameSpaceUnloadedCB(void *context, CSymbol64 gsname) {
    static_cast<CActorExchange *>(context)->OnGameSpaceUnloaded(gsname);
}
}

namespace NRadEngine {
void CActorExchange::OnGameSpaceUnloaded(CSymbol64 gsname) {
    CSystemAllocatorSelect as_;
    for (unsigned __int64 i = 0; i < prevdyngsnames.Used(); ++i) {
        if (prevdyngsnames[i] == gsname) {
            RAD_ASSERT(prevgsdata[i]);
            for (unsigned __int64 csdataidx = 0; csdataidx < prevgsdata[i]->csdata.Used(); ++csdataidx)
                prevgsdata[i]->csdatadestructors[csdataidx](prevgsdata[i]->csdata[csdataidx]);
            RAD_DELETE(prevgsdata[i]);
            prevdyngsnames.Remove(i, 1);
            prevgsdata.Remove(i, 1);
            break;
        }
    }
}
}

namespace NRadEngine {
void CActorExchange::ExclusiveUpdateTransferActors() {
    for (unsigned __int64 i = 0; i < actorstotransfer.Used(); ++i)
        TransferActor(actorstotransfer[i]);
    actorstotransfer.RemoveAll();
    RemoveUnusedRecords();
}
}

namespace NRadEngine {
void CActorExchange::ExclusiveUpdateRemoveActors() {
    for (unsigned __int64 i = 0; i < actorstoremove.Used(); ++i) {
        for (unsigned __int64 j = 0; j < actors.Used(); ++j) {
            if (actors[j].from == actorstoremove[i]) {
                RemoveActorFromDynamicGameSpace(actors[j]);
                break;
            }
        }
    }
    actorstoremove.RemoveAll();
    RemoveUnusedRecords();
}
}

namespace NRadEngine {
void CActorExchange::FlattenNodeGraphs() {
    nodegraphs.RemoveAll();
    for (unsigned __int64 i = 0; i < 32; ++i) {
        for (unsigned __int64 j = 0; j < gsnodegraphs[i].Used(); ++j)
            nodegraphs.Grow(&gsnodegraphs[i][j]);
    }
}
}

namespace NRadEngine {
NRadEngine::CActorExchange::CActorExchange()
    : flags(0), dyngsname(-1ll) {
    for (int i = 0; i < 32; ++i)
        gamespaces[i] = kEmptySymbol;
    gsdata = 0;
    dynarchive = 0;
}
}

namespace NRadEngine {
NRadEngine::CActorExchange::~CActorExchange()
{
    Shutdown();
}
}

namespace NRadEngine {
void CActorExchange::Initialize()
{
    CSystemAllocatorSelect as_;
    dynarchive = RAD_NEW(CArchiveResource)(CArchiveResource::DefaultInit());
    dynarchive->SetName(RAD_SYM("__dynamic"));
}
}

namespace NRadEngine {
void CActorExchange::Shutdown()
{
    CSystemAllocatorSelect as_;
    for (unsigned __int64 i = 0; i < actors.Used(); ++i) {
        SActor &actor = actors[i];
        if (actor.archive) {
            OutputError(actor.archive->UnloadAndShutdown(), NWriteLog::eError);
            RAD_DELETE(actor.archive);
            actor.archive = 0;
        }
    }

    if (gsdata) {
        for (unsigned __int64 i = 0; i < gsdata->csdata.Used(); ++i)
            gsdata->csdatadestructors[i](gsdata->csdata[i]);
        RAD_DELETE(gsdata);
        gsdata = 0;
    }

    for (unsigned __int64 i = 0; i < prevgsdata.Used(); ++i) {
        RAD_ASSERT(prevgsdata[i]);
        for (unsigned __int64 j = 0; j < prevgsdata[i]->csdata.Used(); ++j)
            prevgsdata[i]->csdatadestructors[j](prevgsdata[i]->csdata[j]);
        RAD_DELETE(prevgsdata[i]);
    }
    prevdyngsnames.RemoveAll();
    prevgsdata.RemoveAll();

    if (dynarchive) {
        CTable<CArchiveResource *> &parents = dynarchive->Archive().Parents();
        parents.RemoveAll();
        RAD_DELETE(dynarchive);
        dynarchive = 0;
    }
}
}

namespace NRadEngine {
int CActorExchange::SaveLoad(CGameSaveStream &s)
{
    CSystemAllocatorSelect as_;
    const CSymbol64 blocklabel = RAD_SYM("ActorExchange");
    s.BeginBlock(blocklabel, 0);
    if (s.Loading()) {
        Shutdown();
        Initialize();
    }

    s.CopyBuffer(gamespaces, sizeof(gamespaces));

    unsigned __int64 numactors = actors.Used();
    s.Copy(numactors);
    if (s.Loading())
        actors.Reserve(numactors);
    s.Copy(actors);
    for (unsigned __int64 i = 0; i < numactors; ++i) {
        SActor &actor = actors[i];
        CSymbol64 actorarchivename = kEmptySymbol;
        if (s.Saving() && actor.archive)
            actorarchivename = actor.archive->Archive().Name();
        s.Copy(actorarchivename);
        if (s.Loading()) {
            if ((__int64)actorarchivename != (__int64)kEmptySymbol) {
                actor.archive = RAD_NEW(CArchiveInstance)();
                OutputError(actor.archive->LoadAndInit(actorarchivename, 0), NWriteLog::eError);

                CTable<CArchiveResource *> &dynparents = dynarchive->Archive().Parents();
                unsigned int needsparent = 1;
                for (unsigned __int64 j = 0; i < dynparents.Used(); ++j) {
                    if (dynparents[j]->Name() == actor.archive->Archive().Name()) {
                        needsparent = 0;
                        break;
                    }
                }
                if (needsparent)
                    dynparents.Grow(actor.archive->Resource());
            } else {
                actor.archive = 0;
            }
        }
    }

    unsigned int hasgsdata = gsdata ? 1 : 0;
    s.Copy(hasgsdata);
    if (!hasgsdata) {
        s.EndBlock(blocklabel);
        return 0;
    }

    if (s.Loading()) {
        CMemParmsT<unsigned __int64> mp(64, 64, &CMemoryContext::System());
        gsdata = RAD_NEW(SGameSpaceData)();
        gsdata->actordata.Setup(mp);
    }

    CGameSaveStreamInspector saveinspector(s);
    saveinspector.SetAllowAllocation(1);
    RAD_RETURN_ON_ERROR(Inspect(saveinspector, gsdata->actordata, RAD_SYM("gsdata->actordata")));

    unsigned __int64 numcs = gsdata->cs.Used();
    s.Copy(numcs);
    if (s.Loading())
        gsdata->cs.Reserve(numcs);
    s.Copy(gsdata->cs);
    for (unsigned __int64 i = 0; i < numcs; ++i) {
        CComponentDataFactory *factory = game->ComponentDataRegistry().Factory(gsdata->cs[i]);
        if (!factory)
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cactorexchange.cpp", RAD_BUILD_LINE(0x344, 0x346), RAD_SYM("RAD:SAVE ERROR"), "Could not find component data factory for %s", gsdata->cs[i].String()));
        if (s.Loading()) {
            gsdata->csdata.Grow(factory->Create());
            gsdata->csdatacloners.Grow(factory->CloneFunction());
            gsdata->csdatadestructors.Grow(factory->DestroyFunction());
        }
        RAD_RETURN_ON_ERROR(factory->SaveLoad(gsdata->csdata[i], s));
    }

    if (s.Loading()) {
        dyngsname = CSymbol64::Append(kDynamicGameSpaceName, "0", 1);
        SLevelLoad levelload(dyngsname, 0, C3Vector::realmax);
        game->CreateDynamicGameSpace(levelload, &nodegraphs, gsdata->actordata, gsdata->cs, gsdata->csdata, dynarchive, 0, -1.0f);
        game->RequireGameSpace(dyngsname, 1);
    }

    CncaGameSpace *dyngs = game->GameSpace(dyngsname);
    RAD_ASSERT(dyngs);
    dyngs->SetNoSave(0);
    CMemBlock buffer(0, CMemoryContext::CurrentPtr());
    unsigned __int64 bufflen;
    if (s.Saving()) {
        RAD_RETURN_ON_ERROR(dyngs->SaveGame(buffer));
        bufflen = buffer.Size();
        s.Copy(bufflen);
        s.CopyBuffer(buffer.Get(), bufflen);
    } else {
        s.Copy(bufflen);
        buffer.Resize(bufflen, 1);
        s.CopyBuffer(buffer.Get(), bufflen);
        RAD_RETURN_ON_ERROR(dyngs->LoadGame(buffer));
    }
    dyngs->SetNoSave(1);

    s.EndBlock(blocklabel);
    return 0;
}
}

namespace NRadEngine {
void CActorExchange::OnGameSpaceEnabled(CncaGameSpace *gs)
{
    CncaGameSpace *dyngs = game->GameSpace(dyngsname);
    if (!dyngs)
        return;

    CSymbol64 gsname = gs->LevelName();
    unsigned __int64 numcs = dyngs->compsysmap.Used();

    for (unsigned __int64 i = 0; i < actors.Used(); ++i) {
        SActor actor = actors[i];
        if (!actor.transferred)
            continue;
        if (!(actor.to.gamespace == gsname))
            continue;

        for (unsigned __int64 j = 0; j < numcs; ++j) {
            CComponentSystem *dyncompsys = dyngs->compsysmap[j].value;
            SComponentID dyncompid;
            dyncompsys->FirstActorComponent(actor.to.actor, dyncompid);
            while (dyncompid.actor.Valid()) {
                dyncompsys->EnableComponent(dyncompsys->Component(dyncompid), eEnableTransfer);
                dyncompsys->NextActorComponent(dyncompid);
            }
        }
    }
}
}

namespace NRadEngine {
void CActorExchange::OnGameSpaceDisabled(CncaGameSpace *gs)
{
    CncaGameSpace *dyngs = game->GameSpace(dyngsname);
    if (!dyngs)
        return;

    CSymbol64 gsname = gs->LevelName();
    unsigned __int64 numcs = dyngs->compsysmap.Used();
    for (unsigned __int64 i = 0; i < actors.Used(); ++i)
    {
        SActor actor = actors[i];
        if (!actor.transferred || !(actor.to.gamespace == gsname))
            continue;

        for (unsigned __int64 j = 0; j < numcs; ++j)
        {
            CComponentSystem *dyncompsys = dyngs->compsysmap[j].value;
            SComponentID dyncompid;
            dyncompsys->FirstActorComponent(actor.to.actor, dyncompid);
            while (dyncompid.actor.Valid())
            {
                dyncompsys->DisableComponent(dyncompsys->Component(dyncompid), eEnableTransfer);
                dyncompsys->NextActorComponent(dyncompid);
            }
        }
    }
}
}

namespace NRadEngine {
unsigned __int64 CActorExchange::AddGamespace(CSymbol64 gs) {
    unsigned __int64 idx = GamespaceIdx(gs);
    if (idx != (unsigned __int64)-1)
        return idx;
    CThreadData<CStackAllocator, 0> stackalloc;
    for (unsigned __int64 i = 0; i < 32; ++i) {
        if (gamespaces[i] == kEmptySymbol) {
            gamespaces[i] = gs;
            idx = i;
            CncaGameSpace *gamespace = game->GameSpace(gs);
            if (gamespace) {
                unsigned __int64 numnodegraphs = gamespace->NumNodeGraphs();
                CTable<const SNodeGraph *> srcnodegraphs;
                srcnodegraphs.Setup(CMemParmsT<unsigned __int64>(numnodegraphs, 0, stackalloc));
                gamespace->NodeGraphs(srcnodegraphs);
                CTableXT<SNodeGraph> &destnodegraphs = gsnodegraphs[i];
                for (unsigned __int64 j = 0; j < numnodegraphs; ++j) {
                    destnodegraphs.Grow();
                    const SNodeGraph &srcnodegraph = *srcnodegraphs[j];
                    SNodeGraph &destnodegraph = destnodegraphs[j];
                    CComputeSizeStream sizestream;
                    CBinaryStreamInspectorWrite<1> sizeinspect(sizestream);
                    OutputError(Inspect(sizeinspect, srcnodegraph, SInspectName<CSymbol64>::Get("srcnodegraph", RAD_SYM("srcnodegraph"))), NWriteLog::eError);
                    CMemBlock memblock(0, stackalloc);
                    memblock.Resize(sizestream.Size(), 1);
                    CMemStream wstream;
                    wstream.SetReadWriteMemory(memblock.GetString(), memblock.Size());
                    CBinaryStreamInspectorWrite<1> winspect(wstream);
                    OutputError(Inspect(winspect, srcnodegraph, SInspectName<CSymbol64>::Get("srcnodegraph", RAD_SYM("srcnodegraph"))), NWriteLog::eError);
                    CMemStream rstream;
                    rstream.SetReadOnlyMemory(memblock.GetString(), memblock.Size());
                    CBinaryStreamInspectorRead<1> rinspect(rstream);
                    OutputError(Inspect(rinspect, destnodegraph, SInspectName<CSymbol64>::Get("destnodegraph", RAD_SYM("destnodegraph"))), NWriteLog::eError);
                }
            }
            FlattenNodeGraphs();
            break;
        }
    }
    return idx;
}
}

namespace NRadEngine {
unsigned __int64 CActorExchange::RemoveGamespace(CSymbol64 gs) {
    unsigned __int64 idx = GamespaceIdx(gs);
    if (idx != (unsigned __int64)-1) {
        gamespaces[idx] = kEmptySymbol;
        gsnodegraphs[idx].Reset();
        FlattenNodeGraphs();
    }
    return idx;
}
}

namespace NRadEngine {
unsigned __int64 CActorExchange::AddActor(const SActorGUID &guid) {
    unsigned __int64 idx = (unsigned __int64)-1;
    if (!actors.BinarySearch<SActor>(guid, idx)) {
        actors.Insert(idx, 0, 1);
        SActor &actor = actors[idx];
        actor.from = guid;
        actor.to = guid;
        actor.prevactoridx = guid.actor.idx;
        actor.transferred = 0;
        actor.inside.SetFlags(0);
        actor.entered.RemoveAll();
        actor.archive = 0;
        CncaGameSpace *actorgs = game->GameSpace(guid.gamespace);
        if (actorgs && actorgs->LevelHasPortals())
            actor.entered.Grow((unsigned char)GamespaceIdx(guid.gamespace));
    }
    return idx;
}
}

namespace NRadEngine {
unsigned __int64 CActorExchange::RemoveActor(const SActorGUID &guid) {
    unsigned __int64 idx = (unsigned __int64)-1;
    if (actors.BinarySearch<SActor>(guid, idx)) {
        actors.Remove(idx, 1);
        return idx;
    }
    return (unsigned __int64)-1;
}
}

namespace NRadEngine {
SActorGUID CActorExchange::OriginalGUID(const SActorGUID &guid) const {
    SActorGUID oguid = guid;
    unsigned int dynamic = guid.gamespace == dyngsname;
    for (unsigned __int64 i = 0; !dynamic && i < prevdyngsnames.Used(); ++i)
        dynamic = guid.gamespace == prevdyngsnames[i];
    if (dynamic) {
        for (unsigned __int64 i = 0; i < actors.Used(); ++i) {
            if (actors[i].to.actor == guid.actor) {
                oguid = actors[i].from;
                break;
            }
        }
    }
    return oguid;
}
}

namespace NRadEngine {
SActorGUID CActorExchange::CurrentGUID(const SActorGUID &guid) const {
    SActorGUID curguid = guid;
    unsigned __int64 idx = (unsigned __int64)-1;
    if (actors.BinarySearch<SActor>(guid, idx) && actors[idx].to.gamespace != actors[idx].from.gamespace) {
        if (flags.True(eSaveStateForTransfer)) {
            if (actors[idx].transferred)
                curguid = SActorGUID(prevdyngsnames[0], actors[idx].prevactoridx);
            else
                curguid = actors[idx].from;
        } else if (flags.True(eLoadStateForTransfer)) {
            curguid = SActorGUID(dyngsname, actors[idx].to.actor);
        } else if (actors[idx].transferred) {
            curguid = SActorGUID(dyngsname, actors[idx].to.actor);
        }
    }
    return curguid;
}
}

namespace NRadEngine {
void CActorExchange::TransferActorInside(const SActorGUID &guid, CSymbol64 gs) {
    SActorGUID oguid = OriginalGUID(guid);
    unsigned __int64 actoridx = AddActor(oguid);
    unsigned __int64 gsidx = AddGamespace(gs);
    actors[actoridx].inside.Set(1 << gsidx);
    if (actorstotransfer.Empty())
        game->RegisterExclusiveUpdate<CActorExchange, &CActorExchange::ExclusiveUpdateTransferActors>(this);
    actorstotransfer.Grow(oguid);
}
}

namespace NRadEngine {
void CActorExchange::TransferActorOutside(const SActorGUID &guid, CSymbol64 gs) {
    SActorGUID oguid = OriginalGUID(guid);
    unsigned __int64 actoridx = ActorIdx(oguid);
    unsigned __int64 gsidx = GamespaceIdx(gs);
    if (actoridx != (unsigned __int64)-1 && gsidx != (unsigned __int64)-1)
        actors[actoridx].inside.Clear(1 << gsidx);
    if (actorstotransfer.Empty())
        game->RegisterExclusiveUpdate<CActorExchange, &CActorExchange::ExclusiveUpdateTransferActors>(this);
    actorstotransfer.Grow(oguid);
}
}

namespace NRadEngine {
void CActorExchange::TransferActorEnterPortal(const SActorGUID &guid, CSymbol64 gs) {
    SActorGUID oguid = OriginalGUID(guid);
    unsigned __int64 actoridx = AddActor(oguid);
    unsigned __int64 gsidx = AddGamespace(gs);
    SActor &actor = actors[actoridx];
    unsigned int entered = 0;
    for (unsigned __int64 i = 0; i < actor.entered.Used(); ++i) {
        if (actor.entered[i] == gsidx) {
            entered = 1;
            break;
        }
    }
    if (!entered)
        actor.entered.Grow((unsigned char)gsidx);
    if (actorstotransfer.Empty())
        game->RegisterExclusiveUpdate<CActorExchange, &CActorExchange::ExclusiveUpdateTransferActors>(this);
    actorstotransfer.Grow(oguid);
}
}

namespace NRadEngine {
void CActorExchange::TransferActorExitPortal(const SActorGUID &guid, CSymbol64 gs) {
    SActorGUID oguid = OriginalGUID(guid);
    unsigned __int64 actoridx = ActorIdx(oguid);
    unsigned __int64 gsidx = GamespaceIdx(gs);
    if (actoridx != (unsigned __int64)-1 && gsidx != (unsigned __int64)-1) {
        SActor &actor = actors[actoridx];
        for (unsigned __int64 i = 0; i < actor.entered.Used(); ++i) {
            if (actor.entered[i] == gsidx) {
                actor.entered.Remove(i);
                break;
            }
        }
    }
    if (actorstotransfer.Empty())
        game->RegisterExclusiveUpdate<CActorExchange, &CActorExchange::ExclusiveUpdateTransferActors>(this);
    actorstotransfer.Grow(oguid);
}
}
