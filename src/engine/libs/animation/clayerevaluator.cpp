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
#include <float.h>
#include "animation/canimtree.h"
#include "animation/ctransitionmanager.h"
#include "animation/crootevaluator.h"
#include "animation/clayerevaluator.h"
#include "animation/clayerevaluator.h"
#include "animation/canimcommandbuffer.h"
#include "animation/canimsamplemask.h"
#include "animation/cautolayerevaluator.h"
#include "animation/cblender.h"
#include "animation/data/animtreetypes.h"
#include "animation/data/poseutils.h"
#include "animation/data/skeletontypes.h"
#include "essentials/cmemorycontext.h"
#include "containers/cstackallocator.h"
#include "threading/cthreaddata.h"
#include "essentials/csymbol64.h"

namespace NRadEngine {
CAttachmentEvaluator *CLayerInst::AttachChildAsAttachEval() const
{
    return attachchild && attachchildtype == eEvalTypeAttachment ? static_cast<CAttachmentEvaluator *>(attachchild) : 0;
}
}

namespace NRadEngine {
CAutoLayerEvaluator *CLayerInst::AttachChildAsAutoLayerEval() const
{
    return attachchild && attachchildtype == (EEvalType)19 ? (CAutoLayerEvaluator *)attachchild : 0;
}
}

namespace NRadEngine {
unsigned int CLayerInst::IsAttachDirty() const
{
    CAttachmentEvaluator *eval = AttachChildAsAttachEval();
    if (eval)
        return lastattachchangetag != eval->attach.changetag;
    return 0;
}
}

namespace NRadEngine {
void CLayerInst::RefreshBlend()
{
    blendramp.SetCurrent(lastblend);
    blendramp.TimeStep(lastnonzerodt);
}
}

namespace NRadEngine {
__int64 CLayerEvaluator::SLayerCallback::Compare(const SLayerCallback &l, const SLayerCallback &r)
{
    if (l.layer < r.layer)
        return -1;
    else if (l.layer > r.layer)
        return 1;
    else if (l.callback < r.callback)
        return -1;
    else if (l.callback > r.callback)
        return 1;
    else if (l.context < r.context)
        return -1;
    else if (l.context > r.context)
        return 1;
    return 0;
}
}

namespace NRadEngine {

unsigned int CLayerEvaluator::EvaluateLayerBlend(unsigned __int64 idx, unsigned int rootchanged, float dt)
{
    RAD_ASSERT(idx < numlayers);

    if (flags.True(4))
        return 0;

    if (idx == 0 && HasRoot())
        return 0;

    CLayerInst &layer = layers[idx];
    if (!layer.attachchild || layer.attachchildtype != eEvalTypeAttachment) {
        if (layer.IsBlenderActive() && layer.blender)
            layer.SnapBlend(layer.blender->Evaluate());
        return 0;
    }

    CAttachmentEvaluator &attachchild = *static_cast<CAttachmentEvaluator *>(layer.attachchild);
    CAnimTree *attachtree = attachchild.Attachment().GetTree();

    rootchanged = layer.lastattachchangetag != attachchild.Attachment().ChangeTag();
    layer.lastattachchangetag = attachchild.Attachment().ChangeTag();

    if (layer.IsBlenderActive() && layer.blender) {
        layer.SnapBlend(layer.blender->Evaluate());
        return 1;
    }

    if (!attachtree) {
        layer.SetIsBlendingIn(0, 0.0f);
        layer.SnapBlend(0.0f);
        return 0;
    }

    const unsigned int isfinished = layer.attachchild->IsFinished();
    if (rootchanged) {
        if (!isfinished && (!layer.IsBlendingIn() || !layer.blendramp.AtGoal())) {
            layer.SetIsBlendingIn(1, (float)attachtree->Root()->UDurationIn() * 0.000001f);
            if (!CMath::FuzzyCmpEQ(layer.Blend(), 0.0f, FLT_EPSILON) && !CMath::FuzzyCmpEQ(layer.Blend(), 1.0f, FLT_EPSILON))
                layer.SetBlendCurve(attachtree->Root()->BlendCurveP(), attachtree->Root()->BlendCurveS());
        }
    } else if (isfinished && layer.IsBlendingIn()) {
        const float overflowinsec = (float)layer.attachchild->GetUOverflow() * 0.000001f;
        layer.blendramp.TimeStep(dt - overflowinsec);
        dt = overflowinsec;
        layer.SetIsBlendingIn(0, CMath::Max(layer.blendouttimeinsec, (float)attachtree->Root()->UDurationOut() * 0.000001f));
    }

    if (dt > FLT_EPSILON) {
        layer.lastnonzerodt = dt;
        layer.lastblend = layer.Blend();
    }
    layer.RefreshBlend();

    if (!layer.IsBlendingIn() && layer.Blend() < FLT_EPSILON && attachtree)
        KillChildTree(idx, attachtree);
    return 1;
}
}

