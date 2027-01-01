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
#include "animation/canimtree.h"
#include "animation/ctransitionmanager.h"
#include "animation/data/animtypes.h"
#include "animation/crootevaluator.h"
#include "numerics/ctransf.h"
namespace NRadEngine {
}

namespace NRadEngine {
CAttachmentEvaluator::CAttachmentEvaluator(const CEvaluatorInit &init_)
    : CEvaluator(init_), name(), attach()
{
    init.parenttree->flags.Set(2);
}
}

namespace NRadEngine {
CAttachmentEvaluator::~CAttachmentEvaluator()
{
    RemoveFromLookup();
}
}

namespace NRadEngine {
unsigned int CAttachmentEvaluator::AdvanceUTime(__int64 elapsed, SAnimUpdateContext &context)
{
    const CAnimTree *tree = attach.GetTree();
    if (tree && !tree->flags.True(1) && !(tree->mode == ePlayOnceAndKill && tree->Root() && tree->Root()->IsFinished())) {
        CRootEvaluator *root = tree->Root();
        unsigned int result = root->AdvanceUTime(elapsed, context);
        flags.SetTo(1, root->IsFinished(), 0);
        flags.SetTo(2, root->flags.True(2), 0);
        return result;
    }
    return 0;
}
}

namespace NRadEngine {
void CAttachmentEvaluator::UpdateDeltaTransform(unsigned int deltajoint) {
    CAnimTree *t = attach.GetTree();
    if (t) {
        t->root->UpdateDeltaTransform(deltajoint);
        deltatransform = t->root->deltatransform;
    } else {
        SetDeltaIdentity(deltatransform);
    }
}
}

namespace NRadEngine {
unsigned int CAttachmentEvaluator::Evaluate(CAnimEvalContext &context) {
    const CAnimTree *tree = attach.GetTree();
    if (tree)
        return tree->Root()->Evaluate(context);
    return 0;
}
}

namespace NRadEngine {
CAnimEvaluator *CAttachmentEvaluator::GetPrimary() {
    auto *tree = attach.GetTree();
    return tree ? tree->root->GetPrimary() : nullptr;
}
}

namespace NRadEngine {
float CAttachmentEvaluator::GetBlendedPhaseLength(unsigned __int64 phasenum) {
    CAnimTree *t = attach.GetTree();
    if (t) {
        return t->root->GetBlendedPhaseLength(phasenum);
    }
    return 0.0f;
}
}

namespace NRadEngine {
void CAttachmentEvaluator::ShutdownAnimationTriggers() {
    CAnimTree *t = attach.GetTree();
    if (t) {
        t->root->ShutdownAnimationTriggers();
    }
}
}

namespace NRadEngine {
CEvaluator *CAttachmentEvaluator::Child(unsigned __int64 i) {
    if (i == 0) {
        const CAnimTree *tree = attach.GetTree();
        if (tree) return tree->root;
    }
    return nullptr;
}
}

namespace NRadEngine {
void CAttachmentEvaluator::SetCurrentUTime(__int64 utm) {
    CAnimTree *t = attach.GetTree();
    if (t) {
        t->root->SetCurrentUTime(utm);
    }
}
}

namespace NRadEngine {
void CAttachmentEvaluator::SetLooping(unsigned int enabled) {
    CAnimTree *t = attach.GetTree();
    if (t) {
        t->root->SetLooping(enabled);
    }
}
}

namespace NRadEngine {
void CAttachmentEvaluator::ResetDeltaTransform() {
    CAnimTree *t = attach.GetTree();
    if (t) {
        t->root->ResetDeltaTransform();
    }
}
}

namespace NRadEngine {
void NRadEngine::CAttachmentEvaluator::AdjustDeltaTransform(const NRadEngine::CTransfQ &trans)
{
    deltatransform.Prepend(trans);
    CAnimTree *t = attach.GetTree();
    if (t) {
        t->root->AdjustDeltaTransform(trans);
    }
}
}

namespace NRadEngine {
unsigned int CAttachmentEvaluator::Looping() const {
    CAnimTree *t = attach.GetTree();
    return t ? t->root->Looping() : 0;
}
}
namespace NRadEngine {
void CAttachmentEvaluator::SetFlag(unsigned int name, unsigned int value)
{
    CEvaluator::SetFlag(name, value);
    CAnimTree *t = attach.GetTree();
    if (t)
        t->Root()->SetFlag(name, value);
}
}

namespace NRadEngine {
unsigned int CAttachmentEvaluator::SetProgress(float progress, SAnimUpdateContext &context)
{
    if (const CAnimTree *tree = attach.GetTree()) {
        CRootEvaluator *root = tree->Root();
        unsigned int result = root->SetProgress(progress, context);
        flags.SetTo(1, root->IsFinished(), 0);
        flags.SetTo(2, root->flags.True(2), 0);
        return result;
    }
    return 0;
}
}

namespace NRadEngine {
float CAttachmentEvaluator::GetProgress() {
    CAnimTree *t = attach.GetTree();
    if (t)
        return t->root->GetProgress();
    return 0.0f;
}
}

namespace NRadEngine {
__int64 CAttachmentEvaluator::GetUOverflow() {
    CAnimTree *t = attach.GetTree();
    if (t) return t->root->GetUOverflow();
    return 0;
}
}

namespace NRadEngine {
void CAttachmentEvaluator::SetUOverflow(__int64 u)
{
    CAnimTree *t = attach.GetTree();
    if (t)
        t->root->SetUOverflow(u);
}
}

namespace NRadEngine {
unsigned __int64 CAttachmentEvaluator::UpdateBlendedUDuration(unsigned int &reeval) {
    CAnimTree *t = attach.GetTree();
    if (t) {
        return t->root->UpdateBlendedUDuration(reeval);
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CAttachmentEvaluator::IsActive() const {
    const CAnimTree *tree = attach.GetTree();
    if (tree && tree->root && tree->root->IsActive())
        return 1;
    return 0;
}
}
