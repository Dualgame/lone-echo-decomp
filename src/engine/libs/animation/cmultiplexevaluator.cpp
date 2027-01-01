#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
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
#include "engine/libs/nodes/canimationsystem.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/numerics/crandom.h"
#include "engine/libs/animation/data/animtreetypes.h"
#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {

}

namespace NRadEngine {
inline unsigned __int64 CMultiplexEvaluator::PickChildBlenderRange(float blenderv, const CTable<SMultiplexPick> &picks, float &rangemin, float &rangemax)
{
    const unsigned __int64 used = picks.Used();
    for (unsigned __int64 i = 0; i < used; ++i) {
        const SMultiplexPick &pick = picks[i];
        if (CMath::FuzzyCmpLT(blenderv, pick.blendermax, 4.7683716e-07f)) {
            rangemin = pick.blendermin;
            rangemax = pick.blendermax;
            return pick.childidx;
        }
    }
    const SMultiplexPick &lastpick = picks.GetLast();
    RAD_ASSERT(CMath::FuzzyCmpLE(blenderv, lastpick.blendermax));
    rangemin = lastpick.blendermin;
    rangemax = lastpick.blendermax;
    return lastpick.childidx;
}
}

namespace NRadEngine {
CMultiplexEvaluator::CMultiplexEvaluator(const CEvaluatorInit &init_) : CEvaluator(init_), name(kEmptySymbol), child(0), pickvalue(0.0f), pickrangemin(0.0f), pickrangemax(0.0f), pad(0)
{
}
}

namespace NRadEngine {
inline unsigned int SEvaluatorEnvironment::GetRandomInt()
{
    if (lastintcache != CGlobal<CClock>::Instance()->TotalUnpausedTime()) {
        lastintcache = CGlobal<CClock>::Instance()->TotalUnpausedTime();
        randint = CGlobal<CAnimationSystem>::Instance()->GetGlobalSequential();
    }
    return randint;
}
inline float SEvaluatorEnvironment::GetRandomReal() {
    const unsigned __int64 time = CGlobal<CClock>::Instance()->TotalUnpausedTime();
    if (lastrealcache != time) {
        lastrealcache = time;
        randreal = CThreadData<CRandom, 0>::Instance()->real_();
    }
    return randreal;
}
void CMultiplexEvaluator::Initialize(CEvaluator *child_, CSymbol64 evalname, float pickvalue_, float pickrangemin_, float pickrangemax_)
{
    child = child_;
    name = evalname;
    pickvalue = pickvalue_;
    pickrangemin = pickrangemin_;
    pickrangemax = pickrangemax_;
}
}
namespace NRadEngine {
unsigned int CMultiplexEvaluator::AdvanceUTime(__int64 a, SAnimUpdateContext& b) {
    unsigned int result = child->AdvanceUTime(a, b);
    flags.SetTo(1, child->IsFinished());
    flags.SetTo(2, child->flags.True(2));
    return result;
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void CMultiplexEvaluator::UpdateDeltaTransform(unsigned a) {
    child->UpdateDeltaTransform(a);
    *(CTransfQ*)((char*)this + 0x30) = *(CTransfQ*)((char*)child + 0x30);
}
}
namespace NRadEngine {
unsigned CMultiplexEvaluator::Evaluate(CAnimEvalContext& a) { return child->Evaluate(a); }
}
namespace NRadEngine {
unsigned int CMultiplexEvaluator::SetProgress(float a, SAnimUpdateContext& b) {
    unsigned int result = child->SetProgress(a, b);
    flags.SetTo(1, child->IsFinished());
    flags.SetTo(2, child->flags.True(2));
    return result;
}
}
namespace NRadEngine {

float CMultiplexEvaluator::GetProgress() { return child->GetProgress(); }
__int64 CMultiplexEvaluator::GetUOverflow() { return child->GetUOverflow(); }
void CMultiplexEvaluator::SetUOverflow(__int64 a) { child->SetUOverflow(a); }
unsigned __int64 CMultiplexEvaluator::UpdateBlendedUDuration(unsigned& a) { return child->UpdateBlendedUDuration(a); }
void CMultiplexEvaluator::ShutdownAnimationTriggers() { child->ShutdownAnimationTriggers(); }
CEvaluator* CMultiplexEvaluator::Child(unsigned __int64 i) { return i == 0 ? child : 0; }
}
namespace NRadEngine {
unsigned __int64 CMultiplexEvaluator::PickChildRandom(unsigned __int64 numchildren, SEvaluatorEnvironment *evalenv)
{
    return evalenv->GetRandomInt() % numchildren;
}
}
namespace NRadEngine {
unsigned __int64 CMultiplexEvaluator::PickChildRandom(float &pickvalue, const CTable<SMultiplexPick> &weights, SEvaluatorEnvironment *evalenv)
{
    const float range = weights.GetLast().blendermax - weights[0].blendermin;
    const float random = evalenv->GetRandomReal();
    pickvalue = weights[0].blendermin + random * range;
    for (unsigned __int64 i = 0; i < weights.Used(); ++i) {
        pickvalue -= weights[i].blendermax - weights[i].blendermin;
        if (pickvalue <= 0.0f)
            return weights[i].childidx;
    }
    return (unsigned __int64)-1;
}
}

namespace NRadEngine {
unsigned __int64 CMultiplexEvaluator::PickChildBlenderExact(float blenderv)
{
    return (unsigned __int64)blenderv;
}
}

namespace NRadEngine {
unsigned __int64 CMultiplexEvaluator::PickChildBlenderRangeClamp(float blenderv, const CTable<SMultiplexPick> &picks, float &rangemin, float &rangemax)
{
    blenderv = CMath::Min(blenderv, picks.GetLast().blendermax);
    return PickChildBlenderRange(blenderv, picks, rangemin, rangemax);
}
}

namespace NRadEngine {
unsigned __int64 CMultiplexEvaluator::PickChildBlenderRangeWrap(float blenderv, const CTable<SMultiplexPick> &picks, float &rangemin, float &rangemax)
{
    const float minv = picks[0].blendermin;
    const float maxv = picks.GetLast().blendermax;
    while (blenderv > maxv + 1.1920929e-07f)
        blenderv = blenderv - maxv + minv;
    return PickChildBlenderRange(blenderv, picks, rangemin, rangemax);
}
}

namespace NRadEngine {
unsigned __int64 CMultiplexEvaluator::PickChildFlagsEqual(float blenderv, const CTable<SMultiplexPick> &picks)
{
    const unsigned int flags = (unsigned int)CMath::Floor(blenderv + 0.5f);
    for (unsigned __int64 i = 0; i < picks.Used(); ++i) {
        const SMultiplexPick &pick = picks[i];
        if (flags == pick.pickflags)
            return pick.childidx;
    }
    return picks.GetLast().childidx;
}
}

namespace NRadEngine {
unsigned __int64 CMultiplexEvaluator::PickChildFlagsMask(float blenderv, const CTable<SMultiplexPick> &picks)
{
    const unsigned int flags = *(const unsigned int *)&blenderv;
    for (unsigned __int64 i = 0; i < picks.Used(); ++i) {
        const SMultiplexPick &pick = picks[i];
        if ((flags & pick.pickflags) == pick.pickflags)
            return pick.childidx;
    }
    return picks.GetLast().childidx;
}
}
