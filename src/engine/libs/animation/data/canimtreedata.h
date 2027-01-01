#pragma once

#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SAnimTreeSize; }
namespace NRadEngine { struct SEvalEmpty; }
namespace NRadEngine { struct SEvalAnim; }
namespace NRadEngine { struct SEvalPhysics; }
namespace NRadEngine { struct SEvalSpeed; }
namespace NRadEngine { struct SEvalScale; }
namespace NRadEngine { struct SEvalDelay; }
namespace NRadEngine { struct SEvalBlenderClock; }
namespace NRadEngine { struct SEval2WayBlend; }
namespace NRadEngine { struct SEval3WayBlend; }
namespace NRadEngine { struct SEval2WayAdd; }
namespace NRadEngine { struct SEval3WayAdd; }
namespace NRadEngine { struct SEvalMultiplex; }
namespace NRadEngine { struct SEvalAnimClock; }
namespace NRadEngine { struct SEvalAttachment; }
namespace NRadEngine { struct SEvalTwoBoneIKEvaluator; }
namespace NRadEngine { struct SEvalJointOffset; }
namespace NRadEngine { struct SEvalTwistJoint; }
namespace NRadEngine { struct SEvalAimConstraint; }
namespace NRadEngine { struct SEvalLayer; }
namespace NRadEngine { struct SEvalAutoLayer; }
namespace NRadEngine { struct SEvalCurve; }
namespace NRadEngine { struct SEvalDurationBlend; }
namespace NRadEngine { struct SEvalPhaseAnim; }
namespace NRadEngine { struct SEvalPhaseAnimClock; }
namespace NRadEngine { struct SEvalSync; }
namespace NRadEngine { struct SEvalTrigger; }
namespace NRadEngine { struct SMultiplexPick; }
namespace NRadEngine { struct SLayer; }
namespace NRadEngine { struct SAimConstraintData; }
namespace NRadEngine { struct SPhaseData; }
namespace NRadEngine {
class CAnimTreeData {
public:
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> trees;
    ::NRadEngine::CTable<::NRadEngine::SAnimTreeSize> treesizes;
    ::NRadEngine::CTable<unsigned int> treeoffsets;
    ::NRadEngine::CTable<unsigned char> treemem;
    void StartAnimTree(::NRadEngine::CSymbol64);
    void AppendEvaluator(const ::NRadEngine::SEvalEmpty &);
    void AppendEvaluator(const ::NRadEngine::SEvalAnim &);
    void AppendEvaluator(const ::NRadEngine::SEvalPhysics &);
    void AppendEvaluator(const ::NRadEngine::SEvalSpeed &);
    void AppendEvaluator(const ::NRadEngine::SEvalScale &);
    void AppendEvaluator(const ::NRadEngine::SEvalDelay &);
    void AppendEvaluator(const ::NRadEngine::SEvalBlenderClock &);
    void AppendEvaluator(const ::NRadEngine::SEval2WayBlend &);
    void AppendEvaluator(const ::NRadEngine::SEval3WayBlend &);
    void AppendEvaluator(const ::NRadEngine::SEval2WayAdd &);
    void AppendEvaluator(const ::NRadEngine::SEval3WayAdd &);
    void AppendEvaluator(const ::NRadEngine::SEvalMultiplex &);
    void AppendEvaluator(const ::NRadEngine::SEvalAnimClock &);
    void AppendEvaluator(const ::NRadEngine::SEvalAttachment &);
    void AppendEvaluator(const ::NRadEngine::SEvalTwoBoneIKEvaluator &);
    void AppendEvaluator(const ::NRadEngine::SEvalJointOffset &);
    void AppendEvaluator(const ::NRadEngine::SEvalTwistJoint &);
    void AppendEvaluator(const ::NRadEngine::SEvalAimConstraint &);
    void AppendEvaluator(const ::NRadEngine::SEvalLayer &);
    void AppendEvaluator(const ::NRadEngine::SEvalAutoLayer &);
    void AppendEvaluator(const ::NRadEngine::SEvalCurve &);
    void AppendEvaluator(const ::NRadEngine::SEvalDurationBlend &);
    void AppendEvaluator(const ::NRadEngine::SEvalPhaseAnim &);
    void AppendEvaluator(const ::NRadEngine::SEvalPhaseAnimClock &);
    void AppendEvaluator(const ::NRadEngine::SEvalSync &);
    void AppendTrigger(const ::NRadEngine::SEvalTrigger &);
    void AppendMultiplexPick(const ::NRadEngine::SMultiplexPick &);
    void AppendLayer(const ::NRadEngine::SLayer &);
    void AppendAimConstraint(const ::NRadEngine::SAimConstraintData &);
    void AppendPhaseData(const ::NRadEngine::SPhaseData &);
    void AppendSymbol(const ::NRadEngine::CSymbol64 &);
    void AppendReal(const float &);
    void AppendUint64(const unsigned __int64 &);
    void AppendAnimTreeSize(const ::NRadEngine::SAnimTreeSize &);
    const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & TreeNames() const;
    unsigned __int64 TreeMemUsed() const;
    void *TreeMemLoc(unsigned __int64);
    const ::NRadEngine::SAnimTreeSize & CurrentTreeSize() const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CAnimTreeData) == 224, "sizeof NRadEngine::CAnimTreeData");
static_assert(offsetof(::NRadEngine::CAnimTreeData, trees) == 0, "offsetof NRadEngine::CAnimTreeData::trees");
static_assert(offsetof(::NRadEngine::CAnimTreeData, treesizes) == 56, "offsetof NRadEngine::CAnimTreeData::treesizes");
static_assert(offsetof(::NRadEngine::CAnimTreeData, treeoffsets) == 112, "offsetof NRadEngine::CAnimTreeData::treeoffsets");
static_assert(offsetof(::NRadEngine::CAnimTreeData, treemem) == 168, "offsetof NRadEngine::CAnimTreeData::treemem");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CAnimTreeData::Inspect(I &inspector) {
    RAD_INSPECT_TABLE(trees, "trees");
    RAD_INSPECT_TABLE(treesizes, "treesizes");
    RAD_INSPECT_TABLE(treeoffsets, "treeoffsets");
    RAD_INSPECT_TABLE(treemem, "treemem");
    return 0;
}
}
