#pragma once

#include "engine/libs/animation/cattachment.h"
#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
#include "animation/cevaluatorlookups.h"
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { class CAttachment; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
class CAttachmentEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CAttachment attach;
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual EEvalType EvaluatorType() const { return (EEvalType)13; }
    virtual void AddToLookup()
    {
        if (!init.shareddata || !init.shareddata->evallookups)
            return;
        if (!flags.False(0x40))
            return;
        if (name == kEmptySymbol)
            return;
        init.shareddata->evallookups->AddEvaluator(name, this, EvaluatorType(), init.parenttree);
        flags.Set(0x40);
    }
    virtual void RemoveFromLookup()
    {
        if (!init.shareddata || !init.shareddata->evallookups)
            return;
        if (flags.True(0x40) && name != kEmptySymbol) {
            init.shareddata->evallookups->RemoveEvaluator(name, this, EvaluatorType());
            flags.Clear(0x40);
        }
    }
    virtual ::NRadEngine::CSymbol64 Name();
    virtual ::NRadEngine::CSymbol64 Name() const;
    CAttachmentEvaluator(const ::NRadEngine::CEvaluatorInit &);
    virtual ~CAttachmentEvaluator();
    void Initialize(::NRadEngine::CSymbol64);
    ::NRadEngine::CAttachment & Attachment();
    const ::NRadEngine::CAttachment & Attachment() const;
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    virtual void UpdateDeltaTransform(unsigned int);
    virtual unsigned int Evaluate(::NRadEngine::CAnimEvalContext &);
    virtual unsigned int SetProgress(float, ::NRadEngine::SAnimUpdateContext &);
    virtual float GetProgress();
    virtual __int64 GetUOverflow();
    virtual void SetUOverflow(__int64);
    virtual unsigned __int64 UpdateBlendedUDuration(unsigned int &);
    virtual ::NRadEngine::CAnimEvaluator * GetPrimary();
    virtual float GetBlendedPhaseLength(unsigned __int64);
    virtual void ShutdownAnimationTriggers();
    virtual ::NRadEngine::CEvaluator * Child(unsigned __int64);
    virtual void SetCurrentUTime(__int64);
    virtual void SetLooping(unsigned int);
    virtual void ResetDeltaTransform();
    virtual void AdjustDeltaTransform(const ::NRadEngine::CTransfQ &);
    virtual unsigned int Looping() const;
    virtual void SetFlag(unsigned int, unsigned int);
    virtual unsigned int IsActive() const;
};
}
static_assert(sizeof(::NRadEngine::CAttachmentEvaluator) == 128, "sizeof NRadEngine::CAttachmentEvaluator");
static_assert(offsetof(::NRadEngine::CAttachmentEvaluator, name) == 80, "offsetof NRadEngine::CAttachmentEvaluator::name");
static_assert(offsetof(::NRadEngine::CAttachmentEvaluator, attach) == 88, "offsetof NRadEngine::CAttachmentEvaluator::attach");
#include "engine/libs/animation/data/animtypes.h"

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CAttachmentEvaluator::IsType(CEvaluator *eval) { return eval->EvaluatorType() == eEvalTypeAttachment; }
inline CAttachment &CAttachmentEvaluator::Attachment() { return attach; }
inline const CAttachment &CAttachmentEvaluator::Attachment() const { return attach; }
}

namespace NRadEngine {
inline CSymbol64 CAttachmentEvaluator::Name() const { return name; }
}

namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CAttachmentEvaluator::Name() { return name; }
}

namespace NRadEngine {
inline void CAttachmentEvaluator::Initialize(CSymbol64 name_) { name = name_; }
}

namespace NRadEngine {
}
