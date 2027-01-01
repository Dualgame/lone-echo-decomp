#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphpagedpool.h"
#include <stddef.h>
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { class CPhBroadPhase; }
namespace NRadEngine { class CPhMidPhase; }
namespace NRadEngine { class CPhCtCollision; }
namespace NRadEngine { class CPhCtEdgeCollision; }
namespace NRadEngine { struct SPhDeltaParms; }
namespace NRadEngine { struct SPhEdgeDeltaParms; }
namespace NRadEngine { struct SPhCtCachedCollision; }
namespace NRadEngine { class CPhSmallFeaturePair; }
namespace NRadEngine {
class CPhCtCollision {
public:
    unsigned short bp;
    unsigned short bt;
    unsigned short p;
    unsigned short t;
    unsigned int next;
    CPhCtCollision(unsigned short, unsigned short, unsigned short, unsigned short);
    void Set(unsigned short, unsigned short, unsigned short, unsigned short);
};
}
static_assert(sizeof(::NRadEngine::CPhCtCollision) == 12, "sizeof NRadEngine::CPhCtCollision");
static_assert(offsetof(::NRadEngine::CPhCtCollision, bp) == 0, "offsetof NRadEngine::CPhCtCollision::bp");
static_assert(offsetof(::NRadEngine::CPhCtCollision, bt) == 2, "offsetof NRadEngine::CPhCtCollision::bt");
static_assert(offsetof(::NRadEngine::CPhCtCollision, p) == 4, "offsetof NRadEngine::CPhCtCollision::p");
static_assert(offsetof(::NRadEngine::CPhCtCollision, t) == 6, "offsetof NRadEngine::CPhCtCollision::t");
static_assert(offsetof(::NRadEngine::CPhCtCollision, next) == 8, "offsetof NRadEngine::CPhCtCollision::next");
namespace NRadEngine {
class CPhCtEdgeCollision {
public:
    unsigned short be;
    unsigned short bf;
    unsigned short e;
    unsigned short f;
    unsigned int next;
    CPhCtEdgeCollision(unsigned short, unsigned short, unsigned short, unsigned short);
    CPhCtEdgeCollision();
    void Set(unsigned short, unsigned short, unsigned short, unsigned short);
};
}
static_assert(sizeof(::NRadEngine::CPhCtEdgeCollision) == 12, "sizeof NRadEngine::CPhCtEdgeCollision");
static_assert(offsetof(::NRadEngine::CPhCtEdgeCollision, be) == 0, "offsetof NRadEngine::CPhCtEdgeCollision::be");
static_assert(offsetof(::NRadEngine::CPhCtEdgeCollision, bf) == 2, "offsetof NRadEngine::CPhCtEdgeCollision::bf");
static_assert(offsetof(::NRadEngine::CPhCtEdgeCollision, e) == 4, "offsetof NRadEngine::CPhCtEdgeCollision::e");
static_assert(offsetof(::NRadEngine::CPhCtEdgeCollision, f) == 6, "offsetof NRadEngine::CPhCtEdgeCollision::f");
static_assert(offsetof(::NRadEngine::CPhCtEdgeCollision, next) == 8, "offsetof NRadEngine::CPhCtEdgeCollision::next");
namespace NRadEngine {
struct SPhCtCachedCollision {
public:
    ::NRadEngine::CPhTarget ba;
    ::NRadEngine::CPhTarget bb;
    unsigned short fa;
    unsigned short fb;
    unsigned int pad;
};
}
static_assert(sizeof(::NRadEngine::SPhCtCachedCollision) == 56, "sizeof NRadEngine::SPhCtCachedCollision");
static_assert(offsetof(::NRadEngine::SPhCtCachedCollision, ba) == 0, "offsetof NRadEngine::SPhCtCachedCollision::ba");
static_assert(offsetof(::NRadEngine::SPhCtCachedCollision, bb) == 24, "offsetof NRadEngine::SPhCtCachedCollision::bb");
static_assert(offsetof(::NRadEngine::SPhCtCachedCollision, fa) == 48, "offsetof NRadEngine::SPhCtCachedCollision::fa");
static_assert(offsetof(::NRadEngine::SPhCtCachedCollision, fb) == 50, "offsetof NRadEngine::SPhCtCachedCollision::fb");
static_assert(offsetof(::NRadEngine::SPhCtCachedCollision, pad) == 52, "offsetof NRadEngine::SPhCtCachedCollision::pad");
namespace NRadEngine {
class CPhCtDebugCollision {
public:
    ::NRadEngine::CPhTarget bp;
    ::NRadEngine::CPhTarget bt;
    unsigned short p;
    unsigned short t;
    unsigned int searchnum;
    CPhCtDebugCollision(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &, unsigned short, unsigned short, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CPhCtDebugCollision) == 56, "sizeof NRadEngine::CPhCtDebugCollision");
static_assert(offsetof(::NRadEngine::CPhCtDebugCollision, bp) == 0, "offsetof NRadEngine::CPhCtDebugCollision::bp");
static_assert(offsetof(::NRadEngine::CPhCtDebugCollision, bt) == 24, "offsetof NRadEngine::CPhCtDebugCollision::bt");
static_assert(offsetof(::NRadEngine::CPhCtDebugCollision, p) == 48, "offsetof NRadEngine::CPhCtDebugCollision::p");
static_assert(offsetof(::NRadEngine::CPhCtDebugCollision, t) == 50, "offsetof NRadEngine::CPhCtDebugCollision::t");
static_assert(offsetof(::NRadEngine::CPhCtDebugCollision, searchnum) == 52, "offsetof NRadEngine::CPhCtDebugCollision::searchnum");
namespace NRadEngine {
class CPhCtEdgeDebugCollision {
public:
    ::NRadEngine::CPhTarget be;
    ::NRadEngine::CPhTarget bf;
    unsigned short e;
    unsigned short f;
    unsigned int searchnum;
    CPhCtEdgeDebugCollision(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &, unsigned short, unsigned short, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CPhCtEdgeDebugCollision) == 56, "sizeof NRadEngine::CPhCtEdgeDebugCollision");
static_assert(offsetof(::NRadEngine::CPhCtEdgeDebugCollision, be) == 0, "offsetof NRadEngine::CPhCtEdgeDebugCollision::be");
static_assert(offsetof(::NRadEngine::CPhCtEdgeDebugCollision, bf) == 24, "offsetof NRadEngine::CPhCtEdgeDebugCollision::bf");
static_assert(offsetof(::NRadEngine::CPhCtEdgeDebugCollision, e) == 48, "offsetof NRadEngine::CPhCtEdgeDebugCollision::e");
static_assert(offsetof(::NRadEngine::CPhCtEdgeDebugCollision, f) == 50, "offsetof NRadEngine::CPhCtEdgeDebugCollision::f");
static_assert(offsetof(::NRadEngine::CPhCtEdgeDebugCollision, searchnum) == 52, "offsetof NRadEngine::CPhCtEdgeDebugCollision::searchnum");
namespace NRadEngine {
class CPhNarrowPhase {
public:
    ::NRadEngine::CPhZone & zone;
    ::NRadEngine::CPhBroadPhase * broad;
    ::NRadEngine::CPhMidPhase * mid;
    unsigned int searchn;
    unsigned int pad0;
    ::NRadEngine::TTaskGroup tgroup;
    ::NRadEngine::CSimpleTable<unsigned int> cphash;
    ::NRadEngine::CSimpleTable<unsigned int> cehash;
    ::NRadEngine::CTable<::NRadEngine::CPhCtCollision> colls;
    ::NRadEngine::CTable<::NRadEngine::CPhCtEdgeCollision> eclls;
    ::NRadEngine::CTable<::NRadEngine::SPhDeltaParms> cpprm;
    ::NRadEngine::CTable<::NRadEngine::SPhEdgeDeltaParms> ceprm;
    ::NRadEngine::CTable<::NRadEngine::SPhCtCachedCollision> pcache;
    ::NRadEngine::CTable<::NRadEngine::SPhCtCachedCollision> ecache;
    static unsigned int HashKey(unsigned int, unsigned int, unsigned int, unsigned int);
    unsigned int InHash(const ::NRadEngine::CPhCtCollision &, unsigned int &) const;
    unsigned int InHash(const ::NRadEngine::CPhCtEdgeCollision &, unsigned int &) const;
    void AddToHash(::NRadEngine::CPhCtCollision &, unsigned int);
    void AddToHash(::NRadEngine::CPhCtEdgeCollision &, unsigned int);
    void UpdateDOPs();
    void AddCandidate(::NRadEngine::CPhCtCollision &);
    void AddCandidate(::NRadEngine::CPhCtEdgeCollision &);
    void GeneratePart0Tri1(unsigned short, unsigned short, const ::NRadEngine::CPhPagedTable<::NRadEngine::CPhSmallFeaturePair> &);
    void GeneratePart1Tri0(unsigned short, unsigned short, const ::NRadEngine::CPhPagedTable<::NRadEngine::CPhSmallFeaturePair> &);
    void GenerateEdgeEdge(unsigned short, unsigned short, const ::NRadEngine::CPhPagedTable<::NRadEngine::CPhSmallFeaturePair> &);
    unsigned int CandidateGeneratesConstraint(const ::NRadEngine::CPhCtCollision &);
    unsigned int CandidateGeneratesConstraint(const ::NRadEngine::CPhCtEdgeCollision &);
    void ProcessTrianglePairs();
    void GenerateCandidates();
    CPhNarrowPhase(::NRadEngine::CPhZone &, ::NRadEngine::CPhBroadPhase *, ::NRadEngine::CPhMidPhase *);
    void FrameReset();
    void Reset();
    void Search();
    void ResetCache();
    void SaveCache();
    void RestoreCache();
    void RestoreCollCache();
    void RestoreEcllCache();
    void Histogram(unsigned __int64 (&)[10], unsigned __int64 (&)[10]);
    unsigned __int64 MemoryUsage() const;
};
}
static_assert(sizeof(::NRadEngine::CPhNarrowPhase) == 440, "sizeof NRadEngine::CPhNarrowPhase");
static_assert(offsetof(::NRadEngine::CPhNarrowPhase, broad) == 8, "offsetof NRadEngine::CPhNarrowPhase::broad");
static_assert(offsetof(::NRadEngine::CPhNarrowPhase, mid) == 16, "offsetof NRadEngine::CPhNarrowPhase::mid");
static_assert(offsetof(::NRadEngine::CPhNarrowPhase, searchn) == 24, "offsetof NRadEngine::CPhNarrowPhase::searchn");
static_assert(offsetof(::NRadEngine::CPhNarrowPhase, pad0) == 28, "offsetof NRadEngine::CPhNarrowPhase::pad0");
static_assert(offsetof(::NRadEngine::CPhNarrowPhase, tgroup) == 32, "offsetof NRadEngine::CPhNarrowPhase::tgroup");
static_assert(offsetof(::NRadEngine::CPhNarrowPhase, cphash) == 40, "offsetof NRadEngine::CPhNarrowPhase::cphash");
static_assert(offsetof(::NRadEngine::CPhNarrowPhase, cehash) == 72, "offsetof NRadEngine::CPhNarrowPhase::cehash");
static_assert(offsetof(::NRadEngine::CPhNarrowPhase, colls) == 104, "offsetof NRadEngine::CPhNarrowPhase::colls");
static_assert(offsetof(::NRadEngine::CPhNarrowPhase, eclls) == 160, "offsetof NRadEngine::CPhNarrowPhase::eclls");
static_assert(offsetof(::NRadEngine::CPhNarrowPhase, cpprm) == 216, "offsetof NRadEngine::CPhNarrowPhase::cpprm");
static_assert(offsetof(::NRadEngine::CPhNarrowPhase, ceprm) == 272, "offsetof NRadEngine::CPhNarrowPhase::ceprm");
static_assert(offsetof(::NRadEngine::CPhNarrowPhase, pcache) == 328, "offsetof NRadEngine::CPhNarrowPhase::pcache");
static_assert(offsetof(::NRadEngine::CPhNarrowPhase, ecache) == 384, "offsetof NRadEngine::CPhNarrowPhase::ecache");
namespace NRadEngine {
inline unsigned int CPhNarrowPhase::HashKey(unsigned int a, unsigned int b, unsigned int c, unsigned int d) {
    return (a ^ (b << 4) ^ (b >> 14) ^ (c << 8) ^ (c >> 10) ^ (d << 12) ^ (c >> 6)) & 0x3ffff;
}
inline void CPhCtCollision::Set(unsigned short bodyp, unsigned short bodyt, unsigned short par, unsigned short tri) {
    bp = bodyp;
    bt = bodyt;
    p = par;
    t = tri;
}
inline CPhCtCollision::CPhCtCollision(unsigned short bodyp, unsigned short bodyt, unsigned short par, unsigned short tri) : next(0xffffffff) {
    Set(bodyp, bodyt, par, tri);
}
inline void CPhCtEdgeCollision::Set(unsigned short bodye, unsigned short bodyf, unsigned short edge0, unsigned short edge1) {
    RAD_ASSERT(bodye > bodyf);
    if (bodye < bodyf) {
        be = bodye;
        bf = bodyf;
        e = edge0;
        f = edge1;
    } else {
        be = bodyf;
        bf = bodye;
        e = edge1;
        f = edge0;
    }
}
inline CPhCtEdgeCollision::CPhCtEdgeCollision(unsigned short bodye, unsigned short bodyf, unsigned short edge0, unsigned short edge1) : next(0xffffffff) {
    Set(bodye, bodyf, edge0, edge1);
}
inline void CPhNarrowPhase::AddToHash(CPhCtCollision &c, unsigned int hashk) {
    c.next = cphash[hashk];
    cphash[hashk] = colls.Used();
    colls.Grow(c);
}
inline void CPhNarrowPhase::AddToHash(CPhCtEdgeCollision &c, unsigned int hashk) {
    c.next = cehash[hashk];
    cehash[hashk] = eclls.Used();
    eclls.Grow(c);
}
inline unsigned int CPhNarrowPhase::InHash(const CPhCtCollision &c, unsigned int &hashk) const {
    hashk = HashKey(c.bp, c.bt, c.p, c.t);
    unsigned int i = cphash[hashk];
    while (i != 0xffffffff) {
        const CPhCtCollision &o = colls[i];
        if (o.bp == c.bp && o.bt == c.bt && o.p == c.p && o.t == c.t)
            return 1;
        i = o.next;
    }
    return 0;
}
inline unsigned int CPhNarrowPhase::InHash(const CPhCtEdgeCollision &c, unsigned int &hashk) const {
    hashk = HashKey(c.be, c.bf, c.e, c.f);
    unsigned int i = cehash[hashk];
    while (i != 0xffffffff) {
        const CPhCtEdgeCollision &o = eclls[i];
        if (o.be == c.be && o.bf == c.bf && o.e == c.e && o.f == c.f)
            return 1;
        i = o.next;
    }
    return 0;
}
}

namespace NRadEngine {
inline void CPhNarrowPhase::Reset() { ++searchn; }
}
