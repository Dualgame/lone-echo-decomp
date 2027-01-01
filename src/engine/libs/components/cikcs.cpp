#include "components/cikcs.h"
#include "essentials/cglobal.h"
#include "error/cerrmsg.h"
#include "game/cncagame.h"
#include "game/cncagamespace.h"
#include "components/ctransformcs.h"
#include "containers/ccompactpool.h"
#include "components/ccomponentsystem.h"
#include "components/canimationcs.h"
#include "components/ccharacterblender.h"
#include "animation/cblendertransf.h"
#include "essentials/cmemorycontext.h"

#include "engine/libs/components/ccharacterblender.h"
#include "engine/libs/animation/cjointoffsetevaluator.h"
#include "engine/libs/components/cikcs.h"
namespace NRadEngine { namespace  {
struct SInitIKCI {
public:
};
}}
static_assert(sizeof(::NRadEngine::SInitIKCI) == 1, "sizeof NRadEngine::SInitIKCI");

#include "presence/cpresencereg.h"
#include "animation/cjointoffsetevaluator.h"
#include "animation/crootevaluator.h"
#include "animation/ctransitionmanager.h"
#include "animation/data/animtypes.h"
#include "animation/data/sanimiddata.h"
#include "animation/splayanimspec.h"
#include "components/canimtreetarget.h"
#include "simulation/cclock.h"
#include "error/errormacros.h"
#include "essentials/csymbol64.h"

namespace NRadEngine {
void CIKControl::Initialize(const SIKControlNames &names, CLocalComponentHandle<CAnimationCS> &comp)
{
    CAnimationCS *acs = comp.ComponentSystem<CAnimationCS>()->GetST();
    effectorname = names.effector;
    if (effectorname != kEmptySymbol) {
        effector = RAD_NEW_IN_(acs->Allocator(), CBlenderTransfQ)();
        acs->RegisterBlender(comp.Component(), effectorname, effector);
    }
    posblender = RAD_NEW_IN_(acs->Allocator(), CCharacterBlender);
    posblender->Initialize(names.posblender, comp);
    oriblender = RAD_NEW_IN_(acs->Allocator(), CCharacterBlender);
    oriblender->Initialize(names.oriblender, comp);
}
}

namespace NRadEngine {
void CIKControl::CleanUp(CLocalComponentHandle<CAnimationCS> &anim)
{
    CAnimationCS *acs = anim.compsys;
    if (effectorname != kEmptySymbol) {
        acs->UnregisterBlender(anim.comp, effectorname);
        RAD_DELETE_IN_(acs->Allocator(), effector);
        effector = nullptr;
    }
    posblender->CleanUp(anim);
    RAD_DELETE_IN_(acs->Allocator(), posblender);
    oriblender->CleanUp(anim);
    RAD_DELETE_IN_(acs->Allocator(), oriblender);
}
}

namespace NRadEngine {
void CIKControl::Update(float dt)
{
    posblender->Update(dt);
    oriblender->Update(dt);
}
}

namespace NRadEngine {
void CIKControl::SetJointOffsetEvaluator(CJointOffsetEvaluator *evaluator) {
    CEvaluatorTarget<CJointOffsetEvaluator> target(evaluator);
    jointoffseteval = target;
}
}

namespace NRadEngine {
void CIKControl::StartBlend(float goal, float time)
{
    posblender->StartBlend(goal, time);
    oriblender->StartBlend(goal, time);
}
}
namespace NRadEngine {
int CIKCS::InitIKCI(SIKCI &ci, const SIKCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    if (!cd.ikanimid.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cikcs.cpp", 0xb6, RAD_SYM("RAD:CODE ERROR"),
                                          "Invalid IK anim for actor %s", gamespace->ActorName(cd.lookup.actorid).String());
    ci.dataidx = dataidx;
    ci.anim.Find(gamespace, compid.actor, cd.animcomp);
    if (!ci.anim.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cikcs.cpp", 0xbe, RAD_SYM("RAD:DATA ERROR"),
                                          "Invalid anim comp %s for actor %s", cd.animcomp.String(), gamespace->ActorName(cd.lookup.actorid).String());
    const unsigned __int64 n = cd.controllist.Used();
    ci.ikcontrols.Setup(CMemParmsT<unsigned __int64>(n, 0, mspace), 0);
    ci.ikcontrols.GrowAll();
    for (unsigned __int64 i = 0; i < n; ++i)
        ci.ikcontrols[i].Initialize(cd.controllist[i], ci.anim);
    SPlayAnimSpec spec;
    cd.ikanimid.FillSpec(spec);
    ci.anim.ComponentSystem<CAnimationCS>()->GetST()->SetIKChain(ci.anim.Component(), spec, &ci.iktree);
    if (!ci.iktree.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cikcs.cpp", 0xda, RAD_SYM("RAD:DATA ERROR"),
                                          "Invalid IK tree for actor %s", gamespace->ActorName(cd.lookup.actorid).String());
    return 0;
}
}

