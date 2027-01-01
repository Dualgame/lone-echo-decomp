#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine { class CSphere; }
#include <stddef.h>
namespace NRadEngine { class CVxAddress; }
namespace NRadEngine { template <int N> class CKDop; }
namespace NRadEngine {
class CVxAddress {
public:
    int x;
    int y;
    int z;
    int c;
    CVxAddress(unsigned int);
    CVxAddress();
    CVxAddress(int, int, int, int);
    int X() const;
    int Y() const;
    int Z() const;
    int C() const;
    __int64 SX() const;
    __int64 SY() const;
    __int64 SZ() const;
    void Set(int, int, int);
    void Set(int, int, int, int);
    void SetX(int);
    void SetY(int);
    void SetZ(int);
    void SetC(int);
    static __int64 CityBlockDistance(const ::NRadEngine::CVxAddress &, const ::NRadEngine::CVxAddress &);
};
}
static_assert(sizeof(::NRadEngine::CVxAddress) == 16, "sizeof NRadEngine::CVxAddress");
static_assert(offsetof(::NRadEngine::CVxAddress, x) == 0, "offsetof NRadEngine::CVxAddress::x");
static_assert(offsetof(::NRadEngine::CVxAddress, y) == 4, "offsetof NRadEngine::CVxAddress::y");
static_assert(offsetof(::NRadEngine::CVxAddress, z) == 8, "offsetof NRadEngine::CVxAddress::z");
static_assert(offsetof(::NRadEngine::CVxAddress, c) == 12, "offsetof NRadEngine::CVxAddress::c");
#include "engine/libs/containers/csparsegrid_internal.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cbox.h"
namespace NRadEngine { class CBox; class CStream; class CRay; class CSerializer; }
namespace NRadEngine {
class CSparseGrid {
public:
    CVxTokens tokens;
    CVxCells cells;
    CVxRecords records;
    CTable<unsigned int> chash;
    C3Vector coffset;
    float cside;
    float cside_;
    struct SStatus {
        unsigned int clustering : 1;
        unsigned int locked : 1;
        unsigned int wlocked : 1;
        unsigned int hashbits : 5;
        unsigned int padding : 24;
    };
    SStatus status;
protected:
    void BucketStats(unsigned short, unsigned int &, unsigned int &) const;
    void BucketStats(CVxAddress, unsigned int &, unsigned int &) const;
public:
    unsigned short HashKey(const CVxAddress &) const;
    template <int N> static unsigned short HashKey_(const CVxAddress &);
    unsigned int &HashBucket(const CVxAddress &addr) const { return chash[HashKey(addr)]; }
    CSparseGrid();
    CSparseGrid(float, unsigned int, unsigned __int64);
    void Construct(float, unsigned int, unsigned __int64);
    ~CSparseGrid();
    void Reset();
    unsigned int Clustering() const { return status.clustering; }
    unsigned int Locked() const;
    void SetLocked(unsigned int locked) { status.locked = locked; }
    unsigned int WriteLocked() const;
    void SetWriteLocked(unsigned int);
    unsigned __int64 HashTableBits() const { return status.hashbits; }
    unsigned __int64 HashTableEntries() const { return (unsigned __int64)1 << HashTableBits(); }
    unsigned __int64 HashTableBytes() const { return HashTableEntries() * sizeof(unsigned int); }
    unsigned int Hash16() const;
    unsigned int Hash12() const;
    void Wipe();
    void Optimize();
    float CellSide() const;
    const C3Vector &GridOffset() const;
    void SetGridOffset(const C3Vector &);
    void TranslateGrid(const C3Vector &);
    C3Vector GridToCell(const C3Vector &v) const {
        return C3Vector((v.x - coffset.x) * cside_, (v.y - coffset.y) * cside_, (v.z - coffset.z) * cside_);
    }
    CVxAddress CellToAddress(const C3Vector &c) const {
        return CVxAddress((int)CMath::Floor(c.x), (int)CMath::Floor(c.y), (int)CMath::Floor(c.z), -1);
    }
    CVxAddress GridToAddress(const C3Vector &v) const { return CellToAddress(GridToCell(v)); }
    CBox CellBox(const CVxAddress &a) const {
        CBox box(false);
        const float ix = (float)a.X();
        const float iy = (float)a.Y();
        const float iz = (float)a.Z();
        box.b.x = coffset.x + cside * ix;
        box.b.y = coffset.y + cside * iy;
        box.b.z = coffset.z + cside * iz;
        box.t.x = coffset.x + cside * (ix + 1.0f);
        box.t.y = coffset.y + cside * (iy + 1.0f);
        box.t.z = coffset.z + cside * (iz + 1.0f);
        return box;
    }
    CBox CellBox(C3Vector &) const;
    unsigned int CellTokenList(CVxAddress) const;
    unsigned short CreateRecord(unsigned short, unsigned short, unsigned short);
    void DeleteRecord(unsigned short rec) { DeleteTokensOf(rec); records.Remove(rec); }
    unsigned __int64 LiveRecords() const;
    unsigned __int64 DeadRecords() const;
    const CVxRecord &Record(unsigned short) const;
    CVxRecord &Record(unsigned short);
    const CVxRecords &Records() const;
    unsigned int AddTokenTo(unsigned short, CVxAddress);
    void DeleteTokensOf(unsigned short);
    void Voxelize(const C3Vector &, unsigned short);
    void Voxelize(const CBox &, unsigned short);
    void Voxelize(const CRay &, unsigned short);
    unsigned short Voxelize(const C3Vector &, unsigned short, unsigned short);
    unsigned short Voxelize(const CBox &, unsigned short, unsigned short);
    unsigned short Voxelize(const CRay &, unsigned short, unsigned short);
    unsigned int FindCell(CVxAddress addr) const { return cells.FindCell(this, addr); }
    unsigned int NextByCluster(unsigned int) const;
    unsigned int FindCellByCluster(CVxAddress addr) const { return cells.FindCellByCluster(this, addr); }
    template <int N> unsigned short Voxelize(const CKDop<N> &dop, unsigned short owner, unsigned short feature) {
        unsigned short record = CreateRecord(owner, feature, 0xffff);
        Voxelize(dop, record);
        return record;
    }
    template <int N> void Voxelize(const CKDop<N> &dop, unsigned short record) {
        RAD_ASSERT(!WriteLocked());
        SVxAddToken token(record);
        Voxels_(dop, token);
    }
    template <int N> void Voxelize(const CKDop<N> &dop, const CSphere &s0, const CSphere &s1, unsigned short record) {
        RAD_ASSERT(!WriteLocked());
        SVxAddToken token(record);
        Voxels_(dop, s0, s1, token);
    }
    const CVxTokens &Tokens() const;
    const CVxCells &Cells() const;
    const CTable<unsigned int> &Hash() const;
    int Serialize(CSerializer &);
#if RAD_SPARSEGRID_ATTACHTOSTREAM
    int AttachToStream(CStream &);
#endif
    unsigned __int64 MemoryUsage() const;
    template <class T> void VoxelsX(const CRay &ray, T &data) { Voxels_(ray, data); }
    template <class T, int N> void VoxelsX(const CKDop<N> &dop, T &data) { Voxels_(dop, data); }
    template <class T, int N> void Voxels(const CKDop<N> &dop, T &data) {
        RAD_ASSERT(Locked() == false);
        SetLocked(1);
        Voxels_(dop, data);
        SetLocked(0);
    }
    template <class T, int N> void Query(const CKDop<N> &dop, T &query);
    template <class T, int N> void QueryX(const CKDop<N> &dop, T &query);
    template <class T> void VoxelsX(const CBox &box, T &data) { Voxels_(box, data); }
protected:
    template <class T> void Voxels_(const CRay &, T &);
    template <class T, int N> void Voxels_(const CKDop<N> &, T &);
    template <class T, int N> void Voxels_(const CKDop<N> &, CSphere, CSphere, T &);
    template <class T> void Voxels_(const CBox &box, T &data);
};
}
static_assert(sizeof(::NRadEngine::CSparseGrid) == 272, "sizeof NRadEngine::CSparseGrid");
static_assert(offsetof(::NRadEngine::CSparseGrid, tokens) == 0, "offsetof NRadEngine::CSparseGrid::tokens");
static_assert(offsetof(::NRadEngine::CSparseGrid, cells) == 64, "offsetof NRadEngine::CSparseGrid::cells");
static_assert(offsetof(::NRadEngine::CSparseGrid, records) == 128, "offsetof NRadEngine::CSparseGrid::records");
static_assert(offsetof(::NRadEngine::CSparseGrid, chash) == 192, "offsetof NRadEngine::CSparseGrid::chash");
static_assert(offsetof(::NRadEngine::CSparseGrid, coffset) == 248, "offsetof NRadEngine::CSparseGrid::coffset");
static_assert(offsetof(::NRadEngine::CSparseGrid, cside) == 260, "offsetof NRadEngine::CSparseGrid::cside");
static_assert(offsetof(::NRadEngine::CSparseGrid, cside_) == 264, "offsetof NRadEngine::CSparseGrid::cside_");
static_assert(offsetof(::NRadEngine::CSparseGrid, status) == 268, "offsetof NRadEngine::CSparseGrid::status");
namespace NRadEngine {
inline CVxAddress::CVxAddress() : x(0x7fffffff), y(0x7fffffff), z(0x7fffffff), c(-1) {}
inline void CVxAddress::Set(int x_, int y_, int z_, int c_) { x = x_; y = y_; z = z_; c = c_; }
inline CVxAddress::CVxAddress(int x_, int y_, int z_, int c_) { Set(x_, y_, z_, c_); }
}

