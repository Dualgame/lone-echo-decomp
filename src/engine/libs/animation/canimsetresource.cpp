#include <JRSMemory.h>
#include "animation/data/canimdata.h"
#include "essentials/csymbol64.h"
#include "animation/data/animtypes.h"
#include "animation/cevaluator.h"
#include "animation/data/canimtriggerdata.h"
#include "animation/data/skeletontypes.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/threading/clocker.h"
#include "engine/libs/threading/creentrantmutex.h"
#include "presence/cpresencefactory.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
#include "animation/cemptyevaluator.h"
#include "animation/canimsetresource.h"
#include "animation/data/animtreetypes.h"
#include "animation/canimbindings.h"
#include "animation/ctwowayevaluator.h"
#include "animation/cthreewayevaluator.h"
#include "animation/cautolayerevaluator.h"
#include "animation/ctwoboneikevaluator.h"
#include "animation/cjointoffsetevaluator.h"
#include "animation/ctwistjointevaluator.h"
#include "animation/caimconstraintevaluator.h"
#include "animation/csyncevaluator.h"
#include <new>
#include "animation/clayerevaluator.h"
#include "animation/ccurveevaluator.h"
#include "animation/crootevaluator.h"
#include "essentials/safecast.h"
#include "containers/ctable.h"
#include "containers/ctablext.h"
#include "animation/canimtrigger.h"
#include "animation/cblender.h"
#include "animation/data/canimtreedata.h"
#include "animation/canimevaluator.h"
#include "animation/cattachmentevaluator.h"
#include "animation/cblenderclockevaluator.h"
#include "animation/cdelayevaluator.h"
#include "animation/cdurationblendevaluator.h"
#include "animation/cphaseblendutil.h"
#include "animation/cmultiplexevaluator.h"
#include "animation/canimclockevaluator.h"
#include "animation/cphaseanimevaluator.h"
#include "animation/cphysicsevaluator.h"
#include "animation/cscaleevaluator.h"
#include "animation/cspeedevaluator.h"
#include "animation/cphaseanimclockevaluator.h"
namespace NRadEngine { struct SSortStruct; }
namespace NRadEngine {
struct SSortStruct {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int fc;
    ::NRadEngine::SPad<4> pad;
    unsigned int operator>(const ::NRadEngine::SSortStruct &) const;
};
}
static_assert(sizeof(::NRadEngine::SSortStruct) == 16, "sizeof NRadEngine::SSortStruct");
static_assert(offsetof(::NRadEngine::SSortStruct, name) == 0, "offsetof NRadEngine::SSortStruct::name");
static_assert(offsetof(::NRadEngine::SSortStruct, fc) == 8, "offsetof NRadEngine::SSortStruct::fc");
static_assert(offsetof(::NRadEngine::SSortStruct, pad) == 12, "offsetof NRadEngine::SSortStruct::pad");
#include "engine/libs/animation/data/cquantizedanimchannels.h"
#include "engine/libs/animation/data/cuncompressedanimchannels.h"
#include "engine/libs/animation/data/sanimsetdata.h"
#include "engine/libs/io/cbinarystreaminspectorattach.h"

namespace NRadEngine {
unsigned int CAnimTreeDef::CalcSize(const SAnimTreeSize &size, unsigned __int64 masksize)
{
    const unsigned int nummasks = size.layercount + size.twowaycount + size.threewaycount + 1;
    const unsigned int maskmemsize = nummasks * uint32_(masksize) * 2;
    return (unsigned int)(maskmemsize + sizeof(CRootEvaluator)
        + size.emptycount * sizeof(CEmptyEvaluator)
        + size.animcount * sizeof(CAnimEvaluator)
        + size.physcount * sizeof(CPhysicsEvaluator)
        + size.speedcount * sizeof(CSpeedEvaluator)
        + size.scalecount * sizeof(CScaleEvaluator)
        + size.delaycount * sizeof(CDelayEvaluator)
        + size.blenderclockcount * sizeof(CBlenderClockEvaluator)
        + size.twowaycount * sizeof(CTwoWayEvaluator)
        + size.threewaycount * sizeof(CThreeWayEvaluator)
        + size.multiplexcount * sizeof(CMultiplexEvaluator)
        + size.animclockcount * sizeof(CAnimClockEvaluator)
        + size.attachmentcount * sizeof(CAttachmentEvaluator)
        + size.twoboneikcount * sizeof(CTwoBoneIKEvaluator)
        + size.jointoffsetcount * sizeof(CJointOffsetEvaluator)
        + size.twistcount * sizeof(CTwistJointEvaluator)
        + size.aimconstraintevalcount * sizeof(CAimConstraintEvaluator)
        + size.constraintcount * sizeof(SAimConstraintData)
        + size.layerevalcount * sizeof(CLayerEvaluator)
        + size.layercount * sizeof(CLayerInst)
        + size.autolayercount * sizeof(CAutoLayerEvaluator)
        + size.curveevalcount * sizeof(CCurveEvaluator)
        + size.durationblendevalcount * sizeof(CDurationBlendEvaluator)
        + size.phaseanimcount * sizeof(CPhaseAnimEvaluator)
        + size.phaseanimclockcount * sizeof(CPhaseAnimClockEvaluator)
        + size.synccount * sizeof(CSyncEvaluator)
        + size.symcount * sizeof(CSymbol64)
        + size.realcount * sizeof(float));
}
}

