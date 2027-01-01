#include "animation/canimtree.h"
#include "animation/cattachment.h"
#include "animation/crootevaluator.h"
#include "presence/ctarget.h"
#include "containers/cpool.h"
#include "animation/ctransitionmanager.h"
#include "engine/libs/gs/data/sgirradiancevolumedata.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "animation/cevaluatorlookups.h"
#include "presence/cpresence.h"
#include "animation/splayanimspec.h"
#include "animation/cattachmentevaluator.h"
#include "animation/canimevaluator.h"
#include "animation/data/skeletontypes.h"
#include "animation/data/animtypes.h"
#include "error/cerrordb.h"
#include "error/cerrmsg.h"
#include "error/errormacros.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "simulation/cclock.h"
#include "essentials/cmemorycontext.h"
#include <float.h>

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
static const CSymbol64 kErrorCode = RAD_SYM("TransitionManager");
}

namespace NRadEngine {
unsigned int CTransitionManager::CheckResumeCache(const SPlayAnimSpec &spec, float &startprogress) {
    RAD_ASSERT(spec.ResumeAnim());
    unsigned __int64 idx = (unsigned __int64)-1;
    if (resumecaches.BinarySearch<SResumeCache, SPlayAnimSpec>(spec, idx)) {
        SResumeCache &cache = resumecaches[idx];
        startprogress = cache.lastprogress;
        cache.timestamp = CGlobal<CClock>::Instance()->TotalTime();
        return 1;
    }
    if (resumecaches.Used() == 10) {
        unsigned __int64 removeidx = (unsigned __int64)-1;
        unsigned __int64 min = 0;
        for (unsigned __int64 i = 0; i < 10; ++i) {
            if (min < resumecaches[i].timestamp) {
                min = resumecaches[i].timestamp;
                removeidx = i;
            }
        }
        if (removeidx < idx)
            --idx;
        resumecaches.Remove(removeidx, 1);
    }
    resumecaches.Insert(idx, SResumeCache(spec), 1);
    SResumeCache &cache = resumecaches[idx];
    cache.timestamp = CGlobal<CClock>::Instance()->TotalTime();
    return 0;
}
}

namespace NRadEngine {
CTransitionManager::CTransitionManager()
    : trees(0, 0x20), resumecaches(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())) {
    resumecaches.Reserve(10);
    resumecaches.SetExpansion(0);
}
}

namespace NRadEngine {
CTransitionManager::~CTransitionManager() { Shutdown(); }
}

namespace NRadEngine {
void CTransitionManager::Initialize(unsigned int evallookuptype) {
    RAD_ASSERT(environment.evallookups == 0);
    RAD_ASSERT(environment.hintpool == 0);
    updatecontext.triggers = 0;
    if (evallookuptype == 1) {
        environment.evallookups = RAD_NEW(CAttachOnlyEvaluatorLookups)();
    } else if (evallookuptype == 2) {
        environment.evallookups = RAD_NEW(CCharacterEvaluatorLookups)();
        environment.hintpool = RAD_NEW(CHintPool)();
    }
}
}

namespace NRadEngine {
void CTransitionManager::Shutdown() {
    for (unsigned int i = trees.Iterate(-1); i != -1; i = trees.Remove(i))
        CAnimTree::Delete(trees.Get(i));
    trees.RemoveAll();
    if (environment.evallookups != 0) {
        RAD_DELETE(environment.evallookups);
        environment.evallookups = 0;
    }
    if (environment.hintpool != 0) {
        RAD_DELETE(environment.hintpool);
        environment.hintpool = 0;
    }
}
}

