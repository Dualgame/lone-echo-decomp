#pragma once

#include "engine/libs/animation/canimtree.h"
#include "engine/libs/animation/cattachmentevaluator.h"
#include "engine/libs/animation/cphaseanimevaluator.h"
#include "engine/libs/animation/csyncevaluator.h"

namespace NRadEngine {
inline CEvaluatorTarget<CEvaluator>::~CEvaluatorTarget() {}
inline void CEvaluatorTarget<CEvaluator>::Refresh() const { parenttree.Refresh(); }
inline CEvaluator *CEvaluatorTarget<CEvaluator>::Instance() const { return eval; }
inline CEvaluator *CEvaluatorTarget<CEvaluator>::operator->() const {
    RAD_ASSERT(parenttree.Instance() && eval);
    return eval;
}
}
namespace NRadEngine {
inline CEvaluatorTarget<CEvaluator>::CEvaluatorTarget(CEvaluator *e) : parenttree(0), eval(0) {
    if (e) {
        if (!CEvaluator::IsType(e)) {
            RAD_ASSERT(false);
        } else {
            eval = static_cast<CEvaluator *>(e);
            RAD_ASSERT(eval->ParentTree());
            parenttree = eval->ParentTree();
        }
    } else {
        eval = 0;
        parenttree = 0;
    }
}
}

namespace NRadEngine {
inline unsigned int CEvaluatorTarget<CEvaluator>::Valid() const {
    Refresh();
    return parenttree.Instance() && eval;
}
}

namespace NRadEngine {
inline CEvaluatorTarget<CPhaseAnimEvaluator>::~CEvaluatorTarget() {}
inline void CEvaluatorTarget<CPhaseAnimEvaluator>::Refresh() const { parenttree.Refresh(); }
inline CPhaseAnimEvaluator *CEvaluatorTarget<CPhaseAnimEvaluator>::Instance() const { return eval; }
inline CPhaseAnimEvaluator *CEvaluatorTarget<CPhaseAnimEvaluator>::operator->() const {
    RAD_ASSERT(parenttree.Instance() && eval);
    return eval;
}
inline unsigned int CEvaluatorTarget<CPhaseAnimEvaluator>::Valid() const {
    Refresh();
    return parenttree.Instance() && eval;
}
}

namespace NRadEngine {
inline CEvaluatorTarget<CPhaseAnimEvaluator>::CEvaluatorTarget(CEvaluator *e) : parenttree(0), eval(0) {
    if (e) {
        if (!CPhaseAnimEvaluator::IsType(e)) {
            RAD_ASSERT(false);
        } else {
            eval = static_cast<CPhaseAnimEvaluator *>(e);
            RAD_ASSERT(eval->ParentTree());
            parenttree = eval->ParentTree();
        }
    } else {
        eval = 0;
        parenttree = 0;
    }
}
}

namespace NRadEngine {
inline CEvaluatorTarget<CAttachmentEvaluator>::CEvaluatorTarget() : parenttree(), eval(0) {}
inline CEvaluatorTarget<CAttachmentEvaluator>::~CEvaluatorTarget() {}
inline void CEvaluatorTarget<CAttachmentEvaluator>::Refresh() const { parenttree.Refresh(); }
inline CAttachmentEvaluator *CEvaluatorTarget<CAttachmentEvaluator>::Instance() const { return eval; }
inline CAttachmentEvaluator *CEvaluatorTarget<CAttachmentEvaluator>::operator->() const {
    RAD_ASSERT(parenttree.Instance() && eval);
    return eval;
}
inline unsigned int CEvaluatorTarget<CAttachmentEvaluator>::Valid() const {
    Refresh();
    return parenttree.Instance() && eval;
}
}

namespace NRadEngine {
inline CEvaluatorTarget<CAttachmentEvaluator>::CEvaluatorTarget(CEvaluator *e) : parenttree(0), eval(0) {
    if (e) {
        if (!CAttachmentEvaluator::IsType(e)) {
            RAD_ASSERT(false);
        } else {
            eval = static_cast<CAttachmentEvaluator *>(e);
            RAD_ASSERT(eval->ParentTree());
            parenttree = eval->ParentTree();
        }
    } else {
        eval = 0;
        parenttree = 0;
    }
}
}
