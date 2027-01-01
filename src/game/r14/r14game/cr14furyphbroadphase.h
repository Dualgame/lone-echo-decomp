#pragma once

#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/numerics/ckdop.h"
#include "engine/libs/physics/cphpagedpool.h"
#include <stddef.h>
namespace NRadEngine { class CPhPagedPool; }
namespace NRadEngine { namespace NRadGame { class CR14FuryPhCandidatePair; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhIntersectingPair; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhZone; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhIntermediateCore; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhPairOutput; }}
namespace NRadEngine { class CSparseGrid; }
namespace NRadEngine { class CVxAddress; }
namespace NRadEngine { namespace NRadGame { class CR14FuryPhBody; }}
namespace NRadEngine { namespace NRadGame {
class CR14FuryPhSmallFeaturePair {
public:
    unsigned short f0;
    unsigned short f1;
    CR14FuryPhSmallFeaturePair(unsigned short, unsigned short);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryPhSmallFeaturePair) == 4, "sizeof NRadEngine::NRadGame::CR14FuryPhSmallFeaturePair");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhSmallFeaturePair, f0) == 0, "offsetof NRadEngine::NRadGame::CR14FuryPhSmallFeaturePair::f0");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhSmallFeaturePair, f1) == 2, "offsetof NRadEngine::NRadGame::CR14FuryPhSmallFeaturePair::f1");
namespace NRadEngine { namespace NRadGame {
class CR14FuryPhPairOutput {
public:
    ::NRadEngine::CPhPagedTable<::NRadEngine::NRadGame::CR14FuryPhSmallFeaturePair> triout;
    ::NRadEngine::CPhPagedTable<::NRadEngine::NRadGame::CR14FuryPhSmallFeaturePair> ptrout;
    ::NRadEngine::CPhPagedTable<::NRadEngine::NRadGame::CR14FuryPhSmallFeaturePair> tprout;
    ::NRadEngine::CPhPagedTable<::NRadEngine::NRadGame::CR14FuryPhSmallFeaturePair> edgout;
    CR14FuryPhPairOutput();
    CR14FuryPhPairOutput(::NRadEngine::CPhPagedPool &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryPhPairOutput) == 192, "sizeof NRadEngine::NRadGame::CR14FuryPhPairOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhPairOutput, triout) == 0, "offsetof NRadEngine::NRadGame::CR14FuryPhPairOutput::triout");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhPairOutput, ptrout) == 48, "offsetof NRadEngine::NRadGame::CR14FuryPhPairOutput::ptrout");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhPairOutput, tprout) == 96, "offsetof NRadEngine::NRadGame::CR14FuryPhPairOutput::tprout");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhPairOutput, edgout) == 144, "offsetof NRadEngine::NRadGame::CR14FuryPhPairOutput::edgout");
namespace NRadEngine { namespace NRadGame {
class CR14FuryPhCandidatePair {
public:
    unsigned short b0;
    unsigned short b1;
    unsigned short next;
    unsigned short ssb;
    CR14FuryPhCandidatePair();
    CR14FuryPhCandidatePair(unsigned short, unsigned short, unsigned short);
    void Set(unsigned short, unsigned short, unsigned short);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryPhCandidatePair) == 8, "sizeof NRadEngine::NRadGame::CR14FuryPhCandidatePair");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCandidatePair, b0) == 0, "offsetof NRadEngine::NRadGame::CR14FuryPhCandidatePair::b0");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCandidatePair, b1) == 2, "offsetof NRadEngine::NRadGame::CR14FuryPhCandidatePair::b1");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCandidatePair, next) == 4, "offsetof NRadEngine::NRadGame::CR14FuryPhCandidatePair::next");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCandidatePair, ssb) == 6, "offsetof NRadEngine::NRadGame::CR14FuryPhCandidatePair::ssb");
