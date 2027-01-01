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
#include "engine/libs/animation/canimcommandbuffer.h"
#include "engine/libs/animation/canimphysics.h"
#include "engine/libs/animation/data/skeletontypes.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/physics/cphskeleton.h"

namespace NRadEngine {
CPhysicsEvaluator::CPhysicsEvaluator(const CEvaluatorInit &init_) :
    CEvaluator(init_),
    name(kEmptySymbol),
    progress(0.0f),
    blendoverrideamount(0.0f),
    overridevalueamount(0.0f),
    blendoverride(0),
    overridevalue(0),
    physskel(),
    cache()
{
}
}

namespace NRadEngine {
CPhysicsEvaluator::~CPhysicsEvaluator()
{
    if (child)
        child->~CEvaluator();
    RemoveFromLookup();
}
}

namespace NRadEngine {
void CPhysicsEvaluator::Initialize(CBlender *over, CBlender *val, CEvaluator *c, CSymbol64 name_, const CSkeletonData &skeleton)
{
    blendoverride = over;
    name = name_;
    overridevalue = val;
    child = c;
    progress = 0.0f;
    cache.Initialize(skeleton);
}
}

namespace NRadEngine {
void CPhysicsEvaluator::AttachPhysics(CPhTarget target)
{
    physskel = target;
}
}

namespace NRadEngine {
unsigned CPhysicsEvaluator::AdvanceUTime(__int64 a, SAnimUpdateContext& b) {
    if (child)
        child->AdvanceUTime(a, b);
    return 1;
}
}

namespace NRadEngine {
void CPhysicsEvaluator::UpdateDeltaTransform(unsigned int deltajoint)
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
unsigned int CPhysicsEvaluator::Evaluate(CAnimEvalContext &context) {
    RAD_ASSERT(!context.skeleton.NonUniformJointScale());
    unsigned int result = 0;
    if (child)
        result = child->Evaluate(context);
    if (!result)
        return 0;
    {
        CPhSkeleton *physicsskeleton = physskel.ResolveSkeleton();
        SAnimPhysicsCmd &cmd = context.cmdbuffer.Physics();
        cmd.params.physicsskeleton = physicsskeleton;
        if (physicsskeleton && !physicsskeleton->Sleeping())
            flags.Set(0x200);
        if ((physicsskeleton || flags.True(0x100)) && flags.True(0x200))
            cmd.params.posecache = &cache;
        else
            cmd.params.posecache = 0;
    }
    return result;
}
}

namespace NRadEngine {
unsigned CPhysicsEvaluator::SetProgress(float a, SAnimUpdateContext& b) {
    progress = a;
    if (child)
        child->SetProgress(a, b);
    return 1;
}
}

namespace NRadEngine {
float CPhysicsEvaluator::GetProgress() {
    if (child)
        return child->GetProgress();
    return progress;
}
}

namespace NRadEngine {
__int64 CPhysicsEvaluator::GetUOverflow() { if (child) return child->GetUOverflow(); return 0; }
}

namespace NRadEngine {
void CPhysicsEvaluator::SetUOverflow(__int64 a) { if (child) child->SetUOverflow(a); }
}

namespace NRadEngine {
unsigned __int64 CPhysicsEvaluator::UpdateBlendedUDuration(unsigned int &looping) { return child ? UpdateBlendedUDuration(looping) : 0; }
}

namespace NRadEngine {
void CPhysicsEvaluator::ShutdownAnimationTriggers() { if (child) child->ShutdownAnimationTriggers(); }
}

namespace NRadEngine {
CEvaluator* CPhysicsEvaluator::Child(unsigned __int64 i) { return i == 0 ? child : 0; }
}
