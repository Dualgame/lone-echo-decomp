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

namespace NRadEngine {
CAimConstraintEvaluator::~CAimConstraintEvaluator()
{
    if (child)
        child->~CEvaluator();
    child = 0;
}
}

namespace NRadEngine {
int CAimConstraintEvaluator::Initialize(const CTableXT<SAimConstraintData> &constraints_, CSymbol64 name_, CEvaluator *child_)
{
    constraints = constraints_;
    name = name_;
    child = child_;
    return 0;
}
}
namespace NRadEngine {
unsigned CAimConstraintEvaluator::AdvanceUTime(__int64 a,SAnimUpdateContext& b) { if (child) return child->AdvanceUTime(a,b); return 0; }
}
namespace NRadEngine {
void CAimConstraintEvaluator::UpdateDeltaTransform(unsigned int deltajoint)
{
    if (child) {
        child->UpdateDeltaTransform(deltajoint);
        const CTransfQ &dt = child->deltatransform;
        deltatransform = dt;
    } else {
        SetDeltaIdentity(deltatransform);
    }
}
}

namespace NRadEngine {
unsigned int CAimConstraintEvaluator::Evaluate(CAnimEvalContext &context) {
    unsigned int result = 0;
    if (child)
        result = child->Evaluate(context);
    for (unsigned __int64 i = 0; i < constraints.Used(); ++i) {
        SAimConstraintData &data = constraints[i];
        SAnimAimConstraintParams &params = context.cmdbuffer.AimConstraintIK().params;
        params.jointidx = data.jointidx;
        params.targetjointidx = data.targetjointidx;
        params.upjointidx = data.upjointidx;
        params.aimdir = data.aimdir;
        params.updir = data.updir;
    }
    return result;
}
}
namespace NRadEngine {

unsigned CAimConstraintEvaluator::SetProgress(float a,SAnimUpdateContext& b) { if (child) return child->SetProgress(a,b); return 0; }
void CAimConstraintEvaluator::ResetDeltaTransform() { if (child) child->ResetDeltaTransform(); }
void CAimConstraintEvaluator::AdjustDeltaTransform(const CTransfQ& a) { if (child) child->AdjustDeltaTransform(a); }
}
