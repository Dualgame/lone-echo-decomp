#include "engine/libs/containers/csimpletable.h"
#include <stddef.h>
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "physics/cphbroadphase.h"
#include "multicore/ctaskscheduler.h"
#include <new>
#include "physics/cphzone.h"
#include "physics/cphbody.h"
#include "threading/cthreaddata.h"
namespace NRadEngine { class CPhBroadPhase; }
namespace NRadEngine { class CPhIntermediateCore; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CSparseGrid; }
namespace NRadEngine { class CVxAddress; }
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine {
struct SPhVxBroadByBody {
public:
    ::NRadEngine::CPhBroadPhase * broad;
    ::NRadEngine::CPhIntermediateCore * cored;
    ::NRadEngine::CPhBody * body;
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
};
}
static_assert(sizeof(::NRadEngine::SPhVxBroadByBody) == 24, "sizeof NRadEngine::SPhVxBroadByBody");
static_assert(offsetof(::NRadEngine::SPhVxBroadByBody, broad) == 0, "offsetof NRadEngine::SPhVxBroadByBody::broad");
static_assert(offsetof(::NRadEngine::SPhVxBroadByBody, cored) == 8, "offsetof NRadEngine::SPhVxBroadByBody::cored");
static_assert(offsetof(::NRadEngine::SPhVxBroadByBody, body) == 16, "offsetof NRadEngine::SPhVxBroadByBody::body");
namespace NRadEngine {
struct SPhVxBroadByBodyExhaustive {
public:
    ::NRadEngine::CPhBroadPhase * broad;
    ::NRadEngine::CPhIntermediateCore * cored;
    ::NRadEngine::CPhBody * body;
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
};
}
static_assert(sizeof(::NRadEngine::SPhVxBroadByBodyExhaustive) == 24, "sizeof NRadEngine::SPhVxBroadByBodyExhaustive");
static_assert(offsetof(::NRadEngine::SPhVxBroadByBodyExhaustive, broad) == 0, "offsetof NRadEngine::SPhVxBroadByBodyExhaustive::broad");
static_assert(offsetof(::NRadEngine::SPhVxBroadByBodyExhaustive, cored) == 8, "offsetof NRadEngine::SPhVxBroadByBodyExhaustive::cored");
static_assert(offsetof(::NRadEngine::SPhVxBroadByBodyExhaustive, body) == 16, "offsetof NRadEngine::SPhVxBroadByBodyExhaustive::body");
namespace NRadEngine {
struct SPhBroadPhaseTask {
public:
    ::NRadEngine::CPhBroadPhase * broad;
    ::NRadEngine::CPhZone * zone;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * ids;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhBroadPhaseTask) == 24, "sizeof NRadEngine::SPhBroadPhaseTask");
static_assert(offsetof(::NRadEngine::SPhBroadPhaseTask, broad) == 0, "offsetof NRadEngine::SPhBroadPhaseTask::broad");
static_assert(offsetof(::NRadEngine::SPhBroadPhaseTask, zone) == 8, "offsetof NRadEngine::SPhBroadPhaseTask::zone");
static_assert(offsetof(::NRadEngine::SPhBroadPhaseTask, ids) == 16, "offsetof NRadEngine::SPhBroadPhaseTask::ids");
namespace NRadEngine {
struct SPhExhaustiveBroadPhaseTask {
public:
    ::NRadEngine::CPhBroadPhase * broad;
    ::NRadEngine::CPhZone * zone;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhExhaustiveBroadPhaseTask) == 16, "sizeof NRadEngine::SPhExhaustiveBroadPhaseTask");
static_assert(offsetof(::NRadEngine::SPhExhaustiveBroadPhaseTask, broad) == 0, "offsetof NRadEngine::SPhExhaustiveBroadPhaseTask::broad");
static_assert(offsetof(::NRadEngine::SPhExhaustiveBroadPhaseTask, zone) == 8, "offsetof NRadEngine::SPhExhaustiveBroadPhaseTask::zone");

