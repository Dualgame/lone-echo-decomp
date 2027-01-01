#pragma once

#include "engine/libs/numerics/ckdop.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/numerics/ckdop.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphpagedpool.h"
#include <stddef.h>
namespace NRadEngine { class CPhPagedPool; }
namespace NRadEngine { class CPhCandidatePair; }
namespace NRadEngine { class CPhIntersectingPair; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { class CPhIntermediateCore; }
namespace NRadEngine { class CPhPairOutput; }
namespace NRadEngine { class CSparseGrid; }
namespace NRadEngine { class CVxAddress; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine {
class CPhSmallFeaturePair {
public:
    unsigned short f0;
    unsigned short f1;
    CPhSmallFeaturePair(unsigned short, unsigned short);
};
}
static_assert(sizeof(::NRadEngine::CPhSmallFeaturePair) == 4, "sizeof NRadEngine::CPhSmallFeaturePair");
static_assert(offsetof(::NRadEngine::CPhSmallFeaturePair, f0) == 0, "offsetof NRadEngine::CPhSmallFeaturePair::f0");
static_assert(offsetof(::NRadEngine::CPhSmallFeaturePair, f1) == 2, "offsetof NRadEngine::CPhSmallFeaturePair::f1");
namespace NRadEngine {
class CPhPairOutput {
public:
    ::NRadEngine::CPhPagedTable<::NRadEngine::CPhSmallFeaturePair> triout;
    ::NRadEngine::CPhPagedTable<::NRadEngine::CPhSmallFeaturePair> ptrout;
    ::NRadEngine::CPhPagedTable<::NRadEngine::CPhSmallFeaturePair> tprout;
    ::NRadEngine::CPhPagedTable<::NRadEngine::CPhSmallFeaturePair> edgout;
    CPhPairOutput();
    CPhPairOutput(::NRadEngine::CPhPagedPool &);
};
}
static_assert(sizeof(::NRadEngine::CPhPairOutput) == 192, "sizeof NRadEngine::CPhPairOutput");
static_assert(offsetof(::NRadEngine::CPhPairOutput, triout) == 0, "offsetof NRadEngine::CPhPairOutput::triout");
static_assert(offsetof(::NRadEngine::CPhPairOutput, ptrout) == 48, "offsetof NRadEngine::CPhPairOutput::ptrout");
static_assert(offsetof(::NRadEngine::CPhPairOutput, tprout) == 96, "offsetof NRadEngine::CPhPairOutput::tprout");
static_assert(offsetof(::NRadEngine::CPhPairOutput, edgout) == 144, "offsetof NRadEngine::CPhPairOutput::edgout");
namespace NRadEngine {
class CPhCandidatePair {
public:
    unsigned short b0;
    unsigned short b1;
    unsigned short next;
    unsigned short ssb;
    CPhCandidatePair();
    CPhCandidatePair(unsigned short, unsigned short, unsigned short);
    void Set(unsigned short, unsigned short, unsigned short);
};
}
static_assert(sizeof(::NRadEngine::CPhCandidatePair) == 8, "sizeof NRadEngine::CPhCandidatePair");
static_assert(offsetof(::NRadEngine::CPhCandidatePair, b0) == 0, "offsetof NRadEngine::CPhCandidatePair::b0");
static_assert(offsetof(::NRadEngine::CPhCandidatePair, b1) == 2, "offsetof NRadEngine::CPhCandidatePair::b1");
static_assert(offsetof(::NRadEngine::CPhCandidatePair, next) == 4, "offsetof NRadEngine::CPhCandidatePair::next");
static_assert(offsetof(::NRadEngine::CPhCandidatePair, ssb) == 6, "offsetof NRadEngine::CPhCandidatePair::ssb");
namespace NRadEngine {
class CPhIntersectingPair {
public:
    unsigned short b0;
    unsigned short b1;
    unsigned short ssb;
    unsigned short pad_;
    ::NRadEngine::CKDop<3> idop;
    CPhIntersectingPair(unsigned short, unsigned short, unsigned short);
    CPhIntersectingPair(unsigned short, unsigned short, unsigned short, const ::NRadEngine::CKDop<3> &);
    void Set(unsigned short, unsigned short, unsigned short);
};
}
static_assert(sizeof(::NRadEngine::CPhIntersectingPair) == 80, "sizeof NRadEngine::CPhIntersectingPair");
static_assert(offsetof(::NRadEngine::CPhIntersectingPair, b0) == 0, "offsetof NRadEngine::CPhIntersectingPair::b0");
static_assert(offsetof(::NRadEngine::CPhIntersectingPair, b1) == 2, "offsetof NRadEngine::CPhIntersectingPair::b1");
static_assert(offsetof(::NRadEngine::CPhIntersectingPair, ssb) == 4, "offsetof NRadEngine::CPhIntersectingPair::ssb");
static_assert(offsetof(::NRadEngine::CPhIntersectingPair, pad_) == 6, "offsetof NRadEngine::CPhIntersectingPair::pad_");
static_assert(offsetof(::NRadEngine::CPhIntersectingPair, idop) == 8, "offsetof NRadEngine::CPhIntersectingPair::idop");
namespace NRadEngine {
class CPhIntermediateCore {
public:
    ::NRadEngine::CTable<::NRadEngine::CPhCandidatePair> pairs;
    ::NRadEngine::CSimpleTable<unsigned short> phash;
    ::NRadEngine::CTable<::NRadEngine::CPhIntersectingPair> output;
    CPhIntermediateCore();
    void Reset();
};
}
static_assert(sizeof(::NRadEngine::CPhIntermediateCore) == 144, "sizeof NRadEngine::CPhIntermediateCore");
static_assert(offsetof(::NRadEngine::CPhIntermediateCore, pairs) == 0, "offsetof NRadEngine::CPhIntermediateCore::pairs");
static_assert(offsetof(::NRadEngine::CPhIntermediateCore, phash) == 56, "offsetof NRadEngine::CPhIntermediateCore::phash");
static_assert(offsetof(::NRadEngine::CPhIntermediateCore, output) == 88, "offsetof NRadEngine::CPhIntermediateCore::output");
namespace NRadEngine {
class CPhDebugPair {
public:
    ::NRadEngine::CPhTarget b0;
    ::NRadEngine::CPhTarget b1;
    unsigned short next;
    unsigned short ssb;
    unsigned short pad1;
    unsigned short pad2;
    CPhDebugPair(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &, unsigned short);
    void Set(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &, unsigned short);
};
}
static_assert(sizeof(::NRadEngine::CPhDebugPair) == 56, "sizeof NRadEngine::CPhDebugPair");
static_assert(offsetof(::NRadEngine::CPhDebugPair, b0) == 0, "offsetof NRadEngine::CPhDebugPair::b0");
static_assert(offsetof(::NRadEngine::CPhDebugPair, b1) == 24, "offsetof NRadEngine::CPhDebugPair::b1");
static_assert(offsetof(::NRadEngine::CPhDebugPair, next) == 48, "offsetof NRadEngine::CPhDebugPair::next");
static_assert(offsetof(::NRadEngine::CPhDebugPair, ssb) == 50, "offsetof NRadEngine::CPhDebugPair::ssb");
static_assert(offsetof(::NRadEngine::CPhDebugPair, pad1) == 52, "offsetof NRadEngine::CPhDebugPair::pad1");
static_assert(offsetof(::NRadEngine::CPhDebugPair, pad2) == 54, "offsetof NRadEngine::CPhDebugPair::pad2");
namespace NRadEngine {
class CPhBroadPhase {
public:
    ::NRadEngine::CPhZone & zone;
    ::NRadEngine::TTaskGroup bphgroup;
    unsigned int ftag;
    unsigned int swept;
    unsigned int dynamics;
    unsigned int statics;
    unsigned int earlyfail;
    unsigned int hitdetect;
    unsigned int findasleep;
    unsigned int wakeup;
    unsigned int preliminary;
    unsigned int pad0;
    ::NRadEngine::CTable<::NRadEngine::CPhIntermediateCore> coreout;
    ::NRadEngine::CTable<::NRadEngine::CPhIntersectingPair> output;
    ::NRadEngine::CTable<::NRadEngine::CPhPairOutput> pairout;
    static unsigned __int64 HashKey(unsigned short, unsigned short, unsigned short);
    unsigned int InHash(const ::NRadEngine::CPhCandidatePair &, unsigned __int64 &, ::NRadEngine::CPhIntermediateCore &) const;
    void AddToHash(const ::NRadEngine::CPhCandidatePair &, unsigned __int64, ::NRadEngine::CPhIntermediateCore &);
    void ProcessPair(const ::NRadEngine::CPhCandidatePair &, ::NRadEngine::CPhIntermediateCore &);
    void ScanRestricted(const ::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress, unsigned short, ::NRadEngine::CPhIntermediateCore &);
    void Scan(const ::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress, unsigned short, ::NRadEngine::CPhIntermediateCore &);
    void ScanExhaustive(const ::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress, unsigned short, ::NRadEngine::CPhIntermediateCore &);
    void SearchDynamicsCell(::NRadEngine::CVxAddress, ::NRadEngine::CPhBody &, ::NRadEngine::CPhIntermediateCore &);
    void SearchDynamicsCellExhaustive(::NRadEngine::CVxAddress, ::NRadEngine::CPhBody &, ::NRadEngine::CPhIntermediateCore &);
    void SearchByBody(::NRadEngine::CPhBody &);
    void SearchByBodyExhaustive(::NRadEngine::CPhBody &);
    void SearchByActv();
    void SearchExhaustive();
    unsigned int WakeupOutputBodies(unsigned __int64 &);
    void GenerateOutput();
    CPhBroadPhase(::NRadEngine::CPhZone &);
    ~CPhBroadPhase();
    void FrameReset();
    void Reset();
    void NextFeatureTag();
    void SetSearchSwept(unsigned int);
    void SetSearchDynamicBodies(unsigned int);
    void SetSearchStaticBodies(unsigned int);
    void SetSearchEarlyFailureBodies(unsigned int);
    void SetSearchHitDetectionBodies(unsigned int);
    void SetSearchFindAsleep(unsigned int);
    void SetSearchWakeup(unsigned int);
    void SetSearchPreliminary(unsigned int);
    void Search();
    void SearchOutsideOfTimeStep(unsigned int);
    unsigned __int64 MemoryUsage() const;
};
}
static_assert(sizeof(::NRadEngine::CPhBroadPhase) == 224, "sizeof NRadEngine::CPhBroadPhase");
static_assert(offsetof(::NRadEngine::CPhBroadPhase, bphgroup) == 8, "offsetof NRadEngine::CPhBroadPhase::bphgroup");
static_assert(offsetof(::NRadEngine::CPhBroadPhase, ftag) == 16, "offsetof NRadEngine::CPhBroadPhase::ftag");
static_assert(offsetof(::NRadEngine::CPhBroadPhase, swept) == 20, "offsetof NRadEngine::CPhBroadPhase::swept");
static_assert(offsetof(::NRadEngine::CPhBroadPhase, dynamics) == 24, "offsetof NRadEngine::CPhBroadPhase::dynamics");
static_assert(offsetof(::NRadEngine::CPhBroadPhase, statics) == 28, "offsetof NRadEngine::CPhBroadPhase::statics");
static_assert(offsetof(::NRadEngine::CPhBroadPhase, earlyfail) == 32, "offsetof NRadEngine::CPhBroadPhase::earlyfail");
static_assert(offsetof(::NRadEngine::CPhBroadPhase, hitdetect) == 36, "offsetof NRadEngine::CPhBroadPhase::hitdetect");
static_assert(offsetof(::NRadEngine::CPhBroadPhase, findasleep) == 40, "offsetof NRadEngine::CPhBroadPhase::findasleep");
static_assert(offsetof(::NRadEngine::CPhBroadPhase, wakeup) == 44, "offsetof NRadEngine::CPhBroadPhase::wakeup");
static_assert(offsetof(::NRadEngine::CPhBroadPhase, preliminary) == 48, "offsetof NRadEngine::CPhBroadPhase::preliminary");
static_assert(offsetof(::NRadEngine::CPhBroadPhase, pad0) == 52, "offsetof NRadEngine::CPhBroadPhase::pad0");
static_assert(offsetof(::NRadEngine::CPhBroadPhase, coreout) == 56, "offsetof NRadEngine::CPhBroadPhase::coreout");
static_assert(offsetof(::NRadEngine::CPhBroadPhase, output) == 112, "offsetof NRadEngine::CPhBroadPhase::output");
static_assert(offsetof(::NRadEngine::CPhBroadPhase, pairout) == 168, "offsetof NRadEngine::CPhBroadPhase::pairout");
namespace NRadEngine {

}

namespace NRadEngine {
inline CPhSmallFeaturePair::CPhSmallFeaturePair(unsigned short a, unsigned short b) : f0(a), f1(b) {}
}

#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
inline void CPhCandidatePair::Set(unsigned short body0, unsigned short body1, unsigned short sub) {
    ssb = sub;
    if (body0 < body1) {
        b0 = body0;
        b1 = body1;
    } else {
        RAD_ASSERT(body0 > body1);
        b1 = body0;
        b0 = body1;
    }
}
inline CPhCandidatePair::CPhCandidatePair(unsigned short body0, unsigned short body1, unsigned short sub) : next(0xffff) { Set(body0, body1, sub); }
inline CPhIntersectingPair::CPhIntersectingPair(unsigned short body0, unsigned short body1, unsigned short sub, const CKDop<3> &dop) : b0(body0), b1(body1), ssb(sub), idop(dop) {
    RAD_ASSERT(b0 < b1);
}
}

namespace NRadEngine {
inline CPhIntermediateCore::CPhIntermediateCore()
    : pairs(CMemParmsT<unsigned __int64>(0x1000, 0x1000, CMemoryContext::CurrentPtr()))
    , phash(0x100, CMemoryContext::CurrentPtr())
    , output(CMemParmsT<unsigned __int64>(0x1000, 0x1000, CMemoryContext::CurrentPtr())) {
    phash.SetUsed(0x100);
}
}

namespace NRadEngine {
inline CPhPairOutput::CPhPairOutput(CPhPagedPool &pool) : triout(&pool), ptrout(&pool), tprout(&pool), edgout(&pool) {}
inline void CPhIntermediateCore::Reset() {
    pairs.Reset();
    phash.Reset(0);
    output.Reset();
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CPhCandidatePair::CPhCandidatePair() : next(0xffff) {}

inline void NRadEngine::CPhBroadPhase::SetSearchDynamicBodies(unsigned int a0) { dynamics = a0; }
inline void NRadEngine::CPhBroadPhase::SetSearchEarlyFailureBodies(unsigned int a0) { earlyfail = a0; }
inline void NRadEngine::CPhBroadPhase::SetSearchFindAsleep(unsigned int a0) { findasleep = a0; }
inline void NRadEngine::CPhBroadPhase::SetSearchHitDetectionBodies(unsigned int a0) { hitdetect = a0; }
inline void NRadEngine::CPhBroadPhase::SetSearchPreliminary(unsigned int a0) { preliminary = a0; }
inline void NRadEngine::CPhBroadPhase::SetSearchStaticBodies(unsigned int a0) { statics = a0; }
inline void NRadEngine::CPhBroadPhase::SetSearchSwept(unsigned int a0) { swept = a0; }
inline void NRadEngine::CPhBroadPhase::SetSearchWakeup(unsigned int a0) { wakeup = a0; }
