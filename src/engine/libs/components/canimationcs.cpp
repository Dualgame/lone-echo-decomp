#include "engine/libs/animation/canimsamplemask.h"
#include "engine/libs/animation/ctransitionmanager.h"
#include "engine/libs/archive/carchive.h"
#include "engine/libs/archive/carchiveresource.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cpool.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/animation/blenderutils.h"
#include "engine/libs/animation/clayerevaluator.h"
#include "engine/libs/animation/crootevaluator.h"
#include "engine/libs/nodes/canimationfeature.h"
#include "engine/libs/animation/splayanimspec.h"
#include "engine/libs/game/cgamespaceselect.h"
#include "engine/libs/components/canimtreetarget.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/animation/cattachmentevaluator.h"
#include "engine/libs/animation/canimsetresource.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/presence/cpresencereg.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include "engine/libs/os/thread/csysthread_win_xb1.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/threading/cthreaddata.h"
#include <stddef.h>
#include "engine/libs/components/canimtreehandle.h"

#include "engine/libs/components/canimationcs.h"
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { namespace  {
struct SInitAnimationCI {
public:
    ::NRadEngine::CModelCS * mcs;
    ::NRadEngine::CTransformCS * tcs;
    ::NRadEngine::CPhysicsCS * pcs;
};
}}
static_assert(sizeof(::NRadEngine::SInitAnimationCI) == 24, "sizeof NRadEngine::SInitAnimationCI");
static_assert(offsetof(::NRadEngine::SInitAnimationCI, mcs) == 0, "offsetof NRadEngine::SInitAnimationCI::mcs");
static_assert(offsetof(::NRadEngine::SInitAnimationCI, tcs) == 8, "offsetof NRadEngine::SInitAnimationCI::tcs");
static_assert(offsetof(::NRadEngine::SInitAnimationCI, pcs) == 16, "offsetof NRadEngine::SInitAnimationCI::pcs");
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "engine/libs/animation/canimcontroller.h"

namespace NRadEngine {
SAnimationCI::SAnimationCI()
    : dataidx(0xffffffffffffffff)
    , animfeature(0)
    , earlyupdatemask(0)
    , animtreehandles(CMemParmsT<unsigned __int64>(kMaxAnimTreeCount, 0, CMemoryContext::CurrentPtr()))
    , animtreehandlestokill(CMemParmsT<unsigned __int64>(kMaxAnimTreeCount, 0, CMemoryContext::CurrentPtr()))
    , rootnode(kEmptySymbol)
    , flags(0)
    , pad_(0)
    , blenders(0)
{
}
}

namespace NRadEngine {
int SAnimationCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle component) {
    s.Copy(rootnode);
    s.Copy(flags);

    unsigned __int64 earlyupdatebufflen = CAnimSampleMask::RequiredMemory(*earlyupdatemask->Skeleton());
    const unsigned __int64 earlyupdatebufflenmax = earlyupdatebufflen;
    s.Copy(earlyupdatebufflen);
    unsigned int earlyupdatesenabled = earlyupdatemask->Enabled();
    s.Copy(earlyupdatesenabled);
    if (s.Loading())
        earlyupdatemask->SetEnabled(earlyupdatesenabled);
    earlyupdatebufflen = CMath::Min(earlyupdatebufflen, earlyupdatebufflenmax);
    s.CopyBuffer(earlyupdatemask->RawMasksBuffer(), earlyupdatebufflen);

    CAnimController &controller = animfeature->Controller();
    const CPool<CAnimTree *, 0, 0> &animtrees = controller.AnimTrees();
    unsigned __int64 numtrees;
    CSymbol64 name((__int64)-1);
    CSymbol64 animset((__int64)-1);
    CSymbol64 parentnode((__int64)-1);
    float progress;
    if (s.Saving()) {
        numtrees = 0;
        for (unsigned int i = animtrees.Iterate((unsigned int)-1); i != (unsigned int)-1; i = animtrees.Iterate(i))
            ++numtrees;
        s.Copy(numtrees);
        for (unsigned int i = animtrees.Iterate((unsigned int)-1); i != (unsigned int)-1; i = animtrees.Iterate(i)) {
            CAnimTree *tree = animtrees.Get(i);
            CRootEvaluator *root = tree->Root();
            name = root->TreeName();
            animset = root->TreeAnimSet();
            parentnode = tree->ParentNode();
            progress = root->GetProgress();
            s.Copy(name);
            s.Copy(animset);
            s.Copy(parentnode);
            s.Copy(progress);
        }
    } else {
        controller.KillAnimationRoot();
        s.Copy(numtrees);
        for (unsigned __int64 i = 0; i < numtrees; ++i) {
            s.Copy(name);
            s.Copy(animset);
            s.Copy(parentnode);
            s.Copy(progress);
            SPlayAnimSpec spec;
            spec.name = name;
            spec.animset = animset;
            spec.parentnode = parentnode;
            spec.startprogress = progress;
            OutputError(controller.PlayAnim(spec), NWriteLog::eError);
        }
    }

    CSymbol64 rootanimname = kEmptySymbol;
    CSymbol64 rootanimset = kEmptySymbol;
    if (s.Saving() && roottree.Valid() && roottree.Instance() && roottree->Root()) {
        rootanimname = roottree->Root()->TreeName();
        rootanimset = roottree->Root()->TreeAnimSet();
    }
    s.Copy(rootanimname);
    s.Copy(rootanimset);
    if (s.Loading())
        roottree = CCachedTarget<CAnimTree>(controller.AnimTree(rootanimname, rootanimset));
    s.Copy(controller.RealAnimators());
    return 0;
}
}