namespace NRadEngine {
unsigned __int64 CPhBroadPhase::HashKey(unsigned short b0, unsigned short b1, unsigned short ssb) {
    RAD_ASSERT(b0 < b1);
    b1 ^= ssb;
    return (unsigned __int64)(unsigned char)(b1 >> 4) ^ (unsigned __int64)(unsigned char)(b1 << 4) ^ (unsigned __int64)(unsigned char)b0;
}
unsigned int CPhBroadPhase::InHash(const CPhCandidatePair &pair, unsigned __int64 &hashk, CPhIntermediateCore &cored) const {
    hashk = HashKey(pair.b0, pair.b1, pair.ssb);
    unsigned short idx = cored.phash[hashk];
    while (idx != 0xffff) {
        const CPhCandidatePair &p = cored.pairs[idx];
        if (p.b0 == pair.b0 && p.b1 == pair.b1 && p.ssb == pair.ssb)
            return 1;
        idx = p.next;
    }
    return 0;
}
void CPhBroadPhase::AddToHash(const CPhCandidatePair &pair, unsigned __int64 hashk, CPhIntermediateCore &cored) {
    CPhCandidatePair p;
    p.b0 = pair.b0;
    p.b1 = pair.b1;
    p.ssb = pair.ssb;
    p.next = cored.phash[hashk];
    cored.phash[hashk] = (unsigned short)cored.pairs.Used();
    cored.pairs.Grow(p);
}

void CPhBroadPhase::ProcessPair(const CPhCandidatePair &pair, CPhIntermediateCore &cored) {
    unsigned __int64 hashk;
    if (InHash(pair, hashk, cored))
        return;
    AddToHash(pair, hashk, cored);
    CPhBody &b0 = zone.Body(pair.b0);
    CPhBody &b1 = zone.Body(pair.b1);
    if (b0.Active() && b1.Active()) {
        RAD_ASSERT(b0.DynamicMode() || b1.DynamicMode());
        if (zone.EvaluateBodiesCanCollide(b0, b1, pair.ssb)) {
            float t0, t1;
            const CKDop<3> dop = swept && !b0.StaticMode() && !b1.StaticMode() && !b0.Warped() && !b1.Warped()
                                     ? CKDop<3>::SweptIntersection(b0.qdop, b1.qdop, b0.pdop, b1.pdop, t0, t1)
                                     : CKDop<3>::Intersection(b0.Hull(pair.ssb), b1.Hull(pair.ssb));
            if (dop.Valid())
                cored.output.Grow(CPhIntersectingPair(pair.b0, pair.b1, pair.ssb, dop));
        }
    }
}
}

namespace NRadEngine {
void CPhBroadPhase::ScanRestricted(const CSparseGrid &grid, CVxAddress addr, unsigned short bodyid, CPhIntermediateCore &cored) {
    const unsigned int cell = grid.FindCell(addr);
    if (cell != 0xffffffff) {
        const unsigned __int64 actvi_ = zone.Body(bodyid).actvi_;
        unsigned int token = grid.Cells()[cell].token;
        RAD_ASSERT(token != 0xffffffff);
        while (token != 0xffffffff) {
            const CVxToken &tk = grid.Tokens()[token];
            if (actvi_ < zone.Body(tk.owner).actvi_)
                ProcessPair(CPhCandidatePair(bodyid, tk.owner, tk.feature), cored);
            token = tk.nextincell;
        }
    }
}
}

namespace NRadEngine {
void CPhBroadPhase::Scan(const CSparseGrid &grid, CVxAddress addr, unsigned short bodyid, CPhIntermediateCore &cored) {
    const unsigned int cell = grid.FindCell(addr);
    if (cell != 0xffffffff) {
        unsigned int token = grid.Cells()[cell].token;
        RAD_ASSERT(token != 0xffffffff);
        while (token != 0xffffffff) {
            const CVxToken &tk = grid.Tokens()[token];
            RAD_ASSERT(tk.owner != bodyid);
            ProcessPair(CPhCandidatePair(bodyid, tk.owner, tk.feature), cored);
            token = tk.nextincell;
        }
    }
}
}

namespace NRadEngine {
void CPhBroadPhase::ScanExhaustive(const CSparseGrid &grid, CVxAddress addr, unsigned short bodyid, CPhIntermediateCore &cored) {
    const unsigned int cell = grid.FindCell(addr);
    if (cell != 0xffffffff) {
        unsigned int token = grid.Cells()[cell].token;
        RAD_ASSERT(token != 0xffffffff);
        while (token != 0xffffffff) {
            const CVxToken &tk = grid.Tokens()[token];
            if (tk.owner != bodyid)
                ProcessPair(CPhCandidatePair(bodyid, tk.owner, tk.feature), cored);
            token = tk.nextincell;
        }
    }
}
}

