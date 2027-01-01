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
#include "essentials/callocator.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "animation/canimbindings.h"
#include "animation/cblender.h"
#include "animation/cblendertransf.h"
#include "engine/libs/animation/canimcommandbuffer.h"
#include "engine/libs/animation/canimik.h"
#include "engine/libs/animation/data/skeletontypes.h"
#include "engine/libs/logging/writelog.h"
namespace NRadEngine {

}
namespace NRadEngine {
CJointOffsetEvaluator::~CJointOffsetEvaluator()
{
    if (outblender && bindings)
        bindings->UnregisterBlender(outblendername);

    CAllocator *prevallocator = CMemoryContext::CurrentPtr();
    CMemoryContext::SetCurrent(CMemoryContext::CurrentPtr());
    CMemoryContext::CurrentPtr()->Free(CMemory::Destruct(outblender));
    CMemoryContext::SetCurrent(prevallocator);
    outblender = 0;

    child->~CEvaluator();
    child = 0;

    CEvaluator &base = *this;
    if (init.shareddata && init.shareddata->evallookups && flags.True(0x40) && name != kEmptySymbol) {
        init.shareddata->evallookups->RemoveEvaluator(name, this, base.EvaluatorType());
        flags.Clear(0x40);
    }
}
}

namespace NRadEngine {
int CJointOffsetEvaluator::Initialize(CAnimBindings &animbindings, CSymbol64 evalname, CSymbol64 joint_, CSymbol64 offsetjoint_, CSymbol64 outblender_, CEvaluator *child_, CBlender *offseteffector_)
{
    bindings = &animbindings;
    name = evalname;
    jointname = joint_;
    offsetjointname = offsetjoint_;
    outblendername = outblender_;
    child = child_;
    offseteffector = offseteffector_;
    outblender = RAD_NEW(CBlenderTransfQ)();
    bindings->RegisterBlender(outblendername, outblender);
    return 0;
}
}
namespace NRadEngine {
unsigned CJointOffsetEvaluator::AdvanceUTime(__int64 a,SAnimUpdateContext& b) { if (child) return child->AdvanceUTime(a,b); return 0; }
}
namespace NRadEngine {
void CJointOffsetEvaluator::UpdateDeltaTransform(unsigned int deltajoint)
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
unsigned int CJointOffsetEvaluator::Evaluate(CAnimEvalContext &context) {
    if (joint == 0xffffffff || offsetjoint == 0xffffffff) {
        joint = context.skeleton.JointLookup(jointname);
        offsetjoint = context.skeleton.JointLookup(offsetjointname);
        if (joint == 0xffffffff || offsetjoint == 0xffffffff) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Couldn't find joints '%s %s' to calulate IK offset for in '%s'", jointname.String(), offsetjointname.String(), name.String()); } while (0);
        }
    }
    unsigned int result = 0;
    if (child)
        result = child->Evaluate(context);
    SAnimJointOffsetCmd &cmd = context.cmdbuffer.JointOffset();
    cmd.params.jointidx = joint;
    cmd.params.offsetjointidx = offsetjoint;
    cmd.params.offseteffector = offseteffector;
    cmd.params.outblender = outblender;
    cmd.params.staticoffset = staticoffset;
    cmd.params.usestaticoffset = flags.True(0x100);
    return result;
}
}
namespace NRadEngine {

unsigned CJointOffsetEvaluator::SetProgress(float a,SAnimUpdateContext& b) { if (child) return child->SetProgress(a,b); return 0; }
void CJointOffsetEvaluator::ResetDeltaTransform() { if (child) child->ResetDeltaTransform(); }
void CJointOffsetEvaluator::AdjustDeltaTransform(const CTransfQ& a) { if (child) child->AdjustDeltaTransform(a); }
}