namespace NRadEngine {
inline void CAnimationCS::SetRootNode(SCompactPoolHandle component, CSymbol64 node) { components.Get(component).rootnode = node; }

int CAnimationCS::InitAnimCI(SAnimationCI &ci, const SAnimationCD::SResource &resdata, SComponentID compid, SCompactPoolHandle component, unsigned __int64 dataidx, void *userdata) {
    SInitAnimationCI &init = *static_cast<SInitAnimationCI *>(userdata);
    const SAnimationCD::SInitData &initdata = resdata.initdatatable[dataidx];
    ci.dataidx = dataidx;
    init.mcs->BindAnimation(*this, compid);
    if (!ci.animfeature)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/canimationcs.cpp", 172, RAD_SYM("RAD:DATA ERROR"),
                                          "Actor '%s' includes an ncaAnimation component (%s) but does not have a model with an animation feature.",
                                          gamespace->ActorDisplayName(compid.actor), compid.componentname.String());

    ci.animfeature->SetManualUpdate(1);
    ci.animfeature->Controller().SetMaxRealAnimators(initdata.maxrealanimators);
    ci.animfeature->Controller().Bindings().SetMaxBlenders(initdata.maxblenders);
    ci.animfeature->Controller().Bindings().SetMaxAnimTriggers(initdata.maxanimtriggers);

    ci.blenders = RAD_NEW_IN_(*mspace, CTableXT<SManualBlender>)();
    ci.blenders->Setup(CMemParmsT<unsigned __int64>(initdata.blenders.Used(), 0, mspace), 0);
    ci.blenders->GrowAll();
    for (unsigned __int64 i = 0; i < initdata.blenders.Used(); ++i) {
        const SAnimationCD::SBlenderData &blenderdata = initdata.blenders[i];
        SManualBlender &blender = (*ci.blenders)[i];
        blender.name = blenderdata.name;
        blender.cur = blenderdata.defaultvalue;
        ci.animfeature->Controller().Bindings().RegisterBlender(blender.name, &blender.blender);
    }

    if (initdata.setupanim.Valid()) {
        SPlayAnimSpec spec;
        initdata.setupanim.FillSpec(spec);
        ci.roottree = CCachedTarget<CAnimTree>(CAnimationCS::PlayAnimation(component, spec, gamespace->LevelName(), 0));
    }
    if (initdata.baseanim.Valid()) {
        SPlayAnimSpec spec;
        initdata.baseanim.FillSpec(spec);
        CAnimationCS::PlayAnimation(component, spec, gamespace->LevelName(), 0);
    }

    ci.earlyupdatemask = RAD_NEW_IN_(*mspace, CAnimSampleMask)();
    ci.earlyupdatemask->SetEnabled(0);
    ci.earlyupdatemask->Initialize(&ci.animfeature->Skeleton());
    ci.earlyupdatemask->Flood(0);

    ci.scriptmask = RAD_NEW_IN_(*mspace, CAnimSampleMask)();
    ci.scriptmask->Initialize(&ci.animfeature->Skeleton());
    ci.scriptmask->Flood(1);
    ci.scriptmask->SetEnabled(1);

    ci.trans = init.tcs->Component(compid.actor, kEmptySymbol);
    if (!ci.trans.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/canimationcs.cpp", 244, RAD_SYM("RAD:DATA ERROR"),
                                          "Actor '%s' includes an ncaAnimation component (%s) but was unable to find a valid transform component.",
                                          gamespace->ActorDisplayName(compid.actor), compid.componentname.String());

    if (init.pcs) {
        CSymbol64 physname = compid.componentname;
        if (physname == Identity())
            physname = CPhysicsCS::Identity_();
        ci.phys = init.pcs->Component(compid.actor, physname);
        if (init.pcs->IsComponentValid(ci.phys))
            ci.flags.SetTo(0x2, init.pcs->UsePhysicsBounds(ci.phys));
    }

    SetRootNode(component, initdata.defaultnode);
    return 0;
}
}

namespace NRadEngine {
int CAnimationCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}

namespace NRadEngine {
int CAnimationCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}

namespace NRadEngine {
void CAnimationCS::OnComponentDisabled(SCompactPoolHandle comp) {
    CComponentSystem::OnComponentDisabled(comp);
    ClearAnimDelta(comp);
}
}

namespace NRadEngine {
template <> inline CAnimTreeHandle *CMemory::Construct<CAnimTreeHandle>(void *mem) { return new (mem) CAnimTreeHandle(CAnimTreeHandle::DefaultInit()); }
CAnimTree *CAnimationCS::AddAnimTreeHandle(SCompactPoolHandle component, CAnimTreeTarget *target, SPlayAnimSpec &spec, CAnimTree *tree) {
    SAnimationCI &ci = components.Get(component);
    if (!target) {
        return tree;
    } else if (!tree) {
        *target = nullptr;
        return tree;
    }

    unsigned __int64 idx = (unsigned __int64)-1;
    if (!ci.animtreehandles.BinarySearch<CAnimTreeHandle>(spec, idx)) {
        const unsigned __int64 poolidx = animtreehandlepool.Grow();
        CAllocatorSelect sel(mspace);
        CAnimTreeHandle *handleptr = &animtreehandlepool[poolidx];
        CMemory::Construct<CAnimTreeHandle>(handleptr);
        handleptr->poolidx = poolidx;
        ci.animtreehandles.Insert(idx, handleptr, 1);
    }

    CAnimTreeHandle &handle = *ci.animtreehandles[idx];
    handle.key.name = spec.name;
    handle.key.parentnode = spec.parentnode;
    handle.tree = CCachedTarget<CAnimTree>(tree);
    handle.anim.Set(GetMT(), component);
    *target = &handle;
    return handle.tree.Instance();
}
}

