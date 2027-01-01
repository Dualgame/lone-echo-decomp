#include "engine/libs/error/errormacros.h"

#include "animation/cevaluatorlookups.h"
#include "animation/canimtree.h"
#include "animation/cevaluator.h"
#include "threading/cspinlocker.h"
#include "essentials/csymbol64.h"
#include "animation/data/animtypes.h"

namespace NRadEngine {
void CAttachOnlyEvaluatorLookups::AddEvaluator(CSymbol64 name, CEvaluator *eval, EEvalType type, CAnimTree *parenttree) {
    CSpinLocker locker(*lookuplock, 0, 1);
    switch (type) {
    case eEvalTypeAttachment:
        CAttachmentEvaluatorhash.Add(name, eval, parenttree);
        break;
    }
}
}

namespace NRadEngine {
void CAttachOnlyEvaluatorLookups::RemoveEvaluator(CSymbol64 name, CEvaluator *eval, EEvalType type) {
    CSpinLocker locker(*lookuplock, 0, 1);
    switch (type) {
    case eEvalTypeAttachment:
        CAttachmentEvaluatorhash.Remove(name, eval);
        break;
    }
}
}

namespace NRadEngine {
CEvaluator *CAttachOnlyEvaluatorLookups::GetEvaluatorByName(CSymbol64 name, EEvalType type, CAnimTree *parenttree) {
    switch (type) {
    case eEvalTypeAttachment: {
        CSpinLocker l_(lookuplock, 0, 1);
        return CAttachmentEvaluatorhash.Get(name, parenttree);
    }
    }
    return 0;
}
}

namespace NRadEngine {
void CCharacterEvaluatorLookups::AddEvaluator(CSymbol64 name, CEvaluator *eval, EEvalType type, CAnimTree *parenttree) {
    CSpinLocker l_(*lookuplock, 0, 1);
    switch (type) {
    case eEvalTypeAttachment:
        CAttachmentEvaluatorhash.Add(name, eval, parenttree);
        break;
    case eEvalTypeJointOffset:
        CJointOffsetEvaluatorhash.Add(name, eval, parenttree);
        break;
    case eEvalTypeAnim:
        CAnimEvaluatorhash.Add(name, eval, parenttree);
        break;
    case eEvalTypePhaseAnim:
        CPhaseAnimEvaluatorhash.Add(name, eval, parenttree);
        break;
    }
}
}

namespace NRadEngine {
void CCharacterEvaluatorLookups::RemoveEvaluator(CSymbol64 name, CEvaluator *eval, EEvalType type) {
    CSpinLocker l_(*lookuplock, 0, 1);
    switch (type)
    {
    case eEvalTypeAttachment:
        CAttachmentEvaluatorhash.Remove(name, eval);
        break;
    case eEvalTypeJointOffset:
        CJointOffsetEvaluatorhash.Remove(name, eval);
        break;
    case eEvalTypeAnim:
        CAnimEvaluatorhash.Remove(name, eval);
        break;
    case eEvalTypePhaseAnim:
        CPhaseAnimEvaluatorhash.Remove(name, eval);
        break;
    }
}
}

namespace NRadEngine {
::NRadEngine::CEvaluator * CCharacterEvaluatorLookups::GetEvaluatorByName(::NRadEngine::CSymbol64 name, ::NRadEngine::EEvalType type, ::NRadEngine::CAnimTree * parenttree) {
    switch (type) {
    case ::NRadEngine::eEvalTypeAttachment: {
        ::NRadEngine::CSpinLocker l_(lookuplock, 0, 1);
        return CAttachmentEvaluatorhash.Get(name, parenttree);
    }
    case ::NRadEngine::eEvalTypeJointOffset: {
        ::NRadEngine::CSpinLocker l_(lookuplock, 0, 1);
        return CJointOffsetEvaluatorhash.Get(name, parenttree);
    }
    case ::NRadEngine::eEvalTypeAnim: {
        ::NRadEngine::CSpinLocker l_(lookuplock, 0, 1);
        return CAnimEvaluatorhash.Get(name, parenttree);
    }
    case ::NRadEngine::eEvalTypePhaseAnim: {
        ::NRadEngine::CSpinLocker l_(lookuplock, 0, 1);
        return CPhaseAnimEvaluatorhash.Get(name, parenttree);
    }
    default:
        return 0;
    }
}
}
