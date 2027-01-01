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
#include "essentials/cmemory.h"
#include "animation/canimtree.h"
#include "essentials/csymbol64.h"
#include "animation/cevaluatorlookups.h"
#include "animation/crootevaluator.h"
#include "engine/libs/animation/canimcommandbuffer.h"
#include "engine/libs/animation/canimsamplemask.h"
#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {

}
namespace NRadEngine {
unsigned short *CHintPool::GetPool()
{
    unsigned int pool = deadt;
    if (pool != (unsigned int)-1) {
        SBucketEntry &entry = entries[pool];
        deadt = entry.next;
        entry.next = (unsigned int)-1;
        CMemory::Fill(framehints + pool * 400, 0, 800);
        return framehints + pool * 400;
    }

    if (usedc == 100)
        return 0;

    entries[usedc].next = (unsigned int)-1;
    CMemory::Fill(framehints + usedc * 400, 0, 800);
    return framehints + usedc++ * 400;
}
}

namespace NRadEngine {
void CHintPool::FreePool(unsigned short *pool) {
    const unsigned int idx = (unsigned int)(pool - framehints) / 400;
    entries[idx].next = deadt;
    deadt = idx;
}
}

namespace NRadEngine {
static unsigned int IsNullBlend(float blend, const CAnimEvalContext &context)
{
    const CAnimSampleMask *mask = context.maskstack.Current();
    return CMath::FuzzyCmpEQ(blend, 0.0f, 4.76837158e-07f) || (mask && mask->Enabled() && !mask->HasAtLeastOne());
}
}

namespace NRadEngine {
void CEvaluator::SetDeltaIdentity(CTransfQ &out)
{
    out.SetI();
}
}

namespace NRadEngine {
CEvaluator::CEvaluator(const CEvaluatorInit &init_) : flags(0), init(init_), uoverflow(0)
{
}
}
namespace NRadEngine {
CEvaluator::~CEvaluator() {}
}
namespace NRadEngine {
CEvaluator *CEvaluator::GetEvaluatorByName(CSymbol64 name, EEvalType type, CAnimTree *parenttree)
{
    if (init.shareddata && init.shareddata->evallookups) {
        CEvaluator *result = init.shareddata->evallookups->GetEvaluatorByName(name, type, parenttree);
        if (result)
            return result;
    }
    if (init.parenttree) {
        for (CEvaluatorIterator iter(init.parenttree->root); iter.forks.Used() && iter.forks.GetLast().parent; ++iter) {
            CEvaluator *eval = iter.forks.GetLast().parent;
            if (eval->EvaluatorType() == type && eval->Name() == name)
                return eval;
        }
    }
    return 0;
}
}
namespace NRadEngine {

}
namespace NRadEngine {
unsigned int CEvaluator::AddEvaluatorToLookupOnInit(EEvalType type) {
    switch (type)
    {
    case 1:
    case 22:
        return 0;
    case 2:
    case 11:
    case 13:
    case 15:
    case 16:
    case 18:
    case 20:
    case 24:
        return 1;
    default:
        return 0;
    }
}
}

namespace NRadEngine {
void BlendEvaluatorOnPose(CEvaluator &rhs, float blend, CAnimEvalContext &context)
{
    blend = CMath::Clamp(blend, 0.0f, 1.0f);
    if (!IsNullBlend(blend, context)) {
        CAnimCommandBuffer &cmds = context.cmdbuffer;
        cmds.PushPose();
        if (rhs.Evaluate(context))
            cmds.PoseBlend().blend = blend;
        else
            cmds.PopPose();
    }
}
}
namespace NRadEngine {

}

namespace NRadEngine {
void AddEvaluatorOnPose(CEvaluator &rhs, float blend, CAnimEvalContext &context)
{
    blend = CMath::Clamp(blend, 0.0f, 1.0f);
    if (!IsNullBlend(blend, context)) {
        CAnimCommandBuffer &cmds = context.cmdbuffer;
        cmds.PushPose();
        if (rhs.Evaluate(context))
            cmds.PoseAdd().blend = blend;
        else
            cmds.PopPose();
    }
}
}

namespace NRadEngine {
unsigned int BlendEvaluators(CEvaluator &lhs, CEvaluator &rhs, float blend, CAnimEvalContext &context, const CAnimSampleMask *smask, CAnimSampleMask *srefmask)
{
    blend = CMath::Clamp(blend, 0.0f, 1.0f);
    unsigned int result = 0;
    unsigned int samemask = 1;
    if (smask && smask->Enabled())
        samemask = context.maskstack.Current() == smask;
    if (CMath::FuzzyCmpEQ(blend, 0.0f, 4.76837158e-07f) && samemask) {
        result = lhs.Evaluate(context);
    } else if (CMath::FuzzyCmpEQ(blend, 1.0f, 4.76837158e-07f) && samemask) {
        result = rhs.Evaluate(context);
    } else {
        result = lhs.Evaluate(context);
        RAD_ASSERT(result);
        CAnimSampleMaskContext mc(context.maskstack, smask, srefmask);
        BlendEvaluatorOnPose(rhs, blend, context);
    }
    return result;
}
}

namespace NRadEngine {
unsigned int AddEvaluators(CEvaluator &lhs, CEvaluator &rhs, float blend, CAnimEvalContext &context, const CAnimSampleMask *smask, CAnimSampleMask *srefmask)
{
    blend = CMath::Clamp(blend, 0.0f, 1.0f);
    unsigned int result = lhs.Evaluate(context);
    RAD_ASSERT(result);
    unsigned int samemask = 1;
    if (smask && smask->Enabled())
        samemask = context.maskstack.Current() == smask;
    if (CMath::FuzzyCmpGT(blend, 0.0f, 4.76837158e-07f) || !samemask) {
        CAnimSampleMaskContext mc(context.maskstack, smask, srefmask);
        AddEvaluatorOnPose(rhs, blend, context);
    }
    return result;
}
}

namespace NRadEngine {
unsigned int CEvaluator::IsActive() const { return 1; }
}