namespace NRadEngine {
void CAnimationCS::DestroyAnimTreeHandles(CTable<CAnimTreeHandle *> &handles)
{
    CAllocatorSelect sel(mspace);
    while (handles.Used() > 0) {
        unsigned __int64 idx = handles[handles.Last()]->poolidx;
        CMemory::Destruct(handles[handles.Last()]);
        animtreehandlepool.Free(idx);
        handles.RemoveLast();
    }
}
}

namespace NRadEngine {
CAnimTree *CAnimationCS::PlayAnimationInternal(SAnimationCI &ci, SPlayAnimSpec &spec) {
    CAnimationFeature *anim = ci.animfeature;
    if (spec.mask && spec.mask->Skeleton() != &anim->Skeleton())
        spec.mask = 0;

    if (spec.NoRestart()) {
        CRootEvaluator *root = 0;
        if (CAnimTree *parent = prcast_<CAnimTree>(spec.parenttree.Target_()))
            root = parent->Root();
        else
            root = static_cast<CRootEvaluator *>(anim->Controller().GetRootEvaluator());
        if (root) {
            if (spec.parentnode == kEmptySymbol) {
                if (root->TreeName() == spec.name && root->TreeAnimSet() == spec.animset)
                    return ci.roottree.Instance();
            } else {
                CAttachmentEvaluator *attacheval = static_cast<CAttachmentEvaluator *>(root->GetEvaluatorByName(spec.parentnode, eEvalTypeAttachment, 0));
                if (attacheval) {
                    CAttachment &attachment = attacheval->Attachment();
                    CAnimTree *tree = attachment.GetTree();
                    if (tree) {
                        root = tree->Root();
                        if (root->TreeName() == spec.name && root->TreeAnimSet() == spec.animset) {
                            attachment.IncChangeTag();
                            return tree;
                        }
                    }
                }
            }
        }
    }

    anim->Controller().SetTimeScale(spec.timescale);
    CTarget newtree;
    spec.newtree = spec.newtree ? spec.newtree : &newtree;
    CAllocatorSelect sel(mspace);
    OutputError(anim->PlayAnim(spec), NWriteLog::eError);
    return prcast_<CAnimTree>(spec.newtree->Target_());
}
}

namespace NRadEngine {
inline unsigned int CAnimationCS::CanPlayAnimation(SPlayAnimSpec spec, CSymbol64 animgsname) {
    RAD_ASSERT(0);
    if (spec.name == kEmptySymbol || spec.animset == kEmptySymbol)
        return 0;
    const CncaGameSpace::MT *animgs = gamespace->GameSpaceMT(animgsname);
    if (!animgs)
        return 0;
    if (animgs->ShuttingDown())
        return 0;
    return 1;
}
}

namespace NRadEngine {
CAnimationCS::CAnimationCS(const CComponentSystemInit &init) : CComponentSystem(init) , data(nullptr) {
}
}

namespace NRadEngine {
CAnimationCS::~CAnimationCS() {}
}

namespace NRadEngine {
int CAnimationCS::Initialize() {
    RAD_CHECK_RETURN(CComponentSystem::Initialize());

    SInitAnimationCI compinit;
    compinit.mcs = GameSpaceMT()->GetST()->FindComponentSystem<CModelCS>();
    if (!compinit.mcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/canimationcs.cpp", 463, RAD_SYM("RAD:CODE ERROR"),
                                          "CModelCS not found in gamespace (%s) during CAnimationCS::Initialize", "");
    compinit.tcs = GameSpaceMT()->GetST()->FindComponentSystem<CTransformCS>();
    if (!compinit.tcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/canimationcs.cpp", 468, RAD_SYM("RAD:CODE ERROR"),
                                          "CTransformCS not found in gamespace (%s) during CAnimationCS::Initialize", "");
    compinit.pcs = GameSpaceMT()->GetST()->FindComponentSystem<CPhysicsCS>();

    animtreehandlepool.Initialize(kMaxAnimTreeHandleCount, mspace);
    return InitializeComponentsFromData(data, components, &CAnimationCS::InitAnimCI, &compinit);
}
}

namespace NRadEngine {
int CAnimationCS::RemoveReferences() {
    const unsigned __int64 count = components.numitems;
    for (unsigned __int64 i = 0; i < count; ++i) {
        SAnimationCI& ci = components.entries[i];
        if (ci.animfeature) {
            ci.animfeature->Controller().KillAnimationRoot();
            if (ci.blenders) {
                for (unsigned __int64 j = 0; j < ci.blenders->Used(); ++j) {
                    SManualBlender &blender = (*ci.blenders)[j];
                    ci.animfeature->Controller().Bindings().UnregisterBlender(blender.name);
                }
            }
        }
    }
    return 0;
}
}

