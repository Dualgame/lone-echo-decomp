#include "essentials/csymbol64.h"
#include "animation/data/animtypes.h"
#include "animation/cevaluator.h"
#include "animation/caimconstraintevaluator.h"
#include "animation/canimclockevaluator.h"
#include "animation/canimevaluator.h"
#include "animation/cattachmentevaluator.h"
#include "animation/cblenderclockevaluator.h"
#include "numerics/c3vector.h"
#include "numerics/cmath.h"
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

namespace NRadEngine {
CTwistJointEvaluator::~CTwistJointEvaluator()
{
    child->~CEvaluator();
    child = 0;
}
}

namespace NRadEngine {
int CTwistJointEvaluator::Initialize(CAnimBindings &bindings_, CSymbol64 name_, CSymbol64 twistinjointname_, CSymbol64 twistoutjoint1name_,
    CSymbol64 twistoutjoint2name_, const C3Vector &twistinaxis_, const C3Vector &twistoutaxis1_, const C3Vector &twistoutaxis2_,
    float twistoutweight1_, float twistoutweight2_, CBlender *twistblend_, CEvaluator *child_)
{
    bindings = &bindings_;
    name = name_;
    twistinjointname = twistinjointname_;
    twistinaxis = twistinaxis_;
    twistinaxis.Normalize();
    twistoutjoint1name = twistoutjoint1name_;
    twistoutaxis1 = twistoutaxis1_;
    twistoutaxis1.Normalize();
    twistoutweight1 = twistoutweight1_;
    twistoutjoint2name = twistoutjoint2name_;
    twistoutaxis2 = twistoutaxis2_;
    twistoutaxis2.Normalize();
    twistoutweight2 = twistoutweight2_;
    twistblend = twistblend_;
    child = child_;
    lasthemisphere = 0.0f;
    return 0;
}
}
namespace NRadEngine {
unsigned CTwistJointEvaluator::AdvanceUTime(__int64 a,SAnimUpdateContext& b) { if (child) return child->AdvanceUTime(a,b); return 0; }
}
namespace NRadEngine {
void CTwistJointEvaluator::UpdateDeltaTransform(unsigned int deltajoint)
{
    if (child) {
        child->UpdateDeltaTransform(deltajoint);
        deltatransform = child->deltatransform;
    } else {
        SetDeltaIdentity(deltatransform);
    }
}

}

namespace NRadEngine {
unsigned int CTwistJointEvaluator::Evaluate(CAnimEvalContext &context)
{
    if (twistinjoint == (unsigned int)-1 || twistoutjoint1 == (unsigned int)-1) {
        twistinjoint = context.skeleton.JointLookup(twistinjointname);
        twistoutjoint1 = context.skeleton.JointLookup(twistoutjoint1name);
        if ((__int64)twistoutjoint2name != (__int64)kEmptySymbol)
            twistoutjoint2 = context.skeleton.JointLookup(twistoutjoint2name);
        if (twistinjoint == (unsigned int)-1 || twistoutjoint1 == (unsigned int)-1)
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Couldn't find joints '%s' for IK Twist in '%s'", twistinjointname.String(), name.String()); } while (0);
    }
    unsigned int result = 0;
    if (child)
        result = child->Evaluate(context);
    twistblendval = 1.0f;
    if (twistblend)
        twistblendval = twistblend->Evaluate();
    SAnimTwistJointCmd &cmd = context.cmdbuffer.TwistJointIK();
    cmd.params.twistinjoint = twistinjoint;
    cmd.params.twistoutjoint1 = twistoutjoint1;
    cmd.params.twistoutjoint2 = twistoutjoint2;
    cmd.params.twistinaxis = twistinaxis;
    cmd.params.twistoutaxis1 = twistoutaxis1;
    cmd.params.twistoutaxis2 = twistoutaxis2;
    cmd.params.twistoutweight1 = twistoutweight1;
    cmd.params.twistoutweight2 = twistoutweight2;
    cmd.params.twistblend = twistblendval;
    cmd.params.lasthemisphere = &lasthemisphere;
    return result;
}
}
namespace NRadEngine {

unsigned CTwistJointEvaluator::SetProgress(float a,SAnimUpdateContext& b) { if (child) return child->SetProgress(a,b); return 0; }
}

namespace NRadEngine {
void CTwistJointEvaluator::ResetDeltaTransform() { if (child) child->ResetDeltaTransform(); }
void CTwistJointEvaluator::AdjustDeltaTransform(const CTransfQ& a) { if (child) child->AdjustDeltaTransform(a); }
}
