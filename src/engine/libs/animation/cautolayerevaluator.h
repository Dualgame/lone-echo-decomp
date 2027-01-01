#pragma once

#include "engine/libs/animation/clayerevaluator.h"
#include "engine/libs/containers/csimpletable.h"
#include <stddef.h>
namespace NRadEngine { class CAnimTree; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CLayerInst; }
namespace NRadEngine {
class CAutoLayerEvaluator : public ::NRadEngine::CLayerEvaluator {
public:
    unsigned int isadditive;
    float blendouttimeinsec;
    ::NRadEngine::CSimpleTable<unsigned __int64> active;
    ::NRadEngine::CSimpleTable<unsigned __int64> inactive;
protected:
    virtual unsigned int KillChildTree(unsigned __int64, ::NRadEngine::CAnimTree *);
    virtual unsigned __int64 GetNextLayerIndexFromIter(unsigned __int64 &);
public:
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual EEvalType EvaluatorType() const { return (EEvalType)19; }
    CAutoLayerEvaluator(const ::NRadEngine::CEvaluatorInit &, unsigned int);
    virtual ~CAutoLayerEvaluator();
    void Initialize(::NRadEngine::CSymbol64, unsigned int, unsigned int, float);
    void AddAutoLayer(unsigned __int64, ::NRadEngine::CEvaluator *, const ::NRadEngine::CSkeletonData &);
    ::NRadEngine::CSymbol64 GetLayerCandidate();
    virtual ::NRadEngine::CAnimEvaluator * GetPrimary();
    virtual unsigned int HasRoot() const;
    unsigned __int64 NumActiveLayers() const;
    const ::NRadEngine::CLayerInst & ActiveLayer(unsigned __int64) const;
    ::NRadEngine::CLayerInst & ActiveLayer(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CAutoLayerEvaluator) == 256, "sizeof NRadEngine::CAutoLayerEvaluator");
static_assert(offsetof(::NRadEngine::CAutoLayerEvaluator, isadditive) == 184, "offsetof NRadEngine::CAutoLayerEvaluator::isadditive");
static_assert(offsetof(::NRadEngine::CAutoLayerEvaluator, blendouttimeinsec) == 188, "offsetof NRadEngine::CAutoLayerEvaluator::blendouttimeinsec");
static_assert(offsetof(::NRadEngine::CAutoLayerEvaluator, active) == 192, "offsetof NRadEngine::CAutoLayerEvaluator::active");
static_assert(offsetof(::NRadEngine::CAutoLayerEvaluator, inactive) == 224, "offsetof NRadEngine::CAutoLayerEvaluator::inactive");

namespace NRadEngine {
inline unsigned int CAutoLayerEvaluator::HasRoot() const { return 0; }
}

namespace NRadEngine {
}
