#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/ckdop.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class CPhId; }
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { class CBitMap; }
namespace NRadEngine { struct SPhTriQueryBodyCand; }
namespace NRadEngine { class CVxAddress; }
namespace NRadEngine { class CSparseGrid; }
namespace NRadEngine {
struct SPhTriQueryBodyCand {
public:
    ::NRadEngine::CPhId id;
    unsigned int ssb;
    unsigned int tbitidx;
    unsigned int tricount;
    SPhTriQueryBodyCand(::NRadEngine::CPhId, unsigned int, unsigned int, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhTriQueryBodyCand) == 16, "sizeof NRadEngine::SPhTriQueryBodyCand");
static_assert(offsetof(::NRadEngine::SPhTriQueryBodyCand, id) == 0, "offsetof NRadEngine::SPhTriQueryBodyCand::id");
static_assert(offsetof(::NRadEngine::SPhTriQueryBodyCand, ssb) == 4, "offsetof NRadEngine::SPhTriQueryBodyCand::ssb");
static_assert(offsetof(::NRadEngine::SPhTriQueryBodyCand, tbitidx) == 8, "offsetof NRadEngine::SPhTriQueryBodyCand::tbitidx");
static_assert(offsetof(::NRadEngine::SPhTriQueryBodyCand, tricount) == 12, "offsetof NRadEngine::SPhTriQueryBodyCand::tricount");
namespace NRadEngine {
struct SPhBodyCand {
public:
    ::NRadEngine::CPhTarget targ;
    unsigned short ssb;
    ::NRadEngine::SPad<6> pad0;
};
}
static_assert(sizeof(::NRadEngine::SPhBodyCand) == 32, "sizeof NRadEngine::SPhBodyCand");
static_assert(offsetof(::NRadEngine::SPhBodyCand, targ) == 0, "offsetof NRadEngine::SPhBodyCand::targ");
static_assert(offsetof(::NRadEngine::SPhBodyCand, ssb) == 24, "offsetof NRadEngine::SPhBodyCand::ssb");
static_assert(offsetof(::NRadEngine::SPhBodyCand, pad0) == 26, "offsetof NRadEngine::SPhBodyCand::pad0");
namespace NRadEngine {
struct SPhTriQueryBroad {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CBitMap * bitmap;
    ::NRadEngine::CKDop<3> dop;
    unsigned int grids;
    unsigned int tricount;
    ::NRadEngine::CFlagsT<unsigned int,1> type;
    ::NRadEngine::CFlagsT<unsigned int,1> mask;
    ::NRadEngine::CSimpleTable<::NRadEngine::SPhTriQueryBodyCand> * cands;
    void ProcessBody(::NRadEngine::CVxAddress, unsigned short, unsigned short);
    void ProcessVoxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
};
}
static_assert(sizeof(::NRadEngine::SPhTriQueryBroad) == 112, "sizeof NRadEngine::SPhTriQueryBroad");
static_assert(offsetof(::NRadEngine::SPhTriQueryBroad, zone) == 0, "offsetof NRadEngine::SPhTriQueryBroad::zone");
static_assert(offsetof(::NRadEngine::SPhTriQueryBroad, bitmap) == 8, "offsetof NRadEngine::SPhTriQueryBroad::bitmap");
static_assert(offsetof(::NRadEngine::SPhTriQueryBroad, dop) == 16, "offsetof NRadEngine::SPhTriQueryBroad::dop");
static_assert(offsetof(::NRadEngine::SPhTriQueryBroad, grids) == 88, "offsetof NRadEngine::SPhTriQueryBroad::grids");
static_assert(offsetof(::NRadEngine::SPhTriQueryBroad, tricount) == 92, "offsetof NRadEngine::SPhTriQueryBroad::tricount");
static_assert(offsetof(::NRadEngine::SPhTriQueryBroad, type) == 96, "offsetof NRadEngine::SPhTriQueryBroad::type");
static_assert(offsetof(::NRadEngine::SPhTriQueryBroad, mask) == 100, "offsetof NRadEngine::SPhTriQueryBroad::mask");
static_assert(offsetof(::NRadEngine::SPhTriQueryBroad, cands) == 104, "offsetof NRadEngine::SPhTriQueryBroad::cands");

#include "engine/libs/containers/cbitmap.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/csparsegrid.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/cphzonegrids.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/cstackallocator.h"
namespace NRadEngine {
inline unsigned int SPhTriQueryBroad::Voxel(CSparseGrid &, CVxAddress addr) {
    if (grids & 1)
        ProcessVoxel(zone->Grids().BoundsStatic(), addr);
    if (grids & 2)
        ProcessVoxel(zone->Grids().BoundsDynamic(), addr);
    if (grids & 4)
        ProcessVoxel(zone->Grids().BoundsSleeping(), addr);
    if (grids & 8)
        ProcessVoxel(zone->Grids().BoundsEffect(), addr);
    return 1;
}

template <class T> struct SPhTriQueryNarrow {
    CPhZone *zone;
    CSimpleTable<SPhTriQueryBodyCand> *cands;
    CBitMap *bitmap;
    T *data;
    CKDop<3> dop;
    SPhTriQueryNarrow(CPhZone *, CSimpleTable<SPhTriQueryBodyCand> *, CBitMap *, T *, const CKDop<3> &);
    void Cell(const CPhBody &, const SPhTriQueryBodyCand &, CSparseGrid &, unsigned int);
    unsigned int Voxel(CSparseGrid &, CVxAddress);
};

template <class T> struct SPhBodyQuery {
    CSimpleTable<SPhBodyCand> *cands;
    CPhZone *zone;
    CBitMap *bitmap;
    CKDop<3> dop;
    unsigned int grids;
    CFlagsT<unsigned int, 1> type;
    CFlagsT<unsigned int, 1> mask;
    SPad<4> pad0;
    void ProcessBody(CVxAddress, unsigned short, unsigned short);
    void ProcessVoxel(CSparseGrid &, CVxAddress);
    unsigned int Voxel(CSparseGrid &, CVxAddress addr) {
        if (grids & 1)
            ProcessVoxel(zone->Grids().BoundsStatic(), addr);
        if (grids & 2)
            ProcessVoxel(zone->Grids().BoundsDynamic(), addr);
        if (grids & 4)
            ProcessVoxel(zone->Grids().BoundsSleeping(), addr);
        if (grids & 8)
            ProcessVoxel(zone->Grids().BoundsEffect(), addr);
        return 1;
    }
};

template <class T> void CPhZone::BodyQuery(const CKDop<3> &dop, T &data, EQueryGrids grids, CFlagsT<unsigned int, 1> type, CFlagsT<unsigned int, 1> mask) {
    CSparseGrid &grid = Grids().BoundsStatic();
    const unsigned __int64 maxbodies = MultibodyCount();
    CThreadData<CStackAllocator, 0> alloc;
    CSimpleTable<SPhBodyCand> cands;
    cands.AllocTemp(*alloc, maxbodies);
    CBitMap bitmap(alloc, maxbodies);
    SPhBodyQuery<T> search = { &cands, this, &bitmap, dop, (unsigned int)grids, type, mask, 0 };
    grid.VoxelsX(dop, search);
    for (unsigned __int64 i = 0; i < cands.Used(); ++i) {
        CPhBody *b = cands[i].targ.ResolveBody();
        if (b)
            data.ProcessBody(*b, cands[i].ssb);
    }
    cands.FreeTemp(*alloc);
}
}

#include "engine/libs/containers/csparsegrid_internal2.h"
#include "engine/libs/numerics/cgeomath_impl.h"
#include "engine/libs/physics/cphgeo.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
inline SPhTriQueryBodyCand::SPhTriQueryBodyCand(CPhId bodyid, unsigned int sub, unsigned int bitidx, unsigned int tris) : id(bodyid), ssb(sub), tbitidx(bitidx), tricount(tris) {}

inline void SPhTriQueryBroad::ProcessBody(CVxAddress, unsigned short id, unsigned short ssb) {
    CPhBody &body = zone->Body(id);
    unsigned __int64 bitidx = id;
    if (ssb && ssb != 0xffff)
        bitidx = body.smbbase_ + zone->Bodies().Used() + ssb - 1;
    if (bitmap->True(bitidx))
        return;
    bitmap->Set(bitidx);
    if (body.Active() && body.Hull(ssb).Intersects(dop) && CGeoMath::Interferes(type, body.BodyType(), mask, body.ColExclude()) && body.Geo().HasFull()) {
        const unsigned int tc = (unsigned int)body.Geo().Full().triangles.Used();
        cands->Grow(SPhTriQueryBodyCand(CPhId(id), ssb, tricount, tc));
        tricount += tc;
    }
}
inline void SPhTriQueryBroad::ProcessVoxel(CSparseGrid &grid, CVxAddress addr) {
    const unsigned int cell = grid.FindCell(addr);
    if (cell != 0xffffffff) {
        const CVxCell &c = grid.Cells()[cell];
        unsigned int token = c.token;
        RAD_ASSERT(token != 0xffffffff);
        while (token != 0xffffffff) {
            const CVxToken &tk = grid.Tokens()[token];
            ProcessBody(c.addr, tk.owner, tk.feature);
            token = tk.nextincell;
        }
    }
}

template <class T> void SPhTriQueryNarrow<T>::Cell(const CPhBody &body, const SPhTriQueryBodyCand &cand, CSparseGrid &bgrid, unsigned int cell) {
    unsigned int token = bgrid.Cells()[cell].token;
    RAD_ASSERT(token != 0xffffffff);
    while (token != 0xffffffff) {
        const CVxToken &tk = bgrid.Tokens()[token];
        const unsigned __int64 bitidx = cand.tbitidx + tk.feature;
        if (bitmap->False(bitidx)) {
            bitmap->Set(bitidx);
            data->Triangle(body, tk.feature);
        }
        token = tk.nextincell;
    }
}
template <class T> unsigned int SPhTriQueryNarrow<T>::Voxel(CSparseGrid &, CVxAddress addr) {
    for (unsigned __int64 i = 0; i < cands->Used(); ++i) {
        const SPhTriQueryBodyCand &cand = (*cands)[i];
        const CPhBody &body = zone->Bodies()[cand.id];
        RAD_ASSERT(body.Active() && body.EffectBody() == false);
        if (cand.ssb == 0xffff) {
            for (unsigned __int64 k = 0; k < body.Grids().Used(); ++k) {
                CSparseGrid &bgrid = *body.Grids()[k];
                const unsigned int cell = bgrid.FindCell(addr);
                if (cell != 0xffffffff)
                    Cell(body, cand, bgrid, cell);
            }
        } else {
            CSparseGrid &bgrid = *body.Grids()[cand.ssb];
            const unsigned int cell = bgrid.FindCell(addr);
            if (cell != 0xffffffff)
                Cell(body, cand, bgrid, cell);
        }
    }
    return 1;
}

template <class T> void SPhBodyQuery<T>::ProcessBody(CVxAddress, unsigned short id, unsigned short ssb) {
    CPhBody &body = zone->Body(id);
    unsigned __int64 bitidx = id;
    if (ssb && ssb != 0xffff)
        bitidx = body.smbbase_ + zone->Bodies().Used() + ssb - 1;
    if (bitmap->True(bitidx))
        return;
    bitmap->Set(bitidx);
    if (body.Active() && body.Hull(ssb).Intersects(dop) && CGeoMath::Interferes(type, body.BodyType(), mask, body.ColExclude())) {
        SPhBodyCand cand = { body.Target(), ssb, 0 };
        cands->Grow(cand);
    }
}
template <class T> void SPhBodyQuery<T>::ProcessVoxel(CSparseGrid &grid, CVxAddress addr) {
    const unsigned int cell = grid.FindCell(addr);
    if (cell != 0xffffffff) {
        const CVxCell &c = grid.Cells()[cell];
        unsigned int token = c.token;
        RAD_ASSERT(token != 0xffffffff);
        while (token != 0xffffffff) {
            const CVxToken &tk = grid.Tokens()[token];
            ProcessBody(c.addr, tk.owner, tk.feature);
            token = tk.nextincell;
        }
    }
}

template <class T> SPhTriQueryNarrow<T>::SPhTriQueryNarrow(CPhZone *z, CSimpleTable<SPhTriQueryBodyCand> *c, CBitMap *b, T *d, const CKDop<3> &k)
    : zone(z), cands(c), bitmap(b), data(d), dop(k) { RAD_ASSERT(cands->Used() > 0);}

template <class T> void CPhZone::TriangleQuery(const CKDop<3> &dop, T &data, EQueryGrids grids, CFlagsT<unsigned int, 1> type, CFlagsT<unsigned int, 1> mask) {
    CSparseGrid &grid = Grids().BoundsStatic();
    CThreadData<CStackAllocator, 0> alloc;
    CSimpleTable<SPhTriQueryBodyCand> cands;
    const unsigned __int64 maxbodies = MultibodyCount();
    CBitMap bitmap(alloc, maxbodies);
    cands.AllocTemp(*alloc, maxbodies);
    SPhTriQueryBroad search = { this, &bitmap, dop, (unsigned int)grids, 0, type, mask, &cands };
    grid.VoxelsX(dop, search);
    if (cands.Used()) {
        CBitMap tbitmap(alloc, search.tricount);
        CSparseGrid &bgrid = *Bodies()[cands[0].id].Grids()[0];
        SPhTriQueryNarrow<T> req(this, &cands, &tbitmap, &data, dop);
        bgrid.VoxelsX(dop, req);
    }
    cands.FreeTemp(*alloc);
}
}