namespace NRadEngine {
void CPhBroadPhase::SearchDynamicsCell(CVxAddress addr, CPhBody &body, CPhIntermediateCore &cored) {
    if (!earlyfail) {
        if (dynamics) {
            if (body.QueryBodyOfInterest())
                ScanExhaustive(zone.grids.BoundsDynamic(), addr, body.Id(), cored);
            else
                ScanRestricted(zone.grids.BoundsDynamic(), addr, body.Id(), cored);
        }
        if (findasleep)
            Scan(zone.grids.BoundsSleeping(), addr, body.Id(), cored);
        if (hitdetect && body.QueryBodyOfInterest())
            ScanExhaustive(zone.grids.BoundsEffect(), addr, body.Id(), cored);
    }
    if (statics)
        Scan(zone.grids.BoundsStatic(), addr, body.Id(), cored);
}
}

namespace NRadEngine {
void CPhBroadPhase::SearchDynamicsCellExhaustive(CVxAddress addr, CPhBody &body, CPhIntermediateCore &cored) {
    if (!earlyfail) {
        if (dynamics) {
            if (body.QueryBodyOfInterest())
                ScanExhaustive(zone.grids.BoundsDynamic(), addr, body.Id(), cored);
            else
                ScanExhaustive(zone.grids.BoundsDynamic(), addr, body.Id(), cored);
        }
        if (findasleep)
            ScanExhaustive(zone.grids.BoundsSleeping(), addr, body.Id(), cored);
        if (hitdetect && body.QueryBodyOfInterest())
            ScanExhaustive(zone.grids.BoundsEffect(), addr, body.Id(), cored);
    }
    if (statics)
        ScanExhaustive(zone.grids.BoundsStatic(), addr, body.Id(), cored);
}
}

namespace NRadEngine {
unsigned int SPhVxBroadByBody::Voxel(CSparseGrid &, CVxAddress addr)
{
    broad->SearchDynamicsCell(addr, *body, *cored);
    return 1;
}
}

namespace NRadEngine {
void CPhBroadPhase::SearchByBody(CPhBody &body) {
    RAD_ASSERT(body.EffectBody() == false);
    RAD_ASSERT(body.DynamicMode());
    RAD_ASSERT(body.Asleep() == false);
    RAD_ASSERT(body.ValidateGridRecord());
    SPhVxBroadByBody search = {this, &coreout[CThreadData<CTaskKernel, 0>()->CoreID()], &body};
    zone.grids.BoundsDynamic().VoxelsX(body.dop, search);
}
}

namespace NRadEngine {
unsigned int SPhVxBroadByBodyExhaustive::Voxel(CSparseGrid &, CVxAddress addr)
{
    broad->SearchDynamicsCellExhaustive(addr, *body, *cored);
    return 1;
}
}

namespace NRadEngine {
void CPhBroadPhase::SearchByBodyExhaustive(CPhBody &body) {
    RAD_ASSERT(body.EffectBody() == false);
    RAD_ASSERT(body.DynamicMode());
    RAD_ASSERT(body.ValidateGridRecord());
    SPhVxBroadByBodyExhaustive search = {this, &coreout[CThreadData<CTaskKernel, 0>()->CoreID()], &body};
    zone.grids.BoundsDynamic().VoxelsX(body.dop, search);
}
}

namespace NRadEngine {
inline void SPhBroadPhaseTask::Main(unsigned int i) {
    CPhBody &body = zone->bodies[(*ids)[i]];
    if (body.Collides() && (!broad->preliminary || body.MotionHysteresis() == 0))
        broad->SearchByBody(body);
}
}

namespace NRadEngine {
void CPhBroadPhase::SearchByActv() {
    SPhBroadPhaseTask task = {this, &zone, &zone.actv};
    PhMap(task, zone.actv.Used(), 1, "ph|broad|searchbyactv");
}
}

namespace NRadEngine {
void SPhExhaustiveBroadPhaseTask::Main(unsigned int i) {
    CPhBody &body = zone->bodies[i];
    if (body.Active() && body.DynamicMode() && !body.EarlyFailure() && !body.EffectBody())
        broad->SearchByBodyExhaustive(body);
}
}

namespace NRadEngine {
void CPhBroadPhase::SearchExhaustive() {
    SPhExhaustiveBroadPhaseTask task = {this, &zone};
    PhMap(task, zone.bodies.Used(), 1, "ph|broad|searchexhaustive");
}
}