namespace NRadEngine {
int CIKCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval)
        return erval;

    SInitIKCI compinit;
    return InitializeComponentsFromData(datatable, components, &CIKCS::InitIKCI, &compinit);
}
}

namespace NRadEngine {
int CIKCS::Shutdown()
{
    for (unsigned __int64 i = 0, iused = components.numitems; i < iused; ++i) {
        SIKCI &ci = components.entries[i];
        if (ci.iktree.Valid())
            ci.iktree->Kill();
        ci.iktree = nullptr;
        for (unsigned __int64 j = 0; j < ci.ikcontrols.Used(); ++j)
            ci.ikcontrols[j].CleanUp(ci.anim);
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CIKCS::Update()
{
    const float dt = GameSpaceClock()->TimeDelta();
    for (unsigned __int64 i = 0, iused = components.numenabled; i < iused; ++i) {
        SIKCI &ci = components.entries[i];
        for (unsigned __int64 j = 0; j < ci.ikcontrols.Used(); ++j) {
            CIKControl &control = ci.ikcontrols[j];
            control.Update(dt);
            const CJointOffsetEvaluator *jointeval = control.JointOffsetEvaluator();
            if (jointeval) {
                CAnimationCS::MT *acs = ci.anim.ComponentSystem<CAnimationCS>();
                control.Effector() = acs->Joint(ci.anim.Component(), jointeval->OffsetJointName());
            }
        }
    }
}
}

namespace NRadEngine {
void CIKCS::SetIKLocked(SCompactPoolHandle h, CSymbol64 controlname, CSymbol64 evaluatorname, float blendtime, float posweight, float oriweight, unsigned int locked)
{
    SIKCI &ci = components.Get(h);
    if (!ci.iktree.Valid())
        return;
    const SIKCD::SProperties &cd = (*datatable)[ci.dataidx];
    const unsigned __int64 idx = cd.controllist.BinarySearch<SIKControlNames>(controlname);
    if (idx == 0xffffffffffffffff) {
        RAD_ASSERT(false);
        return;
    }
    CIKControl &control = ci.ikcontrols[idx];
    if (!locked) {
        CJointOffsetEvaluator *jointeval = control.JointOffsetEvaluator();
        if (jointeval)
            jointeval->ClearStaticOffset();
        control.StartBlend(0.0f, blendtime);
        control.SetJointOffsetEvaluator(nullptr);
        return;
    }
    CRootEvaluator *root = ci.iktree->Root();
    CJointOffsetEvaluator *offseteval = static_cast<CJointOffsetEvaluator *>(root->GetEvaluatorByName(evaluatorname, eEvalTypeJointOffset, nullptr));
    if (!offseteval) {
        RAD_ASSERT(false);
        return;
    }
    CAnimationCS::MT *acs = ci.anim.ComponentSystem<CAnimationCS>();
    CTransfQ offsettrans = acs->Joint(ci.anim.Component(), offseteval->OffsetJointName());
    CTransfQ jointtrans = acs->Joint(ci.anim.Component(), offseteval->JointName());
    jointtrans.Append(offsettrans.Inverse());
    offseteval->SetStaticOffset(jointtrans);
    control.Effector() = offsettrans;
    control.PosBlender().StartBlend(posweight, blendtime);
    control.OriBlender().StartBlend(oriweight, blendtime);
    control.SetJointOffsetEvaluator(offseteval);
}
}