namespace NRadEngine { namespace NRadGame {
class CR14FuryPhIntersectingPair {
public:
    unsigned short b0;
    unsigned short b1;
    unsigned short ssb;
    unsigned short pad_;
    ::NRadEngine::CKDop<3> idop;
    CR14FuryPhIntersectingPair(unsigned short, unsigned short, unsigned short);
    CR14FuryPhIntersectingPair(unsigned short, unsigned short, unsigned short, const ::NRadEngine::CKDop<3> &);
    void Set(unsigned short, unsigned short, unsigned short);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryPhIntersectingPair) == 80, "sizeof NRadEngine::NRadGame::CR14FuryPhIntersectingPair");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhIntersectingPair, b0) == 0, "offsetof NRadEngine::NRadGame::CR14FuryPhIntersectingPair::b0");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhIntersectingPair, b1) == 2, "offsetof NRadEngine::NRadGame::CR14FuryPhIntersectingPair::b1");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhIntersectingPair, ssb) == 4, "offsetof NRadEngine::NRadGame::CR14FuryPhIntersectingPair::ssb");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhIntersectingPair, pad_) == 6, "offsetof NRadEngine::NRadGame::CR14FuryPhIntersectingPair::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhIntersectingPair, idop) == 8, "offsetof NRadEngine::NRadGame::CR14FuryPhIntersectingPair::idop");
namespace NRadEngine { namespace NRadGame {
class CR14FuryPhIntermediateCore {
public:
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FuryPhCandidatePair> pairs;
    ::NRadEngine::CSimpleTable<unsigned short> phash;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FuryPhIntersectingPair> output;
    CR14FuryPhIntermediateCore();
    void Reset();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryPhIntermediateCore) == 144, "sizeof NRadEngine::NRadGame::CR14FuryPhIntermediateCore");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhIntermediateCore, pairs) == 0, "offsetof NRadEngine::NRadGame::CR14FuryPhIntermediateCore::pairs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhIntermediateCore, phash) == 56, "offsetof NRadEngine::NRadGame::CR14FuryPhIntermediateCore::phash");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhIntermediateCore, output) == 88, "offsetof NRadEngine::NRadGame::CR14FuryPhIntermediateCore::output");
namespace NRadEngine { namespace NRadGame {
class CR14FuryPhBroadPhase {
public:
    ::NRadEngine::NRadGame::CR14FuryPhZone & zone;
    ::NRadEngine::TTaskGroup bphgroup;
    unsigned int ftag;
    unsigned int swept;
    unsigned int preliminary;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FuryPhIntermediateCore> coreout;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FuryPhIntersectingPair> output;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FuryPhPairOutput> pairout;
    static unsigned __int64 HashKey(unsigned short, unsigned short, unsigned short);
    unsigned int InHash(const ::NRadEngine::NRadGame::CR14FuryPhCandidatePair &, unsigned __int64 &, ::NRadEngine::NRadGame::CR14FuryPhIntermediateCore &) const;
    void AddToHash(const CR14FuryPhCandidatePair &pair, unsigned __int64 hash, CR14FuryPhIntermediateCore &core)
    {
        CR14FuryPhCandidatePair newpair;
        newpair.b0 = pair.b0;
        newpair.b1 = pair.b1;
        newpair.ssb = pair.ssb;
        newpair.next = core.phash[hash];
        core.phash[hash] = (unsigned short)core.pairs.Used();
        core.pairs.Grow(newpair);
    }
    void ProcessPair(const ::NRadEngine::NRadGame::CR14FuryPhCandidatePair &, ::NRadEngine::NRadGame::CR14FuryPhIntermediateCore &);
    void Scan(const ::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress, unsigned short, ::NRadEngine::NRadGame::CR14FuryPhIntermediateCore &);
    void SearchDynamicsCell(::NRadEngine::CVxAddress, ::NRadEngine::NRadGame::CR14FuryPhBody &, ::NRadEngine::NRadGame::CR14FuryPhIntermediateCore &);
    void SearchByBody(::NRadEngine::NRadGame::CR14FuryPhBody &);
    void SearchByActv();
    void GenerateOutput();
    CR14FuryPhBroadPhase(::NRadEngine::NRadGame::CR14FuryPhZone &);
    ~CR14FuryPhBroadPhase();
    void Initialize();
    void Reset();
    void NextFeatureTag();
    void SetSearchSwept(unsigned int);
    void SetSearchPreliminary(unsigned int);
    void Search();
    void SearchOutsideOfTimeStep();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryPhBroadPhase) == 200, "sizeof NRadEngine::NRadGame::CR14FuryPhBroadPhase");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBroadPhase, bphgroup) == 8, "offsetof NRadEngine::NRadGame::CR14FuryPhBroadPhase::bphgroup");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBroadPhase, ftag) == 16, "offsetof NRadEngine::NRadGame::CR14FuryPhBroadPhase::ftag");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBroadPhase, swept) == 20, "offsetof NRadEngine::NRadGame::CR14FuryPhBroadPhase::swept");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBroadPhase, preliminary) == 24, "offsetof NRadEngine::NRadGame::CR14FuryPhBroadPhase::preliminary");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBroadPhase, pad_) == 28, "offsetof NRadEngine::NRadGame::CR14FuryPhBroadPhase::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBroadPhase, coreout) == 32, "offsetof NRadEngine::NRadGame::CR14FuryPhBroadPhase::coreout");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBroadPhase, output) == 88, "offsetof NRadEngine::NRadGame::CR14FuryPhBroadPhase::output");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBroadPhase, pairout) == 144, "offsetof NRadEngine::NRadGame::CR14FuryPhBroadPhase::pairout");

