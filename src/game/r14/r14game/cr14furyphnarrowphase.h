#pragma once

#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphpagedpool.h"
#include <stddef.h>
namespace NRadEngine { class CPhId; }
namespace NRadEngine { namespace NRadGame { class CR14FuryPhZone; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhBroadPhase; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhMidPhase; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhCtCollision; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhCtEdgeCollision; }}
namespace NRadEngine { namespace NRadGame { struct SR14FuryPhDeltaParms; }}
namespace NRadEngine { namespace NRadGame { struct SR14FuryPhEdgeDeltaParms; }}
namespace NRadEngine { namespace NRadGame { struct SR14FuryPhCtCachedCollision; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhSmallFeaturePair; }}
namespace NRadEngine { namespace NRadGame {
class CR14FuryPhCtCollision {
public:
    unsigned short bp;
    unsigned short bt;
    unsigned short p;
    unsigned short t;
    unsigned int next;
    CR14FuryPhCtCollision(unsigned short, unsigned short, unsigned short, unsigned short);
    void Set(unsigned short, unsigned short, unsigned short, unsigned short);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryPhCtCollision) == 12, "sizeof NRadEngine::NRadGame::CR14FuryPhCtCollision");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtCollision, bp) == 0, "offsetof NRadEngine::NRadGame::CR14FuryPhCtCollision::bp");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtCollision, bt) == 2, "offsetof NRadEngine::NRadGame::CR14FuryPhCtCollision::bt");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtCollision, p) == 4, "offsetof NRadEngine::NRadGame::CR14FuryPhCtCollision::p");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtCollision, t) == 6, "offsetof NRadEngine::NRadGame::CR14FuryPhCtCollision::t");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtCollision, next) == 8, "offsetof NRadEngine::NRadGame::CR14FuryPhCtCollision::next");
namespace NRadEngine { namespace NRadGame {
class CR14FuryPhCtEdgeCollision {
public:
    unsigned short be;
    unsigned short bf;
    unsigned short e;
    unsigned short f;
    unsigned int next;
    CR14FuryPhCtEdgeCollision(unsigned short, unsigned short, unsigned short, unsigned short);
    CR14FuryPhCtEdgeCollision();
    void Set(unsigned short, unsigned short, unsigned short, unsigned short);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision) == 12, "sizeof NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision, be) == 0, "offsetof NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision::be");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision, bf) == 2, "offsetof NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision::bf");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision, e) == 4, "offsetof NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision::e");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision, f) == 6, "offsetof NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision::f");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision, next) == 8, "offsetof NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision::next");
namespace NRadEngine { namespace NRadGame {
struct SR14FuryPhCtCachedCollision {
public:
    ::NRadEngine::CPhId ba;
    ::NRadEngine::CPhId bb;
    unsigned short fa;
    unsigned short fb;
    unsigned int pad;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FuryPhCtCachedCollision) == 16, "sizeof NRadEngine::NRadGame::SR14FuryPhCtCachedCollision");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhCtCachedCollision, ba) == 0, "offsetof NRadEngine::NRadGame::SR14FuryPhCtCachedCollision::ba");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhCtCachedCollision, bb) == 4, "offsetof NRadEngine::NRadGame::SR14FuryPhCtCachedCollision::bb");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhCtCachedCollision, fa) == 8, "offsetof NRadEngine::NRadGame::SR14FuryPhCtCachedCollision::fa");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhCtCachedCollision, fb) == 10, "offsetof NRadEngine::NRadGame::SR14FuryPhCtCachedCollision::fb");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhCtCachedCollision, pad) == 12, "offsetof NRadEngine::NRadGame::SR14FuryPhCtCachedCollision::pad");
namespace NRadEngine { namespace NRadGame {
class CR14FuryPhCtDebugCollision {
public:
    ::NRadEngine::CPhId bp;
    ::NRadEngine::CPhId bt;
    unsigned short p;
    unsigned short t;
    unsigned int searchnum;
    CR14FuryPhCtDebugCollision(const ::NRadEngine::CPhId &, const ::NRadEngine::CPhId &, unsigned short, unsigned short, unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryPhCtDebugCollision) == 16, "sizeof NRadEngine::NRadGame::CR14FuryPhCtDebugCollision");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtDebugCollision, bp) == 0, "offsetof NRadEngine::NRadGame::CR14FuryPhCtDebugCollision::bp");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtDebugCollision, bt) == 4, "offsetof NRadEngine::NRadGame::CR14FuryPhCtDebugCollision::bt");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtDebugCollision, p) == 8, "offsetof NRadEngine::NRadGame::CR14FuryPhCtDebugCollision::p");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtDebugCollision, t) == 10, "offsetof NRadEngine::NRadGame::CR14FuryPhCtDebugCollision::t");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtDebugCollision, searchnum) == 12, "offsetof NRadEngine::NRadGame::CR14FuryPhCtDebugCollision::searchnum");