namespace NRadEngine {
int CAnimationCS::Shutdown() {
    const unsigned __int64 iused = components.numitems;
    for (unsigned __int64 i = 0; i < iused; ++i) {
        SAnimationCI &ci = components.entries[i];
        DestroyAnimTreeHandles(ci.animtreehandles);
        DestroyAnimTreeHandles(ci.animtreehandlestokill);
        if (ci.earlyupdatemask)
            RAD_DELETE_IN_(*mspace, ci.earlyupdatemask);
        if (ci.scriptmask)
            RAD_DELETE_IN_(*mspace, ci.scriptmask);
        if (ci.blenders)
            RAD_DELETE_IN_(*mspace, ci.blenders);
    }
    components.Shutdown();
    animtreehandlepool.Shutdown();
    data = 0;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CAnimationCS::OnArchiveUnload(CArchiveResource &archive) {
    const CSymbol64 archivename = archive.Archive().Name();
    for (unsigned short i = 0; i < components.numitems; ++i) {
        CAnimController &controller = components.entries[i].animfeature->Controller();
        const CPool<CAnimTree *, 0, 0> &animtrees = controller.AnimTrees();
        unsigned int killedanims = 0;
        for (unsigned int j = animtrees.Iterate((unsigned int)-1); j != (unsigned int)-1; j = animtrees.Iterate(j)) {
            CAnimTree *tree = animtrees.Get(j);
            if (tree) {
                CAnimSetResource *animsetresource = tree->ResourceInstance().Resource();
                if (animsetresource) {
                    CArchive *animsetarchive = animsetresource->Archive();
                    if (animsetarchive && animsetarchive->Name() == archivename) {
                        do {
                            NWriteLog::WriteLog(NWriteLog::eError, 0,
                                                "Killing animation %s in animset %s, playing on the actor %s, because the archive %s which contains the animset is unloading. "
                                                "The animation should be stopped before this archive is unloaded.",
                                                tree->Root() ? tree->Root()->TreeName().String() : "", tree->Root() ? tree->Root()->TreeAnimSet().String() : "",
                                                gamespace->ActorDisplayName(components.owners[i].actor), archivename.String());
                        } while (0);
                        tree->Kill();
                        killedanims = 1;
                    }
                }
            }
        }
        if (killedanims)
            controller.FlushDeadAnims();
    }
}
}

namespace NRadEngine {
void CAnimationCS::BindFeature(SCompactPoolHandle component, CAnimationFeature *animfeature) { components.Get(component).animfeature = animfeature; }
}

namespace NRadEngine {
void CAnimationCS::UpdateEarly() {
    const unsigned __int64 timedeltaus = GameSpaceClock()->TimeDeltaUs();
    const CTable<SAnimationCD::SRuntimeData> &runtimedatatable = data->runtimedatatable;
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SAnimationCI &component = components.entries[i];
        DestroyAnimTreeHandles(component.animtreehandlestokill);

        CAnimationFeature *animfeat = component.animfeature;
        CAnimController &controller = animfeat->Controller();
        if (!controller.GetRootEvaluator() && !controller.HasActiveAnimators())
            continue;

        controller.UpdateTime(timedeltaus);
        controller.FinalizeUpdateTime();
        if (component.flags.True(0x1) && controller.RequiresPoseUpdate())
            animfeat->UpdatePose(0x21, component.earlyupdatemask, updategroup, 0);
        if (component.flags.True(0x4) || runtimedatatable[component.dataidx].useanimdelta)
            controller.UpdateDeltaTransform(1);
    }
    for (unsigned short i = components.numenabled; i < components.numitems; ++i)
        DestroyAnimTreeHandles(components.entries[i].animtreehandlestokill);
}
}

namespace NRadEngine {
void CAnimationCS::UpdateAnimDelta() {
    const float dt = GameSpaceClock()->TimeDelta();
    if (CMath::FuzzyCmpEQ(dt, 0.0f, 4.76837158e-7f))
        return;
    const float invdt = 1.0f / dt;
    const CTable<SAnimationCD::SRuntimeData> &runtimedatatable = data->runtimedatatable;
    CTransformCS *tcs = gamespace->FindComponentSystemMT<CTransformCS>();
    CPhysicsCS *pcs = gamespace->FindComponentSystemMT<CPhysicsCS>();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        const SAnimationCI &ci = components.entries[i];
        if (!runtimedatatable[ci.dataidx].useanimdelta)
            continue;
        CAnimController &controller = ci.animfeature->Controller();
        CQuaternion rot = tcs->LocalRotation(ci.trans);
        CQuaternion invrot = rot.UnitInverse();
        CTransfQ delta = controller.Delta();
        C3Vector localvel = invrot * (delta.T() * invdt);
        CQuaternion deltarot = delta.R();
        const unsigned int hasphys = pcs && pcs->IsComponentValid(ci.phys);
        if (hasphys && pcs->IntegrationEnabled(ci.phys)) {
            pcs->DeferredSetLocalVelocity(ci.phys, localvel);
        } else {
            if (hasphys)
                localvel += pcs->InheritedLocalVelocity(ci.phys);
            tcs->DeferredSetLocalPosition(ci.trans, tcs->LocalPosition(ci.trans) + localvel * dt);
        }
        tcs->DeferredSetLocalRotation(ci.trans, (rot * deltarot).Normalized());
    }
}
}

namespace NRadEngine {
void CAnimationCS::UpdateAnimationsGlobal() {
    mtupdateitr = 0;
    CGlobal<CTaskScheduler> scheduler(0);
    const unsigned short count = (unsigned short)(uint16_(scheduler->UsedKernels()) + 1);
    TaskedUpdate(&CAnimationCS::UpdateAnimationsGlobalMT, count, 1, "UpdateAnimationsGlobal");
}
}

namespace NRadEngine {
void CAnimationCS::UpdateIKGlobal() {
    mtupdateitr = 0;
    CGlobal<CTaskScheduler> scheduler(0);
    const unsigned short count = (unsigned short)(uint16_(scheduler->UsedKernels()) + 1);
    TaskedUpdate(&CAnimationCS::UpdateIKGlobalMT, count, 1, "UpdateAnimationsGlobal");
}
}