namespace NRadEngine {

unsigned int CLayerEvaluator::KillChildTree(unsigned __int64 idx, CAnimTree *childtree)
{
    if (childtree)
        childtree->Kill();

    CAttachmentEvaluator *attacheval = layers[idx].AttachChildAsAttachEval();
    if (!attacheval)
        return 0;

    CAnimTree *attachchildtree = attacheval->Attachment().GetTree();
    if (!attachchildtree)
        return 0;

    attachchildtree->Kill();
    return 1;
}
}

namespace NRadEngine {
unsigned __int64 CLayerEvaluator::GetNextLayerIndexFromIter(unsigned __int64 &it) {
    if (numlayers != 0) {
        if (it < numlayers) {
            it = it + 1;
            return it - 1;
        }
    }
    it = (unsigned __int64)-1;
    return (unsigned __int64)-1;
}
}

namespace NRadEngine {
CLayerEvaluator::CLayerEvaluator(const CEvaluatorInit &init_, unsigned int numlayers_) :
    CEvaluator(init_),
    name(-1LL),
    layers(),
    callbacks(),
    numlayers(numlayers_),
    primlayeridx(-1)
{
    layers.InitConstruct(numlayers, 0, CMemoryContext::CurrentPtr());
    layers.SetUsed(0);
}
}

namespace NRadEngine {
CLayerEvaluator::~CLayerEvaluator()
{
    for (unsigned __int64 i = 0; i < numlayers; ++i) {
        layers[i].Child()->~CEvaluator();
        layers[i].~CLayerInst();
    }
    layers.Reset(0);
    RemoveFromLookup();
}
}

namespace NRadEngine {
void CLayerEvaluator::Initialize(CSymbol64 name_, unsigned int primlayeridx_)
{
    name = name_;
    primlayeridx = primlayeridx_;
    numlayers = uint32_(layers.Used());
}
}