namespace NRadEngine {
inline const CVxTokens &CSparseGrid::Tokens() const { return tokens; }
inline const CVxCells &CSparseGrid::Cells() const { return cells; }
inline unsigned short CSparseGrid::CreateRecord(unsigned short owner, unsigned short feature, unsigned short next) { RAD_ASSERT(Locked() == false); return records.Add(owner, feature, next); }
}
#include "engine/libs/containers/csparsegrid_internal2.h"

namespace NRadEngine {
inline CVxRecord &CSparseGrid::Record(unsigned short idx) { RAD_ASSERT(records[record].Alive()); return records[idx]; }
}

namespace NRadEngine {
inline void CSparseGrid::SetGridOffset(const C3Vector &offset) { coffset = offset; }
}

namespace NRadEngine {
inline void CSparseGrid::TranslateGrid(const C3Vector &offset) { coffset += offset; }
}

inline int NRadEngine::CVxAddress::C() const { return c; }
inline __int64 NRadEngine::CVxAddress::SX() const { return x; }
inline __int64 NRadEngine::CVxAddress::SY() const { return y; }
inline __int64 NRadEngine::CVxAddress::SZ() const { return z; }
inline void NRadEngine::CVxAddress::SetC(int a0) { c = a0; }
inline void NRadEngine::CVxAddress::SetX(int a0) { x = a0; }
inline void NRadEngine::CVxAddress::SetY(int a0) { y = a0; }
inline void NRadEngine::CVxAddress::SetZ(int a0) { z = a0; }
inline int NRadEngine::CVxAddress::X() const { return x; }
inline int NRadEngine::CVxAddress::Y() const { return y; }
inline int NRadEngine::CVxAddress::Z() const { return z; }