namespace NRadEngine {
void CAnimationCS::UpdateAnimationsGlobalMT(unsigned int, unsigned int) {
    CTable<CAnimationCS *> cs(CMemParmsT<unsigned __int64>(GameSpaceMT()->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance()));
    GlobalGetST(cs);

    const unsigned __int64 numcs = cs.Used();
    if (numcs == 0)
        return;

    TUpdateItr itr;
    itr.val = mtupdateitr;
    while (itr.itr.csitr < numcs) {
        TUpdateItr nextitr = itr;
        ++nextitr.itr.ciitr;
        if (nextitr.itr.ciitr >= cs[nextitr.itr.csitr]->components.numenabled) {
            ++nextitr.itr.csitr;
            nextitr.itr.ciitr = 0;
        }
        if (CSysThread::AtomicUpdateVariable64(&mtupdateitr, itr.val, nextitr.val)) {
            if (itr.itr.csitr < numcs && itr.itr.ciitr < cs[itr.itr.csitr]->components.numenabled) {
                SAnimationCI &ci = cs[itr.itr.csitr]->components.entries[itr.itr.ciitr];
                CAnimationFeature *animfeat = ci.animfeature;
                CAnimController &controller = animfeat->Controller();
                if (controller.RequiresPoseUpdate())
                    animfeat->UpdatePose(0x9, 0, 0, 0);
            }
        }
        itr.val = mtupdateitr;
    }
}
}

namespace NRadEngine {
void CAnimationCS::UpdateIKGlobalMT(unsigned int, unsigned int) {
    CTable<CAnimationCS *> cs(CMemParmsT<unsigned __int64>(GameSpaceMT()->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance()));
    GlobalGetST(cs);

    const unsigned __int64 numcs = cs.Used();
    if (numcs == 0)
        return;

    TUpdateItr itr;
    itr.val = mtupdateitr;
    while (itr.itr.csitr < numcs) {
        TUpdateItr nextitr = itr;
        ++nextitr.itr.ciitr;
        if (nextitr.itr.ciitr >= cs[nextitr.itr.csitr]->components.numenabled) {
            ++nextitr.itr.csitr;
            nextitr.itr.ciitr = 0;
        }
        if (CSysThread::AtomicUpdateVariable64(&mtupdateitr, itr.val, nextitr.val)) {
            if (itr.itr.csitr < numcs && itr.itr.ciitr < cs[itr.itr.csitr]->components.numenabled) {
                SAnimationCI &ci = cs[itr.itr.csitr]->components.entries[itr.itr.ciitr];
                CAnimationFeature *animfeat = ci.animfeature;
                CAnimController &controller = animfeat->Controller();
                unsigned __int64 updateflags = 0x4;
                if (ci.flags.False(0x2))
                    updateflags |= 0x10;
                if (controller.RequiresIKUpdate())
                    updateflags |= 0x2;
                animfeat->UpdatePose(updateflags, 0, 0, 0);
            }
        }
        itr.val = mtupdateitr;
    }
}
}
namespace NRadEngine {

CAnimTree *CAnimationCS::PlayAnimation(SCompactPoolHandle component, SPlayAnimSpec spec, CSymbol64 animgsname, CAnimTreeTarget *target) {
    if (!CanPlayAnimation(spec, animgsname))
        return 0;
    CncaGameSpace::MT *animgs = gamespace->GameSpaceMT(animgsname);
    RAD_ASSERT(animgs->LevelArchiveLoaded());
    CGameSpaceSelect sel(animgs);
    SAnimationCI &ci = components.Get(component);
    if (spec.parenttree == CTarget()) {
        ci.roottree.Refresh();
        spec.parenttree = CTarget(ci.roottree.Instance());
    }
    if (spec.parentnode == kEmptySymbol)
        spec.parentnode = ci.rootnode;
    return AddAnimTreeHandle(component, target, spec, PlayAnimationInternal(ci, spec));
}
}

namespace NRadEngine {
static void MaskAnimJoint(CAnimSampleMask &mask, unsigned __int64 jointidx, unsigned int t, unsigned int r, unsigned int s) {
    if (t)
        mask.SetTransformTUsage(eJointTransform, jointidx, 0);
    if (r)
        mask.SetTransformRUsage(eJointTransform, jointidx, 0);
    if (s)
        mask.SetTransformSUsage(eJointTransform, jointidx, 0);
}

CAnimTree *CAnimationCS::PlayAnimation(SCompactPoolHandle component, SPlayAnimSpec spec, CSymbol64 animgsname, CAnimTreeTarget *target, CFixedTable<CSymbol64, 4> maskjoints) {
    if (!CanPlayAnimation(spec, animgsname))
        return 0;
    if (maskjoints.Used() > 0) {
        SAnimationCI &ci = components.Get(component);
        unsigned int maskedany = 0;
        for (unsigned __int64 i = 0; i < maskjoints.Used(); ++i) {
            const CSymbol64 jointname = maskjoints[i];
            const unsigned int jointidx = JointIndex(component, jointname);
            if (jointidx == 0xffffffff) {
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "Invalid joint %s found when trying to mask from script", jointname.String());
                } while (0);
                continue;
            }
            maskedany = 1;
            MaskAnimJoint(*ci.scriptmask, jointidx, 1, 1, 1);
        }
        if (maskedany && !ci.scriptmask->HasAll()) {
            spec.mask = ci.scriptmask;
        } else {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "PlayAnimation with masked joints called but did not mask any joints");
            } while (0);
        }
    }
    return PlayAnimation(component, spec, animgsname, target);
}
}

namespace NRadEngine {
void CAnimationCS::KillAnimationRoot(SCompactPoolHandle handle) {
    components.Get(handle).animfeature->Controller().KillAnimationRoot();
}
}