namespace NRadEngine {
void UnpackMask(char *, const SEvalMask &, CAnimSampleMask &, const CSkeletonData &);

void CLayerEvaluator::AddLayer(const SLayer &layerdata, CEvaluator *child, CBlender *blender, const CSkeletonData &skeleton, char *smaskmem, char *rmaskmem)
{
    RAD_ASSERT(child);

    layers.Grow();
    CLayerInst &layer = layers.GetLast();
    layer.name = layerdata.name;
    layer.child = child;
    layer.childtype = child->EvaluatorType();
    layer.mode = layerdata.isadditive == 1 ? eAnimBlendAdditive : eAnimBlendLinear;
    layer.lastrootname = kEmptySymbol;
    layer.SetBlender(blender, blender ? 1 : 0);
    layer.SetIsDisabled(layerdata.isinitdisabled);
    layer.blendouttimeinsec = layerdata.blendouttimeinsec;
    layer.blendoutputmax = layerdata.initblendoutputmax;
    layer.attachchild = 0;

    CEvaluatorBreadthIterator evaliter(0, CThreadData<CStackAllocator, 0>::Instance_());
    evaliter = child;
    while (evaliter.Instance()) {
        CEvaluator *current = evaliter.Instance();
        const EEvalType evaltype = current->EvaluatorType();
        if (evaltype == eEvalTypeAttachment || evaltype == eEvalTypeAutoLayer) {
            layer.attachchild = evaliter.Instance();
            break;
        }
        ++evaliter;
    }

    layer.attachchildtype = eNumEvalTypes;
    if (layer.attachchild)
        layer.attachchildtype = layer.attachchild->EvaluatorType();

    if (!blender) {
        if (layer.attachchildtype == eEvalTypeAttachment && (layers.Used() != 1 || !HasRoot()))
            layer.SnapBlend(0.0f);
        else
            layer.SnapBlend(1.0f);
    } else {
        layer.SnapBlend(blender->Evaluate());
    }

    UnpackMask(smaskmem, layerdata.mask, layer.samplemask, skeleton);
    layer.hasdeltajoint = 1;
    if (layer.samplemask.Enabled()) {
        if (rmaskmem)
            layer.refsamplemask.Initialize(rmaskmem, &skeleton);
        else
            layer.refsamplemask.Initialize(&skeleton);

        const unsigned int deltaidx = skeleton.ZeroJoint();
        if (deltaidx != (unsigned int)-1) {
            unsigned int t, r, s;
            if (!skeleton.NonUniformJointScale())
                layer.samplemask.TransformUsage(eJointTransform, deltaidx, t, r, s);
            else
                layer.samplemask.NonUniformTransformUsage(eJointTransformNU, deltaidx, t, r, s);
            layer.hasdeltajoint = t || r || s;
        }
    }

    if (layer.name == kEmptySymbol && layer.attachchild) {
        if (layer.attachchildtype == eEvalTypeAttachment) {
            CAttachmentEvaluator &attachment = *static_cast<CAttachmentEvaluator *>(layer.attachchild);
            layer.name = attachment.Name();
        } else {
            RAD_ASSERT(layer.attachchildtype == eEvalTypeAutoLayer);
            CAutoLayerEvaluator &autolayer = *static_cast<CAutoLayerEvaluator *>(layer.attachchild);
            layer.name = autolayer.Name();
        }
    }
}
}

namespace NRadEngine {

void CLayerEvaluator::AddLayerCallback(void (*cb)(const CAnimPose &, SPerAnimTypeTRS<CAnimPoseFlags> &, void *, unsigned __int64), unsigned int layer, void *context)
{
    SLayerCallback newcb;
    newcb.callback = cb;
    newcb.layer = layer;
    newcb.context = context;

    unsigned __int64 idx;
    const unsigned int found = callbacks.BinarySearch(newcb, idx);
    RAD_ASSERT(!found);
    callbacks.Insert(idx, newcb);
}
}

namespace NRadEngine {
void CLayerEvaluator::RemoveLayerCallback(void (*cb)(const CAnimPose &, SPerAnimTypeTRS<CAnimPoseFlags> &, void *, unsigned __int64), unsigned int layer, void *context)
{
    SLayerCallback newcb;
    newcb.callback = cb;
    newcb.layer = layer;
    newcb.context = context;

    unsigned __int64 idx;
    if (callbacks.BinarySearch(newcb, idx))
        callbacks.Remove(idx, 1);
}
}

namespace NRadEngine {
unsigned int CLayerEvaluator::AdvanceUTime(__int64 utime, SAnimUpdateContext &context)
{
    unsigned int result = 0;
    unsigned int finished = 0;
    unsigned int almostfinished = 0;
    for (unsigned __int64 i = 0; i < numlayers; i++) {
        CLayerInst &layer = layers[i];
        if (layer.flags.True(8))
            continue;
        CEvaluator *child = layer.child;
        CSymbol64 rootname = kEmptySymbol;
        if (layer.attachchild && layer.attachchildtype == eEvalTypeAttachment) {
            CAnimTree *t = static_cast<CAttachmentEvaluator *>(layer.attachchild)->attach.GetTree();
            if (!t)
                rootname = kEmptySymbol;
            else
                rootname = t->root->treename;
        } else if (layer.childtype == eEvalTypeRoot) {
            rootname = static_cast<CRootEvaluator *>(child)->treename;
        }
        unsigned int changed = layer.lastrootname != rootname;
        layer.lastrootname = rootname;
        result = child->AdvanceUTime(utime, context) || result;
        EvaluateLayerBlend(i, changed, (float)utime * 0.000001f);
        finished = child->IsFinished() && finished;
        almostfinished = child->flags.True(2) && almostfinished;
    }
    flags.SetTo(1, finished);
    flags.SetTo(2, almostfinished);
    return result;
}
}

