#pragma once

#include "engine/libs/animation/canimtree.h"
#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/presence/ccachedtarget.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> class CEvaluatorTarget; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { class CPhaseAnimEvaluator; }
namespace NRadEngine { class CAttachmentEvaluator; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CTransfQ; }
typedef ::NRadEngine::CEvaluatorTarget<::NRadEngine::CEvaluator> NRadEngine_CEvaluatorTarget_NRadEngine_CEvaluator;
namespace NRadEngine {
template <> class CEvaluatorTarget<::NRadEngine::CEvaluator> {
public:
    ::NRadEngine::CCachedTarget<::NRadEngine::CAnimTree> parenttree;
    ::NRadEngine::CEvaluator * eval;
    CEvaluatorTarget();
    CEvaluatorTarget(::NRadEngine::CEvaluator *);
    ~CEvaluatorTarget();
    void Refresh() const;
    unsigned int Valid() const;
    ::NRadEngine::CEvaluator * Instance() const;
    ::NRadEngine::CEvaluator * operator->() const;
    ::NRadEngine::CEvaluator & operator*() const;
    operator unsigned int() const;
};
}
static_assert(sizeof(::NRadEngine_CEvaluatorTarget_NRadEngine_CEvaluator) == 24, "sizeof NRadEngine_CEvaluatorTarget_NRadEngine_CEvaluator");
static_assert(offsetof(::NRadEngine_CEvaluatorTarget_NRadEngine_CEvaluator, parenttree) == 0, "offsetof NRadEngine_CEvaluatorTarget_NRadEngine_CEvaluator::parenttree");
static_assert(offsetof(::NRadEngine_CEvaluatorTarget_NRadEngine_CEvaluator, eval) == 16, "offsetof NRadEngine_CEvaluatorTarget_NRadEngine_CEvaluator::eval");
typedef ::NRadEngine::CEvaluatorTarget<::NRadEngine::CPhaseAnimEvaluator> NRadEngine_CEvaluatorTarget_NRadEngine_CPhaseAnimEvaluator;
namespace NRadEngine {
template <> class CEvaluatorTarget<::NRadEngine::CPhaseAnimEvaluator> {
public:
    ::NRadEngine::CCachedTarget<::NRadEngine::CAnimTree> parenttree;
    ::NRadEngine::CPhaseAnimEvaluator * eval;
    CEvaluatorTarget();
    CEvaluatorTarget(::NRadEngine::CEvaluator *);
    ~CEvaluatorTarget();
    void Refresh() const;
    unsigned int Valid() const;
    ::NRadEngine::CPhaseAnimEvaluator * Instance() const;
    ::NRadEngine::CPhaseAnimEvaluator * operator->() const;
    ::NRadEngine::CPhaseAnimEvaluator & operator*() const;
    operator unsigned int() const;
};
}
static_assert(sizeof(::NRadEngine_CEvaluatorTarget_NRadEngine_CPhaseAnimEvaluator) == 24, "sizeof NRadEngine_CEvaluatorTarget_NRadEngine_CPhaseAnimEvaluator");
static_assert(offsetof(::NRadEngine_CEvaluatorTarget_NRadEngine_CPhaseAnimEvaluator, parenttree) == 0, "offsetof NRadEngine_CEvaluatorTarget_NRadEngine_CPhaseAnimEvaluator::parenttree");
static_assert(offsetof(::NRadEngine_CEvaluatorTarget_NRadEngine_CPhaseAnimEvaluator, eval) == 16, "offsetof NRadEngine_CEvaluatorTarget_NRadEngine_CPhaseAnimEvaluator::eval");
typedef ::NRadEngine::CEvaluatorTarget<::NRadEngine::CAttachmentEvaluator> NRadEngine_CEvaluatorTarget_NRadEngine_CAttachmentEvaluator;
namespace NRadEngine {
template <> class CEvaluatorTarget<::NRadEngine::CAttachmentEvaluator> {
public:
    ::NRadEngine::CCachedTarget<::NRadEngine::CAnimTree> parenttree;
    ::NRadEngine::CAttachmentEvaluator * eval;
    CEvaluatorTarget();
    CEvaluatorTarget(::NRadEngine::CEvaluator *);
    ~CEvaluatorTarget();
    void Refresh() const;
    unsigned int Valid() const;
    ::NRadEngine::CAttachmentEvaluator * Instance() const;
    ::NRadEngine::CAttachmentEvaluator * operator->() const;
    ::NRadEngine::CAttachmentEvaluator & operator*() const;
    operator unsigned int() const;
};
}
static_assert(sizeof(::NRadEngine_CEvaluatorTarget_NRadEngine_CAttachmentEvaluator) == 24, "sizeof NRadEngine_CEvaluatorTarget_NRadEngine_CAttachmentEvaluator");
static_assert(offsetof(::NRadEngine_CEvaluatorTarget_NRadEngine_CAttachmentEvaluator, parenttree) == 0, "offsetof NRadEngine_CEvaluatorTarget_NRadEngine_CAttachmentEvaluator::parenttree");
static_assert(offsetof(::NRadEngine_CEvaluatorTarget_NRadEngine_CAttachmentEvaluator, eval) == 16, "offsetof NRadEngine_CEvaluatorTarget_NRadEngine_CAttachmentEvaluator::eval");
namespace NRadEngine {
class CSyncEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CEvaluator * child;
    ::NRadEngine::CEvaluatorTarget<::NRadEngine::CEvaluator> syncto;
    ::NRadEngine::CEvaluatorTarget<::NRadEngine::CPhaseAnimEvaluator> phasesyncto;
    ::NRadEngine::CEvaluatorTarget<::NRadEngine::CAttachmentEvaluator> childattach;
    ::NRadEngine::CEvaluatorTarget<::NRadEngine::CAttachmentEvaluator> synctoattach;
    ::NRadEngine::CSymbol64 synctoname;
    unsigned int synctotype;
    ::NRadEngine::SPad<4> padding;
    unsigned __int64 lastphasenum;
    unsigned __int64 lastchildattachchangetag;
    unsigned __int64 lastsynctoattachchangetag;
protected:
    unsigned int RefreshSyncToEvaluator();
    unsigned int RefreshPhaseSyncToEvaluator();
    unsigned int SupportPhaseSync() const;
    unsigned int InPhaseMode() const;
    unsigned int ChildHasPhaseEvals() const;
    void SetInPhaseMode(unsigned int);
    void SetChildHasPhaseEvals(unsigned int);
    void UpdatePhaseSync(::NRadEngine::SAnimUpdateContext &);
public:
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual EEvalType EvaluatorType() const { return (EEvalType)25; }
    CSyncEvaluator(const ::NRadEngine::CEvaluatorInit &);
    virtual ~CSyncEvaluator();
    void Initialize(unsigned int, ::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *, unsigned int);
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    virtual void UpdateDeltaTransform(unsigned int);
    virtual unsigned int Evaluate(::NRadEngine::CAnimEvalContext &);
    virtual unsigned int SetProgress(float, ::NRadEngine::SAnimUpdateContext &);
    virtual float GetProgress() { return child->GetProgress(); }
    virtual unsigned __int64 UpdateBlendedUDuration(unsigned& a) { return effectiveuduration = child->UpdateBlendedUDuration(a); }
    virtual CAnimEvaluator* GetPrimary() { return child->GetPrimary(); }
    virtual float GetBlendedPhaseLength(unsigned __int64 a) { return child->GetBlendedPhaseLength(a); }
    virtual void ShutdownAnimationTriggers();
    virtual ::NRadEngine::CEvaluator * Child(unsigned __int64);
    ::NRadEngine::CEvaluator * Child() const;
    virtual void SetCurrentUTime(__int64 a) { child->SetCurrentUTime(a); }
    virtual void SetLooping(unsigned a) { child->SetLooping(a); }
    virtual void ResetDeltaTransform() { child->ResetDeltaTransform(); }
    virtual void AdjustDeltaTransform(const CTransfQ &a) {
        deltatransform.Prepend(a);
        child->AdjustDeltaTransform(a);
    }
    virtual unsigned Looping() const { return child->Looping(); }
    virtual void SetFlag(unsigned f, unsigned on) { CEvaluator::SetFlag(f, on); child->SetFlag(f, on); }
    ::NRadEngine::CSymbol64 SyncToName() const;
};
}
static_assert(sizeof(::NRadEngine::CSyncEvaluator) == 224, "sizeof NRadEngine::CSyncEvaluator");
static_assert(offsetof(::NRadEngine::CSyncEvaluator, child) == 80, "offsetof NRadEngine::CSyncEvaluator::child");
static_assert(offsetof(::NRadEngine::CSyncEvaluator, syncto) == 88, "offsetof NRadEngine::CSyncEvaluator::syncto");
static_assert(offsetof(::NRadEngine::CSyncEvaluator, phasesyncto) == 112, "offsetof NRadEngine::CSyncEvaluator::phasesyncto");
static_assert(offsetof(::NRadEngine::CSyncEvaluator, childattach) == 136, "offsetof NRadEngine::CSyncEvaluator::childattach");
static_assert(offsetof(::NRadEngine::CSyncEvaluator, synctoattach) == 160, "offsetof NRadEngine::CSyncEvaluator::synctoattach");
static_assert(offsetof(::NRadEngine::CSyncEvaluator, synctoname) == 184, "offsetof NRadEngine::CSyncEvaluator::synctoname");
static_assert(offsetof(::NRadEngine::CSyncEvaluator, synctotype) == 192, "offsetof NRadEngine::CSyncEvaluator::synctotype");
static_assert(offsetof(::NRadEngine::CSyncEvaluator, padding) == 196, "offsetof NRadEngine::CSyncEvaluator::padding");
static_assert(offsetof(::NRadEngine::CSyncEvaluator, lastphasenum) == 200, "offsetof NRadEngine::CSyncEvaluator::lastphasenum");
static_assert(offsetof(::NRadEngine::CSyncEvaluator, lastchildattachchangetag) == 208, "offsetof NRadEngine::CSyncEvaluator::lastchildattachchangetag");
static_assert(offsetof(::NRadEngine::CSyncEvaluator, lastsynctoattachchangetag) == 216, "offsetof NRadEngine::CSyncEvaluator::lastsynctoattachchangetag");

#include "engine/libs/animation/cevaluatortarget.h"
namespace NRadEngine {
inline unsigned int CSyncEvaluator::SupportPhaseSync() const { return flags.True(0x100); }
inline unsigned int CSyncEvaluator::InPhaseMode() const { return flags.True(0x200); }
inline unsigned int CSyncEvaluator::ChildHasPhaseEvals() const { return flags.True(0x400); }
inline void CSyncEvaluator::SetInPhaseMode(unsigned int on) { flags.SetTo(0x200, on); }
inline void CSyncEvaluator::SetChildHasPhaseEvals(unsigned int on) { flags.SetTo(0x400, on); }
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}