namespace NRadEngine { namespace NRadGame {
class CR14FuryPhCtEdgeDebugCollision {
public:
    ::NRadEngine::CPhId be;
    ::NRadEngine::CPhId bf;
    unsigned short e;
    unsigned short f;
    unsigned int searchnum;
    CR14FuryPhCtEdgeDebugCollision(const ::NRadEngine::CPhId &, const ::NRadEngine::CPhId &, unsigned short, unsigned short, unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryPhCtEdgeDebugCollision) == 16, "sizeof NRadEngine::NRadGame::CR14FuryPhCtEdgeDebugCollision");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtEdgeDebugCollision, be) == 0, "offsetof NRadEngine::NRadGame::CR14FuryPhCtEdgeDebugCollision::be");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtEdgeDebugCollision, bf) == 4, "offsetof NRadEngine::NRadGame::CR14FuryPhCtEdgeDebugCollision::bf");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtEdgeDebugCollision, e) == 8, "offsetof NRadEngine::NRadGame::CR14FuryPhCtEdgeDebugCollision::e");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtEdgeDebugCollision, f) == 10, "offsetof NRadEngine::NRadGame::CR14FuryPhCtEdgeDebugCollision::f");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhCtEdgeDebugCollision, searchnum) == 12, "offsetof NRadEngine::NRadGame::CR14FuryPhCtEdgeDebugCollision::searchnum");
namespace NRadEngine { namespace NRadGame {
class CR14FuryPhNarrowPhase {
public:
    ::NRadEngine::NRadGame::CR14FuryPhZone & zone;
    ::NRadEngine::NRadGame::CR14FuryPhBroadPhase * broad;
    ::NRadEngine::NRadGame::CR14FuryPhMidPhase * mid;
    unsigned int searchn;
    unsigned int pad0;
    ::NRadEngine::TTaskGroup tgroup;
    ::NRadEngine::CSimpleTable<unsigned int> cphash;
    ::NRadEngine::CSimpleTable<unsigned int> cehash;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FuryPhCtCollision> colls;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision> eclls;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14FuryPhDeltaParms> cpprm;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms> ceprm;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14FuryPhCtCachedCollision> pcache;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14FuryPhCtCachedCollision> ecache;
    static unsigned int HashKey(unsigned int, unsigned int, unsigned int, unsigned int);
    unsigned int InHash(const ::NRadEngine::NRadGame::CR14FuryPhCtCollision &, unsigned int &) const;
    unsigned int InHash(const ::NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision &, unsigned int &) const;
    void AddToHash(::NRadEngine::NRadGame::CR14FuryPhCtCollision &, unsigned int);
    void AddToHash(::NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision &, unsigned int);
    void UpdateDOPs();
    void AddCandidate(::NRadEngine::NRadGame::CR14FuryPhCtCollision &);
    void AddCandidate(::NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision &);
    void GeneratePart0Tri1(unsigned short, unsigned short, const ::NRadEngine::CPhPagedTable<::NRadEngine::NRadGame::CR14FuryPhSmallFeaturePair> &);
    void GeneratePart1Tri0(unsigned short, unsigned short, const ::NRadEngine::CPhPagedTable<::NRadEngine::NRadGame::CR14FuryPhSmallFeaturePair> &);
    void GenerateEdgeEdge(unsigned short, unsigned short, const ::NRadEngine::CPhPagedTable<::NRadEngine::NRadGame::CR14FuryPhSmallFeaturePair> &);
    unsigned int CandidateGeneratesConstraint(const ::NRadEngine::NRadGame::CR14FuryPhCtCollision &);
    unsigned int CandidateGeneratesConstraint(const ::NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision &);
    void ProcessTrianglePairs();
    void GenerateCandidates();
    CR14FuryPhNarrowPhase(::NRadEngine::NRadGame::CR14FuryPhZone &, ::NRadEngine::NRadGame::CR14FuryPhBroadPhase *, ::NRadEngine::NRadGame::CR14FuryPhMidPhase *);
    void FrameReset();
    void Reset();
    void Search();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryPhNarrowPhase) == 440, "sizeof NRadEngine::NRadGame::CR14FuryPhNarrowPhase");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhNarrowPhase, broad) == 8, "offsetof NRadEngine::NRadGame::CR14FuryPhNarrowPhase::broad");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhNarrowPhase, mid) == 16, "offsetof NRadEngine::NRadGame::CR14FuryPhNarrowPhase::mid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhNarrowPhase, searchn) == 24, "offsetof NRadEngine::NRadGame::CR14FuryPhNarrowPhase::searchn");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhNarrowPhase, pad0) == 28, "offsetof NRadEngine::NRadGame::CR14FuryPhNarrowPhase::pad0");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhNarrowPhase, tgroup) == 32, "offsetof NRadEngine::NRadGame::CR14FuryPhNarrowPhase::tgroup");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhNarrowPhase, cphash) == 40, "offsetof NRadEngine::NRadGame::CR14FuryPhNarrowPhase::cphash");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhNarrowPhase, cehash) == 72, "offsetof NRadEngine::NRadGame::CR14FuryPhNarrowPhase::cehash");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhNarrowPhase, colls) == 104, "offsetof NRadEngine::NRadGame::CR14FuryPhNarrowPhase::colls");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhNarrowPhase, eclls) == 160, "offsetof NRadEngine::NRadGame::CR14FuryPhNarrowPhase::eclls");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhNarrowPhase, cpprm) == 216, "offsetof NRadEngine::NRadGame::CR14FuryPhNarrowPhase::cpprm");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhNarrowPhase, ceprm) == 272, "offsetof NRadEngine::NRadGame::CR14FuryPhNarrowPhase::ceprm");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhNarrowPhase, pcache) == 328, "offsetof NRadEngine::NRadGame::CR14FuryPhNarrowPhase::pcache");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhNarrowPhase, ecache) == 384, "offsetof NRadEngine::NRadGame::CR14FuryPhNarrowPhase::ecache");

namespace NRadEngine { namespace NRadGame {
inline void CR14FuryPhNarrowPhase::Reset() { ++searchn; }
}}