namespace NRadEngine {
void CLayerEvaluator::UpdateDeltaTransform(unsigned int deltaidx)
{
    for (unsigned __int64 i = 0; i < numlayers; ++i) {
        CLayerInst &layer = layers[i];
        if (layer.hasdeltajoint)
            layer.child->UpdateDeltaTransform(deltaidx);
    }

    unsigned int first = 1;
    unsigned __int64 iter = 0;
    unsigned __int64 layeridx = GetNextLayerIndexFromIter(iter);
    while (layeridx != (unsigned __int64)-1) {
        CLayerInst &layer = layers[layeridx];
        const unsigned int active = layer.child->IsActive() && layer.OutputBlend() > FLT_EPSILON && !layer.IsDisabled() && layer.hasdeltajoint;
        if (active) {
            const float blend = layer.OutputBlend();
            const CTransfQ &delta = layer.child->DeltaTransform();
            if (blend > FLT_EPSILON) {
                if (first) {
                    deltatransform = delta;
                    first = 0;
                } else if (layer.mode == eAnimBlendAdditive) {
                    if (layer.samplemask.Enabled()) {
                        unsigned int t, r, s;
                        layer.samplemask.TransformUsage(eJointTransform, deltaidx, t, r, s);
                        AddTransforms(deltatransform, delta, blend, t, r, s);
                    } else {
                        AddTransforms(deltatransform, delta, blend);
                    }
                } else {
                    RAD_ASSERT(layer.mode == eAnimBlendLinear);
                    if (layer.samplemask.Enabled()) {
                        unsigned int t, r, s;
                        layer.samplemask.TransformUsage(eJointTransform, deltaidx, t, r, s);
                        BlendTransforms(deltatransform, delta, blend, t, r, s);
                    } else {
                        BlendTransforms(deltatransform, delta, blend);
                    }
                }
            }
        }
        layeridx = GetNextLayerIndexFromIter(iter);
    }

    if (first)
        SetDeltaIdentity(deltatransform);
}
}

namespace NRadEngine {
void AddEvaluatorOnPose(CEvaluator &, float, CAnimEvalContext &);
void BlendEvaluatorOnPose(CEvaluator &, float, CAnimEvalContext &);

unsigned int CLayerEvaluator::Evaluate(CAnimEvalContext &context)
{
    if (numlayers == 0)
        return 0;

    unsigned int first = 1;
    unsigned __int64 iter = 0;
    unsigned __int64 layeridx = GetNextLayerIndexFromIter(iter);
    unsigned int curcbidx = 0;
    RAD_ASSERT((!layers[0].blender && layers[0].OutputBlend() > 1.0f - FLT_EPSILON) || !HasRoot());

    unsigned int result = 0;
    while (layeridx != (unsigned __int64)-1) {
        CLayerInst &layer = layers[layeridx];
        if (layer.child->IsActive() && layer.OutputBlend() > FLT_EPSILON && !layer.IsDisabled()) {
            CAnimSampleMaskContext mc(context.maskstack, &layer.samplemask, &layer.refsamplemask);
            if (first) {
                result = layer.child->Evaluate(context);
                first = 0;
            } else if (layer.mode == eAnimBlendAdditive) {
                AddEvaluatorOnPose(*layer.child, layer.OutputBlend(), context);
            } else {
                BlendEvaluatorOnPose(*layer.child, layer.OutputBlend(), context);
            }
        }

        while (curcbidx < callbacks.Used() && callbacks[curcbidx].layer == layeridx) {
            SAnimCallbackCmd &cmd = context.cmdbuffer.Callback();
            cmd.callback = callbacks[curcbidx].callback;
            cmd.data1 = callbacks[curcbidx].context;
            ++curcbidx;
        }
        layeridx = GetNextLayerIndexFromIter(iter);
    }
    RAD_ASSERT(curcbidx == callbacks.Used());
    return result;
}
}