namespace NRadEngine {
int CTransitionManager::PlayAnimation(SPlayAnimSpec &spec, const CSkeletonData &skeleton, CAnimBindings &bindings) {
    CAnimTree *newtree = 0;
    RAD_RETURN_ON_ERROR(CAnimTree::Create(spec.name, spec, skeleton, bindings, environment, newtree));
    trees.Add(newtree);
    CRootEvaluator *newroot = newtree->Root();
    newroot->SetTreeAnimSet(spec.animset);
    CAttachment *attachpoint = 0;
    CEvaluator *target = 0;
    CAnimTree *parenttree = prcast_<CAnimTree>(spec.parenttree.Target_());
    if (parenttree != 0 || spec.parentnode != kEmptySymbol) {
        if (parenttree == 0)
            parenttree = root.GetTree();
        if (parenttree != 0)
            target = parenttree->Root()->GetEvaluatorByName(spec.parentnode, eEvalTypeAttachment, 0);
        if (target == 0) {
            if (spec.name != kEmptySymbol && spec.animset != kEmptySymbol)
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/animation/ctransitionmanager.cpp", 168, kErrorCode,
                                                  "Could not find attachment target \"%s\" with animation \"%s\" from animset \"%s\"",
                                                  spec.parentnode.String(), spec.name.String(), spec.animset.String());
            else
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/animation/ctransitionmanager.cpp", 172, kErrorCode,
                                                  "Could not find attachment target \"%s\"", spec.parentnode.String());
        }
        attachpoint = &static_cast<CAttachmentEvaluator *>(target)->Attachment();
    } else {
        attachpoint = &root;
    }
    if (attachpoint != 0 && attachpoint->HasResumeCache()) {
        UpdateResumeCache(*attachpoint, spec.parentnode);
        attachpoint->SetHasResumeCache(0);
    }
    if (spec.ResumeAnim()) {
        RAD_ASSERT(newroot->GetPrimary() != 0 && newroot->GetPrimary()->Looping());
        float cachedprogress = 0.0f;
        if (CheckResumeCache(spec, cachedprogress))
            spec.startprogress = cachedprogress;
        if (attachpoint != 0)
            attachpoint->SetHasResumeCache(1);
    }
    if (spec.startprogress > FLT_EPSILON && !spec.ContinueAnim()) {
        RAD_ASSERT(spec.startprogress < 1.0f + FLT_EPSILON);
        if (spec.startutime != 0)
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "An anim spec with a non-zero start progress should not also have a start time set as it conflicts with the init progress setting"); } while (0);
        SAnimUpdateContext context;
        newroot->SetProgress(spec.startprogress, context);
        newroot->ResetDeltaTransform();
    } else if (spec.startutime != 0 || spec.ContinueAnim()) {
        CAnimEvaluator *refeval = newroot->GetPrimary();
        RAD_ASSERT(refeval != 0);
        const unsigned __int64 udur = refeval != 0 ? refeval->UDuration() : 0;
        if (udur > 0) {
            float progress = 0.0f;
            if (spec.startprogress > FLT_EPSILON)
                progress = spec.startprogress;
            else
                progress = (float)spec.startutime / (float)udur;
            SAnimUpdateContext context;
            newroot->SetProgress(progress, context);
            newroot->ResetDeltaTransform();
            if (spec.ContinueAnim() && attachpoint->GetTree()) {
                CRootEvaluator *attachroot = attachpoint->GetTree()->Root();
                __int64 overflow = attachroot->GetUOverflow();
                SAnimUpdateContext context_;
                newroot->SetProgress(progress + (float)overflow / (float)udur, context_);
                CTransfQ olddelta = attachroot->DeltaTransform();
                olddelta.Invert();
                newroot->AdjustDeltaTransform(olddelta);
                newroot->UpdateDeltaTransform(skeleton.ZeroJoint());
            }
        }
    }
    CAnimTree *transtree = 0;
    if (spec.transitionparms.name != kEmptySymbol) {
        if (spec.transitionparms.transmode == eLinear)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/animation/ctransitionmanager.cpp", 275, RAD_SYM("RAD:DATA ERROR"),
                                              "If using a transition animation, need to supply appropriate mode");
        SPlayAnimSpec tspec(spec);
        tspec.startutime = spec.transitionparms.starttime;
        tspec.name = spec.transitionparms.name;
        tspec.animset = spec.transitionparms.animset;
        RAD_RETURN_ON_ERROR(CAnimTree::Create(spec.transitionparms.name, tspec, skeleton, bindings, environment, transtree));
        trees.Add(transtree);
    }
    switch (spec.attachmode) {
    case eAttachNone:
        attachpoint->TransitionTo(newtree, 0, spec.mask, 0);
        break;
    case eAttachTransition:
        attachpoint->TransitionTo(newtree, spec.transitionparms, spec.mask, transtree);
        break;
    default:
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/animation/ctransitionmanager.cpp", 298, RAD_SYM("Transition Manager: Invalid attachment mode")));
    }
    if (spec.newtree != 0)
        *spec.newtree = newtree;
    return 0;
}
}

namespace NRadEngine {
void CTransitionManager::KillRoot()
{
    root.Detach();
    for (unsigned int id = trees.Iterate(-1); id != -1; id = trees.Remove(id)) {
        CAnimTree *&tree = trees.Get(id);
        CAnimTree::Delete(tree);
        tree = 0;
    }
}
}

namespace NRadEngine {
unsigned int CTransitionManager::AdvanceUTime(__int64 uelapsed) {
    CAnimTree *roottree = root.GetTree();
    if (!roottree)
        return 0;
    updatecontext.realelapsed = CGlobal<CClock>::Instance()->RealTimeDeltaUs();
    return roottree->Root()->AdvanceUTime(uelapsed, updatecontext);
}
void CTransitionManager::FinalizeAdvanceUTime() { CleanUp(); }
}

namespace NRadEngine {
CAnimTree *CTransitionManager::AnimTree(CSymbol64 treename, CSymbol64 treeanimset)
{
    for (unsigned int id = trees.Iterate(-1); id != -1; id = trees.Iterate(id)) {
        CAnimTree *tree = trees.Get(id);
        CRootEvaluator *rooteval = tree ? tree->Root() : 0;
        if (rooteval && rooteval->treename == treename && rooteval->treeanimset == treeanimset)
            return tree;
    }
    return 0;
}
}

namespace NRadEngine {
void CTransitionManager::CleanUp()
{
    for (unsigned int id = trees.Iterate(-1); id != -1;) {
        CAnimTree *&tree = trees.Get(id);
        if (tree->flags.True(1) || (tree->mode == ePlayOnceAndKill && tree->root && tree->root->flags.True(1))) {
            CAnimTree::Delete(tree);
            tree = 0;
            id = trees.Remove(id);
        } else {
            id = trees.Iterate(id);
        }
    }
}
}

namespace NRadEngine {
unsigned int CTransitionManager::UpdateResumeCache(CAttachment &attachpoint, CSymbol64 parentnode) {
    CAnimTree *attachtree = attachpoint.GetTree();
    if (attachtree == 0)
        return 0;
    CRootEvaluator *root = attachtree->Root();
    if (root == 0)
        return 0;
    SResumeCache lookup(root->TreeName(), root->TreeAnimSet(), parentnode);
    unsigned __int64 idx = (unsigned __int64)-1;
    if (resumecaches.BinarySearch<SResumeCache, SResumeCache>(lookup, idx)) {
        resumecaches[idx].lastprogress = root->GetProgress();
        return 1;
    }
    return 0;
}
}
