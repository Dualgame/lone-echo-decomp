#pragma once

#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
class CEmptyEvaluator : public ::NRadEngine::CEvaluator {
public:
    ::NRadEngine::CSymbol64 name;
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual ::NRadEngine::EEvalType EvaluatorType() const;
    CEmptyEvaluator(const ::NRadEngine::CEvaluatorInit &);
    virtual ~CEmptyEvaluator();
    int Initialize(::NRadEngine::CSymbol64);
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    virtual void UpdateDeltaTransform(unsigned int);
    virtual unsigned int Evaluate(::NRadEngine::CAnimEvalContext &);
    virtual unsigned int SetProgress(float, ::NRadEngine::SAnimUpdateContext &);
    virtual float GetProgress();
    virtual unsigned __int64 UpdateBlendedUDuration(unsigned& a) { a = 0; return 0; }
    virtual ::NRadEngine::CAnimEvaluator * GetPrimary();
    virtual void ShutdownAnimationTriggers();
    virtual ::NRadEngine::CEvaluator * Child(unsigned __int64);
    virtual void SetCurrentUTime(__int64);
    virtual void SetLooping(unsigned int);
    virtual void SetNeverFinish(unsigned int);
    virtual void ResetDeltaTransform();
    virtual void AdjustDeltaTransform(const ::NRadEngine::CTransfQ &);
    virtual __int64 CurrentUTime() const;
    virtual __int64 UDuration() const;
    virtual ::NRadEngine::CSymbol64 Name() const;
};
}
static_assert(sizeof(::NRadEngine::CEmptyEvaluator) == 88, "sizeof NRadEngine::CEmptyEvaluator");
static_assert(offsetof(::NRadEngine::CEmptyEvaluator, name) == 80, "offsetof NRadEngine::CEmptyEvaluator::name");

namespace NRadEngine {
inline CEmptyEvaluator::CEmptyEvaluator(const CEvaluatorInit &init) : CEvaluator(init) { name = kEmptySymbol; }
inline int CEmptyEvaluator::Initialize(CSymbol64 name_) {
    name = name_;
    return 0;
}
}

namespace NRadEngine {
inline CSymbol64 CEmptyEvaluator::Name() const { return name; }
}

inline NRadEngine::CEmptyEvaluator::~CEmptyEvaluator() {}

namespace NRadEngine {
inline unsigned int CEmptyEvaluator::AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &) { return 0; }
inline ::NRadEngine::CEvaluator *CEmptyEvaluator::Child(unsigned __int64) { return nullptr; }
inline __int64 CEmptyEvaluator::CurrentUTime() const { return 0; }
inline unsigned int CEmptyEvaluator::Evaluate(::NRadEngine::CAnimEvalContext &) { return 0; }
inline ::NRadEngine::EEvalType CEmptyEvaluator::EvaluatorType() const { return (::NRadEngine::EEvalType)0; }
inline ::NRadEngine::CAnimEvaluator *CEmptyEvaluator::GetPrimary() { return nullptr; }
inline unsigned int CEmptyEvaluator::SetProgress(float, ::NRadEngine::SAnimUpdateContext &) { return 0; }
inline __int64 CEmptyEvaluator::UDuration() const { return 0; }
inline void CEmptyEvaluator::AdjustDeltaTransform(const ::NRadEngine::CTransfQ &) {}
inline void CEmptyEvaluator::ResetDeltaTransform() {}
inline void CEmptyEvaluator::SetCurrentUTime(__int64) {}
inline void CEmptyEvaluator::SetLooping(unsigned int) {}
inline void CEmptyEvaluator::SetNeverFinish(unsigned int) {}
inline void CEmptyEvaluator::ShutdownAnimationTriggers() {}
inline void CEmptyEvaluator::UpdateDeltaTransform(unsigned int) {}
inline float CEmptyEvaluator::GetProgress() { return 0.0f; }
}

namespace NRadEngine {
}