namespace NRadEngine { namespace NRadGame {
inline CR14FuryPhSmallFeaturePair::CR14FuryPhSmallFeaturePair(unsigned short a, unsigned short b) : f0(a), f1(b) {}
}}

#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/csimpletable.h"
namespace NRadEngine { namespace NRadGame {
inline CR14FuryPhIntersectingPair::CR14FuryPhIntersectingPair(unsigned short b0_, unsigned short b1_, unsigned short ssb_, const CKDop<3> &idop_)
    : b0(b0_), b1(b1_), ssb(ssb_), idop(idop_) {
    do { } while (0);
}
inline unsigned __int64 CR14FuryPhBroadPhase::HashKey(unsigned short b0, unsigned short b1, unsigned short ssb) {
    do { } while (0);
    b1 ^= ssb;
    return (unsigned char)(b0 ^ (b1 << 4) ^ (b1 >> 4));
}
inline unsigned int CR14FuryPhBroadPhase::InHash(const CR14FuryPhCandidatePair &pair, unsigned __int64 &key, CR14FuryPhIntermediateCore &core) const {
    key = HashKey(pair.b0, pair.b1, pair.ssb);
    unsigned short index = core.phash[key];
    while (index != 0xffff) {
        const CR14FuryPhCandidatePair &candidate = core.pairs[index];
        if (candidate.b0 == pair.b0 && candidate.b1 == pair.b1 && candidate.ssb == pair.ssb)
            return 1;
        index = candidate.next;
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
inline CR14FuryPhPairOutput::CR14FuryPhPairOutput(CPhPagedPool &pool) : triout(&pool), ptrout(&pool), tprout(&pool), edgout(&pool) {}
inline CR14FuryPhIntermediateCore::CR14FuryPhIntermediateCore()
    : pairs(CMemParmsT<unsigned __int64>(0x1000, 0x1000)), phash(0x100), output(CMemParmsT<unsigned __int64>(0x1000, 0x1000))
{
    phash.SetUsed(0x100);
}
inline void CR14FuryPhIntermediateCore::Reset()
{
    pairs.Reset();
    phash.Reset(0);
    output.Reset();
}
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14FuryPhCandidatePair::Set(unsigned short body0, unsigned short body1, unsigned short substance) {
    ssb = substance;
    if (body0 < body1) {
        b0 = body0;
        b1 = body1;
    } else {
        RAD_ASSERT(body0 > body1);
        b1 = body0;
        b0 = body1;
    }
}
inline CR14FuryPhCandidatePair::CR14FuryPhCandidatePair(unsigned short body0, unsigned short body1, unsigned short substance) : next(0xffff) { Set(body0, body1, substance); }
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14FuryPhBroadPhase::NextFeatureTag() {
    ftag = (ftag & 0x7fffffff) + 1;
    if (ftag >= 0x7fffffff)
        ftag = 1;
    if (swept)
        ftag |= 0x80000000;
}
inline void CR14FuryPhBroadPhase::SearchOutsideOfTimeStep() {
    Reset();
    NextFeatureTag();
    SearchByActv();
    GenerateOutput();
}
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14FuryPhCandidatePair::CR14FuryPhCandidatePair() : next(0xffff) {}

inline void NRadEngine::NRadGame::CR14FuryPhBroadPhase::SetSearchPreliminary(unsigned int a0) { preliminary = a0; }
inline void NRadEngine::NRadGame::CR14FuryPhBroadPhase::SetSearchSwept(unsigned int a0) { swept = a0; }
