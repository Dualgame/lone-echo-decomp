#pragma once

#include <stddef.h>
namespace NRadEngine { class CSparseGrid; }
namespace NRadEngine { class CVxAddress; }
namespace NRadEngine {
struct SVxAddToken {
public:
    unsigned short record;
    SVxAddToken(unsigned short r) : record(r) {}
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
};
}
static_assert(sizeof(::NRadEngine::SVxAddToken) == 2, "sizeof NRadEngine::SVxAddToken");
static_assert(offsetof(::NRadEngine::SVxAddToken, record) == 0, "offsetof NRadEngine::SVxAddToken::record");

#include "engine/libs/containers/csparsegrid.h"
namespace NRadEngine {
inline unsigned int SameCoord(const CVxAddress &a, const CVxAddress &b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
inline unsigned int CVxCells::FindCell(const CSparseGrid *grid, CVxAddress addr) const {
    unsigned int idx = grid->HashBucket(addr);
    while (idx != 0xffffffff) {
        const CVxCell *cell = GetEntry(idx);
        RAD_ASSERT(cell->Alive());
        if (SameCoord(cell->addr, addr))
            return idx;
        idx = cell->next;
    }
    return idx;
}
template <class T> struct SVxVisitVoxel {
    T &visitor;
    SVxVisitVoxel(T &v) : visitor(v) {}
    unsigned int Voxel(CSparseGrid &, const CVxCell &);
    unsigned int Voxel(CSparseGrid &, CVxAddress);
};
template <class T, int N> void CSparseGrid::QueryX(const CKDop<N> &dop, T &query) {
    SVxVisitVoxel<T> visit(query);
    Voxels_(dop, visit);
}
template <class T, int N> void CSparseGrid::Query(const CKDop<N> &dop, T &query) {
    RAD_ASSERT(Locked() == false);
    SetLocked(1);
    QueryX(dop, query);
    SetLocked(0);
}
}

#include <math.h>
#include "engine/libs/numerics/c3ivector.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/numerics/ckdop.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/numerics/csphere.h"
namespace NRadEngine {
inline unsigned int operator!=(const CVxAddress &a, const CVxAddress &b) { return a.x != b.x || a.y != b.y || a.z != b.z || a.c != b.c; }
inline __int64 CVxAddress::CityBlockDistance(const CVxAddress &a, const CVxAddress &b) {
    return CMath::Abs(a.SX() - b.SX()) + CMath::Abs(a.SY() - b.SY()) + CMath::Abs(a.SZ() - b.SZ());
}
inline float CSparseGrid::CellSide() const { return cside; }
inline unsigned int SVxAddToken::Voxel(CSparseGrid &grid, CVxAddress addr) {
    grid.AddTokenTo(record, addr);
    return 1;
}

template <class T> void CSparseGrid::Voxels_(const CBox &box, T &data) {
    const CVxAddress from = GridToAddress(box.b);
    const CVxAddress to = GridToAddress(box.t);
    const int fx = from.X();
    const int fy = from.Y();
    const int fz = from.Z();
    const int tx = to.X();
    const int ty = to.Y();
    const int tz = to.Z();
    do {} while (0);
    do {} while (0);
    do {} while (0);
    CVxAddress addr;
    for (int z = fz; z <= tz; ++z) {
        addr.SetZ(z);
        for (int y = fy; y <= ty; ++y) {
            addr.SetY(y);
            for (int x = fx; x <= tx; ++x) {
                addr.SetX(x);
                if (!data.Voxel(*this, addr))
                    return;
            }
        }
    }
}

template <class T> void CSparseGrid::Voxels_(const CRay &ray, T &data) {
    const C3Vector from = GridToCell(ray.At(0.0f));
    const C3Vector to = GridToCell(ray.At(1.0f));
    const C3Vector delta = to - from;
    const C3Vector inv = C3Vector(1.0f) / delta;
    const C3Vector sign(CMath::Sign(delta.x), CMath::Sign(delta.y), CMath::Sign(delta.z));
    const C3Vector tstep = sign * inv;
    const C3Vector next(sign.x > 0.0f ? CMath::Floor(from.x) + 1.0f : CMath::Floor(from.x), sign.y > 0.0f ? CMath::Floor(from.y) + 1.0f : CMath::Floor(from.y),
                        sign.z > 0.0f ? CMath::Floor(from.z) + 1.0f : CMath::Floor(from.z));
    const C3iVector step((int)sign.x, (int)sign.y, (int)sign.z);
    CVxAddress addr = CellToAddress(from);
    if (!data.Voxel(*this, addr))
        return;
    const CVxAddress last = CellToAddress(to);
    C3Vector t(CMath::Abs(delta.x) > 0.0f ? CMath::Abs((next.x - from.x) * inv.x) : INFINITY, CMath::Abs(delta.y) > 0.0f ? CMath::Abs((next.y - from.y) * inv.y) : INFINITY,
               CMath::Abs(delta.z) > 0.0f ? CMath::Abs((next.z - from.z) * inv.z) : INFINITY);
    while (CVxAddress::CityBlockDistance(addr, last) > 1) {
        if (t.x < t.y && t.x < t.z) {
            addr.SetX(addr.X() + step.x);
            t.x += tstep.x;
        } else if (t.y < t.z) {
            addr.SetY(addr.Y() + step.y);
            t.y += tstep.y;
        } else {
            addr.SetZ(addr.Z() + step.z);
            t.z += tstep.z;
        }
        if (!data.Voxel(*this, addr))
            return;
    }
    if (addr != last)
        data.Voxel(*this, last);
}

template <class T, int N> void CSparseGrid::Voxels_(const CKDop<N> &dop, T &data) {
    const CBox box = dop.Bounds();
    const CVxAddress from = GridToAddress(box.b);
    const CVxAddress to = GridToAddress(box.t);
    const int fx = from.X();
    const int fy = from.Y();
    const int fz = from.Z();
    const int tx = to.X();
    const int ty = to.Y();
    const int tz = to.Z();
    do {} while (0);
    CVxAddress addr(fx, fy, fz, -1);
    for (int z = fz; z <= tz; ++z) {
        addr.SetZ(z);
        for (int y = fy; y <= ty; ++y) {
            addr.SetY(y);
            for (int x = fx; x <= tx; ++x) {
                addr.SetX(x);
                if (dop.Intersects(CKDop<N>(CellBox(addr))))
                    if (!data.Voxel(*this, addr))
                        return;
            }
        }
    }
}

template <class T, int N> void CSparseGrid::Voxels_(const CKDop<N> &dop, CSphere from, CSphere to, T &data) {
    const CBox box = dop.Bounds();
    const CVxAddress lo = GridToAddress(box.b);
    const CVxAddress hi = GridToAddress(box.t);
    const int fx = lo.X();
    const int fy = lo.Y();
    const int fz = lo.Z();
    const int tx = hi.X();
    const int ty = hi.Y();
    const int tz = hi.Z();
    do {} while (0);
    CVxAddress addr(fx, fy, fz, -1);
    const float radius = CellSide() * 0.5f * 1.73205078f + 9.53674316e-07f;
    from.r += radius;
    to.r += radius;
    for (int z = fz; z <= tz; ++z) {
        addr.SetZ(z);
        for (int y = fy; y <= ty; ++y) {
            addr.SetY(y);
            for (int x = fx; x <= tx; ++x) {
                addr.SetX(x);
                const CBox cell = CellBox(addr);
                if (dop.Intersects(CKDop<N>(cell)) && CGeoMath::PointInSweptSphere(from, to, cell.Center()))
                    if (!data.Voxel(*this, addr))
                        return;
            }
        }
    }
}
}

#include "engine/libs/containers/csparsegrid_internal.h"
namespace NRadEngine {
inline unsigned int CVxCell::Alive() const { return token != (unsigned int)-2; }
inline CVxRecord::CVxRecord(unsigned short aowner, unsigned short afeature, unsigned short anext) : owner(aowner), feature(afeature), token((unsigned int)-1), next(anext), pad(0) {}
inline unsigned int CVxCells::NextByCluster(unsigned int cellidx) const {
    const CVxCell *curr = GetEntry(cellidx);
    RAD_ASSERT(curr->Alive());
    cellidx = curr->next;
    while (cellidx != (unsigned int)-1) {
        const CVxCell *cell = GetEntry(cellidx);
        RAD_ASSERT(cell->Alive());
        if (SameCoord(cell->addr, curr->addr)) {
            RAD_ASSERT(cell->addr.C() != curr->addr.C());
            break;
        }
        cellidx = cell->next;
    }
    return cellidx;
}
inline unsigned int CSparseGrid::NextByCluster(unsigned int cellidx) const { return cells.NextByCluster(cellidx); }
inline unsigned short CVxRecords::Add(unsigned short owner, unsigned short feature, unsigned short next) {
    ++livec;
    RAD_ASSERT(livec < (unsigned short)-1);
    if (deadt == 0xffff) {
        Grow(CVxRecord(owner, feature, next));
        return (unsigned short)Last();
    }
    CVxRecord *record = GetEntry(deadt);
    RAD_ASSERT(record->Alive() == false);
    const unsigned short idx = deadt;
    deadt = record->next;
    *record = CVxRecord(owner, feature, next);
    return idx;
}
template <class T> unsigned int SVxVisitVoxel<T>::Voxel(CSparseGrid &grid, const CVxCell &cl) {
    RAD_ASSERT(cl.Alive());
    unsigned int token = cl.token;
    RAD_ASSERT(token != (unsigned int)-1);
    while (token != (unsigned int)-1) {
        const CVxToken &t = grid.Tokens()[token];
        if (!visitor.Voxel(grid, cl.addr, t.owner, t.feature))
            return 0;
        token = t.nextincell;
    }
    return 1;
}
template <class T> unsigned int SVxVisitVoxel<T>::Voxel(CSparseGrid &grid, CVxAddress addr) {
    RAD_ASSERT(addr.C() == 0xFFFFFFFF);
    unsigned int cellidx = grid.FindCell(addr);
    const unsigned int clustering = grid.Clustering();
    while (cellidx != (unsigned int)-1) {
        if (!Voxel(grid, grid.Cells()[cellidx]))
            return 0;
        if (!clustering)
            return 1;
        cellidx = grid.NextByCluster(cellidx);
    }
    return 1;
}
template <int N> unsigned short CSparseGrid::HashKey_(const CVxAddress &addr) {
    const int x = addr.X();
    const int y = addr.Y();
    const int z = addr.Z();
    return (unsigned short)((x ^ (y << (N / 3)) ^ (y >> (N - N / 3)) ^ (z << (N / 3 * 2)) ^ (z >> (N - N / 3 * 2))) & ((1 << N) - 1));
}
inline unsigned short CSparseGrid::HashKey(const CVxAddress &addr) const {
    RAD_ASSERT(status.hashbits >= 4 && status.hashbits <= 16);
    switch (status.hashbits) {
    case 4: return HashKey_<4>(addr);
    case 5: return HashKey_<5>(addr);
    case 6: return HashKey_<6>(addr);
    case 7: return HashKey_<7>(addr);
    case 8: return HashKey_<8>(addr);
    case 9: return HashKey_<9>(addr);
    case 10: return HashKey_<10>(addr);
    case 11: return HashKey_<11>(addr);
    case 12: return HashKey_<12>(addr);
    case 13: return HashKey_<13>(addr);
    case 14: return HashKey_<14>(addr);
    case 15: return HashKey_<15>(addr);
    default: return HashKey_<16>(addr);
    }
}
inline CVxCells::CVxCells(const CMemParmsT<unsigned __int64> &parms) : CTable<CVxCell>(parms), deadt(0xffffffff), livec(0) {}
inline CVxTokens::CVxTokens(const CMemParmsT<unsigned __int64> &parms) : CTable<CVxToken>(parms), deadt(0xffffffff), pad(0) {}
inline CVxRecords::CVxRecords(const CMemParmsT<unsigned __int64> &parms) : CTable<CVxRecord>(parms), deadt(0xffff), livec(0), pad(0) {}
inline void CVxCells::Wipe() {
    RemoveAll();
    livec = 0;
    deadt = 0xffffffff;
}
inline void CVxTokens::Wipe() {
    RemoveAll();
    deadt = 0xffffffff;
}
inline void CVxRecords::Wipe() {
    RemoveAll();
    livec = 0;
    deadt = 0xffff;
}
inline void CVxTokens::Remove(unsigned int token) {
    GetEntry(token)->next = deadt;
    deadt = token;
}
inline unsigned int operator==(const CVxAddress &a, const CVxAddress &b) { return a.x == b.x && a.y == b.y && a.z == b.z && a.c == b.c; }
inline unsigned int CVxCells::FindCellByCluster(const CSparseGrid *grid, CVxAddress addr) const {
    RAD_ASSERT(addr.C() != 0xFFFFFFFF);
    unsigned int idx = grid->HashBucket(addr);
    while (idx != 0xffffffff) {
        const CVxCell *cell = GetEntry(idx);
        RAD_ASSERT(cell->Alive());
        if (cell->addr == addr)
            break;
        idx = cell->next;
    }
    return idx;
}
}

namespace NRadEngine {
inline void CVxRecords::Remove(unsigned short r) {
    while (r != 0xffff) {
        --livec;
        CVxRecord *rec = GetEntry(r);
        rec->token = 0xfffffffe;
        unsigned short next = rec->next;
        if (r < Last()) {
            rec->next = deadt;
            deadt = r;
        } else
            RemoveLast();
        r = next;
    }
}
inline unsigned int CVxTokens::Add() {
    if (deadt == 0xffffffff) {
        Grow(0);
        return (unsigned int)Last();
    }
    const unsigned int t = deadt;
    deadt = GetEntry(deadt)->next;
    return t;
}
}