namespace NRadEngine {
unsigned int CPhBroadPhase::WakeupOutputBodies(unsigned __int64 &aw) {
    aw = zone.actv.Used();
    for (unsigned __int64 i = 0; i < coreout.Used(); ++i) {
        CPhIntermediateCore &cored = coreout[i];
        for (unsigned __int64 j = 0; j < cored.output.Used(); ++j) {
            CPhIntersectingPair &pair = cored.output[j];
            zone.bodies[pair.b0].WakeUp_(0);
            zone.bodies[pair.b1].WakeUp_(0);
        }
    }
    return zone.actv.Used() > aw;
}
}

namespace NRadEngine {
void CPhBroadPhase::GenerateOutput() {
    for (unsigned __int64 i = 0; i < coreout.Used(); ++i) {
        CPhIntermediateCore &cored = coreout[i];
        for (unsigned __int64 j = 0; j < cored.output.Used(); ++j)
            output.Grow(cored.output[j]);
    }
    pairout.RemoveAll();
    pairout.Grow(static_cast<const CPhPairOutput *>(0), output.Used());
    for (unsigned __int64 i = 0; i < pairout.Used(); ++i) {
        CPhPairOutput *pout = pairout.GetEntry(i);
        CMemory::Construct<CPhPairOutput>(pout, zone.pages0);
    }
}
}

namespace NRadEngine {
CPhBroadPhase::CPhBroadPhase(CPhZone &zone)
    : zone(zone),
      bphgroup(0),
      ftag(1),
      swept(0),
      dynamics(0),
      statics(0),
      earlyfail(0),
      hitdetect(0),
      findasleep(0),
      wakeup(0),
      preliminary(0),
      coreout(CMemParmsT<unsigned __int64>(0, 8, CMemoryContext::CurrentPtr())),
      output(CMemParmsT<unsigned __int64>(0, 0x1000, CMemoryContext::CurrentPtr())),
      pairout(CMemParmsT<unsigned __int64>(0, 0x1000, CMemoryContext::CurrentPtr())) {
    CGlobal<CTaskScheduler> taskscheduler(0);
    unsigned int numkernels = taskscheduler->kernels.Used();
    coreout.Grow(0, numkernels);
    for (unsigned __int64 i = 0; i < coreout.Used(); ++i) {
        CPhIntermediateCore *icore = coreout.GetEntry(i);
        CMemory::Construct<CPhIntermediateCore>(icore);
    }
}
}

namespace NRadEngine {
CPhBroadPhase::~CPhBroadPhase()
{
    for (unsigned __int64 i = 0; i < coreout.Used(); i++)
    {
        coreout[i].Reset();
    }
    coreout.RemoveAll();
}
}

namespace NRadEngine {
void CPhBroadPhase::FrameReset() {}
}

namespace NRadEngine {
void CPhBroadPhase::Reset() {
    zone.pages0.Reset(0x800);
    for (unsigned __int64 i = 0; i < coreout.Used(); ++i) {
        CPhIntermediateCore &cored = coreout[i];
        cored.pairs.RemoveAll();
        CMemory::Fill(cored.phash.Get(), 0xff, 0x200);
        cored.output.RemoveAll();
    }
    output.RemoveAll();
    pairout.RemoveAll();
}
}

namespace NRadEngine {
void CPhBroadPhase::NextFeatureTag() {
    ftag = (ftag & 0x7fffffff) + 1;
    if (ftag >= 0x7fffffff)
        ftag = 1;
    if (swept)
        ftag |= 0x80000000;
}
}

namespace NRadEngine {
void CPhBroadPhase::Search() { SearchOutsideOfTimeStep(0); }
}

namespace NRadEngine {

void CPhBroadPhase::SearchOutsideOfTimeStep(unsigned int exhaustive) {
    RAD_ASSERT(dynamics || statics || hitdetect);
    RAD_ASSERT(!earlyfail || statics);
    RAD_ASSERT(!wakeup || findasleep);
    RAD_ASSERT(!preliminary || !exhaustive);
    Reset();
    NextFeatureTag();
    if (exhaustive)
        SearchExhaustive();
    else
        SearchByActv();
    if (wakeup) {
        unsigned __int64 fromactv;
        while (WakeupOutputBodies(fromactv)) {
            for (unsigned __int64 i = fromactv; i < zone.actv.Used(); ++i)
                SearchByBody(zone.bodies[zone.actv[i]]);
        }
    }
    GenerateOutput();
}
}
