#include "game/r14/r14game/cr14furyphbroadphase.h"
#include "essentials/csymbol64.h"
#include "numerics/c3vector.h"
#include "script/cscriptinstance.h"
#include "gs/cgtexturecache.h"
#include "containers/cmemblock.h"
#include "containers/ctable.h"
#include "physics/cphbroadphase.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14FuryPhBroadPhase; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhIntermediateCore; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhBody; }}
namespace NRadEngine { class CSparseGrid; }
namespace NRadEngine { class CVxAddress; }
namespace NRadEngine { namespace NRadGame {
struct SR14FuryPhVxBroadByBody {
public:
    ::NRadEngine::NRadGame::CR14FuryPhBroadPhase * broad;
    ::NRadEngine::NRadGame::CR14FuryPhIntermediateCore * cored;
    ::NRadEngine::NRadGame::CR14FuryPhBody * body;
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FuryPhVxBroadByBody) == 24, "sizeof NRadEngine::NRadGame::SR14FuryPhVxBroadByBody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhVxBroadByBody, broad) == 0, "offsetof NRadEngine::NRadGame::SR14FuryPhVxBroadByBody::broad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhVxBroadByBody, cored) == 8, "offsetof NRadEngine::NRadGame::SR14FuryPhVxBroadByBody::cored");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhVxBroadByBody, body) == 16, "offsetof NRadEngine::NRadGame::SR14FuryPhVxBroadByBody::body");
using namespace NRadEngine;

#include "engine/libs/containers/csparsegrid.h"
#include "engine/libs/numerics/ckdop.h"
#include "game/r14/r14game/cr14furyphbody.h"
#include "game/r14/r14game/cr14furyphbroadphase.h"
#include "game/r14/r14game/cr14furyphzone.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/multicore/ctaskscheduler.h"

namespace NRadEngine { namespace NRadGame {
void CR14FuryPhBroadPhase::ProcessPair(const CR14FuryPhCandidatePair &pair, CR14FuryPhIntermediateCore &core) {
    unsigned __int64 key;
    if (InHash(pair, key, core))
        return;
    AddToHash(pair, key, core);
    CR14FuryPhBody &b0 = zone.Body(CPhId(pair.b0));
    CR14FuryPhBody &b1 = zone.Body(CPhId(pair.b1));
    if (b0.Active() && b1.Active()) {
        CKDop<3> idop = CKDop<3>::Intersection(b0.Hull(), b1.Hull());
        if (idop.Valid())
            core.output.Grow(CR14FuryPhIntersectingPair(pair.b0, pair.b1, pair.ssb, idop));
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhBroadPhase::Scan(const CSparseGrid &grid, CVxAddress addr, unsigned short bodyid, CR14FuryPhIntermediateCore &cored) {
    const unsigned int cellid = grid.FindCell(addr);
    if (cellid != ((unsigned int)-1)) {
        const CVxCell &cell = grid.Cells()[cellid];
        unsigned int token = cell.token;
        RAD_ASSERT(token != (((unsigned int)-1)));
        while (token != ((unsigned int)-1)) {
            const CVxToken &tk = grid.Tokens()[token];
            if (tk.owner != bodyid)
                ProcessPair(CR14FuryPhCandidatePair(bodyid, tk.owner, tk.feature), cored);
            token = tk.nextincell;
        }
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhBroadPhase::SearchDynamicsCell(CVxAddress addr, CR14FuryPhBody &body, CR14FuryPhIntermediateCore &cored)
{
    Scan(zone.grid, addr, (unsigned short)body.Id(), cored);
}
unsigned int SR14FuryPhVxBroadByBody::Voxel(CSparseGrid &, CVxAddress addr)
{
    broad->SearchDynamicsCell(addr, *body, *cored);
    return 1;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14FuryPhBroadPhase::SearchByBody(CR14FuryPhBody &body) {
    SR14FuryPhVxBroadByBody search = { this, &coreout[CThreadData<CTaskKernel, 0>()->CoreID()], &body };
    zone.grid.VoxelsX(body.dop, search);
}
void CR14FuryPhBroadPhase::SearchByActv() {
    CR14FuryPhBody &body = zone.PlayerBody();
    SearchByBody(body);
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhBroadPhase::GenerateOutput() {
    for (unsigned __int64 i = 0; i < coreout.Used(); ++i) {
        CR14FuryPhIntermediateCore &cored = coreout[i];
        for (unsigned __int64 j = 0; j < cored.output.Used(); ++j)
            output.Grow(cored.output[j]);
    }
    pairout.RemoveAll();
    pairout.Grow(static_cast<const CR14FuryPhPairOutput *>(0), output.Used());
    for (unsigned __int64 i = 0; i < pairout.Used(); ++i) {
        CR14FuryPhPairOutput *pout = pairout.GetEntry(i);
        CMemory::Construct<CR14FuryPhPairOutput>(pout, zone.pages0);
    }
}
}}
namespace NRadEngine { namespace NRadGame {
CR14FuryPhBroadPhase::CR14FuryPhBroadPhase(CR14FuryPhZone &zone)
    : zone(zone),
      bphgroup(0),
      ftag(1),
      swept(0),
      preliminary(0),
      coreout(CMemParmsT<unsigned __int64>(0, 8, CMemoryContext::CurrentPtr())),
      output(CMemParmsT<unsigned __int64>(0, 0x1000, CMemoryContext::CurrentPtr())),
      pairout(CMemParmsT<unsigned __int64>(0, 0x1000, CMemoryContext::CurrentPtr())) {
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhBroadPhase::Initialize() {
    coreout.Setup(CMemParmsT<unsigned __int64>(8, 0, CMemoryContext::CurrentPtr()));
    CGlobal<CTaskScheduler> taskscheduler(0);
    unsigned int numkernels = taskscheduler->kernels.Used();
    coreout.Grow(0, numkernels);
    for (unsigned __int64 i = 0; i < coreout.Used(); ++i) {
        CR14FuryPhIntermediateCore *icore = coreout.GetEntry(i);
        CMemory::Construct<CR14FuryPhIntermediateCore>(icore);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
CR14FuryPhBroadPhase::~CR14FuryPhBroadPhase() {
    for (unsigned __int64 i = 0; i < coreout.Used(); ++i)
        coreout[i].Reset();
    coreout.RemoveAll();
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhBroadPhase::Reset() {
    zone.pages0.Reset(0x800);
    for (unsigned __int64 i = 0; i < coreout.Used(); ++i) {
        CR14FuryPhIntermediateCore &cored = coreout[i];
        cored.pairs.RemoveAll();
        CMemory::Fill(cored.phash.Get(), 0xff, 0x200);
        cored.output.RemoveAll();
    }
    output.RemoveAll();
    pairout.RemoveAll();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14FuryPhBroadPhase::Search() { SearchOutsideOfTimeStep(); }
}}