namespace NRadEngine {
void CAnimationCS::CondemnAnimTreeHandle(SCompactPoolHandle handle, CAnimTreeHandle::SKey key) {
    SAnimationCI &ci = components.Get(handle);
    const unsigned __int64 idx = ci.animtreehandles.BinarySearch<CAnimTreeHandle>(key);
    if (idx == (unsigned __int64)-1)
        return;
    if (!ci.animtreehandles[idx]->condemned)
        return;
    ci.animtreehandlestokill.Grow(ci.animtreehandles[idx]);
    ci.animtreehandles.Remove(idx, 1);
}
}

namespace NRadEngine {
void CAnimationCS::RestoreAnimTreeHandle(SCompactPoolHandle component, CAnimTreeHandle *handle) {
    if (!handle) {
        return;
    }
    SAnimationCI &ci = components.Get(component);
    unsigned int killed = 0;
    const unsigned __int64 count = ci.animtreehandlestokill.Used();
    for (unsigned __int64 i = 0; i < count; ++i) {
        if (ci.animtreehandlestokill[i] == handle) {
            killed = 1;
            ci.animtreehandlestokill.SwapEntries(i, count - 1);
            ci.animtreehandlestokill.RemoveLast();
            break;
        }
    }
    if (killed) {
        unsigned __int64 index;
        ci.animtreehandles.BinarySearch<CAnimTreeHandle>(handle->key, index);
        ci.animtreehandles.Insert(index, handle);
        return;
    }
    handle->condemned = 0;
}
}

namespace NRadEngine {
void CAnimationCS::UpdateAnimTreeHandle(SCompactPoolHandle handle, const SPlayAnimSpec &spec, CAnimTree *newtree)
{
    SAnimationCI &ci = components.Get(handle);
    unsigned __int64 idx = 0xffffffffffffffff;
    if (ci.animtreehandles.BinarySearch<CAnimTreeHandle>(spec, idx))
    {
        CAnimTreeHandle *handleptr = ci.animtreehandles[idx];
        handleptr->tree = CCachedTarget<CAnimTree>(newtree);
    }
}
}

namespace NRadEngine {
void CAnimationCS::UpdateResumeCache(SCompactPoolHandle component, CAttachment &attachpoint, CSymbol64 parentnode) { components.Get(component).animfeature->Controller().UpdateResumeCache(attachpoint, parentnode); }
}

namespace NRadEngine {
unsigned __int64 CAnimationCS::GenerateRealAnimator(SCompactPoolHandle component, CSymbol64 channelid, CAnimController::EAnimatorType type, float value, float blend, unsigned persistent) {
    CAnimController& controller = components.Get(component).animfeature->Controller();
    unsigned __int64 animator = -1;
    OutputError(controller.GenerateRealAnimator(channelid,type,value,blend,persistent,animator), (NWriteLog::ELogLevel)8);
    return animator;
}
}

namespace NRadEngine {
void CAnimationCS::UpdateRealAnimator(SCompactPoolHandle component, unsigned __int64 handle, float newvalue, float newblend) { components.Get(component).animfeature->Controller().UpdateRealAnimator(handle, newvalue, newblend); }
}

namespace NRadEngine {
void CAnimationCS::UpdateRealAnimators(const CTable<SRealAnimatorUpdate> *updates) {
    for (unsigned __int64 i = 0; i < updates->Used(); ++i) {
        const SRealAnimatorUpdate &update = (*updates)[i];
        components.Get(update.component).animfeature->Controller().UpdateRealAnimator(update.handle, update.newvalue, update.newblend);
    }
}
}

namespace NRadEngine {
void CAnimationCS::TerminateRealAnimator(SCompactPoolHandle component, unsigned __int64 handle, unsigned int fadeout) { components.Get(component).animfeature->Controller().TerminateRealAnimator(handle, fadeout); }
}
namespace NRadEngine {
CTransfQ CAnimationCS::Joint(SCompactPoolHandle cmpt, CSymbol64 joint) const { return Joint(cmpt, JointIndex(cmpt, joint)); }
}

namespace NRadEngine {
CTransfQ CAnimationCS::Joint(SCompactPoolHandle component, unsigned int idx) const {
    CAnimationFeature *animation = components.Get(component).animfeature;
    CTransfQ transform(C3Vector(0.0f), CQuaternion(), 1.0f);
    if (idx != 0xffffffff && idx != animation->Skeleton().ZeroJoint())
        animation->Joint(idx, transform);
    return transform;
}
}
namespace NRadEngine {
CTransfQS CAnimationCS::JointTransfQS(SCompactPoolHandle cmpt, CSymbol64 joint) const { return JointTransfQS(cmpt, JointIndex(cmpt, joint)); }
}

namespace NRadEngine {
CTransfQS CAnimationCS::JointTransfQS(SCompactPoolHandle component, unsigned int idx) const {
    CAnimationFeature *animation = components.Get(component).animfeature;
    CTransfQS transform(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f));
    if (idx != 0xffffffff && idx != animation->Skeleton().ZeroJoint())
        animation->Joint(idx, transform);
    return transform;
}
}

namespace NRadEngine {
void CAnimationCS::SetJoint(SCompactPoolHandle component, CSymbol64 name, CTransfQ transform) {
    const unsigned int idx = JointIndex(component, name);
    SetJoint(component, idx, transform);
}
}

namespace NRadEngine {
void CAnimationCS::SetJoint(SCompactPoolHandle handle, unsigned int joint, CTransfQ transform) {
    CAnimationFeature *animation = components.Get(handle).animfeature;
    animation->SetJoint(joint, transform);
}
}

