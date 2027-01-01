#include "essentials/csymbol64.h"
#include "animation/data/animtypes.h"
#include "animation/cevaluator.h"
#include "animation/caimconstraintevaluator.h"
#include "animation/canimclockevaluator.h"
#include "animation/canimevaluator.h"
#include "animation/cattachmentevaluator.h"
#include "animation/cblenderclockevaluator.h"
#include "animation/cdelayevaluator.h"
#include "animation/cdurationblendevaluator.h"
#include "animation/cemptyevaluator.h"
#include "animation/cjointoffsetevaluator.h"
#include "animation/cmultiplexevaluator.h"
#include "animation/cphaseanimclockevaluator.h"
#include "animation/cphaseanimevaluator.h"
#include "animation/cphysicsevaluator.h"
#include "animation/cscaleevaluator.h"
#include "animation/cspeedevaluator.h"
#include "animation/ctwistjointevaluator.h"
#include "animation/ctwoboneikevaluator.h"
#include "animation/cphaseblendutil.h"
#include "numerics/ctransf.h"
#include "engine/libs/animation/canimcommandbuffer.h"
#include "engine/libs/animation/cblender.h"
#include "engine/libs/animation/data/skeletontypes.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/logging/writelog.h"

namespace NRadEngine {
CTwoBoneIKEvaluator::~CTwoBoneIKEvaluator() {
    child->~CEvaluator();
    child = 0;
}
}

namespace NRadEngine {
int CTwoBoneIKEvaluator::Initialize(CSymbol64 name_, CSymbol64 joint1_, CSymbol64 joint2_, CEvaluator *child_, CBlender *endeffector_, CBlender *polevector_, CBlender *posblend_, CBlender *oriblend_)
{
    child = child_;
    endeffector = endeffector_;
    polevector = polevector_;
    ikblend = posblend_;
    oriblend = oriblend_;
    name = name_;
    joint1name = joint1_;
    joint2name = joint2_;
    return 0;
}
}

namespace NRadEngine {
unsigned CTwoBoneIKEvaluator::AdvanceUTime(__int64 a,SAnimUpdateContext& b) { if (child) return child->AdvanceUTime(a,b); return 0; }
}
namespace NRadEngine {
void CTwoBoneIKEvaluator::UpdateDeltaTransform(unsigned int deltajoint) {
    if (child) {
        child->UpdateDeltaTransform(deltajoint);
        deltatransform = child->deltatransform;
    } else {
        SetDeltaIdentity(deltatransform);
    }
}
}

namespace NRadEngine {
unsigned int CTwoBoneIKEvaluator::Evaluate(CAnimEvalContext &context) {
    const CSkeletonData &skel = context.skeleton;
    if (joint1parent == (unsigned int)-1 || joint1 == (unsigned int)-1 || joint2 == (unsigned int)-1) {
        joint1 = skel.JointLookup(joint1name);
        joint2 = skel.JointLookup(joint2name);
        joint1parent = skel.JointTree()[joint1].parent;
        if (joint1parent == (unsigned int)-1)
            joint1parent = skel.ZeroJoint();
        if (joint1 == (unsigned int)-1 || joint2 == (unsigned int)-1 || joint1parent == (unsigned int)-1) {
            flags.Set(0x100);
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "Invalid IK data, couldn't find joints '%s %s' to IK in '%s'", joint1name.String(), joint2name.String(), name.String());
            } while (0);
        }
    }
    unsigned int result = 0;
    if (child)
        result = child->Evaluate(context);
    if (flags.True(0x100))
        return result;
    unsigned int forceeval = 0;
    ikblendval = oriblendval = 0.0f;
    if (ikblend)
        ikblendval = ikblend->Evaluate();
    else
        forceeval = 1;
    if (oriblend)
        oriblendval = oriblend->Evaluate();
    else
        forceeval = 1;
    if (CMath::FuzzyCmpGT(ikblendval, 0.0f, 4.76837158e-07f) || CMath::FuzzyCmpGT(oriblendval, 0.0f, 4.76837158e-07f) || forceeval) {
        if (joint1 != joint2) {
            SAnimTwoBoneIKCmd &cmd = context.cmdbuffer.TwoBoneIK();
            cmd.params.joint1parent = joint1parent;
            cmd.params.joint1 = joint1;
            cmd.params.joint2 = joint2;
            cmd.params.ikblend = ikblendval;
            cmd.params.oriblend = oriblendval;
            cmd.params.endeffector = endeffector;
            cmd.params.polevector = polevector;
            cmd.params.useeffectorscale = forceeval;
        } else {
            SAnimOneBoneIKCmd &cmd = context.cmdbuffer.OneBoneIK();
            cmd.params.joint1parent = joint1parent;
            cmd.params.joint1 = joint1;
            cmd.params.ikblend = ikblendval;
            cmd.params.oriblend = oriblendval;
            cmd.params.endeffector = endeffector;
            cmd.params.useeffectorscale = forceeval;
        }
    }
    return result;
}
}
namespace NRadEngine {

unsigned CTwoBoneIKEvaluator::SetProgress(float a,SAnimUpdateContext& b) { if (child) return child->SetProgress(a,b); return 0; }
void CTwoBoneIKEvaluator::ResetDeltaTransform() { if (child) child->ResetDeltaTransform(); }
void CTwoBoneIKEvaluator::AdjustDeltaTransform(const CTransfQ& a) { if (child) child->AdjustDeltaTransform(a); }
}

namespace NRadEngine {
float CTwoBoneIKEvaluator::GetBlendedPhaseLength(unsigned __int64 a) { return child->GetBlendedPhaseLength(a); }
void CTwoBoneIKEvaluator::ShutdownAnimationTriggers() { if (child) child->ShutdownAnimationTriggers(); }
CEvaluator* CTwoBoneIKEvaluator::Child(unsigned __int64 i) { return i == 0 ? child : 0; }
}