namespace NRadEngine {
void CAnimTreeDef::UnpackTriggers(SUnpackParams &p, unsigned int triggercount, CAnimEvaluator *eval)
{
    CLockerT<CReentrantMutex> exclusiveL__(*CGlobal<CReentrantMutex>::Instance(), 1);
    for (unsigned int i = 0; i < triggercount; i++) {
        CAnimTrigger *trigger = 0;
        const SEvalTrigger &trigdef = *reinterpret_cast<const SEvalTrigger *>(p.def);
        p.def += sizeof(SEvalTrigger);
        CSymbol64 identity = p.animtriggerdatalist->TypeOf(trigdef.dataidx);
        CAnimTriggerInit *init = p.bindings.AnimTriggerInit();
        CAnimTriggerInit temp(CAnimTrigger::Category_(), identity);
        if (!init)
            init = &temp;
        init->SetIdentity(identity);
        init->animbindings = &p.bindings;
        init->animtriggerdata = &(*p.animtriggerdatalist)[trigdef.dataidx];
        init->scene = p.scene;
        trigger = CreatePresence<CAnimTrigger>(identity, init);
        if (trigger) {
            RAD_ASSERT(eval != 0);
            eval->BindAnimationTrigger(trigger);
        }
        if (trigger)
            trigger->Initialize(0);
    }
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalEmpty(SUnpackParams &p) const
{
    const SEvalEmpty &evaldef = *reinterpret_cast<const SEvalEmpty *>(p.def);
    p.def += sizeof(SEvalEmpty);
    p.bytesleft -= sizeof(CEmptyEvaluator);
    CEmptyEvaluator *eval = new (p.mem) CEmptyEvaluator(p.evalinit);
    if (int erval = eval->Initialize(evaldef.name))
        return erval;
    p.mem += sizeof(CEmptyEvaluator);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalAnim(SUnpackParams &p) const
{
    const SEvalAnim &evaldef = *reinterpret_cast<const SEvalAnim *>(p.def);
    p.def += sizeof(SEvalAnim);
    p.bytesleft -= sizeof(CAnimEvaluator);
    CAnimEvaluator *eval = new (p.mem) CAnimEvaluator(p.evalinit);
    if (int erval = eval->Initialize(evaldef.animname, p.skeleton, evaldef.name))
        return erval;
    p.mem += sizeof(CAnimEvaluator);
    UnpackTriggers(p, evaldef.triggercount, eval);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalPhysics(SUnpackParams &p) const
{
    const SEvalPhysics &evaldef = *reinterpret_cast<const SEvalPhysics *>(p.def);
    p.def += sizeof(SEvalPhysics);
    p.bytesleft -= sizeof(CPhysicsEvaluator);
    CPhysicsEvaluator *eval = new (p.mem) CPhysicsEvaluator(p.evalinit);
    p.mem += sizeof(CPhysicsEvaluator);
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    eval->Initialize(p.bindings.FindBlender(evaldef.blendoverride), p.bindings.FindBlender(evaldef.overridevalue), p.result, evaldef.name, p.skeleton);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalSpeed(SUnpackParams &p) const
{
    const SEvalSpeed &evaldef = *reinterpret_cast<const SEvalSpeed *>(p.def);
    p.def += sizeof(SEvalSpeed);
    p.bytesleft -= sizeof(CSpeedEvaluator);
    CSpeedEvaluator *eval = new (p.mem) CSpeedEvaluator(p.evalinit);
    p.mem += sizeof(CSpeedEvaluator);
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    eval->Initialize(p.bindings.FindBlender(evaldef.blender), evaldef.minspeed, evaldef.maxspeed, p.result, evaldef.name);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalScale(SUnpackParams &p) const
{
    const SEvalScale &evaldef = *reinterpret_cast<const SEvalScale *>(p.def);
    p.def += sizeof(SEvalScale);
    p.bytesleft -= sizeof(CScaleEvaluator);
    CScaleEvaluator *eval = new (p.mem) CScaleEvaluator(p.evalinit);
    p.mem += sizeof(CScaleEvaluator);
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    eval->Initialize(p.bindings.FindBlender(evaldef.blender), evaldef.minscale, evaldef.maxscale, p.result, evaldef.name);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalDelay(SUnpackParams &p) const
{
    const SEvalDelay &evaldef = *reinterpret_cast<const SEvalDelay *>(p.def);
    p.def += sizeof(SEvalDelay);
    p.bytesleft -= sizeof(CDelayEvaluator);
    CDelayEvaluator *eval = new (p.mem) CDelayEvaluator(p.evalinit);
    p.mem += sizeof(CDelayEvaluator);
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    eval->Initialize(evaldef.delay, p.result, evaldef.name);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalBlenderClock(SUnpackParams &p) const
{
    const SEvalBlenderClock &evaldef = *reinterpret_cast<const SEvalBlenderClock *>(p.def);
    p.def += sizeof(SEvalBlenderClock);
    p.bytesleft -= sizeof(CBlenderClockEvaluator);
    CBlenderClockEvaluator *eval = new (p.mem) CBlenderClockEvaluator(p.evalinit);
    p.mem += sizeof(CBlenderClockEvaluator);
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    eval->Initialize(p.bindings.FindBlender(evaldef.blender), p.result, evaldef.name);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalBlend2(SUnpackParams &p) const
{
    const SEval2WayBlend &evaldef = *reinterpret_cast<const SEval2WayBlend *>(p.def);
    p.def += sizeof(SEval2WayBlend);
    p.bytesleft -= sizeof(CTwoWayEvaluator);
    CTwoWayEvaluator *eval = new (p.mem) CTwoWayEvaluator(p.evalinit);
    p.mem += sizeof(CTwoWayEvaluator);
    char *mask = p.mem;
    char *rmask = p.mem + p.masksize;
    p.bytesleft -= p.masksize * 2;
    p.mem += p.masksize * 2;
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    CEvaluator *child0 = p.result;
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    eval->Initialize(p.bindings.FindBlender(evaldef.blender), eAnimBlendLinear, child0, p.result, evaldef.mask, evaldef.name, evaldef.primchildidx, p.skeleton, mask, rmask);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalBlend3(SUnpackParams &p) const
{
    const SEval3WayBlend &evaldef = *reinterpret_cast<const SEval3WayBlend *>(p.def);
    p.def += sizeof(SEval3WayBlend);
    p.bytesleft -= sizeof(CThreeWayEvaluator);
    CThreeWayEvaluator *eval = new (p.mem) CThreeWayEvaluator(p.evalinit);
    p.mem += sizeof(CThreeWayEvaluator);
    char *mask = p.mem;
    char *rmask = p.mem + p.masksize;
    p.bytesleft -= p.masksize * 2;
    p.mem += p.masksize * 2;
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    CEvaluator *child0 = p.result;
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    CEvaluator *child1 = p.result;
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    eval->Initialize(p.bindings.FindBlender(evaldef.blender), eAnimBlendLinear, (EInterpMode)evaldef.interpmode, child0, child1, p.result, evaldef.mask, evaldef.name, evaldef.primchildidx, p.skeleton, mask, rmask);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalAdd2(SUnpackParams &p) const
{
    const SEval2WayAdd &evaldef = *reinterpret_cast<const SEval2WayAdd *>(p.def);
    p.def += sizeof(SEval2WayAdd);
    p.bytesleft -= sizeof(CTwoWayEvaluator);
    CTwoWayEvaluator *eval = new (p.mem) CTwoWayEvaluator(p.evalinit);
    p.mem += sizeof(CTwoWayEvaluator);
    char *mask = p.mem;
    char *rmask = p.mem + p.masksize;
    p.bytesleft -= p.masksize * 2;
    p.mem += p.masksize * 2;
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    CEvaluator *child0 = p.result;
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    eval->Initialize(p.bindings.FindBlender(evaldef.blender), eAnimBlendAdditive, child0, p.result, evaldef.mask, evaldef.name, evaldef.primchildidx, p.skeleton, mask, rmask);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalAdd3(SUnpackParams &p) const
{
    const SEval3WayAdd &evaldef = *reinterpret_cast<const SEval3WayAdd *>(p.def);
    p.def += sizeof(SEval3WayAdd);
    p.bytesleft -= sizeof(CThreeWayEvaluator);
    CThreeWayEvaluator *eval = new (p.mem) CThreeWayEvaluator(p.evalinit);
    p.mem += sizeof(CThreeWayEvaluator);
    char *mask = p.mem;
    char *rmask = p.mem + p.masksize;
    p.bytesleft -= p.masksize * 2;
    p.mem += p.masksize * 2;
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    CEvaluator *child0 = p.result;
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    CEvaluator *child1 = p.result;
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    eval->Initialize(p.bindings.FindBlender(evaldef.blender), eAnimBlendAdditive, (EInterpMode)evaldef.interpmode, child0, child1, p.result, evaldef.mask, evaldef.name, evaldef.primchildidx, p.skeleton, mask, rmask);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalMultiplex(SUnpackParams &p) const
{
    const SEvalMultiplex &evaldef = *reinterpret_cast<const SEvalMultiplex *>(p.def);
    p.def += sizeof(SEvalMultiplex);
    p.bytesleft -= sizeof(CMultiplexEvaluator);
    CMultiplexEvaluator *eval = new (p.mem) CMultiplexEvaluator(p.evalinit);
    p.mem += sizeof(CMultiplexEvaluator);
    CTable<SMultiplexPick> picks;
    picks.SetExternalReadOnly(p.def, evaldef.numpicks);
    p.def += evaldef.numpicks * sizeof(SMultiplexPick);
    unsigned __int64 childidx = (unsigned __int64)-1;
    float pickvalue = 0.0f;
    float pickrangemin = 0.0f;
    float pickrangemax = 0.0f;
    if (evaldef.pickmode == 0) {
        if (picks.Used() > 0)
            childidx = CMultiplexEvaluator::PickChildRandom(pickvalue, picks, p.evalinit.shareddata);
        else
            childidx = CMultiplexEvaluator::PickChildRandom(evaldef.numchildren, p.evalinit.shareddata);
    } else {
        CBlender *blender = 0;
        if (evaldef.blender != kEmptySymbol)
            blender = p.bindings.FindBlender(evaldef.blender);
        if (!blender) {
            childidx = 0;
        } else {
            pickvalue = blender->Evaluate();
            if (evaldef.pickmode == 1) {
                childidx = CMultiplexEvaluator::PickChildBlenderExact(pickvalue);
                if (childidx >= evaldef.numchildren)
                    childidx = evaldef.numchildren - 1;
            } else if (evaldef.pickmode == 2) {
                childidx = CMultiplexEvaluator::PickChildBlenderRangeClamp(pickvalue, picks, pickrangemin, pickrangemax);
            } else if (evaldef.pickmode == 4) {
                childidx = CMultiplexEvaluator::PickChildFlagsEqual(pickvalue, picks);
            } else if (evaldef.pickmode == 5) {
                childidx = CMultiplexEvaluator::PickChildFlagsMask(pickvalue, picks);
            } else {
                RAD_ASSERT(evaldef.pickmode == 3);
                childidx = CMultiplexEvaluator::PickChildBlenderRangeWrap(pickvalue, picks, pickrangemin, pickrangemax);
            }
        }
    }
    RAD_ASSERT(childidx < evaldef.numchildren);
    CTable<unsigned __int64> childsizes;
    childsizes.SetExternalReadOnly(p.def, evaldef.numchildren);
    p.def += evaldef.numchildren * sizeof(unsigned __int64);
    CTable<SAnimTreeSize> childtreesizes;
    childtreesizes.SetExternalReadOnly(p.def, evaldef.numchildren);
    p.def += evaldef.numchildren * sizeof(SAnimTreeSize);
    for (unsigned __int64 i = 0; i < evaldef.numchildren; i++) {
        if (i == childidx) {
            RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
            CEvaluator *child = p.result;
            eval->Initialize(child, evaldef.name, pickvalue, pickrangemin, pickrangemax);
        } else {
            p.def += childsizes[i];
            unsigned int rootsize = uint32_(p.masksize) * 2 + sizeof(CRootEvaluator);
            const unsigned int childsize = CalcSize(childtreesizes[i], p.masksize) - rootsize;
            p.bytesleft -= childsize;
        }
    }
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalAnimClock(SUnpackParams &p) const
{
    const SEvalAnimClock &evaldef = *reinterpret_cast<const SEvalAnimClock *>(p.def);
    p.def += sizeof(SEvalAnimClock);
    p.bytesleft -= sizeof(CAnimClockEvaluator);
    CAnimClockEvaluator *eval = new (p.mem) CAnimClockEvaluator(p.evalinit);
    p.mem += sizeof(CAnimClockEvaluator);
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    eval->Initialize(p.result, evaldef.name);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalAttachment(SUnpackParams &p) const {
    const SEvalAttachment &evaldef = *reinterpret_cast<const SEvalAttachment *>(p.def);
    p.def += sizeof(SEvalAttachment);
    p.bytesleft -= sizeof(CAttachmentEvaluator);
    CAttachmentEvaluator *eval = new (p.mem) CAttachmentEvaluator(p.evalinit);
    p.mem += sizeof(CAttachmentEvaluator);
    eval->Initialize(evaldef.name);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalTwoBoneIK(SUnpackParams &p) const
{
    const SEvalTwoBoneIKEvaluator &evaldef = *reinterpret_cast<const SEvalTwoBoneIKEvaluator *>(p.def);
    p.def += sizeof(SEvalTwoBoneIKEvaluator);
    p.bytesleft -= sizeof(CTwoBoneIKEvaluator);
    CTwoBoneIKEvaluator *eval = new (p.mem) CTwoBoneIKEvaluator(p.evalinit);
    p.mem += sizeof(CTwoBoneIKEvaluator);
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    CEvaluator *child = p.result;
    CAnimBindings &bindings = p.bindings;
    CBlender *b0 = bindings.FindBlender(evaldef.endeffector);
    CBlender *b1 = bindings.FindBlender(evaldef.polevector);
    CBlender *b2 = bindings.FindBlender(evaldef.posblend);
    CBlender *b3 = bindings.FindBlender(evaldef.oriblend);
    if (int erval = eval->Initialize(evaldef.name, evaldef.joint1, evaldef.joint2, child, b0, b1, b2, b3))
        return erval;
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalJointOffset(SUnpackParams &p) const
{
    const SEvalJointOffset &evaldef = *reinterpret_cast<const SEvalJointOffset *>(p.def);
    p.def += sizeof(SEvalJointOffset);
    p.bytesleft -= sizeof(CJointOffsetEvaluator);
    CJointOffsetEvaluator *eval = new (p.mem) CJointOffsetEvaluator(p.evalinit);
    p.mem += sizeof(CJointOffsetEvaluator);
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    CEvaluator *child = p.result;
    CBlender *offseteffector = p.bindings.FindBlender(evaldef.offseteffector);
    if (int erval = eval->Initialize(p.bindings, evaldef.name, evaldef.joint, evaldef.offsetjoint, evaldef.outblender, child, offseteffector))
        return erval;
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalTwistJoint(SUnpackParams &p) const
{
    const SEvalTwistJoint &evaldef = *reinterpret_cast<const SEvalTwistJoint *>(p.def);
    p.def += sizeof(SEvalTwistJoint);
    p.bytesleft -= sizeof(CTwistJointEvaluator);
    CTwistJointEvaluator *eval = new (p.mem) CTwistJointEvaluator(p.evalinit);
    p.mem += sizeof(CTwistJointEvaluator);
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    CEvaluator *child = p.result;
    CBlender *twistblend = p.bindings.FindBlender(evaldef.twistblend);
    if (int erval = eval->Initialize(p.bindings, evaldef.name, evaldef.twistinjoint, evaldef.twistoutjoint1, evaldef.twistoutjoint2, evaldef.twistinaxis, evaldef.twistoutaxis1, evaldef.twistoutaxis2, evaldef.twistoutweight1, evaldef.twistoutweight2, twistblend, child))
        return erval;
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalAimConstraint(SUnpackParams &p) const
{
    const SEvalAimConstraint &evaldef = *reinterpret_cast<const SEvalAimConstraint *>(p.def);
    p.def += sizeof(SEvalAimConstraint);
    unsigned int memreq = sizeof(CAimConstraintEvaluator);
    memreq += (unsigned int)(evaldef.constraintcount * sizeof(SAimConstraintData));
    p.bytesleft -= memreq;
    CAimConstraintEvaluator *eval = new (p.mem) CAimConstraintEvaluator(p.evalinit, evaldef.constraintcount);
    p.mem += sizeof(CAimConstraintEvaluator);
    CTableXT<SAimConstraintData> constraints;
    constraints.SetExternalReadOnly(p.def, evaldef.constraintcount);
    p.def += evaldef.constraintcount * sizeof(SAimConstraintData);
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    CEvaluator *child = p.result;
    if (int erval = eval->Initialize(constraints, evaldef.name, child))
        return erval;
    p.result = eval;
    return 0;
}
}
namespace NRadEngine {
int CAnimTreeDef::UnpackEvalLayer(SUnpackParams &p) const
{
    const SEvalLayer &evaldef = *reinterpret_cast<const SEvalLayer *>(p.def);
    p.def += sizeof(SEvalLayer);
    unsigned int memreq = sizeof(CLayerEvaluator);
    memreq += (unsigned int)(evaldef.layercount * sizeof(CLayerInst));
    RAD_ASSERT(p.bytesleft >= memreq);
    p.bytesleft -= memreq;
    CLayerEvaluator *eval = new (p.mem) CLayerEvaluator(p.evalinit, evaldef.layercount);
    RAD_ASSERT(eval != 0);
    p.mem += sizeof(CLayerEvaluator);
    CTable<SLayer> layers;
    layers.SetExternalReadOnly(p.def, evaldef.layercount);
    p.def += evaldef.layercount * sizeof(SLayer);
    CBlender *blender = 0;
    for (unsigned __int64 i = 0; i < evaldef.layercount; i++) {
        const SLayer &layer = layers[i];
        RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
        CEvaluator *child = p.result;
        blender = p.bindings.FindBlender(layer.blender);
        RAD_ASSERT(p.bytesleft >= p.masksize * 2);
        char *smask = p.mem;
        char *rmask = p.mem + p.masksize;
        eval->AddLayer(layer, child, blender, p.skeleton, smask, rmask);
        p.bytesleft -= p.masksize * 2;
        p.mem += p.masksize * 2;
    }
    eval->Initialize(evaldef.name, evaldef.primarylayeridx);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalAutoLayer(SUnpackParams &p) const
{
    const SEvalAutoLayer &evaldef = *reinterpret_cast<const SEvalAutoLayer *>(p.def);
    p.def += sizeof(SEvalAutoLayer);
    p.bytesleft -= sizeof(CAutoLayerEvaluator);
    CAutoLayerEvaluator *eval = new (p.mem) CAutoLayerEvaluator(p.evalinit, evaldef.maxlayercount);
    p.mem += sizeof(CAutoLayerEvaluator);
    eval->Initialize(evaldef.name, evaldef.maxlayercount, evaldef.isadditive == 1, evaldef.blendouttimeinsec);
    for (unsigned __int64 i = 0; i < evaldef.maxlayercount; i++) {
        RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
        eval->AddAutoLayer(i, p.result, p.skeleton);
    }
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalCurve(SUnpackParams &p) const
{
    const SEvalCurve &evaldef = *reinterpret_cast<const SEvalCurve *>(p.def);
    p.def += sizeof(SEvalCurve);
    unsigned int memreq = sizeof(CCurveEvaluator);
    memreq += (unsigned int)(evaldef.keycount * sizeof(float));
    p.bytesleft -= memreq;
    CCurveEvaluator *eval = new (p.mem) CCurveEvaluator(p.evalinit);
    p.mem += sizeof(CCurveEvaluator);
    CTable<float> curvevalues;
    curvevalues.SetExternalReadOnly(p.def, evaldef.keycount);
    p.def += evaldef.keycount * sizeof(float);
    for (unsigned __int64 i = 0; i < evaldef.keycount; i++) {
        RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
        CEvaluator *child = p.result;
        eval->AddKey(curvevalues[i], child);
    }
    CBlender *blender = p.bindings.FindBlender(evaldef.blender);
    eval->Initialize(evaldef.name, evaldef.qtzr, blender, evaldef.smoothtime, evaldef.lerpdeltatransmag);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalDurationBlend(SUnpackParams &p) const
{
    const SEvalDurationBlend &evaldef = *reinterpret_cast<const SEvalDurationBlend *>(p.def);
    p.def += sizeof(SEvalDurationBlend);
    p.bytesleft -= sizeof(CDurationBlendEvaluator);
    CDurationBlendEvaluator *eval = new (p.mem) CDurationBlendEvaluator(p.evalinit);
    p.mem += sizeof(CDurationBlendEvaluator);
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    CEvaluator *child0 = p.result;
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    eval->Initialize(child0, p.result, evaldef.udur, evaldef.name, evaldef.primchildidx);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalRoot(SUnpackParams &p) const
{
    unsigned int memreq = sizeof(CRootEvaluator);
    RAD_ASSERT(p.bytesleft >= memreq);
    p.bytesleft -= memreq;
    CRootEvaluator *eval = new (p.mem) CRootEvaluator(p.evalinit);
    RAD_ASSERT(eval != 0);
    p.mem += sizeof(CRootEvaluator);
    RAD_ASSERT(p.bytesleft >= p.masksize * 2);
    char *smask = p.mem;
    char *rmask = p.mem + p.masksize;
    p.bytesleft -= p.masksize * 2;
    p.mem += p.masksize * 2;
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    CEvaluator *child = p.result;
    eval->Initialize(child, p.skeleton, smask, rmask);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalPhaseAnim(SUnpackParams &p) const
{
    const SEvalPhaseAnim &evaldef = *reinterpret_cast<const SEvalPhaseAnim *>(p.def);
    p.def += sizeof(SEvalPhaseAnim);
    p.bytesleft -= sizeof(CPhaseAnimEvaluator);
    CPhaseAnimEvaluator *eval = new (p.mem) CPhaseAnimEvaluator(p.evalinit);
    p.mem += sizeof(CPhaseAnimEvaluator);
    if (int erval = eval->Initialize(evaldef.animname, p.skeleton, evaldef.name, p.def, evaldef.phasecount))
        return erval;
    p.def += (unsigned __int64)evaldef.phasecount * 32;
    UnpackTriggers(p, evaldef.triggercount, eval);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalPhaseAnimClock(SUnpackParams &p) const
{
    const SEvalPhaseAnimClock &evaldef = *reinterpret_cast<const SEvalPhaseAnimClock *>(p.def);
    p.def += sizeof(SEvalPhaseAnimClock);
    p.bytesleft -= sizeof(CPhaseAnimClockEvaluator);
    CPhaseAnimClockEvaluator *eval = new (p.mem) CPhaseAnimClockEvaluator(p.evalinit);
    p.mem += sizeof(CPhaseAnimClockEvaluator);
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    eval->Initialize(p.result, evaldef.name);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackEvalSync(SUnpackParams &p) const
{
    const SEvalSync &evaldef = *reinterpret_cast<const SEvalSync *>(p.def);
    p.def += sizeof(SEvalSync);
    p.bytesleft -= sizeof(CSyncEvaluator);
    CSyncEvaluator *eval = new (p.mem) CSyncEvaluator(p.evalinit);
    p.mem += sizeof(CSyncEvaluator);
    RAD_RETURN_ON_ERROR(RecursiveUnpackTree(p));
    eval->Initialize(evaldef.synctoevaltype, evaldef.synctoevalname, p.result, evaldef.supportphasesync == 1);
    p.result = eval;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::RecursiveUnpackTree(SUnpackParams &p) const
{
    const SEvalHeader &header = *reinterpret_cast<const SEvalHeader *>(p.def);
    p.def += sizeof(SEvalHeader);
    switch (header.type) {
    case eEvalTypeEmpty:
        if (int erval = UnpackEvalEmpty(p))
            return erval;
        break;
    case eEvalTypeAnim:
        if (int erval = UnpackEvalAnim(p))
            return erval;
        break;
    case eEvalTypePhysics:
        if (int erval = UnpackEvalPhysics(p))
            return erval;
        break;
    case eEvalTypeSpeed:
        if (int erval = UnpackEvalSpeed(p))
            return erval;
        break;
    case eEvalTypeScale:
        if (int erval = UnpackEvalScale(p))
            return erval;
        break;
    case eEvalTypeDelay:
        if (int erval = UnpackEvalDelay(p))
            return erval;
        break;
    case eEvalTypeBlenderClock:
        if (int erval = UnpackEvalBlenderClock(p))
            return erval;
        break;
    case eEvalType2WayBlend:
        if (int erval = UnpackEvalBlend2(p))
            return erval;
        break;
    case eEvalType3WayBlend:
        if (int erval = UnpackEvalBlend3(p))
            return erval;
        break;
    case eEvalType2WayAdd:
        if (int erval = UnpackEvalAdd2(p))
            return erval;
        break;
    case eEvalType3WayAdd:
        if (int erval = UnpackEvalAdd3(p))
            return erval;
        break;
    case eEvalTypeMultiplex:
        if (int erval = UnpackEvalMultiplex(p))
            return erval;
        break;
    case eEvalTypeAnimClock:
        if (int erval = UnpackEvalAnimClock(p))
            return erval;
        break;
    case eEvalTypeAttachment:
        if (int erval = UnpackEvalAttachment(p))
            return erval;
        break;
    case eEvalTypeTwoBoneIK:
        if (int erval = UnpackEvalTwoBoneIK(p))
            return erval;
        break;
    case eEvalTypeJointOffset:
        if (int erval = UnpackEvalJointOffset(p))
            return erval;
        break;
    case eEvalTypeTwistJoint:
        if (int erval = UnpackEvalTwistJoint(p))
            return erval;
        break;
    case eEvalTypeAimConstraint:
        if (int erval = UnpackEvalAimConstraint(p))
            return erval;
        break;
    case eEvalTypeLayer:
        if (int erval = UnpackEvalLayer(p))
            return erval;
        break;
    case eEvalTypeAutoLayer:
        if (int erval = UnpackEvalAutoLayer(p))
            return erval;
        break;
    case eEvalTypeCurve:
        if (int erval = UnpackEvalCurve(p))
            return erval;
        break;
    case eEvalTypeDurationBlend:
        if (int erval = UnpackEvalDurationBlend(p))
            return erval;
        break;
    case eEvalTypePhaseAnim:
        if (int erval = UnpackEvalPhaseAnim(p))
            return erval;
        break;
    case eEvalTypePhaseAnimClock:
        if (int erval = UnpackEvalPhaseAnimClock(p))
            return erval;
        break;
    case eEvalTypeSync:
        if (int erval = UnpackEvalSync(p))
            return erval;
        break;
    default:
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/animation/canimsetresource.cpp", 1246, RAD_SYM("Unpack error:"), "Invalid evaluator type");
    }
    if (p.result && CEvaluator::AddEvaluatorToLookupOnInit((EEvalType)header.type))
        p.result->AddToLookup();
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::Load(const CAnimTreeData &data_)
{
    data = &data_;
    return 0;
}
}

namespace NRadEngine {
int CAnimTreeDef::UnpackTree(unsigned __int64 treeindex, char *mem, CAnimBindings &bindings, const CAnimTriggerDataList *animtriggerdatalist, CGScene *scene,
                             CEvaluator *&result, const CSkeletonData &skeleton, const CEvaluatorInit &evalinit, unsigned __int64 treesize,
                             unsigned __int64 masksize) const
{
    RAD_ASSERT(data != NULL);
    RAD_ASSERT(treesize == CalcSize(data->treesizes[treeindex], masksize));
    unsigned int bytesleft = uint32_(treesize);
    const char *treemem = (const char *)&data->treemem[data->treeoffsets[treeindex]];
    SUnpackParams params(mem, treemem, bytesleft, bindings, animtriggerdatalist, scene, result, skeleton,
                         evalinit, uint32_(masksize));
    RAD_RETURN_ON_ERROR(UnpackEvalRoot(params));
    RAD_ASSERT(bytesleft == 0);
    return 0;
}
}

namespace NRadEngine {
const CAnimTreeDef &CAnimSetResource::TreeData() const { return trees; }
}
namespace NRadEngine {

int CAnimSetResource::Load(SResourceLoadContext &context)
{
    Reset();
    CBinaryStreamInspectorAttach attach(context.data[0]);
    RAD_RETURN_ON_ERROR(attach.Fixup(data));
    RAD_ASSERT(data != 0);
    return trees.Load(data->trees);
}
}