namespace NRadEngine {
CAnimEvaluator *CLayerEvaluator::GetPrimary() {
    if (primlayeridx != (unsigned)-1) return layers[primlayeridx].child->GetPrimary();
    return layers[0].child->GetPrimary();
}
}

namespace NRadEngine {
float CLayerEvaluator::GetBlendedPhaseLength(unsigned __int64 i) { return GetPrimary()->GetBlendedPhaseLength(i); }
}

namespace NRadEngine {
void CLayerEvaluator::ShutdownAnimationTriggers() {
    for (unsigned __int64 i = 0; i < numlayers; ++i) layers[i].child->ShutdownAnimationTriggers();
}
}

namespace NRadEngine {
CEvaluator *CLayerEvaluator::Child(unsigned __int64 idx) {
    if (idx >= numlayers)
        return 0;
    return layers[idx].child;
}
}

namespace NRadEngine {
void CLayerEvaluator::ClearLayer(unsigned __int64 idx, float blendtimeinsec, float p, float s)
{
    CLayerInst &layer = layers[idx];

    layer.blendcurvep = p;
    layer.blendcurves = s;

    layer.flags.Clear(1);
    layer.blendramp.ispeed = blendtimeinsec;
    layer.blendramp.g = 0.0f;

    layer.blendramp.c = layer.lastblend;
    layer.blendramp.TimeStepWithOverrun(layer.lastnonzerodt);

    if (layer.attachchild && layer.attachchildtype == eEvalTypeAttachment)
        layer.lastattachchangetag = static_cast<CAttachmentEvaluator *>(layer.attachchild)->attach.changetag;
}
}

namespace NRadEngine {

void CLayerEvaluator::ClearLayer(CSymbol64 layername, float blendtimeinsec, float p, float s)
{
    const unsigned __int64 layeridx = LayerIdx(layername);
    if (layeridx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to clear layer '%s', which was not found on this evaluator '%s':", layername.String(), name.String()); } while (0);
        for (unsigned __int64 i = 0; i < layers.Used(); ++i)
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "\t[%2llu] %s", i, Layer(i).Name().String()); } while (0);
    } else {
        ClearLayer(layeridx, blendtimeinsec, p, s);
    }
}
}

namespace NRadEngine {
void CLayerEvaluator::SetLayerPaused(unsigned __int64 idx, unsigned int paused)
{
    RAD_ASSERT(idx < layers.Used());
    CLayerInst &layer = layers[idx];
    layer.SetIsPaused(paused);
}
}

namespace NRadEngine {
void CLayerEvaluator::SetLayerPaused(CSymbol64 layername, unsigned int paused) { SetLayerPaused(LayerIdx(layername), paused); }
}
namespace NRadEngine {
unsigned __int64 CLayerEvaluator::LayerIdx(CSymbol64 layername) const
{
    if (layername == kEmptySymbol)
        return (unsigned __int64)-1;

    for (unsigned __int64 i = 0; i < numlayers; ++i) {
        if (layers[i].name == layername)
            return i;
    }
    return (unsigned __int64)-1;
}
}

namespace NRadEngine {
void CLayerEvaluator::SetCurrentUTime(__int64 t) {
    for (unsigned __int64 i = 0; i < numlayers; ++i) layers[i].child->SetCurrentUTime(t);
}
}

namespace NRadEngine {
void CLayerEvaluator::SetLooping(unsigned int on) {
    for (unsigned __int64 i = 0; i < numlayers; ++i) layers[i].child->SetLooping(on);
}
}

