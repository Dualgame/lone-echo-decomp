#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/csparsegrid.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphpagedpool.h"
#include <stddef.h>
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine { namespace NRadGame { class CR14FuryPhBody; }}
namespace NRadEngine { class CPhEventDB; }
namespace NRadEngine { namespace NRadGame { class CR14FuryPhBroadPhase; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhMidPhase; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhNarrowPhase; }}
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { namespace NRadGame { struct SR14FuryPhDeltaParms; }}
namespace NRadEngine { namespace NRadGame { struct SR14FuryPhEdgeDeltaParms; }}
namespace NRadEngine { namespace NRadGame {
class CR14FuryPhZone {
public:
    ::NRadEngine::CPhZone * originalzone;
    ::NRadEngine::CPhPagedPool pages0;
    ::NRadEngine::CAllocator * mspace;
    float boundscs;
    float featcs;
    ::NRadEngine::CMap<::NRadEngine::CPhId,::NRadEngine::NRadGame::CR14FuryPhBody> bodies;
    ::NRadEngine::CPhEventDB * eventdb;
    ::NRadEngine::CSparseGrid grid;
    ::NRadEngine::NRadGame::CR14FuryPhBroadPhase * broad;
    ::NRadEngine::NRadGame::CR14FuryPhMidPhase * mid;
    ::NRadEngine::NRadGame::CR14FuryPhNarrowPhase * narrow;
    ::NRadEngine::CSimpleTable<unsigned int> ccref_;
    ::NRadEngine::CSimpleTable<float> cctoc_;
    ::NRadEngine::CSimpleTable<unsigned int> ccsub_;
    ::NRadEngine::CSimpleTable<unsigned int> ccrbi_;
    unsigned __int64 iter_;
    unsigned __int64 itercount_;
    ::NRadEngine::CPhId originalplayerid;
    ::NRadEngine::CPhId originalfuryid;
    ::NRadEngine::CPhTarget closestfurytgt;
    ::NRadEngine::CTransfQ furyqframe;
    ::NRadEngine::CTransfQ furypframe;
    unsigned int initialized = 0;
    unsigned int ptag_;
    unsigned int rtag_;
    ::NRadEngine::SPad<4> pad_;
    void Initialize(::NRadEngine::CPhId, ::NRadEngine::CPhTarget);
    unsigned int Initialized();
    ::NRadEngine::NRadGame::CR14FuryPhBody & SetupFuryPhBody(::NRadEngine::CPhId);
    ::NRadEngine::NRadGame::CR14FuryPhBody & Body(::NRadEngine::CPhId);
    ::NRadEngine::NRadGame::CR14FuryPhBody & PlayerBody();
    void UpdatePlayer(::NRadEngine::CPhId, ::NRadEngine::CPhTarget);
    void ProjectPlayer(::NRadEngine::CPhId);
    void MaintainSweptHulls();
    void VoxelizeSweptHulls();
    void PrepareCollisionSet();
    void ReleaseCollisionSet();
    unsigned int DiscoverConstraints(unsigned int);
    unsigned int CollisionIterations(unsigned __int64, unsigned int, unsigned int);
    void SecondaryCollisionResolution(unsigned int &, unsigned int, unsigned int);
    void EvaluateCollisionSet(unsigned int, unsigned int);
    void GenerateIndependentSet();
    void ResolveIndependentSet();
    void AddToIndependentSubset(unsigned int, unsigned int, float);
    void RemoveFromIndependentSubset(unsigned int);
    unsigned int PTag() const;
    void NextPTag();
    void SetPTagReset();
    void NextRTag();
    unsigned int MustEval(const ::NRadEngine::NRadGame::SR14FuryPhDeltaParms &) const;
    unsigned int MustEval(const ::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms &) const;
    unsigned int CanBeDependent(const ::NRadEngine::NRadGame::CR14FuryPhBody &) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryPhZone) == 704, "sizeof NRadEngine::NRadGame::CR14FuryPhZone");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, originalzone) == 0, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::originalzone");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, pages0) == 8, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::pages0");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, mspace) == 64, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::mspace");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, boundscs) == 72, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::boundscs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, featcs) == 76, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::featcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, bodies) == 80, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::bodies");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, eventdb) == 144, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::eventdb");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, grid) == 152, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::grid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, broad) == 424, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::broad");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, mid) == 432, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::mid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, narrow) == 440, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::narrow");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, ccref_) == 448, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::ccref_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, cctoc_) == 480, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::cctoc_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, ccsub_) == 512, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::ccsub_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, ccrbi_) == 544, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::ccrbi_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, iter_) == 576, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::iter_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, itercount_) == 584, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::itercount_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, originalplayerid) == 592, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::originalplayerid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, originalfuryid) == 596, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::originalfuryid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, closestfurytgt) == 600, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::closestfurytgt");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, furyqframe) == 624, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::furyqframe");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, furypframe) == 656, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::furypframe");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, initialized) == 688, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::initialized");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, ptag_) == 692, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::ptag_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, rtag_) == 696, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::rtag_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhZone, pad_) == 700, "offsetof NRadEngine::NRadGame::CR14FuryPhZone::pad_");
#include "game/r14/r14game/cr14furyphbody.h"
#include "engine/libs/physics/cphparticle.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14FuryPhZone::MustEval(const SR14FuryPhDeltaParms &p) const {
    RAD_ASSERT(ptag_ > 0);
    const unsigned __int64 last = ptag_ - 1;
    return (ptag_ & 0x80000000) || (p.ptx && p.ptx->ptag >= last) || (p.t0x && p.t0x->ptag >= last) || (p.t1x && p.t1x->ptag >= last) ||
           (p.t2x && p.t2x->ptag >= last);
}
inline unsigned int CR14FuryPhZone::MustEval(const SR14FuryPhEdgeDeltaParms &e) const {
    RAD_ASSERT(ptag_ > 0);
    const unsigned __int64 last = ptag_ - 1;
    return (ptag_ & 0x80000000) || (e.ep0x && e.ep0x->ptag >= last) || (e.ep1x && e.ep1x->ptag >= last) || (e.fp0x && e.fp0x->ptag >= last) ||
           (e.fp1x && e.fp1x->ptag >= last);
}
}}

inline unsigned int NRadEngine::NRadGame::CR14FuryPhZone::PTag() const { return ptag_ & 0x7fffffff; }
inline unsigned int NRadEngine::NRadGame::CR14FuryPhZone::Initialized() { return initialized; }

inline unsigned int NRadEngine::NRadGame::CR14FuryPhZone::CanBeDependent(const ::NRadEngine::NRadGame::CR14FuryPhBody &) const { return 1; }