namespace NRadEngine {
void CAnimationCS::SetJointAndChildren(SCompactPoolHandle component, CSymbol64 name, CTransfQ transform) {
    const unsigned int idx = JointIndex(component, name);
    SetJointAndChildren(component, idx, transform);
}
void CAnimationCS::SetJointAndChildren(SCompactPoolHandle component, unsigned int joint, CTransfQ transform) {
    CAnimationFeature *animation = components.Get(component).animfeature;
    animation->SetJointAndChildren(joint, transform);
}
}
namespace NRadEngine {
unsigned int CAnimationCS::JointIndex(SCompactPoolHandle component, CSymbol64 name) const {
    return components.Get(component).animfeature->JointIndex(name);
}
}

namespace NRadEngine {
unsigned int CAnimationCS::SimpleRealIndex(SCompactPoolHandle component, CSymbol64 node, CSymbol64 attribute) const {
    return components.Get(component).animfeature->SimpleRealIndex(node, attribute);
}
}

namespace NRadEngine {
float CAnimationCS::SimpleReal(SCompactPoolHandle component, unsigned int index) const {
    const CAnimationFeature *anim = components.Get(component).animfeature;
    float real = 0.0f;
    if (index != 0xffffffff)
        anim->SimpleReal(index, real);
    return real;
}
}

namespace NRadEngine {
void CAnimationCS::RegisterBlender(SCompactPoolHandle component, CSymbol64 name, CBlender *blender) {
    RAD_ASSERT(components.IsValidHandle(component));
    SAnimationCI &ci = components.Get(component);
    CAnimationFeature *anim = ci.animfeature;
    if (anim) {
        CAnimController &controller = anim->Controller();
        controller.Bindings().RegisterBlender(name, blender);
    }
}
}
namespace NRadEngine {
void CAnimationCS::UnregisterBlender(SCompactPoolHandle component, CSymbol64 name) {
    CAnimationFeature *feature = components.Get(component).animfeature;
    if (feature)
        feature->Controller().Bindings().UnregisterBlender(name);
}
}

namespace NRadEngine {
CBlender *CAnimationCS::FindBlender(SCompactPoolHandle component, CSymbol64 name) const { return components.Get(component).animfeature->Controller().Bindings().FindBlender(name); }
}

namespace NRadEngine {
void CAnimationCS::SetEarlyUpdateJoint(SCompactPoolHandle handle, unsigned int jointindex, unsigned int t, unsigned int r, unsigned int s) {
    if (jointindex == 0xffffffff)
        return;
    SAnimationCI &ci = components.Get(handle);
    const CSkeletonData &skeleton = ci.animfeature->Skeleton();
    if (skeleton.CountUsage(eJointTransform) > jointindex) {
        ci.earlyupdatemask->SetTransformTUsage(eJointTransform, jointindex, t);
        ci.earlyupdatemask->SetTransformRUsage(eJointTransform, jointindex, r);
        ci.earlyupdatemask->SetTransformSUsage(eJointTransform, jointindex, s);
        const unsigned int newstate = ci.earlyupdatemask->HasAtLeastOne();
        ci.earlyupdatemask->SetEnabled(newstate);
        ci.flags.SetTo(0x1, newstate);
    }
}
}

namespace NRadEngine {
CAnimTree *CAnimationCS::SetIKChain(SCompactPoolHandle handle, SPlayAnimSpec &spec, CAnimTreeTarget *target)
{
    SAnimationCI &ci = components.Get(handle);
    CTarget newtree;
    spec.newtree = &newtree;
    OutputError(ci.animfeature->SetIKChain(spec), NWriteLog::eError);
    return AddAnimTreeHandle(handle, target, spec, static_cast<CAnimTree *>(spec.newtree->Target_()));
}
}

namespace NRadEngine {
inline void CAnimationCS::ClearAnimDelta(SCompactPoolHandle cmpt) {
    SAnimationCI &ci = components.Get(cmpt);
    ci.animfeature->Controller().ClearDelta();
}
}

namespace NRadEngine {
CAnimTree *CAnimationCS::RootTree(SCompactPoolHandle component) const {
    const SAnimationCI &ci = components.Get(component);
    ci.roottree.Refresh();
    return ci.roottree.Instance();
}
}

namespace NRadEngine {
CRootEvaluator *CAnimationCS::RootEvaluator(SCompactPoolHandle handle) const
{
    const SAnimationCI &ci = components.Get(handle);
    if (ci.roottree.Valid())
        return ci.roottree->Root();
    return static_cast<CRootEvaluator *>(ci.animfeature->Controller().GetRootEvaluator());
}
}

namespace NRadEngine {
void CAnimationCS::SetLayerPaused(SCompactPoolHandle component, unsigned __int64 layer, unsigned int paused) {
    CRootEvaluator *root = RootEvaluator(component);
    if (root->Child(0)->EvaluatorType() != eEvalTypeLayer)
        return;
    static_cast<CLayerEvaluator *>(root->Child(0))->SetLayerPaused(layer, paused);
}
}
namespace NRadEngine {
void CAnimationCS::SetLayerPaused(SCompactPoolHandle cmpt, CSymbol64 layer, unsigned int paused) {
    CRootEvaluator *root = RootEvaluator(cmpt);
    if (root->Child(0)->EvaluatorType() == eEvalTypeLayer)
        static_cast<CLayerEvaluator *>(root->Child(0))->SetLayerPaused(layer, paused);
}
}

namespace NRadEngine {
float CAnimationCS::GetLayerProgress(SCompactPoolHandle handle, CSymbol64 name) const {
    CRootEvaluator *root = RootEvaluator(handle);
    if (root->Child(0)->EvaluatorType() != static_cast<EEvalType>(0x12)) {
        return 0.0f;
    }
    return static_cast<CLayerEvaluator *>(root->Child(0))->GetLayerProgress(name);
}
}