namespace NRadEngine {
void CLayerEvaluator::ResetDeltaTransform() {
    for (unsigned __int64 i = 0; i < numlayers; ++i) layers[i].child->ResetDeltaTransform();
}
}

namespace NRadEngine {
void CLayerEvaluator::AdjustDeltaTransform(const CTransfQ &t) {
    deltatransform.Prepend(t);
    for (unsigned __int64 i = 0; i < numlayers; ++i) layers[i].child->AdjustDeltaTransform(t);
}
}

namespace NRadEngine {
void CLayerEvaluator::SetFlag(unsigned name,unsigned value) { CEvaluator::SetFlag(name,value); for(unsigned __int64 i=0;i<numlayers;++i) layers[i].child->SetFlag(name,value); }
}

namespace NRadEngine {
unsigned int CLayerEvaluator::Looping() const {
    for (unsigned __int64 i = 0; i < numlayers; ++i) if (layers[i].child->Looping()) return 1;
    return 0;
}
}

namespace NRadEngine {
unsigned int CLayerEvaluator::SetProgress(float newprogress, SAnimUpdateContext &context)
{
    unsigned int result = 0;
    unsigned int finished = 0;
    unsigned int almostfinished = 0;
    for (unsigned __int64 i = 0; i < numlayers; i++) {
        CLayerInst &layer = layers[i];
        CEvaluator *child = layer.child;
        float delta = newprogress - child->GetProgress();
        CSymbol64 rootname = kEmptySymbol;
        if (layer.attachchild && layer.attachchildtype == eEvalTypeAttachment) {
            CAnimTree *t = static_cast<CAttachmentEvaluator *>(layer.attachchild)->attach.GetTree();
            if (!t)
                rootname = kEmptySymbol;
            else
                rootname = t->root->treename;
        } else if (layer.childtype == eEvalTypeRoot) {
            rootname = static_cast<CRootEvaluator *>(child)->treename;
        }
        unsigned int changed = layer.lastrootname != rootname;
        layer.lastrootname = rootname;
        result = child->SetProgress(newprogress, context) || result;
        unsigned int blended = 0;
        unsigned __int64 udur = child->UpdateBlendedUDuration(blended);
        float dt = 0.0f;
        if (delta > -FLT_EPSILON)
            dt = (float)udur * delta;
        EvaluateLayerBlend(i, changed, dt);
        finished = child->IsFinished() && finished;
        almostfinished = child->flags.True(2) && almostfinished;
    }
    flags.SetTo(1, finished);
    flags.SetTo(2, almostfinished);
    return result;
}
}

namespace NRadEngine {
float CLayerEvaluator::GetProgress()
{
    CAnimEvaluator *primary = GetPrimary();
    return primary ? primary->GetProgress() : 0.0f;
}
}

namespace NRadEngine {
float CLayerEvaluator::GetLayerProgress(CSymbol64 n) const {
    unsigned __int64 cnt = layers.Used();
    unsigned __int64 i = 0;
    if (cnt) {
        CLayerInst *l = layers.data;
        do {
            if (l->name == n) return l->child->GetProgress();
            ++i;
            ++l;
        } while (i < cnt);
    }
    return 0.0f;
}
}

namespace NRadEngine {
__int64 CLayerEvaluator::GetUOverflow()
{
    CAnimEvaluator *primary = GetPrimary();
    return primary ? primary->GetUOverflow() : 0;
}
}

namespace NRadEngine {
void CLayerEvaluator::SetUOverflow(__int64 overflow)
{
    CAnimEvaluator *primary = GetPrimary();
    if (primary)
        primary->SetUOverflow(overflow);
}
}

namespace NRadEngine {
unsigned __int64 CLayerEvaluator::UpdateBlendedUDuration(unsigned int &d) {
    CEvaluator *p = GetPrimary();
    return p ? p->UpdateBlendedUDuration(d) : 0;
}
}