namespace NRadEngine {
volatile __int64 CAnimationCS::mtupdateitr;
}

namespace NRadEngine {
const CSkeletonData &CAnimationCS::Skeleton(SCompactPoolHandle component) const { return components.Get(component).animfeature->Skeleton(); }
}

namespace NRadEngine {
const CAnimPose &CAnimationCS::CurrentPose(SCompactPoolHandle component) const { return components.Get(component).animfeature->Controller().CurrentPose(); }
}
namespace NRadEngine {
CAnimPose &CAnimationCS::WritableCurrentPose(SCompactPoolHandle cmpt) { return components.Get(cmpt).animfeature->Controller().CurrentPose(); }
}

namespace NRadEngine {
void CAnimationCS::SetAnimPoseDirty(SCompactPoolHandle component) { components.Get(component).animfeature->Controller().SetAnimPoseDirty(1); }
}

namespace NRadEngine {
void CAnimationCS::SetIKPoseDirty(SCompactPoolHandle component) { components.Get(component).animfeature->Controller().SetIKPoseDirty(1); }
}

namespace NRadEngine {
float CAnimationCS::LayerBlend(SCompactPoolHandle component, unsigned __int64 layer) {
    CEvaluator *root = components.Get(component).animfeature->Controller().GetRootEvaluator();
    return static_cast<CLayerEvaluator *>(root->Child(0))->Layer(layer).OutputBlend();
}
}

namespace NRadEngine {
float CAnimationCS::LayerBlend(SCompactPoolHandle handle, CSymbol64 layer) {
    CLayerEvaluator* layers = static_cast<CLayerEvaluator*>(
        components.Get(handle).animfeature->Controller().GetRootEvaluator()->Child(0));
    const unsigned __int64 index = layers->LayerIdx(layer);
    return LayerBlend(handle, index);
}
}

namespace NRadEngine {
void CAnimationCS::SetLayerBlend(SCompactPoolHandle component, unsigned __int64 layer, float blend) {
    CEvaluator *root = components.Get(component).animfeature->Controller().GetRootEvaluator();
    static_cast<CLayerEvaluator *>(root->Child(0))->Layer(layer).SnapBlend(blend);
}
}

namespace NRadEngine {
void CAnimationCS::SetLayerBlend(SCompactPoolHandle handle, CSymbol64 name, float blend) {
    CEvaluator *root = components.Get(handle).animfeature->Controller().GetRootEvaluator();
    CLayerEvaluator *layers = static_cast<CLayerEvaluator *>(root->Child(0));
    const unsigned __int64 layer = layers->LayerIdx(name);
    SetLayerBlend(handle, layer, blend);
}
}

namespace NRadEngine {
void CAnimationCS::ClearLayer(SCompactPoolHandle handle, unsigned __int64 layer, float blend, float blendin, float blendout) {
    CEvaluator *root = components.Get(handle).animfeature->Controller().GetRootEvaluator();
    static_cast<CLayerEvaluator *>(root->Child(0))->ClearLayer(layer, blend, blendin, blendout);
}
}

namespace NRadEngine {
void CAnimationCS::ClearLayer(SCompactPoolHandle handle, CSymbol64 layer, float blend, float blendin, float blendout) {
    CEvaluator *root = components.Get(handle).animfeature->Controller().GetRootEvaluator();
    static_cast<CLayerEvaluator *>(root->Child(0))->ClearLayer(layer, blend, blendin, blendout);
}
}

namespace NRadEngine {
float CAnimationCS::BlenderValue(SCompactPoolHandle component, CSymbol64 name) const {
    const SAnimationCI &ci = components.Get(component);
    const unsigned __int64 idx = ci.blenders->BinarySearch<SManualBlender>(name);
    if (idx != (unsigned __int64)-1)
        return (*ci.blenders)[idx].cur;
    return -1.0f;
}
}

namespace NRadEngine {
void CAnimationCS::SetBlenderValue(SCompactPoolHandle h, CSymbol64 name, float val) {
    const SAnimationCI &ci = components.Get(h);
    const unsigned __int64 idx = ci.blenders->BinarySearch<SManualBlender>(name);
    if (idx != (unsigned __int64)-1)
        (*ci.blenders)[idx].cur = val;
}
}

namespace NRadEngine {
unsigned int CAnimationCS::HasChannelID(SCompactPoolHandle hcomponentpool, CSymbol64 channel) const {
    SAnimationCI &ci = components.Get(hcomponentpool);
    if (ci.animfeature)
        return ci.animfeature->Controller().HasChannelID(channel);
    return 0;
}
}
namespace NRadEngine {
void CAnimationCS::Teleport(SCompactPoolHandle cmpt, const CTransfQ &) { ClearAnimDelta(cmpt); }
}
namespace NRadEngine {

}
namespace NRadEngine {

}

NRadEngine::CAnimTrigger *NRadEngine::CAnimationCS::FindAnimTrigger(SCompactPoolHandle component, CSymbol64 name, CSymbol64 parentnode)
{
    SAnimationCI &ci = components.Get(component);
    return ci.animfeature->Controller().Bindings().FindAnimTrigger(name, parentnode);
}

unsigned __int64 NRadEngine::CAnimationCS::FindAllAnimTriggers(SCompactPoolHandle component, CSymbol64 name, CTable<SAnimTrigger *> &triggers, CSymbol64 parentnode)
{
    SAnimationCI &ci = components.Get(component);
    return ci.animfeature->Controller().Bindings().FindAllAnimTriggers(name, triggers, parentnode);
}

namespace NRadEngine {
void StandIn_canimationcs(CAnimSampleMask *masks, SAnimationCD::SProperties *props) { delete[] masks; delete[] props; }
}
