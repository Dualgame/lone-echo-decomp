#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
static const CSymbol64 kARMatProp = RAD_SYM("layer2_blend_mask_offset");
}
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c2ivector.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14components/cr14futurecuttablecs.h"
#include <stddef.h>
#include <float.h>
#include <math.h>
#include <string.h>
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/containers/cstreamtable.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgmesh.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include "engine/libs/nodes/ccameranode.h"
#include "engine/libs/nodes/cphysicsnode.h"
#include "engine/libs/physics/cphgeo.h"
#include "engine/libs/physics/cphsystem.h"
#include "engine/libs/physics/phevents.h"
#include "engine/libs/threading/cfiber.h"
#include "engine/libs/threading/clockfreequeue.h"
#include "game/r14/r14components/cr14cuttertoolcs.h"
#include "engine/libs/numerics/cspring.h"
#include "engine/libs/script/cscriptinstance.h"
#include "engine/libs/animation/canimcontroller.h"
#include "engine/libs/components/ctransformcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/containers/cbitmap.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/containers/cstack.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/gs/cggpuparticleeffectinstance.h"
#include "engine/libs/gs/cgscene.h"
#include "engine/libs/nodes/cgpuparticlesystemnode.h"
#include "engine/libs/nodes/cmodel.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/crandom.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/threading/cthreaddata.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14utils/cr14cuttingrenderer.h"
#include "engine/libs/numerics/cgeomath_impl.h"

namespace NRadEngine { namespace NRadGame { struct STriangle; }}
namespace NRadEngine { namespace NRadGame { struct SSubSeg; }}
namespace NRadEngine { namespace NRadGame { struct SVertex; }}
namespace NRadEngine { namespace NRadGame { struct SOTri; }}
namespace NRadEngine { namespace NRadGame { struct SOSub; }}
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class C2iVector; }
namespace NRadEngine { namespace NRadGame { struct SCuttingInstanceData; }}
namespace NRadEngine { namespace NRadGame {
enum ELocateResult : int { eInTriangle = 0, eOnEdge = 1, eOnVertex = 2, eOutside = 3 };
}}
namespace NRadEngine { namespace NRadGame {
enum EFindDirectionResult : int { eWithin = 0, eLeftCollinear = 1, eRightCollinear = 2 };
}}
namespace NRadEngine { namespace NRadGame {
struct SVertex {
public:
    float r[2];
    unsigned int i;
    unsigned int pad_;
    ::NRadEngine::NRadGame::STriangle * tri;
    unsigned int Dead() const;
    void Kill();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SVertex) == 24, "sizeof NRadEngine::NRadGame::SVertex");
static_assert(offsetof(::NRadEngine::NRadGame::SVertex, r) == 0, "offsetof NRadEngine::NRadGame::SVertex::r");
static_assert(offsetof(::NRadEngine::NRadGame::SVertex, i) == 8, "offsetof NRadEngine::NRadGame::SVertex::i");
static_assert(offsetof(::NRadEngine::NRadGame::SVertex, pad_) == 12, "offsetof NRadEngine::NRadGame::SVertex::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SVertex, tri) == 16, "offsetof NRadEngine::NRadGame::SVertex::tri");
namespace NRadEngine { namespace NRadGame {
struct __declspec(align(8)) SSubSeg {
public:
    ::NRadEngine::NRadGame::SSubSeg * s[2];
    ::NRadEngine::NRadGame::SVertex * v[4];
    ::NRadEngine::NRadGame::STriangle * t[2];
    unsigned int Dead() const;
    void Kill();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SSubSeg) == 64, "sizeof NRadEngine::NRadGame::SSubSeg");
static_assert(offsetof(::NRadEngine::NRadGame::SSubSeg, s) == 0, "offsetof NRadEngine::NRadGame::SSubSeg::s");
static_assert(offsetof(::NRadEngine::NRadGame::SSubSeg, v) == 16, "offsetof NRadEngine::NRadGame::SSubSeg::v");
static_assert(offsetof(::NRadEngine::NRadGame::SSubSeg, t) == 48, "offsetof NRadEngine::NRadGame::SSubSeg::t");
namespace NRadEngine { namespace NRadGame {
struct __declspec(align(8)) STriangle {
public:
    ::NRadEngine::NRadGame::STriangle * t[3];
    ::NRadEngine::NRadGame::SVertex * v[3];
    ::NRadEngine::NRadGame::SSubSeg * s[3];
    unsigned int Dead() const;
    void Kill();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::STriangle) == 72, "sizeof NRadEngine::NRadGame::STriangle");
static_assert(offsetof(::NRadEngine::NRadGame::STriangle, t) == 0, "offsetof NRadEngine::NRadGame::STriangle::t");
static_assert(offsetof(::NRadEngine::NRadGame::STriangle, v) == 24, "offsetof NRadEngine::NRadGame::STriangle::v");
static_assert(offsetof(::NRadEngine::NRadGame::STriangle, s) == 48, "offsetof NRadEngine::NRadGame::STriangle::s");
namespace NRadEngine { namespace NRadGame {
struct SOTri {
public:
    ::NRadEngine::NRadGame::STriangle * tri;
    unsigned __int64 orient;
    SOTri();
    SOTri(::NRadEngine::NRadGame::STriangle *, unsigned __int64);
    SOTri(::NRadEngine::NRadGame::STriangle *);
    unsigned int operator==(const ::NRadEngine::NRadGame::SOTri &) const;
    unsigned int operator!=(const ::NRadEngine::NRadGame::SOTri &) const;
    ::NRadEngine::NRadGame::STriangle * Encode() const;
    void Decode(::NRadEngine::NRadGame::STriangle *);
    ::NRadEngine::NRadGame::SOTri Flip() const;
    void FlipSelf();
    unsigned __int64 NextOrient() const;
    unsigned __int64 PrevOrient() const;
    ::NRadEngine::NRadGame::SOTri Next() const;
    void NextSelf();
    ::NRadEngine::NRadGame::SOTri Prev() const;
    void PrevSelf();
    ::NRadEngine::NRadGame::SOTri OrgNext() const;
    void OrgNextSelf();
    ::NRadEngine::NRadGame::SOTri OrgPrev() const;
    void OrgPrevSelf();
    ::NRadEngine::NRadGame::SVertex * Org() const;
    ::NRadEngine::NRadGame::SVertex * Dest() const;
    ::NRadEngine::NRadGame::SVertex * Apex() const;
    void SetOrg(::NRadEngine::NRadGame::SVertex *);
    void SetDest(::NRadEngine::NRadGame::SVertex *);
    void SetApex(::NRadEngine::NRadGame::SVertex *);
    ::NRadEngine::NRadGame::SOSub Sub() const;
    void Infect();
    void Cure();
    unsigned int Infected() const;
    static void Bond(::NRadEngine::NRadGame::SOTri &, ::NRadEngine::NRadGame::SOTri &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SOTri) == 16, "sizeof NRadEngine::NRadGame::SOTri");
static_assert(offsetof(::NRadEngine::NRadGame::SOTri, tri) == 0, "offsetof NRadEngine::NRadGame::SOTri::tri");
static_assert(offsetof(::NRadEngine::NRadGame::SOTri, orient) == 8, "offsetof NRadEngine::NRadGame::SOTri::orient");
namespace NRadEngine { namespace NRadGame {
struct SOSub {
public:
    ::NRadEngine::NRadGame::SSubSeg * ss;
    unsigned __int64 orient;
    SOSub();
    SOSub(::NRadEngine::NRadGame::SSubSeg *, unsigned __int64);
    SOSub(::NRadEngine::NRadGame::SSubSeg *);
    ::NRadEngine::NRadGame::SSubSeg * Encode() const;
    void Decode(::NRadEngine::NRadGame::SSubSeg *);
    ::NRadEngine::NRadGame::SOSub Flip() const;
    void FlipSelf();
    ::NRadEngine::NRadGame::SOSub Pivot() const;
    void PivotSelf();
    ::NRadEngine::NRadGame::SOSub Next() const;
    void NextSelf();
    ::NRadEngine::NRadGame::SVertex * Org() const;
    ::NRadEngine::NRadGame::SVertex * Dest() const;
    void SetOrg(::NRadEngine::NRadGame::SVertex *);
    void SetDest(::NRadEngine::NRadGame::SVertex *);
    ::NRadEngine::NRadGame::SVertex * SegOrg() const;
    ::NRadEngine::NRadGame::SVertex * SegDest() const;
    void SetSegOrg(::NRadEngine::NRadGame::SVertex *);
    void SetSegDest(::NRadEngine::NRadGame::SVertex *);
    ::NRadEngine::NRadGame::SOTri Tri() const;
    static void Bond(::NRadEngine::NRadGame::SOSub &, ::NRadEngine::NRadGame::SOSub &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SOSub) == 16, "sizeof NRadEngine::NRadGame::SOSub");
static_assert(offsetof(::NRadEngine::NRadGame::SOSub, ss) == 0, "offsetof NRadEngine::NRadGame::SOSub::ss");
static_assert(offsetof(::NRadEngine::NRadGame::SOSub, orient) == 8, "offsetof NRadEngine::NRadGame::SOSub::orient");
namespace NRadEngine { namespace NRadGame {
struct STriangulateIn {
public:
    ::NRadEngine::CTable<::NRadEngine::C2Vector> points;
    ::NRadEngine::CTable<::NRadEngine::C2iVector> segments;
    ::NRadEngine::CTable<::NRadEngine::C2Vector> holes;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::STriangulateIn) == 168, "sizeof NRadEngine::NRadGame::STriangulateIn");
static_assert(offsetof(::NRadEngine::NRadGame::STriangulateIn, points) == 0, "offsetof NRadEngine::NRadGame::STriangulateIn::points");
static_assert(offsetof(::NRadEngine::NRadGame::STriangulateIn, segments) == 56, "offsetof NRadEngine::NRadGame::STriangulateIn::segments");
static_assert(offsetof(::NRadEngine::NRadGame::STriangulateIn, holes) == 112, "offsetof NRadEngine::NRadGame::STriangulateIn::holes");
namespace NRadEngine { namespace NRadGame {
struct STriangulateOut {
public:
    ::NRadEngine::CTable<::NRadEngine::C2Vector> points;
    ::NRadEngine::CTable<unsigned int> segments;
    ::NRadEngine::CTable<unsigned int> triangles;
    unsigned int npoints;
    unsigned int nsegments;
    unsigned int ntriangles;
    ::NRadEngine::SPad<4> pad_;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::STriangulateOut) == 184, "sizeof NRadEngine::NRadGame::STriangulateOut");
static_assert(offsetof(::NRadEngine::NRadGame::STriangulateOut, points) == 0, "offsetof NRadEngine::NRadGame::STriangulateOut::points");
static_assert(offsetof(::NRadEngine::NRadGame::STriangulateOut, segments) == 56, "offsetof NRadEngine::NRadGame::STriangulateOut::segments");
static_assert(offsetof(::NRadEngine::NRadGame::STriangulateOut, triangles) == 112, "offsetof NRadEngine::NRadGame::STriangulateOut::triangles");
static_assert(offsetof(::NRadEngine::NRadGame::STriangulateOut, npoints) == 168, "offsetof NRadEngine::NRadGame::STriangulateOut::npoints");
static_assert(offsetof(::NRadEngine::NRadGame::STriangulateOut, nsegments) == 172, "offsetof NRadEngine::NRadGame::STriangulateOut::nsegments");
static_assert(offsetof(::NRadEngine::NRadGame::STriangulateOut, ntriangles) == 176, "offsetof NRadEngine::NRadGame::STriangulateOut::ntriangles");
static_assert(offsetof(::NRadEngine::NRadGame::STriangulateOut, pad_) == 180, "offsetof NRadEngine::NRadGame::STriangulateOut::pad_");
namespace NRadEngine { namespace NRadGame {
struct SUpdateRenderingTaskData {
public:
    unsigned int cancut : 1;
    unsigned int uvmode : 2;
    unsigned int unused : 29;
    unsigned int nboxes;
    const unsigned int * boxindices;
    const ::NRadEngine::NRadGame::SR14FutureCuttableCI::SBoxData * boxes;
    const ::NRadEngine::NRadGame::SR14FutureCuttableCI::SPhBodyData * phbodies;
    ::NRadEngine::CTransfQ leveltoworld;
    float gridhalfcellsz;
    float gridhalfthickness;
    ::NRadEngine::C2Vector gridmin;
    ::NRadEngine::C2iVector griddims;
    float ustart;
    float umag;
    float vstart;
    float vmag;
    ::NRadEngine::NRadGame::SCuttingInstanceData * instdatamem;
    void Main();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SUpdateRenderingTaskData) == 112, "sizeof NRadEngine::NRadGame::SUpdateRenderingTaskData");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRenderingTaskData, nboxes) == 4, "offsetof NRadEngine::NRadGame::SUpdateRenderingTaskData::nboxes");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRenderingTaskData, boxindices) == 8, "offsetof NRadEngine::NRadGame::SUpdateRenderingTaskData::boxindices");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRenderingTaskData, boxes) == 16, "offsetof NRadEngine::NRadGame::SUpdateRenderingTaskData::boxes");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRenderingTaskData, phbodies) == 24, "offsetof NRadEngine::NRadGame::SUpdateRenderingTaskData::phbodies");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRenderingTaskData, leveltoworld) == 32, "offsetof NRadEngine::NRadGame::SUpdateRenderingTaskData::leveltoworld");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRenderingTaskData, gridhalfcellsz) == 64, "offsetof NRadEngine::NRadGame::SUpdateRenderingTaskData::gridhalfcellsz");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRenderingTaskData, gridhalfthickness) == 68, "offsetof NRadEngine::NRadGame::SUpdateRenderingTaskData::gridhalfthickness");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRenderingTaskData, gridmin) == 72, "offsetof NRadEngine::NRadGame::SUpdateRenderingTaskData::gridmin");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRenderingTaskData, griddims) == 80, "offsetof NRadEngine::NRadGame::SUpdateRenderingTaskData::griddims");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRenderingTaskData, ustart) == 88, "offsetof NRadEngine::NRadGame::SUpdateRenderingTaskData::ustart");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRenderingTaskData, umag) == 92, "offsetof NRadEngine::NRadGame::SUpdateRenderingTaskData::umag");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRenderingTaskData, vstart) == 96, "offsetof NRadEngine::NRadGame::SUpdateRenderingTaskData::vstart");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRenderingTaskData, vmag) == 100, "offsetof NRadEngine::NRadGame::SUpdateRenderingTaskData::vmag");
static_assert(offsetof(::NRadEngine::NRadGame::SUpdateRenderingTaskData, instdatamem) == 104, "offsetof NRadEngine::NRadGame::SUpdateRenderingTaskData::instdatamem");

namespace NRadEngine { namespace NRadGame {
static int Triangulate(const STriangulateIn &, STriangulateOut &);
}}
namespace NRadEngine {
extern const float kCutScorchRate;
extern const float kCutGlowRate;
extern const float kCutDecalFadeTime;
extern const float kCutBreakAwayVelocity;
extern const float kCutARFadeMin;
extern const float kCutARFadeMax;
extern const float kCuttableSleepThreshold;
extern const float kTwoPointFiveDThicknessThreshold;
static const C2iVector kNeighborDir[4] = {C2iVector(0, -1), C2iVector(1, 0), C2iVector(0, 1), C2iVector(-1, 0)};
namespace NRadGame { void Task_UpdateRendering(CTaskKernel &, const STask &); }
}
namespace NRadEngine { namespace NRadGame {
template <class T> struct SMemoryPool {
    struct SBlock {
        SBlock *next;
        T *items;
    };
    CAllocator *allocator;
    SBlock *first;
    SBlock *current;
    unsigned int nitemsperblock;
    unsigned int nitemsinblock;
    unsigned int nitems;
    unsigned int nfreeitems;
    T *freelist;
    SMemoryPool() : allocator(nullptr), first(nullptr), current(nullptr), nitemsperblock(0), nitemsinblock(0), nitems(0), nfreeitems(0), freelist(nullptr) {}
    ~SMemoryPool();
    void Initialize(CAllocator &, unsigned int);
    void Shutdown();
    T *Alloc();
    void Free(T *);
    void Reset();
    T &operator[](unsigned __int64) const;
};
}}
namespace NRadEngine { namespace NRadGame {
#define CUTTABLE_CHECK(cond) do { } while (0)
}}
namespace NRadEngine { namespace NRadGame {
#define R14_ASSERT(cond) do { RAD_ASSERT(cond); } while (0)
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SVertex::Dead() const { return tri == (STriangle *)(unsigned __int64)0xdeadbeef; }
inline void SVertex::Kill() {
    tri = (STriangle *)(unsigned __int64)0xdeadbeef;
    i = 0xffffffff;
}
inline unsigned int SSubSeg::Dead() const { return s[1] == nullptr; }
inline void SSubSeg::Kill() {
    s[1] = nullptr;
    v[0] = nullptr;
}
inline unsigned int STriangle::Dead() const { return t[1] == nullptr; }
inline void STriangle::Kill() {
    t[1] = nullptr;
    v[0] = nullptr;
}

inline SOTri::SOTri() : tri(nullptr), orient(0) {}
inline SOTri::SOTri(STriangle *t, unsigned __int64 o) : tri(t), orient(o) {}
inline SOTri::SOTri(STriangle *t) { Decode(t); }
inline unsigned int SOTri::operator!=(const SOTri &o) const { return tri != o.tri || orient != o.orient; }
inline STriangle *SOTri::Encode() const { return (STriangle *)((unsigned __int64)tri | orient); }
inline void SOTri::Decode(STriangle *t) {
    orient = (unsigned __int64)t & 3;
    tri = (STriangle *)((unsigned __int64)t ^ orient);
}
inline SOTri SOTri::Flip() const { return SOTri(tri->t[orient]); }
inline void SOTri::FlipSelf() { Decode(tri->t[orient]); }
inline unsigned __int64 SOTri::NextOrient() const { return (orient + 1) % 3; }
inline unsigned __int64 SOTri::PrevOrient() const { return (orient + 2) % 3; }
inline SOTri SOTri::Next() const { return SOTri(tri, NextOrient()); }
inline void SOTri::NextSelf() { orient = NextOrient(); }
inline SOTri SOTri::Prev() const { return SOTri(tri, PrevOrient()); }
inline void SOTri::PrevSelf() { orient = PrevOrient(); }
inline SOTri SOTri::OrgNext() const { return Prev().Flip(); }
inline void SOTri::OrgNextSelf() {
    PrevSelf();
    FlipSelf();
}
inline SOTri SOTri::OrgPrev() const { return Flip().Next(); }
inline void SOTri::OrgPrevSelf() {
    FlipSelf();
    NextSelf();
}
inline SVertex *SOTri::Org() const { return tri->v[NextOrient()]; }
inline SVertex *SOTri::Dest() const { return tri->v[PrevOrient()]; }
inline SVertex *SOTri::Apex() const { return tri->v[orient]; }
inline void SOTri::SetOrg(SVertex *vert) { tri->v[(orient + 1) % 3] = vert; }
inline void SOTri::SetDest(SVertex *vert) { tri->v[(orient + 2) % 3] = vert; }
inline void SOTri::SetApex(SVertex *vert) { tri->v[orient] = vert; }
inline void SOTri::Infect() { tri->s[0] = (SSubSeg *)((unsigned __int64)tri->s[0] | 2); }
inline void SOTri::Cure() { tri->s[0] = (SSubSeg *)((unsigned __int64)tri->s[0] & ~(unsigned __int64)2); }
inline unsigned int SOTri::Infected() const { return ((unsigned __int64)tri->s[0] & 2) != 0; }
inline void SOTri::Bond(SOTri &a, SOTri &b) {
    a.tri->t[a.orient] = b.Encode();
    b.tri->t[b.orient] = a.Encode();
}

inline SOSub::SOSub() : ss(nullptr), orient(0) {}
inline SOSub::SOSub(SSubSeg *s) { Decode(s); }
inline SSubSeg *SOSub::Encode() const { return (SSubSeg *)((unsigned __int64)ss | orient); }
inline void SOSub::Decode(SSubSeg *s) {
    orient = (unsigned __int64)s & 1;
    ss = (SSubSeg *)((unsigned __int64)s & ~(unsigned __int64)3);
}
inline void SOSub::FlipSelf() { orient = 1 - orient; }
inline SOSub SOSub::Pivot() const { return SOSub(ss->s[orient]); }
inline void SOSub::NextSelf() { Decode(ss->s[1 - orient]); }
inline SVertex *SOSub::Org() const { return ss->v[orient]; }
inline SVertex *SOSub::Dest() const { return ss->v[1 - orient]; }
inline void SOSub::SetOrg(SVertex *vert) { ss->v[orient] = vert; }
inline void SOSub::SetDest(SVertex *vert) { ss->v[1 - orient] = vert; }
inline SVertex *SOSub::SegOrg() const { return ss->v[2 + orient]; }
inline SVertex *SOSub::SegDest() const { return ss->v[3 - orient]; }
inline void SOSub::SetSegOrg(SVertex *vert) { ss->v[2 + orient] = vert; }
inline void SOSub::SetSegDest(SVertex *vert) { ss->v[3 - orient] = vert; }
inline void SOSub::Bond(SOSub &a, SOSub &b) {
    a.ss->s[a.orient] = b.Encode();
    b.ss->s[b.orient] = a.Encode();
}
inline SOSub SOTri::Sub() const { return SOSub(tri->s[orient]); }
static void Bond(SOTri &tri, SOSub &sub) {
    tri.tri->s[tri.orient] = sub.Encode();
    sub.ss->t[sub.orient] = tri.Encode();
}
}}

namespace NRadEngine {
template <class T> NRadGame::SMemoryPool<T>::~SMemoryPool() { Shutdown(); }
}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine {
template <class T> void NRadGame::SMemoryPool<T>::Initialize(CAllocator &alloc, unsigned int itemsperblock)
{
    R14_ASSERT(itemsperblock > 0);
    Shutdown();
    allocator = &alloc;
    nfreeitems = itemsperblock;
    nitemsperblock = itemsperblock;
    nitems = 0;
    nitemsinblock = 0;
    char *mem = (char *)alloc.Alloc(itemsperblock * sizeof(T) + sizeof(SBlock));
    current = (SBlock *)mem;
    current->next = nullptr;
    current->items = (T *)(mem + sizeof(SBlock));
    first = current;
}
}
namespace NRadEngine { namespace NRadGame {
template <class T> inline void SMemoryPool<T>::Shutdown() {
    if (allocator) {
        SBlock *block = first;
        while (block) {
            SBlock *next = block->next;
            allocator->Free(block);
            block = next;
        }
        nfreeitems = 0;
        nitems = 0;
        nitemsinblock = 0;
        nitemsperblock = 0;
        current = nullptr;
        first = nullptr;
        freelist = nullptr;
        allocator = nullptr;
    }
}
}}

namespace NRadEngine {
template <class T> T *NRadGame::SMemoryPool<T>::Alloc()
{
    if (nfreeitems == 0) {
        R14_ASSERT(nitemsinblock == nitemsperblock);
        R14_ASSERT(freelist == 0);
        if (current->next == nullptr) {
            char *mem = (char *)allocator->Alloc(nitemsperblock * sizeof(T) + sizeof(SBlock));
            current->next = (SBlock *)mem;
            current->next->next = nullptr;
            current->next->items = (T *)(mem + sizeof(SBlock));
        }
        current = current->next;
        nfreeitems = nitemsperblock;
        nitemsinblock = 0;
    }
    T *item = nullptr;
    if (freelist != nullptr) {
        item = freelist;
        freelist = ((T **)freelist)[0];
    } else {
        R14_ASSERT(nitemsinblock < nitemsperblock);
        item = &current->items[nitemsinblock];
        ++nitemsinblock;
    }
    ++nitems;
    --nfreeitems;
    return item;
}
}
namespace NRadEngine { namespace NRadGame {

template <class T> inline void SMemoryPool<T>::Free(T *item) {
    ((T **)item)[0] = freelist;
    freelist = item;
    --nitems;
    ++nfreeitems;
}
template <class T> inline T &SMemoryPool<T>::operator[](unsigned __int64 i) const {
    unsigned __int64 blockidx = i / nitemsperblock;
    unsigned __int64 itemidx = i % nitemsperblock;
    SBlock *iter = first;
    while (blockidx-- > 0) {
        R14_ASSERT(iter->next != 0);
        iter = iter->next;
    }
    return iter->items[itemidx];
}

template <class T> struct SMemoryPoolIterator {
    const SMemoryPool<T> &pool;
    unsigned int i;
    unsigned int n;
    SMemoryPoolIterator(const SMemoryPool<T> &p) : pool(p) { First(); }
    void First() {
        i = 0;
        n = pool.nitems;
        if (Valid()) {
            while (pool[i].Dead())
                ++i;
        }
    }
    unsigned int Valid() const { return n > 0; }
    void Next() {
        R14_ASSERT(Valid());
        --n;
        if (Valid()) {
            do {
                ++i;
            } while (pool[i].Dead());
        }
    }
    T &Item() { return pool[i]; }
    T *ItemPtr() const { return &pool[i]; }
};

struct SMesh {
    SMemoryPool<SVertex> vertices;
    SMemoryPool<STriangle> triangles;
    SMemoryPool<SSubSeg> subsegs;
    SMemoryPool<STriangle *> viri;
    float xmin;
    float xmax;
    float ymin;
    float ymax;
    unsigned int samples;
    SPad<4> pad_;
    STriangle dummytri;
    SSubSeg dummysub;
    SOTri recenttri;
    void MakeTriangle(SOTri &);
    void DiscardTriangle(STriangle *);
    void MakeSubSeg(SOSub &);
    void DiscardSubSeg(SSubSeg *);
    void MakeVertex(SVertex *&);
    void DiscardVertex(SVertex *);
    void HullTri(SOTri &);
    void Dissolve(SOTri &);
    void Dissolve(SOSub &);
    void TriSubDissolve(SOTri &);
    void SubTriDissolve(SOSub &);
    void Infect(SOTri &);
};
static_assert(sizeof(SMesh) == 368, "sizeof NRadEngine::NRadGame::SMesh");
static_assert(offsetof(SMesh, samples) == 0xd0, "offsetof NRadEngine::NRadGame::SMesh::samples");
static_assert(offsetof(SMesh, recenttri) == 0x160, "offsetof NRadEngine::NRadGame::SMesh::recenttri");

inline void SMesh::MakeTriangle(SOTri &newotri) {
    newotri.tri = triangles.Alloc();
    newotri.tri->t[0] = &dummytri;
    newotri.tri->t[1] = &dummytri;
    newotri.tri->t[2] = &dummytri;
    newotri.tri->v[0] = nullptr;
    newotri.tri->v[1] = nullptr;
    newotri.tri->v[2] = nullptr;
    newotri.tri->s[0] = &dummysub;
    newotri.tri->s[1] = &dummysub;
    newotri.tri->s[2] = &dummysub;
    newotri.orient = 0;
}
inline void SMesh::DiscardTriangle(STriangle *tri) {
    tri->Kill();
    triangles.Free(tri);
}
inline void SMesh::MakeSubSeg(SOSub &newsubseg) {
    newsubseg.ss = subsegs.Alloc();
    newsubseg.ss->s[0] = &dummysub;
    newsubseg.ss->s[1] = &dummysub;
    newsubseg.ss->v[0] = nullptr;
    newsubseg.ss->v[1] = nullptr;
    newsubseg.ss->v[2] = nullptr;
    newsubseg.ss->v[3] = nullptr;
    newsubseg.ss->t[0] = &dummytri;
    newsubseg.ss->t[1] = &dummytri;
    newsubseg.orient = 0;
}
inline void SMesh::DiscardSubSeg(SSubSeg *subseg) {
    subseg->Kill();
    subsegs.Free(subseg);
}
inline void SMesh::MakeVertex(SVertex *&vertex) {
    vertex = vertices.Alloc();
    vertex->i = 0xffffffff;
    vertex->pad_ = 0;
    vertex->tri = nullptr;
}
inline void SMesh::DiscardVertex(SVertex *vertex) {
    vertex->Kill();
    vertices.Free(vertex);
}
inline void SMesh::HullTri(SOTri &tri) {
    tri.tri = &dummytri;
    tri.orient = 0;
    tri.FlipSelf();
}
inline void SMesh::Dissolve(SOTri &tri) { tri.tri->t[tri.orient] = &dummytri; }
inline void SMesh::Dissolve(SOSub &sub) { sub.ss->s[sub.orient] = &dummysub; }
inline void SMesh::TriSubDissolve(SOTri &tri) { tri.tri->s[tri.orient] = &dummysub; }
inline void SMesh::SubTriDissolve(SOSub &sub) { sub.ss->t[sub.orient] = &dummytri; }
inline void SMesh::Infect(SOTri &tri) {
    tri.Infect();
    STriangle **deadtri = viri.Alloc();
    *deadtri = tri.tri;
}

static float CCW(const SVertex &a, const SVertex &b, const SVertex &c) {
    const float deta = a.r[0] - c.r[0];
    const float detb = a.r[1] - c.r[1];
    const float detc = b.r[0] - c.r[0];
    const float detd = b.r[1] - c.r[1];
    return deta * detd - detb * detc;
}
}}

namespace NRadEngine { namespace NRadGame {
static float InCircle(const SVertex &a, const SVertex &b, const SVertex &c, const SVertex &d)
{
    const float adx = a.r[0] - d.r[0];
    const float bdx = b.r[0] - d.r[0];
    const float cdx = c.r[0] - d.r[0];
    const float ady = a.r[1] - d.r[1];
    const float bdy = b.r[1] - d.r[1];
    const float cdy = c.r[1] - d.r[1];
    const float bdxcdy = bdx * cdy;
    const float cdxbdy = cdx * bdy;
    const float alift = adx * adx + ady * ady;
    const float cdxady = cdx * ady;
    const float adxcdy = adx * cdy;
    const float blift = bdx * bdx + bdy * bdy;
    const float adxbdy = adx * bdy;
    const float bdxady = bdx * ady;
    const float clift = cdx * cdx + cdy * cdy;
    return alift * (bdxcdy - cdxbdy) + blift * (cdxady - adxcdy) + clift * (adxbdy - bdxady);
}
}}

namespace NRadEngine { namespace NRadGame {
static ELocateResult PreciseLocate(SMesh &m, const SVertex &searchpoint, SOTri &searchtri, unsigned int stopatsubseg)
{
    SOTri backtracktri;
    SOSub checkedge;
    SVertex *forg = searchtri.Org();
    SVertex *fdest = searchtri.Dest();
    SVertex *fapex = searchtri.Apex();
    while (1) {
        if (fapex->r[0] == searchpoint.r[0] && fapex->r[1] == searchpoint.r[1]) {
            searchtri.PrevSelf();
            return eOnVertex;
        }
        const float destorient = CCW(*forg, *fapex, searchpoint);
        const float orgorient = CCW(*fapex, *fdest, searchpoint);
        unsigned int moveleft;
        if (destorient > 0.0f) {
            if (orgorient > 0.0f)
                moveleft = (fapex->r[0] - searchpoint.r[0]) * (fdest->r[0] - forg->r[0]) + (fapex->r[1] - searchpoint.r[1]) * (fdest->r[1] - forg->r[1]) > 0.0f;
            else
                moveleft = 1;
        } else {
            if (orgorient > FLT_EPSILON) {
                moveleft = 0;
            } else {
                if (CMath::Abs(destorient) <= FLT_EPSILON) {
                    searchtri.PrevSelf();
                    return eOnEdge;
                }
                if (CMath::Abs(orgorient) <= FLT_EPSILON) {
                    searchtri.NextSelf();
                    return eOnEdge;
                }
                return eInTriangle;
            }
        }
        if (moveleft) {
            backtracktri = searchtri.Prev();
            fdest = fapex;
        } else {
            backtracktri = searchtri.Next();
            forg = fapex;
        }
        searchtri = backtracktri.Flip();
        if (stopatsubseg) {
            checkedge = backtracktri.Sub();
            if (checkedge.ss != &m.dummysub) {
                searchtri = backtracktri;
                return eOutside;
            }
        }
        if (searchtri.tri == &m.dummytri) {
            searchtri = backtracktri;
            return eOutside;
        }
        fapex = searchtri.Apex();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
static ELocateResult Locate(SMesh &m, const SVertex &searchpoint, SOTri &searchtri)
{
    CThreadData<CRandom, 0> rng;
    SOTri sampletri;
    SVertex *torg = searchtri.Org();
    float searchdist = (searchpoint.r[0] - torg->r[0]) * (searchpoint.r[0] - torg->r[0]) + (searchpoint.r[1] - torg->r[1]) * (searchpoint.r[1] - torg->r[1]);
    if (m.recenttri.tri != nullptr && !m.recenttri.tri->Dead()) {
        torg = m.recenttri.Org();
        if (torg->r[0] == searchpoint.r[0] && torg->r[1] == searchpoint.r[1]) {
            searchtri = m.recenttri;
            return eOnVertex;
        }
        const float dist = (searchpoint.r[0] - torg->r[0]) * (searchpoint.r[0] - torg->r[0]) + (searchpoint.r[1] - torg->r[1]) * (searchpoint.r[1] - torg->r[1]);
        if (dist < searchdist) {
            searchtri = m.recenttri;
            searchdist = dist;
        }
    }
    const unsigned __int64 samplefactor = 11;
    while (samplefactor * m.samples * m.samples * m.samples < m.triangles.nitems)
        ++m.samples;
    const unsigned int nblocks = (m.triangles.nitems + m.triangles.nitemsperblock - 1) / m.triangles.nitemsperblock;
    const unsigned int samplesperblock = (m.samples + nblocks - 1) / nblocks;
    unsigned int samplesleft = samplesperblock;
    unsigned int totalsamplesleft = m.samples;
    unsigned int population = m.triangles.nitemsinblock;
    unsigned int totalpopulation = m.triangles.nitems;
    SMemoryPool<STriangle>::SBlock *sampleblock = m.triangles.first;
    while (totalsamplesleft > 0) {
        if (population > totalpopulation)
            population = totalpopulation;
        do {
            sampletri.tri = &sampleblock->items[rng->dice_(population)];
            if (!sampletri.tri->Dead()) {
                torg = sampletri.Org();
                const float dist = (searchpoint.r[0] - torg->r[0]) * (searchpoint.r[0] - torg->r[0]) + (searchpoint.r[1] - torg->r[1]) * (searchpoint.r[1] - torg->r[1]);
                if (dist < searchdist) {
                    searchtri = sampletri;
                    searchdist = dist;
                }
            }
            --samplesleft;
            --totalsamplesleft;
        } while (samplesleft > 0 && totalsamplesleft > 0);
        if (totalsamplesleft > 0) {
            sampleblock = sampleblock->next;
            samplesleft = samplesperblock;
            totalpopulation -= population;
            population = m.triangles.nitemsperblock;
        }
    }
    torg = searchtri.Org();
    SVertex *tdest = searchtri.Dest();
    if (torg->r[0] == searchpoint.r[0] && torg->r[1] == searchpoint.r[1])
        return eOnVertex;
    if (tdest->r[0] == searchpoint.r[0] && tdest->r[1] == searchpoint.r[1]) {
        searchtri.NextSelf();
        return eOnVertex;
    }
    const float ahead = CCW(*torg, *tdest, searchpoint);
    if (ahead < -FLT_EPSILON) {
        searchtri.FlipSelf();
    } else if (ahead <= FLT_EPSILON) {
        if ((searchpoint.r[0] > torg->r[0]) == (tdest->r[0] > searchpoint.r[0]) && (searchpoint.r[1] > torg->r[1]) == (tdest->r[1] > searchpoint.r[1]))
            return eOnEdge;
    }
    return PreciseLocate(m, searchpoint, searchtri, 0);
}
}}

namespace NRadEngine { namespace NRadGame {
static void Merge(SMesh &m, SOTri &farleft, SOTri &innerleft, SOTri &innerright, SOTri &farright, unsigned int axis)
{
    SOTri leftcand, rightcand;
    SOTri baseedge;
    SOTri nextedge;
    SOTri sidecasing, topcasing, outercasing;
    SOTri checkedge;
    SVertex *innerleftdest = innerleft.Dest();
    SVertex *innerleftapex = innerleft.Apex();
    SVertex *innerrightorg = innerright.Org();
    SVertex *innerrightapex = innerright.Apex();
    unsigned int atbottom;
    do {
        atbottom = 1;
        if (CCW(*innerleftdest, *innerleftapex, *innerrightorg) > FLT_EPSILON) {
            innerleft.PrevSelf();
            innerleft.FlipSelf();
            innerleftdest = innerleftapex;
            innerleftapex = innerleft.Apex();
            atbottom = 0;
        }
        if (CCW(*innerrightapex, *innerrightorg, *innerleftdest) > FLT_EPSILON) {
            innerright.NextSelf();
            innerright.FlipSelf();
            innerrightorg = innerrightapex;
            innerrightapex = innerright.Apex();
            atbottom = 0;
        }
    } while (!atbottom);
    leftcand = innerleft.Flip();
    rightcand = innerright.Flip();
    m.MakeTriangle(baseedge);
    SOTri::Bond(baseedge, innerleft);
    baseedge.NextSelf();
    SOTri::Bond(baseedge, innerright);
    baseedge.NextSelf();
    baseedge.SetOrg(innerrightorg);
    baseedge.SetDest(innerleftdest);
    SVertex *farleftpt = farleft.Org();
    if (innerleftdest == farleftpt)
        farleft = baseedge.Next();
    SVertex *farrightpt = farright.Dest();
    if (innerrightorg == farrightpt)
        farright = baseedge.Prev();
    SVertex *lowerleft = innerleftdest;
    SVertex *lowerright = innerrightorg;
    SVertex *upperleft = leftcand.Apex();
    SVertex *upperright = rightcand.Apex();
    while (1) {
        const unsigned int leftfinished = CCW(*upperleft, *lowerleft, *lowerright) <= FLT_EPSILON;
        const unsigned int rightfinished = CCW(*upperright, *lowerleft, *lowerright) <= FLT_EPSILON;
        if (leftfinished && rightfinished) {
            m.MakeTriangle(nextedge);
            nextedge.SetOrg(lowerleft);
            nextedge.SetDest(lowerright);
            SOTri::Bond(nextedge, baseedge);
            nextedge.NextSelf();
            SOTri::Bond(nextedge, rightcand);
            nextedge.NextSelf();
            SOTri::Bond(nextedge, leftcand);
            return;
        }
        if (!leftfinished) {
            nextedge = leftcand.Prev();
            nextedge.FlipSelf();
            SVertex *nextapex = nextedge.Apex();
            if (nextapex != nullptr) {
                unsigned int badedge = InCircle(*lowerleft, *lowerright, *upperleft, *nextapex) > FLT_EPSILON;
                while (badedge) {
                    nextedge.NextSelf();
                    topcasing = nextedge.Flip();
                    nextedge.NextSelf();
                    sidecasing = nextedge.Flip();
                    SOTri::Bond(nextedge, topcasing);
                    SOTri::Bond(leftcand, sidecasing);
                    leftcand.NextSelf();
                    outercasing = leftcand.Flip();
                    nextedge.PrevSelf();
                    SOTri::Bond(nextedge, outercasing);
                    leftcand.SetOrg(lowerleft);
                    leftcand.SetDest(nullptr);
                    leftcand.SetApex(nextapex);
                    nextedge.SetOrg(nullptr);
                    nextedge.SetDest(upperleft);
                    nextedge.SetApex(nextapex);
                    upperleft = nextapex;
                    nextedge = sidecasing;
                    nextapex = nextedge.Apex();
                    if (nextapex != nullptr)
                        badedge = InCircle(*lowerleft, *lowerright, *upperleft, *nextapex) > FLT_EPSILON;
                    else
                        badedge = 0;
                }
            }
        }
        if (!rightfinished) {
            nextedge = rightcand.Next();
            nextedge.FlipSelf();
            SVertex *nextapex = nextedge.Apex();
            if (nextapex != nullptr) {
                unsigned int badedge = InCircle(*lowerleft, *lowerright, *upperright, *nextapex) > FLT_EPSILON;
                while (badedge) {
                    nextedge.PrevSelf();
                    topcasing = nextedge.Flip();
                    nextedge.PrevSelf();
                    sidecasing = nextedge.Flip();
                    SOTri::Bond(nextedge, topcasing);
                    SOTri::Bond(rightcand, sidecasing);
                    rightcand.PrevSelf();
                    outercasing = rightcand.Flip();
                    nextedge.NextSelf();
                    SOTri::Bond(nextedge, outercasing);
                    rightcand.SetOrg(nullptr);
                    rightcand.SetDest(lowerright);
                    rightcand.SetApex(nextapex);
                    nextedge.SetOrg(upperright);
                    nextedge.SetDest(nullptr);
                    nextedge.SetApex(nextapex);
                    upperright = nextapex;
                    nextedge = sidecasing;
                    nextapex = nextedge.Apex();
                    if (nextapex != nullptr)
                        badedge = InCircle(*lowerleft, *lowerright, *upperright, *nextapex) > FLT_EPSILON;
                    else
                        badedge = 0;
                }
            }
        }
        if (leftfinished || (!rightfinished && InCircle(*upperleft, *lowerleft, *lowerright, *upperright) > FLT_EPSILON)) {
            SOTri::Bond(baseedge, rightcand);
            baseedge = rightcand.Prev();
            baseedge.SetDest(lowerleft);
            lowerright = upperright;
            rightcand = baseedge.Flip();
            upperright = rightcand.Apex();
        } else {
            SOTri::Bond(baseedge, leftcand);
            baseedge = leftcand.Next();
            baseedge.SetOrg(lowerright);
            lowerleft = upperleft;
            leftcand = baseedge.Flip();
            upperleft = leftcand.Apex();
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
static void DivideAndConquer(SMesh &m, SVertex **sortarray, unsigned int vertices, unsigned int axis, SOTri &farleft, SOTri &farright)
{
    SOTri midtri, tri1, tri2, tri3;
    SOTri innerleft, innerright;
    if (vertices == 2) {
        m.MakeTriangle(farleft);
        farleft.SetOrg(sortarray[0]);
        farleft.SetDest(sortarray[1]);
        m.MakeTriangle(farright);
        farright.SetOrg(sortarray[1]);
        farright.SetDest(sortarray[0]);
        SOTri::Bond(farleft, farright);
        farleft.PrevSelf();
        farright.NextSelf();
        SOTri::Bond(farleft, farright);
        farleft.PrevSelf();
        farright.NextSelf();
        SOTri::Bond(farleft, farright);
        farleft = farright.Prev();
        return;
    } else if (vertices == 3) {
        m.MakeTriangle(midtri);
        m.MakeTriangle(tri1);
        m.MakeTriangle(tri2);
        m.MakeTriangle(tri3);
        const float area = CCW(*sortarray[0], *sortarray[1], *sortarray[2]);
        if (CMath::Abs(area) <= FLT_EPSILON) {
            midtri.SetOrg(sortarray[0]);
            midtri.SetDest(sortarray[1]);
            tri1.SetOrg(sortarray[1]);
            tri1.SetDest(sortarray[0]);
            tri2.SetOrg(sortarray[2]);
            tri2.SetDest(sortarray[1]);
            tri3.SetOrg(sortarray[1]);
            tri3.SetDest(sortarray[2]);
            SOTri::Bond(midtri, tri1);
            SOTri::Bond(tri2, tri3);
            midtri.NextSelf();
            tri1.PrevSelf();
            tri2.NextSelf();
            tri3.PrevSelf();
            SOTri::Bond(midtri, tri3);
            SOTri::Bond(tri1, tri2);
            midtri.NextSelf();
            tri1.PrevSelf();
            tri2.NextSelf();
            tri3.PrevSelf();
            SOTri::Bond(midtri, tri1);
            SOTri::Bond(tri2, tri3);
            farleft = tri1;
            farright = tri2;
        } else {
            midtri.SetOrg(sortarray[0]);
            tri1.SetDest(sortarray[0]);
            tri3.SetOrg(sortarray[0]);
            if (area > 0.0f) {
                midtri.SetDest(sortarray[1]);
                tri1.SetOrg(sortarray[1]);
                tri2.SetDest(sortarray[1]);
                midtri.SetApex(sortarray[2]);
                tri2.SetOrg(sortarray[2]);
                tri3.SetDest(sortarray[2]);
            } else {
                midtri.SetDest(sortarray[2]);
                tri1.SetOrg(sortarray[2]);
                tri2.SetDest(sortarray[2]);
                midtri.SetApex(sortarray[1]);
                tri2.SetOrg(sortarray[1]);
                tri3.SetDest(sortarray[1]);
            }
            SOTri::Bond(midtri, tri1);
            midtri.NextSelf();
            SOTri::Bond(midtri, tri2);
            midtri.NextSelf();
            SOTri::Bond(midtri, tri3);
            tri1.PrevSelf();
            tri2.NextSelf();
            SOTri::Bond(tri1, tri2);
            tri1.PrevSelf();
            tri3.PrevSelf();
            SOTri::Bond(tri1, tri3);
            tri2.NextSelf();
            tri3.PrevSelf();
            SOTri::Bond(tri2, tri3);
            farleft = tri1;
            farright = area > 0.0f ? tri2 : farleft.Next();
        }
        return;
    } else {
        const unsigned int divider = vertices >> 1;
        DivideAndConquer(m, sortarray, divider, 1 - axis, farleft, innerleft);
        DivideAndConquer(m, &sortarray[divider], vertices - divider, 1 - axis, innerright, farright);
        Merge(m, farleft, innerleft, innerright, farright, axis);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
static void GhostBusters(SMesh &m, SOTri &startghost)
{
    SOTri dissolvetri;
    SOTri deadtri;
    dissolvetri = startghost;
    do {
        deadtri = dissolvetri.Next();
        dissolvetri.PrevSelf();
        dissolvetri.FlipSelf();
        m.Dissolve(dissolvetri);
        dissolvetri = deadtri.Flip();
        m.DiscardTriangle(deadtri.tri);
    } while (dissolvetri != startghost);
}
}}

namespace NRadEngine { namespace NRadGame {
static int DivideAndConquerDelaunay(SMesh &m)
{
    SOTri hullleft, hullright;
    SOTri searchedge;
    SVertex **sortarray = (SVertex **)CMemoryContext::Current().Alloc(m.vertices.nitems * sizeof(SVertex *));
    unsigned int nvertices = 0;
    for (SMemoryPoolIterator<SVertex> it(m.vertices); it.Valid(); it.Next())
        sortarray[nvertices++] = it.ItemPtr();
    auto comparefn = [](const SVertex *a, const SVertex *b) -> __int64 {
        __int64 cmp = (a->r[0] > b->r[0]) - (a->r[0] < b->r[0]);
        if (cmp == 0)
            cmp = (a->r[1] > b->r[1]) - (a->r[1] < b->r[1]);
        return cmp;
    };
    Sort<decltype(comparefn), SVertex *>(sortarray, nvertices, comparefn);
    for (unsigned int i = 0, j = 1; j < nvertices; ++i, ++j) {
        if (sortarray[i]->r[0] == sortarray[j]->r[0] && sortarray[i]->r[1] == sortarray[j]->r[1])
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(0x55f, 0x560), RAD_SYM("RAD:CODE ERROR"),
                                              "Duplicate vertices at (%.12g, %.12g)", sortarray[i]->r[0], sortarray[i]->r[1]);
    }
    DivideAndConquer(m, sortarray, nvertices, 0, hullleft, hullright);
    CMemoryContext::Current().Free(sortarray);
    searchedge = hullleft.Prev();
    searchedge.FlipSelf();
    m.dummytri.t[0] = searchedge.Encode();
    GhostBusters(m, hullleft);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
static int Delaunay(SMesh &m)
{
    m.triangles.Initialize(CMemoryContext::System(), 4092);
    m.subsegs.Initialize(CMemoryContext::System(), 508);
    m.dummytri.t[0] = &m.dummytri;
    m.dummytri.t[1] = &m.dummytri;
    m.dummytri.t[2] = &m.dummytri;
    m.dummytri.v[0] = nullptr;
    m.dummytri.v[1] = nullptr;
    m.dummytri.v[2] = nullptr;
    m.dummysub.s[0] = &m.dummysub;
    m.dummysub.s[1] = &m.dummysub;
    m.dummysub.v[0] = nullptr;
    m.dummysub.v[1] = nullptr;
    m.dummysub.v[2] = nullptr;
    m.dummysub.v[3] = nullptr;
    m.dummysub.t[0] = &m.dummytri;
    m.dummysub.t[1] = &m.dummytri;
    m.dummytri.s[0] = &m.dummysub;
    m.dummytri.s[1] = &m.dummysub;
    m.dummytri.s[2] = &m.dummysub;
    return DivideAndConquerDelaunay(m);
}
}}

namespace NRadEngine { namespace NRadGame {
static int FindDirection(SMesh &m, SOTri &searchtri, const SVertex &searchpoint, EFindDirectionResult &result)
{
    SOTri checktri;
    SVertex *startvertex = searchtri.Org();
    SVertex *rightvertex = searchtri.Dest();
    SVertex *leftvertex = searchtri.Apex();
    float leftccw = CCW(searchpoint, *startvertex, *leftvertex);
    unsigned int leftflag = leftccw > FLT_EPSILON;
    float rightccw = CCW(*startvertex, searchpoint, *rightvertex);
    unsigned int rightflag = rightccw > FLT_EPSILON;
    if (leftflag && rightflag) {
        checktri = searchtri.OrgNext();
        if (checktri.tri == &m.dummytri)
            leftflag = 0;
        else
            rightflag = 0;
    }
    while (leftflag) {
        searchtri.OrgNextSelf();
        if (searchtri.tri == &m.dummytri)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(0x5bd, 0x5be), RAD_SYM("RAD:CODE ERROR"),
                                              "Failed to find a triangle leading from (%.12g, %.12g) to (%.12g, %.12g)", startvertex->r[0], startvertex->r[1],
                                              searchpoint.r[0], searchpoint.r[1]);
        leftvertex = searchtri.Apex();
        rightccw = leftccw;
        leftccw = CCW(searchpoint, *startvertex, *leftvertex);
        leftflag = leftccw > FLT_EPSILON;
    }
    while (rightflag) {
        searchtri.OrgPrevSelf();
        if (searchtri.tri == &m.dummytri)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(0x5ca, 0x5cb), RAD_SYM("RAD:CODE ERROR"),
                                              "Failed to find a triangle leading from (%.12g, %.12g) to (%.12g, %.12g)", startvertex->r[0], startvertex->r[1],
                                              searchpoint.r[0], searchpoint.r[1]);
        rightvertex = searchtri.Dest();
        leftccw = rightccw;
        rightccw = CCW(*startvertex, searchpoint, *rightvertex);
        rightflag = rightccw > FLT_EPSILON;
    }
    if (CMath::Abs(leftccw) <= FLT_EPSILON)
        result = eLeftCollinear;
    else if (CMath::Abs(rightccw) <= FLT_EPSILON)
        result = eRightCollinear;
    else
        result = eWithin;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
static void EdgeFlip(SMesh &m, SOTri &flipedge)
{
    SOTri botleft, botright;
    SOTri topleft, topright;
    SOTri top;
    SOTri botlcasing, botrcasing;
    SOTri toplcasing, toprcasing;
    SOSub botlsubseg, botrsubseg;
    SOSub toplsubseg, toprsubseg;
    SVertex *rightvertex = flipedge.Org();
    SVertex *leftvertex = flipedge.Dest();
    SVertex *botvertex = flipedge.Apex();
    top = flipedge.Flip();
    SVertex *topvertex = top.Apex();
    topleft = top.Prev();
    toplcasing = topleft.Flip();
    topright = top.Next();
    toprcasing = topright.Flip();
    botleft = flipedge.Next();
    botlcasing = botleft.Flip();
    botright = flipedge.Prev();
    botrcasing = botright.Flip();
    SOTri::Bond(topleft, botlcasing);
    SOTri::Bond(botleft, botrcasing);
    SOTri::Bond(botright, toprcasing);
    SOTri::Bond(topright, toplcasing);
    toplsubseg = topleft.Sub();
    botlsubseg = botleft.Sub();
    botrsubseg = botright.Sub();
    toprsubseg = topright.Sub();
    if (toplsubseg.ss == &m.dummysub)
        m.TriSubDissolve(topright);
    else
        Bond(topright, toplsubseg);
    if (botlsubseg.ss == &m.dummysub)
        m.TriSubDissolve(topleft);
    else
        Bond(topleft, botlsubseg);
    if (botrsubseg.ss == &m.dummysub)
        m.TriSubDissolve(botleft);
    else
        Bond(botleft, botrsubseg);
    if (toprsubseg.ss == &m.dummysub)
        m.TriSubDissolve(botright);
    else
        Bond(botright, toprsubseg);
    flipedge.SetOrg(topvertex);
    flipedge.SetDest(botvertex);
    flipedge.SetApex(rightvertex);
    top.SetOrg(botvertex);
    top.SetDest(topvertex);
    top.SetApex(leftvertex);
}
}}

namespace NRadEngine { namespace NRadGame {
static void InsertSubSeg(SMesh &m, SOTri &tri)
{
    SOTri oppotri;
    SOSub newsubseg;
    SVertex *triorg = tri.Org();
    SVertex *tridest = tri.Dest();
    newsubseg = tri.Sub();
    if (newsubseg.ss == &m.dummysub) {
        m.MakeSubSeg(newsubseg);
        newsubseg.SetOrg(tridest);
        newsubseg.SetDest(triorg);
        newsubseg.SetSegOrg(tridest);
        newsubseg.SetSegDest(triorg);
        Bond(tri, newsubseg);
        oppotri = tri.Flip();
        newsubseg.FlipSelf();
        Bond(oppotri, newsubseg);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
static void InsertVertex(SMesh &m, SVertex &newvertex, SOTri &searchtri, SOSub &splitseg)
{
    SOTri horiz;
    SOTri top;
    SOTri botleft, botright;
    SOTri topleft, topright;
    SOTri newbotleft, newbotright;
    SOTri newtopright;
    SOTri botlcasing, botrcasing;
    SOTri toplcasing, toprcasing;
    SOTri testtri;
    SOSub botlsubseg, botrsubseg;
    SOSub toplsubseg, toprsubseg;
    SOSub brokensubseg;
    SOSub checksubseg;
    SOSub rightsubseg;
    SOSub newsubseg;
    horiz = searchtri;
    botright = horiz.Prev();
    botrcasing = botright.Flip();
    topright = horiz.Flip();
    const unsigned int mirror = topright.tri != &m.dummytri;
    if (mirror) {
        topright.NextSelf();
        toprcasing = topright.Flip();
        m.MakeTriangle(newtopright);
    }
    m.MakeTriangle(newbotright);
    SVertex *rightvertex = horiz.Org();
    SVertex *leftvertex = horiz.Dest();
    SVertex *botvertex = horiz.Apex();
    newbotright.SetOrg(botvertex);
    newbotright.SetDest(rightvertex);
    newbotright.SetApex(&newvertex);
    horiz.SetOrg(&newvertex);
    if (mirror) {
        SVertex *topvertex = topright.Dest();
        newtopright.SetOrg(rightvertex);
        newtopright.SetDest(topvertex);
        newtopright.SetApex(&newvertex);
        topright.SetOrg(&newvertex);
    }
    botrsubseg = botright.Sub();
    if (botrsubseg.ss != &m.dummysub) {
        m.TriSubDissolve(botright);
        Bond(newbotright, botrsubseg);
    }
    if (mirror) {
        toprsubseg = topright.Sub();
        if (toprsubseg.ss != &m.dummysub) {
            m.TriSubDissolve(topright);
            Bond(newtopright, toprsubseg);
        }
    }
    SOTri::Bond(newbotright, botrcasing);
    newbotright.PrevSelf();
    SOTri::Bond(newbotright, botright);
    newbotright.PrevSelf();
    if (mirror) {
        SOTri::Bond(newtopright, toprcasing);
        newtopright.NextSelf();
        SOTri::Bond(newtopright, topright);
        newtopright.NextSelf();
        SOTri::Bond(newtopright, newbotright);
    }
    splitseg.SetDest(&newvertex);
    SVertex *segmentorg = splitseg.SegOrg();
    SVertex *segmentdest = splitseg.SegDest();
    splitseg.FlipSelf();
    rightsubseg = splitseg.Pivot();
    InsertSubSeg(m, newbotright);
    newsubseg = newbotright.Sub();
    newsubseg.SetSegOrg(segmentorg);
    newsubseg.SetSegDest(segmentdest);
    SOSub::Bond(splitseg, newsubseg);
    newsubseg.FlipSelf();
    SOSub::Bond(newsubseg, rightsubseg);
    splitseg.FlipSelf();
    horiz.NextSelf();
    SVertex *first = horiz.Org();
    rightvertex = first;
    leftvertex = horiz.Dest();
    while (1) {
        unsigned int doflip = 1;
        checksubseg = horiz.Sub();
        if (checksubseg.ss != &m.dummysub)
            doflip = 0;
        if (doflip) {
            top = horiz.Flip();
            if (top.tri == &m.dummytri) {
                doflip = 0;
            } else {
                SVertex *farvertex = top.Apex();
                doflip = InCircle(*leftvertex, newvertex, *rightvertex, *farvertex) > FLT_EPSILON;
                if (doflip) {
                    horiz.SetApex(&newvertex);
                    EdgeFlip(m, horiz);
                    horiz.PrevSelf();
                    leftvertex = farvertex;
                }
            }
        }
        if (!doflip) {
            horiz.NextSelf();
            testtri = horiz.Flip();
            if (leftvertex == first || testtri.tri == &m.dummytri) {
                searchtri = horiz.Next();
                m.recenttri = horiz.Next();
                return;
            }
            horiz = testtri.Next();
            rightvertex = leftvertex;
            leftvertex = horiz.Dest();
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
static int SegmentIntersection(SMesh &m, SOTri &splittri, SOSub &splitsubseg, const SVertex &endpoint2)
{
    SOSub opposubseg;
    SVertex *endpoint1 = splittri.Apex();
    SVertex *torg = splittri.Org();
    SVertex *tdest = splittri.Dest();
    const float tx = tdest->r[0] - torg->r[0];
    const float ty = tdest->r[1] - torg->r[1];
    const float ex = endpoint2.r[0] - endpoint1->r[0];
    const float ey = endpoint2.r[1] - endpoint1->r[1];
    const float etx = torg->r[0] - endpoint2.r[0];
    const float ety = torg->r[1] - endpoint2.r[1];
    const float denom = ty * ex - tx * ey;
    if (denom == 0.0f)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(0x6f0, 0x6f1), RAD_SYM("RAD:CODE ERROR"),
                                          "Attempt to find the intersection of parallel segments");
    const float split = (ey * etx - ex * ety) / denom;
    SVertex *newvertex;
    m.MakeVertex(newvertex);
    for (unsigned __int64 i = 0; i < 2; ++i)
        newvertex->r[i] = torg->r[i] + split * (tdest->r[i] - torg->r[i]);
    InsertVertex(m, *newvertex, splittri, splitsubseg);
    newvertex->tri = splittri.Encode();
    splitsubseg.FlipSelf();
    opposubseg = splitsubseg.Pivot();
    m.Dissolve(splitsubseg);
    m.Dissolve(opposubseg);
    do {
        splitsubseg.SetSegOrg(newvertex);
        splitsubseg.NextSelf();
    } while (splitsubseg.ss != &m.dummysub);
    do {
        opposubseg.SetSegOrg(newvertex);
        opposubseg.NextSelf();
    } while (opposubseg.ss != &m.dummysub);
    EFindDirectionResult collinear;
    RAD_RETURN_ON_ERROR(FindDirection(m, splittri, *endpoint1, collinear));
    SVertex *rightvertex = splittri.Dest();
    SVertex *leftvertex = splittri.Apex();
    if (leftvertex->r[0] == endpoint1->r[0] && leftvertex->r[1] == endpoint1->r[1])
        splittri.OrgNextSelf();
    else if (rightvertex->r[0] != endpoint1->r[0] || rightvertex->r[1] != endpoint1->r[1])
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(0x713, 0x714), RAD_SYM("RAD:CODE ERROR"), "Uh-oh Spaghetti-O's");
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
static int ScoutSegment(SMesh &m, SOTri &searchtri, const SVertex &endpoint2, unsigned int &result)
{
    SOTri crosstri;
    SOSub crosssubseg;
    EFindDirectionResult collinear;
    RAD_RETURN_ON_ERROR(FindDirection(m, searchtri, endpoint2, collinear));
    SVertex *rightvertex = searchtri.Dest();
    SVertex *leftvertex = searchtri.Apex();
    if ((leftvertex->r[0] == endpoint2.r[0] && leftvertex->r[1] == endpoint2.r[1]) || (rightvertex->r[0] == endpoint2.r[0] && rightvertex->r[1] == endpoint2.r[1])) {
        if (leftvertex->r[0] == endpoint2.r[0] && leftvertex->r[1] == endpoint2.r[1])
            searchtri.PrevSelf();
        InsertSubSeg(m, searchtri);
        result = 1;
        return 0;
    } else if (collinear == eLeftCollinear) {
        searchtri.PrevSelf();
        InsertSubSeg(m, searchtri);
        RAD_RETURN_ON_ERROR(ScoutSegment(m, searchtri, endpoint2, result));
        return 0;
    } else if (collinear == eRightCollinear) {
        InsertSubSeg(m, searchtri);
        searchtri.NextSelf();
        RAD_RETURN_ON_ERROR(ScoutSegment(m, searchtri, endpoint2, result));
        return 0;
    } else {
        crosstri = searchtri.Next();
        crosssubseg = crosstri.Sub();
        if (crosssubseg.ss == &m.dummysub) {
            result = 0;
            return 0;
        } else {
            RAD_RETURN_ON_ERROR(SegmentIntersection(m, crosstri, crosssubseg, endpoint2));
            searchtri = crosstri;
            InsertSubSeg(m, searchtri);
            RAD_RETURN_ON_ERROR(ScoutSegment(m, searchtri, endpoint2, result));
            return 0;
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
static void Fixup(SMesh &m, SOTri &fixuptri, unsigned int leftside)
{
    SOTri neartri;
    SOTri fartri;
    SOSub faredge;
    neartri = fixuptri.Next();
    fartri = neartri.Flip();
    if (fartri.tri == &m.dummytri)
        return;
    faredge = neartri.Sub();
    if (faredge.ss != &m.dummysub)
        return;
    SVertex *nearvertex = neartri.Apex();
    SVertex *leftvertex = neartri.Org();
    SVertex *rightvertex = neartri.Dest();
    SVertex *farvertex = fartri.Apex();
    if (leftside) {
        if (CCW(*nearvertex, *leftvertex, *farvertex) <= FLT_EPSILON)
            return;
    } else {
        if (CCW(*farvertex, *rightvertex, *nearvertex) <= FLT_EPSILON)
            return;
    }
    if (CCW(*rightvertex, *leftvertex, *farvertex) > FLT_EPSILON) {
        if (InCircle(*leftvertex, *farvertex, *rightvertex, *nearvertex) <= FLT_EPSILON)
            return;
    }
    EdgeFlip(m, neartri);
    fixuptri.PrevSelf();
    Fixup(m, fixuptri, leftside);
    Fixup(m, fartri, leftside);
}
}}

namespace NRadEngine { namespace NRadGame {
static int ForceInsertSegment(SMesh &m, const SOTri &starttri, const SVertex &endpoint2)
{
    SOTri fixuptri, fixuptri2;
    SOSub crosssubseg;
    SVertex *endpoint1 = starttri.Org();
    fixuptri = starttri.Next();
    EdgeFlip(m, fixuptri);
    unsigned int collision = 0;
    unsigned int done = 0;
    do {
        SVertex *farvertex = fixuptri.Org();
        if (farvertex->r[0] == endpoint2.r[0] && farvertex->r[1] == endpoint2.r[1]) {
            fixuptri2 = fixuptri.OrgPrev();
            Fixup(m, fixuptri, 0);
            Fixup(m, fixuptri2, 1);
            done = 1;
        } else {
            const float area = CCW(*endpoint1, endpoint2, *farvertex);
            if (CMath::Abs(area) <= FLT_EPSILON) {
                collision = 1;
                fixuptri2 = fixuptri.OrgPrev();
                Fixup(m, fixuptri, 0);
                Fixup(m, fixuptri2, 1);
                done = 1;
            } else {
                if (area > 0.0) {
                    fixuptri2 = fixuptri.OrgPrev();
                    Fixup(m, fixuptri2, 1);
                    fixuptri.PrevSelf();
                } else {
                    Fixup(m, fixuptri, 0);
                    fixuptri.OrgPrevSelf();
                }
                crosssubseg = fixuptri.Sub();
                if (crosssubseg.ss == &m.dummysub) {
                    EdgeFlip(m, fixuptri);
                } else {
                    collision = 1;
                    RAD_RETURN_ON_ERROR(SegmentIntersection(m, fixuptri, crosssubseg, endpoint2));
                    done = 1;
                }
            }
        }
    } while (!done);
    InsertSubSeg(m, fixuptri);
    if (collision) {
        unsigned int scout;
        RAD_RETURN_ON_ERROR(ScoutSegment(m, fixuptri, endpoint2, scout));
        if (!scout)
            RAD_RETURN_ON_ERROR(ForceInsertSegment(m, fixuptri, endpoint2));
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
static int InsertSegment(SMesh &m, const SVertex *endpoint1, const SVertex *endpoint2)
{
    SOTri searchtri1, searchtri2;
    unsigned int scout;
    SVertex *checkvertex = nullptr;
    STriangle *encodedtri = endpoint1->tri;
    searchtri1.Decode(encodedtri);
    checkvertex = searchtri1.Org();
    if (checkvertex != endpoint1) {
        m.HullTri(searchtri1);
        if (Locate(m, *endpoint1, searchtri1) != eOnVertex)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(0x7f7, 0x7f8), RAD_SYM("RAD:CODE ERROR"),
                                              "Failed to locate vertex (%.12g, %.12g) in the triangulation", endpoint1->r[0], endpoint1->r[1]);
    }
    m.recenttri = searchtri1;
    RAD_RETURN_ON_ERROR(ScoutSegment(m, searchtri1, *endpoint2, scout));
    if (scout)
        return 0;
    endpoint1 = searchtri1.Org();
    checkvertex = nullptr;
    encodedtri = endpoint2->tri;
    searchtri2.Decode(encodedtri);
    checkvertex = searchtri2.Org();
    if (checkvertex != endpoint2) {
        m.HullTri(searchtri2);
        if (Locate(m, *endpoint2, searchtri2) != eOnVertex)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(0x80e, 0x80f), RAD_SYM("RAD:CODE ERROR"),
                                              "Failed to locate vertex (%.12g, %.12g) in triangulation", endpoint2->r[0], endpoint2->r[1]);
    }
    m.recenttri = searchtri2;
    RAD_RETURN_ON_ERROR(ScoutSegment(m, searchtri2, *endpoint1, scout));
    if (scout)
        return 0;
    endpoint2 = searchtri2.Org();
    return ForceInsertSegment(m, searchtri1, *endpoint2);
}
}}

namespace NRadEngine { namespace NRadGame {
static int InsertSegments(SMesh &m, const CTable<C2iVector> &segments)
{
    if (segments.Used() > 0) {
        SOTri otri;
        for (SMemoryPoolIterator<STriangle> it(m.triangles); it.Valid(); it.Next()) {
            otri.tri = it.ItemPtr();
            for (otri.orient = 0; otri.orient < 3; ++otri.orient)
                otri.Org()->tri = otri.Encode();
        }
        for (unsigned __int64 i = 0; i < segments.Used(); ++i) {
            const C2iVector &segment = segments[i];
            const SVertex &endpoint1 = m.vertices[segment[0]];
            const SVertex &endpoint2 = m.vertices[segment[1]];
            RAD_RETURN_ON_ERROR(InsertSegment(m, &endpoint1, &endpoint2));
        }
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
static void CarveHoles(SMesh &m, const CTable<C2Vector> &holes)
{
    SOTri searchtri;
    SOTri hulltri;
    SOTri nexttri;
    SOTri starttri;
    SOTri testtri;
    SOTri neighbor;
    SOSub hullsubseg;
    SOSub neighborsubseg;
    m.viri.Initialize(CMemoryContext::System(), 1020);
    m.HullTri(hulltri);
    starttri = hulltri;
    do {
        if (!hulltri.Infected()) {
            hullsubseg = hulltri.Sub();
            if (hullsubseg.ss == &m.dummysub)
                m.Infect(hulltri);
        }
        hulltri.NextSelf();
        nexttri = hulltri.OrgPrev();
        while (nexttri.tri != &m.dummytri) {
            hulltri = nexttri;
            nexttri = hulltri.OrgPrev();
        }
    } while (hulltri != starttri);
    for (unsigned __int64 i = 0; i < holes.Used(); ++i) {
        SVertex hole;
        hole.r[0] = holes[i].x;
        hole.r[1] = holes[i].y;
        if (m.xmin <= hole.r[0] && m.xmax >= hole.r[0] && m.ymin <= hole.r[1] && m.ymax >= hole.r[1]) {
            m.HullTri(searchtri);
            if (CCW(*searchtri.Org(), *searchtri.Dest(), hole) > FLT_EPSILON) {
                const ELocateResult intersect = Locate(m, hole, searchtri);
                if (intersect != eOutside && !searchtri.Infected())
                    m.Infect(searchtri);
            }
        }
    }
    for (unsigned __int64 i = 0; i < m.viri.nitems; ++i) {
        testtri.tri = m.viri[i];
        testtri.Cure();
        for (testtri.orient = 0; testtri.orient < 3; ++testtri.orient) {
            neighbor = testtri.Flip();
            neighborsubseg = testtri.Sub();
            if (neighbor.tri == &m.dummytri || neighbor.Infected()) {
                if (neighborsubseg.ss != &m.dummysub) {
                    m.DiscardSubSeg(neighborsubseg.ss);
                    if (neighbor.tri != &m.dummytri) {
                        neighbor.Cure();
                        m.TriSubDissolve(neighbor);
                        neighbor.Infect();
                    }
                }
            } else {
                if (neighborsubseg.ss == &m.dummysub)
                    m.Infect(neighbor);
                else
                    m.SubTriDissolve(neighborsubseg);
            }
        }
        testtri.Infect();
    }
    for (unsigned __int64 i = 0; i < m.viri.nitems; ++i) {
        testtri.tri = m.viri[i];
        for (testtri.orient = 0; testtri.orient < 3; ++testtri.orient) {
            SVertex *testvertex = testtri.Org();
            if (testvertex != nullptr) {
                unsigned int killorg = 1;
                testtri.SetOrg(nullptr);
                neighbor = testtri.OrgNext();
                while (neighbor.tri != &m.dummytri && neighbor != testtri) {
                    if (neighbor.Infected())
                        neighbor.SetOrg(nullptr);
                    else
                        killorg = 0;
                    neighbor.OrgNextSelf();
                }
                if (neighbor.tri == &m.dummytri) {
                    neighbor = testtri.OrgPrev();
                    while (neighbor.tri != &m.dummytri) {
                        if (neighbor.Infected())
                            neighbor.SetOrg(nullptr);
                        else
                            killorg = 0;
                        neighbor.OrgPrevSelf();
                    }
                }
                if (killorg)
                    m.DiscardVertex(testvertex);
            }
        }
        for (testtri.orient = 0; testtri.orient < 3; ++testtri.orient) {
            neighbor = testtri.Flip();
            if (neighbor.tri != &m.dummytri)
                m.Dissolve(neighbor);
        }
        m.DiscardTriangle(testtri.tri);
    }
    m.viri.Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
#define TRIANGULATE_FAIL(expr) do { int erval = (expr); R14_ASSERT(erval != eNoError); ProxyIgnoreRefCount(erval); return erval; } while (0)
#define TRIANGULATE_CHECK(expr) \
    do { \
        int erval = (expr); \
        R14_ASSERT(erval != eNoError); \
        if (erval != 0) { \
            ProxyIgnoreRefCount(erval); \
            return erval; \
        } \
        do { do { if (erval != 0) ProxyHandleError(erval); } while (0); } while (0); \
    } while (0)
static int TriangulateMain(const STriangulateIn &in, STriangulateOut &out)
{
    if (in.points.Used() < 3)
        TRIANGULATE_FAIL(CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(0x8e5, 0x8e6), RAD_SYM("RAD:CODE ERROR"),
                                                    "Not enough points to triangulate"));
    SMesh m;
    SOTri otri;
    SOTri otri1;
    SOSub osub;
    SVertex *v;
    m.samples = 1;
    m.vertices.Initialize(CMemoryContext::System(), 4092);
    for (unsigned __int64 i = 0; i < in.points.Used(); ++i) {
        m.MakeVertex(v);
        const C2Vector &point = in.points[i];
        v->r[0] = point.x;
        v->r[1] = point.y;
        if (i == 0) {
            m.xmin = m.xmax = point.x;
            m.ymin = m.ymax = point.y;
        } else {
            m.xmin = CMath::Min(m.xmin, point.x);
            m.xmax = CMath::Max(m.xmax, point.x);
            m.ymin = CMath::Min(m.ymin, point.y);
            m.ymax = CMath::Max(m.ymax, point.y);
        }
    }
    TRIANGULATE_CHECK(Delaunay(m));
    if (m.triangles.nitems == 0)
        TRIANGULATE_FAIL(CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(0x909, 0x90a), RAD_SYM("RAD:CODE ERROR"),
                                                    "Triangulation failed"));
    TRIANGULATE_CHECK(InsertSegments(m, in.segments));
    CarveHoles(m, in.holes);
    if (m.triangles.nitems == 0)
        TRIANGULATE_FAIL(CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(0x923, 0x924), RAD_SYM("RAD:CODE ERROR"),
                                                    "Triangulation was eaten away"));
    out.npoints = m.vertices.nitems;
    out.points.Setup(CMemParmsT<unsigned __int64>(m.vertices.nitems, 0, CThreadData<CStackAllocator, 0>::Instance()));
    for (SMemoryPoolIterator<SVertex> it(m.vertices); it.Valid(); it.Next()) {
        out.points.Grow();
        out.points.GetLast().x = it.Item().r[0];
        out.points.GetLast().y = it.Item().r[1];
        it.Item().i = (unsigned int)out.points.Last();
    }
    out.ntriangles = m.triangles.nitems;
    out.triangles.Setup(CMemParmsT<unsigned __int64>(m.triangles.nitems * 3, 0, CThreadData<CStackAllocator, 0>::Instance()));
    for (SMemoryPoolIterator<STriangle> it(m.triangles); it.Valid(); it.Next()) {
        otri.tri = it.ItemPtr();
        R14_ASSERT(!otri.Org()->Dead());
        R14_ASSERT(!otri.Dest()->Dead());
        R14_ASSERT(!otri.Apex()->Dead());
        out.triangles.Grow(otri.Org()->i);
        out.triangles.Grow(otri.Dest()->i);
        out.triangles.Grow(otri.Apex()->i);
    }
    out.nsegments = m.subsegs.nitems;
    out.segments.Setup(CMemParmsT<unsigned __int64>(m.subsegs.nitems * 2, 0, CThreadData<CStackAllocator, 0>::Instance()));
    for (SMemoryPoolIterator<SSubSeg> it(m.subsegs); it.Valid(); it.Next()) {
        osub.ss = it.ItemPtr();
        R14_ASSERT(!osub.Org()->Dead());
        R14_ASSERT(!osub.Dest()->Dead());
        out.segments.Grow(osub.Org()->i);
        out.segments.Grow(osub.Dest()->i);
    }
    return 0;
}
#undef TRIANGULATE_CHECK
#undef TRIANGULATE_FAIL
}}

namespace NRadEngine {
unsigned int NRadGame::SR14FutureCuttableCI::LocalBoxIndex(unsigned int bodyidx, unsigned int boxidx) const
{
    const SBodyData &bodydata = bodies[bodyidx];
    CSet<unsigned int, CTable> localboxindices;
    localboxindices.SetExternalReadOnly(boxindices.Get() + bodydata.boxofs, bodydata.nboxes);
    return uint32_(localboxindices.Find(boxidx));
}
}

namespace NRadEngine {
namespace NRadGame {
int SR14FutureCuttableCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp) {
    return static_cast<CR14FutureCuttableCS &>(cs).SaveLoadCI(s, hcomp);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14FutureCuttableCS::CAttachGraph::Prealloc(CAllocator &alloc, unsigned int nvertices, unsigned int nedges) {
    graph.Prealloc(alloc, nvertices, nedges);
    ids.Setup(CMemParmsT<unsigned __int64>(nvertices, 0, &alloc));
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14FutureCuttableCS::CAttachGraph::RemoveAll() {
    while (ids.Used() > 0)
        Remove(ids.GetKeyID(ids.Used() - 1));
    dirty = 1;
}
} }

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::CAttachGraph::Add(const CPhTarget &id)
{
    unsigned __int64 idx;
    if (!ids.FindKey(id, idx)) {
        SVertex v;
        v.body = id;
        const unsigned int vhandle = graph.Add(v);
        ids.AddKeyAtIndex(id, vhandle, idx);
    }
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::CAttachGraph::Remove(const CPhTarget &id)
{
    unsigned __int64 idx;
    if (ids.FindKey(id, idx)) {
        const unsigned int vhandle = ids.GetValue(idx);
        const SVertex &v = graph.Vertex(vhandle);
        while (graph.BeginIter(v, graph.eTargetIterator) != graph.EndIter())
            Unlink(id, graph.BeginIter(v, graph.eTargetIterator)->body);
        R14_ASSERT(graph.IsSourceLeaf(vhandle) && graph.IsTargetLeaf(vhandle));
        graph.Remove(vhandle);
        ids.RemoveKeyAt(idx);
        dirty = 1;
    } else {
        CComponentHandle<CR14FutureCuttableCS> hcuttable;
        unsigned int bodyidx;
        const CPhBody *body = id.ResolveBody();
        if (body && PhysicsBodyToCuttableBody(*body, hcuttable, bodyidx)) {
            const CR14FutureCuttableCS *cs = hcuttable.ComponentSystem<CR14FutureCuttableCS>();
            const char *componentname = cs->ComponentName(hcuttable.Component()).String();
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "[FUTURECUTTABLES] Attempt to remove body that was never in attach graph\n\tGamespace: %s\n\tActor:     %s\n\tComponent: %s",
                                cs->GameSpaceMT()->LevelNameStr(), cs->ActorNodeID(hcuttable.Component()).String(), componentname); } while (0);
        } else {
            const CR14FutureCuttableCS *cs = reinterpret_cast<const CR14FutureCuttableCS *>(reinterpret_cast<const char *>(this) - offsetof(CR14FutureCuttableCS, attachgraph));
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "[FUTURECUTTABLES] Attempt to remove invalid body from the attach graph\n\tGamespace: %s", cs->GameSpaceMT()->LevelNameStr()); } while (0);
        }
    }
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::CAttachGraph::Link(const CPhTarget &src, const CPhTarget &dst)
{
    Add(src);
    Add(dst);
    const unsigned __int64 srcidx = ids.FindKey(src);
    const unsigned __int64 dstidx = ids.FindKey(dst);
    R14_ASSERT(srcidx != unint(-1));
    R14_ASSERT(dstidx != unint(-1));
    const unsigned int srchandle = ids.GetValue(srcidx);
    const unsigned int dsthandle = ids.GetValue(dstidx);
    graph.Link(srchandle, dsthandle, 1, nullptr, nullptr);
    graph.Link(dsthandle, srchandle, 1, nullptr, nullptr);
    R14_ASSERT(zone->HasExclusionRecord(src, dst) == false);
    zone->AddExclusionRecord(src, dst);
    dirty = 1;
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::CAttachGraph::Unlink(const CPhTarget &src, const CPhTarget &dst)
{
    const unsigned __int64 srcidx = ids.FindKey(src);
    const unsigned __int64 dstidx = ids.FindKey(dst);
    R14_ASSERT(srcidx != unint(-1));
    R14_ASSERT(dstidx != unint(-1));
    const unsigned int srchandle = ids.GetValue(srcidx);
    const unsigned int dsthandle = ids.GetValue(dstidx);
    graph.Unlink(srchandle, dsthandle);
    graph.Unlink(dsthandle, srchandle);
    R14_ASSERT(zone->HasExclusionRecord(src, dst));
    zone->RemoveExclusionRecord(src, dst);
    R14_ASSERT(zone->HasExclusionRecord(src, dst) == false);
    dirty = 1;
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::CAttachGraph::Replace(const CPhTarget &oldid, const CPhTarget &newid)
{
    const unsigned __int64 graphididx = ids.FindKey(oldid);
    R14_ASSERT(graphididx != unint(-1));
    const unsigned int vhandle = ids.GetValue(graphididx);
    SVertex &v = graph.Vertex(vhandle);
    ids.RemoveKeyAt(graphididx);
    ids.AddKeySorted(newid, vhandle);
    v.body = newid;
    for (CGraphT<SVertex, CEdge>::CIterator it = graph.BeginIter(v, graph.eTargetIterator); it != graph.EndIter(); ++it) {
        R14_ASSERT(zone->HasExclusionRecord(oldid, it->body));
        zone->RemoveExclusionRecord(oldid, it->body);
        R14_ASSERT(zone->HasExclusionRecord(oldid, it->body) == false);
        R14_ASSERT(zone->HasExclusionRecord(newid, it->body) == false);
        zone->AddExclusionRecord(newid, it->body);
    }
    dirty = 1;
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::SetStaticMode(SCompactPoolHandle hcomp, unsigned int bodyidx)
{
    SR14FutureCuttableCI &ci = components.Get(hcomp);
    SR14FutureCuttableCI::SBodyData &bodydata = ci.bodies[bodyidx];
    const SR14FutureCuttableCI::SPhBodyData &phbodydata = ci.phbodies[bodyidx];
    if (!bodydata.isstatic) {
        CPhBody &body = zone->Body(phbodydata.body);
        body.BodyData().flags0.Clear(0x10b30);
        body.BodyData().flags1.Clear(0x1000050);
        body.BodyData().flags2.Clear(0x100);
        body.SetBounciness(1000000.0f);
        body.SetPriority(10.0f);
        body.SetStaticMode();
        bodydata.isstatic = 1;
    }
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::SetDynamicMode(SCompactPoolHandle hcomp, unsigned int bodyidx)
{
    SR14FutureCuttableCI &ci = components.Get(hcomp);
    SR14FutureCuttableCI::SBodyData &bodydata = ci.bodies[bodyidx];
    const SR14FutureCuttableCI::SPhBodyData &phbodydata = ci.phbodies[bodyidx];
    if (bodydata.isstatic) {
        CPhBody &body = zone->Body(phbodydata.body);
        body.SetBounciness(0.0f);
        body.SetPriority(0.0f);
        body.SetDynamicMode();
        body.BodyData().flags0.Set(0x10b30);
        body.BodyData().flags1.Set(0x1000050);
        body.BodyData().flags2.Set(0x100);
        bodydata.isstatic = 0;
    }
}
}

namespace NRadEngine { namespace NRadGame {
static int Triangulate(const STriangulateIn &in, STriangulateOut &out)
{
    __try {
        return TriangulateMain(in, out);
    } __except (1) {
        return -1;
    }
}
}}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::UpdateBody(SCompactPoolHandle hcomp, unsigned int bodyidx)
{
    SR14FutureCuttableCI &ci = components.Get(hcomp);
    SR14FutureCuttableCI::SBodyData &bodydata = ci.bodies[bodyidx];
    SR14FutureCuttableCI::SPhBodyData &phbodydata = ci.phbodies[bodyidx];
    SR14FutureCuttableCI::SPhEventData &pheventdata = ci.phevents[bodyidx];
    R14_ASSERT(bodydata.nboxes > 0);
    if (SystemEnabled() && Enabled(hcomp))
        attachgraph.dirty = 1;
    CTransfQ leveltoworld(C3Vector(0.0f), CQuaternion(), 1.0f);
    gamespace->ComputeLevelToWorld(leveltoworld);
    CPhBody &body = zone->Body(phbodydata.body);
    CPhGeo &geo = body.Geo_();
    C3Vector vel = body.Velocity();
    C3Vector angvel = body.AngularVelocity();
    CAllocatorSelect memsel_(zone->Allocator());
    CPhTarget oldtarget = body.Target();
    CEventDB &phevtdb = CGlobal<CPhSystem>(0)->EventDB();
    if (pheventdata.collfailcb != (unsigned __int64)-1) {
        phevtdb.UnregisterListener<SPhSeparatedEventRecord>(pheventdata.collfailcb);
        pheventdata.collfailcb = (unsigned __int64)-1;
    }
    body.Reset();
    body.Self_().SetTag(CGlobal<CPhSystem>(0)->AllocateUniqueTag());
    body.SetContext(GetMT());
    body.SetIntContext(((unsigned __int64)hcomp.AsUint32() << 32) | bodyidx);
    unsigned int staticboxcnt = 0;
    const unsigned int maxattach = bodydata.nattach != 0xffffffff ? bodydata.nattach : uint32_(ci.attachments.Allocated());
    CSet<SR14FutureCuttableCI::SAttach, CTable> attachments(CMemParmsT<unsigned __int64>(maxattach, 0, CThreadData<CStackAllocator, 0>::Instance()));
    for (unsigned int localboxidx = 0; localboxidx < bodydata.nboxes; ++localboxidx) {
        const unsigned int boxidx = ci.boxindices[bodydata.boxofs + localboxidx];
        const SR14FutureCuttableCI::SBoxData &box = ci.boxes[boxidx];
        if (box.isstatic)
            ++staticboxcnt;
        if (bodydata.nattach > 0) {
            for (unsigned __int64 i = 0; i < 4; ++i) {
                const unsigned int bidx = box.connectedbodies[i];
                if (bidx == 0xffffffff)
                    continue;
                const CPhBody *b = ci.connectedbodies[bidx].ResolveBody();
                if (b) {
                    SR14FutureCuttableCI::SAttach att;
                    att.body = ci.connectedbodies[bidx];
                    attachments.Add(att);
                }
            }
        }
    }
    if (attachments.Used() > 0) {
        SR14FutureCuttableCI::SAttach att;
        att.body = body.Target();
        attachments.Add(att);
    }
    const unsigned int nattach = uint32_(attachments.Used());
    if (bodydata.nattach > 0) {
        if (bodydata.nattach != 0xffffffff) {
            R14_ASSERT(nattach <= bodydata.nattach);
            R14_ASSERT(bodydata.attachofs + bodydata.nattach <= ci.attachments.Used());
            attachgraph.Replace(oldtarget, body.Target());
            if (bodydata.nattach > nattach) {
                if (nattach > 0) {
                    for (unsigned int i = bodydata.nattach - 1; i != 0xffffffff; --i) {
                        const unsigned int attachidx = bodydata.attachofs + i;
                        SR14FutureCuttableCI::SAttach &att = ci.attachments[attachidx];
                        if (att.body.Id() == phbodydata.body) {
                            att.body = body.Target();
                            continue;
                        }
                        if (!attachments.Contains(att)) {
                            attachgraph.Unlink(body.Target(), att.body);
                            ci.attachments.Remove(attachidx, 1);
                        }
                    }
                    R14_ASSERT(ci.attachments.Used() >= nattach);
                    const unsigned int removecnt = bodydata.nattach - nattach;
                    R14_ASSERT(removecnt > 0);
                    for (unsigned int i = bodyidx + 1, nbodies = uint32_(ci.bodies.Used()); i < nbodies; ++i)
                        ci.bodies[i].attachofs -= removecnt;
                    bodydata.nattach = nattach;
                } else {
                    attachgraph.Remove(body.Target());
                    ci.attachments.Remove(bodydata.attachofs, bodydata.nattach);
                    for (unsigned int i = bodyidx + 1, nbodies = uint32_(ci.bodies.Used()); i < nbodies; ++i)
                        ci.bodies[i].attachofs -= bodydata.nattach;
                    bodydata.attachofs = 0xffffffff;
                    bodydata.nattach = 0;
                }
            } else {
                R14_ASSERT(bodydata.nattach == nattach);
                CMemory::Copy(ci.attachments.Get() + bodydata.attachofs, attachments.Get(), attachments.UsedSize());
            }
        } else if (nattach > 0) {
            bodydata.attachofs = uint32_(ci.attachments.Used());
            bodydata.nattach = nattach;
            ci.attachments.Append(attachments);
            if (SystemEnabled() && Enabled(hcomp)) {
                for (unsigned int i = 0; i < bodydata.nattach; ++i) {
                    const unsigned int attachidx = bodydata.attachofs + i;
                    const SR14FutureCuttableCI::SAttach &att = ci.attachments[attachidx];
                    if (att.body.Id() == phbodydata.body)
                        continue;
                    attachgraph.Link(body.Target(), att.body);
                }
            }
        } else {
            bodydata.nattach = 0;
        }
    }
    bodydata.wantsstatic = bodydata.isstatic = staticboxcnt >= ci.staticthreshold;
    geo.PrepareDynamicFull();
    SPhGeoFull &geof = geo.Full();
    STriangulateIn in;
    CTable<C2Vector> &points = in.points;
    CTable<C2iVector> &segments = in.segments;
    CTable<C2Vector> &holes = in.holes;
    {
        CSet<unsigned int, CTable> bordercells(CMemParmsT<unsigned __int64>(ci.grid.bordercells.Used(), 0, CThreadData<CStackAllocator, 0>::Instance()));
        CTable<unsigned char> borderflags(CMemParmsT<unsigned __int64>(ci.grid.borderflags.Used(), 0, CThreadData<CStackAllocator, 0>::Instance()));
        borderflags.GrowAll();
        borderflags.Zero();
        for (unsigned int i = 0, n = uint32_(ci.grid.bordercells.Used()); i < n; ++i) {
            const unsigned int boxidx = ci.grid.bordercells[i];
            const SR14FutureCuttableCI::SBoxData &box = ci.boxes[boxidx];
            R14_ASSERT(box.bodyidx != 0xffffffff);
            if (box.bodyidx != bodyidx)
                continue;
            const unsigned char flags = ci.grid.borderflags[boxidx];
            R14_ASSERT(flags > 0);
            R14_ASSERT(flags <= 0xf);
            bordercells.AddUnsorted(boxidx);
            borderflags[boxidx] = flags;
        }
        bordercells.SetSorted(1);
        R14_ASSERT(bordercells.Used() > 0);
        const unsigned int nbc = uint32_(bordercells.Used());
        points.Setup(CMemParmsT<unsigned __int64>(nbc * 4 + 1, 0, CThreadData<CStackAllocator, 0>::Instance()));
        segments.Setup(CMemParmsT<unsigned __int64>(nbc * 4, 0, CThreadData<CStackAllocator, 0>::Instance()));
        holes.Setup(CMemParmsT<unsigned __int64>((nbc + 3) / 4, 0, CThreadData<CStackAllocator, 0>::Instance()));
        C2iVector kInvalid(0, 0);
        C2iVector kLeft(-1, 0);
        C2iVector kRight(1, 0);
        C2iVector kUp(0, -1);
        C2iVector kDown(0, 1);
        const C2iVector kMarchingDirs[16] = {kInvalid, kLeft, kUp, kLeft, kDown, kDown, kDown, kDown, kRight, kLeft, kUp, kLeft, kRight, kRight, kUp, kInvalid};
        enum EConfig { eInvalid = 0, eSegment = 1, eOuterCorner = 2, eInnerCorner = 3, eDiagonal = 4 };
        const EConfig kConfigs[16] = {eInvalid, eOuterCorner, eOuterCorner, eSegment, eOuterCorner, eSegment, eDiagonal, eInnerCorner,
            eOuterCorner, eDiagonal, eSegment, eInnerCorner, eSegment, eInnerCorner, eInnerCorner, eInvalid};
        C2iVector startcoords(0);
        C2iVector coords(0);
        C2iVector boxcoords(0);
        C2iVector leftcoords(0);
        C2iVector upcoords(0);
        C2iVector ulcoords(0);
        unsigned char lastconfig;
        unsigned char config;
        for (unsigned __int64 bordercellidx = 0; bordercellidx < bordercells.Used(); ++bordercellidx) {
            const unsigned int startpidx = uint32_(points.Used());
            const unsigned int startboxidx = bordercells[bordercellidx];
            startcoords.y = startboxidx / ci.grid.dims.x;
            startcoords.x = startboxidx % ci.grid.dims.x;
            unsigned char &startflags = borderflags[startboxidx];
            if (startflags & 8) {
                startcoords += C2iVector(0, 0);
            } else if (startflags & 1) {
                startcoords += C2iVector(1, 0);
            } else if (startflags & 2) {
                startcoords += C2iVector(1, 1);
            } else if (startflags & 4) {
                startcoords += C2iVector(0, 1);
            } else {
                startflags = 0;
                continue;
            }
            coords = startcoords;
            lastconfig = 0;
            do {
                boxcoords = coords;
                leftcoords = boxcoords + C2iVector(-1, 0);
                upcoords = coords + C2iVector(0, -1);
                ulcoords = upcoords + C2iVector(-1, 0);
                config = 0;
                if (ulcoords.x >= 0 && ulcoords.x < ci.grid.dims.x && ulcoords.y >= 0 && ulcoords.y < ci.grid.dims.y && ci.IsBoxPartOfBody(bodyidx, ulcoords)) {
                    config |= 1;
                    const unsigned int idx = ulcoords.y * ci.grid.dims.x + ulcoords.x;
                    borderflags[idx] &= ~2;
                }
                if (upcoords.x >= 0 && upcoords.x < ci.grid.dims.x && upcoords.y >= 0 && upcoords.y < ci.grid.dims.y && ci.IsBoxPartOfBody(bodyidx, upcoords)) {
                    config |= 2;
                    const unsigned int idx = upcoords.y * ci.grid.dims.x + upcoords.x;
                    borderflags[idx] &= ~4;
                }
                if (leftcoords.x >= 0 && leftcoords.x < ci.grid.dims.x && leftcoords.y >= 0 && leftcoords.y < ci.grid.dims.y && ci.IsBoxPartOfBody(bodyidx, leftcoords)) {
                    config |= 4;
                    const unsigned int idx = leftcoords.y * ci.grid.dims.x + leftcoords.x;
                    borderflags[idx] &= ~1;
                }
                if (boxcoords.x >= 0 && boxcoords.x < ci.grid.dims.x && boxcoords.y >= 0 && boxcoords.y < ci.grid.dims.y && ci.IsBoxPartOfBody(bodyidx, boxcoords)) {
                    config |= 8;
                    const unsigned int idx = boxcoords.y * ci.grid.dims.x + boxcoords.x;
                    borderflags[idx] &= ~8;
                }
                R14_ASSERT(config < 16);
                switch (config) {
                case 1: {
                    C2Vector p0 = ci.Local(ulcoords, 1.0f, 0.5f);
                    C2Vector p1 = ci.Local(ulcoords, 0.5f, 1.0f);
                    if (kConfigs[lastconfig] != eInnerCorner) {
                        if (kConfigs[lastconfig] == eOuterCorner)
                            points.GetLast() = p0;
                        else
                            points.Grow(p0);
                        points.Grow(p1);
                    } else {
                        points.GetLast() = p1;
                    }
                    break;
                }
                case 2: {
                    C2Vector p0 = ci.Local(upcoords, 0.5f, 1.0f);
                    C2Vector p1 = ci.Local(upcoords, 0.0f, 0.5f);
                    if (kConfigs[lastconfig] != eInnerCorner) {
                        if (kConfigs[lastconfig] == eOuterCorner)
                            points.GetLast() = p0;
                        else
                            points.Grow(p0);
                        points.Grow(p1);
                    } else {
                        points.GetLast() = p1;
                    }
                    break;
                }
                case 4: {
                    C2Vector p0 = ci.Local(leftcoords, 0.5f, 0.0f);
                    C2Vector p1 = ci.Local(leftcoords, 1.0f, 0.5f);
                    if (kConfigs[lastconfig] != eInnerCorner) {
                        if (kConfigs[lastconfig] == eOuterCorner)
                            points.GetLast() = p0;
                        else
                            points.Grow(p0);
                        points.Grow(p1);
                    } else {
                        points.GetLast() = p1;
                    }
                    break;
                }
                case 8: {
                    C2Vector p0 = ci.Local(boxcoords, 0.0f, 0.5f);
                    C2Vector p1 = ci.Local(boxcoords, 0.5f, 0.0f);
                    if (kConfigs[lastconfig] != eInnerCorner) {
                        if (kConfigs[lastconfig] == eOuterCorner)
                            points.GetLast() = p0;
                        else
                            points.Grow(p0);
                        points.Grow(p1);
                    } else {
                        points.GetLast() = p1;
                    }
                    break;
                }
                case 7: {
                    C2Vector p0 = ci.Local(upcoords, 0.5f, 1.0f);
                    C2Vector p1 = ci.Local(leftcoords, 1.0f, 0.5f);
                    if (kConfigs[lastconfig] != eOuterCorner) {
                        if (kConfigs[lastconfig] == eInnerCorner)
                            points.GetLast() = p0;
                        else
                            points.Grow(p0);
                        points.Grow(p1);
                    } else {
                        points.GetLast() = p1;
                    }
                    break;
                }
                case 11: {
                    C2Vector p0 = ci.Local(boxcoords, 0.0f, 0.5f);
                    C2Vector p1 = ci.Local(ulcoords, 0.5f, 1.0f);
                    if (kConfigs[lastconfig] != eOuterCorner) {
                        if (kConfigs[lastconfig] == eInnerCorner)
                            points.GetLast() = p0;
                        else
                            points.Grow(p0);
                        points.Grow(p1);
                    } else {
                        points.GetLast() = p1;
                    }
                    break;
                }
                case 13: {
                    C2Vector p0 = ci.Local(ulcoords, 1.0f, 0.5f);
                    C2Vector p1 = ci.Local(boxcoords, 0.5f, 0.0f);
                    if (kConfigs[lastconfig] != eOuterCorner) {
                        if (kConfigs[lastconfig] == eInnerCorner)
                            points.GetLast() = p0;
                        else
                            points.Grow(p0);
                        points.Grow(p1);
                    } else {
                        points.GetLast() = p1;
                    }
                    break;
                }
                case 14: {
                    C2Vector p0 = ci.Local(leftcoords, 0.5f, 0.0f);
                    C2Vector p1 = ci.Local(upcoords, 0.0f, 0.5f);
                    if (kConfigs[lastconfig] != eOuterCorner) {
                        if (kConfigs[lastconfig] == eInnerCorner)
                            points.GetLast() = p0;
                        else
                            points.Grow(p0);
                        points.Grow(p1);
                    } else {
                        points.GetLast() = p1;
                    }
                    break;
                }
                case 6: {
                    if (kMarchingDirs[lastconfig] == kRight) {
                        config = 4;
                        C2Vector p0 = ci.Local(leftcoords, 0.5f, 0.0f);
                        C2Vector p1 = ci.Local(leftcoords, 1.0f, 0.5f);
                        if (kConfigs[lastconfig] != eInnerCorner) {
                            if (kConfigs[lastconfig] == eOuterCorner)
                                points.GetLast() = p0;
                            else
                                points.Grow(p0);
                            points.Grow(p1);
                        } else {
                            points.GetLast() = p1;
                        }
                    } else {
                        R14_ASSERT(kMarchingDirs[lastconfig] == kLeft);
                        config = 2;
                        C2Vector p0 = ci.Local(upcoords, 0.5f, 1.0f);
                        C2Vector p1 = ci.Local(upcoords, 0.0f, 0.5f);
                        if (kConfigs[lastconfig] != eInnerCorner) {
                            if (kConfigs[lastconfig] == eOuterCorner)
                                points.GetLast() = p0;
                            else
                                points.Grow(p0);
                            points.Grow(p1);
                        } else {
                            points.GetLast() = p1;
                        }
                    }
                    break;
                }
                case 9: {
                    if (kMarchingDirs[lastconfig] == kDown) {
                        config = 1;
                        C2Vector p0 = ci.Local(ulcoords, 1.0f, 0.5f);
                        C2Vector p1 = ci.Local(ulcoords, 0.5f, 1.0f);
                        if (kConfigs[lastconfig] != eInnerCorner) {
                            if (kConfigs[lastconfig] == eOuterCorner)
                                points.GetLast() = p0;
                            else
                                points.Grow(p0);
                            points.Grow(p1);
                        } else {
                            points.GetLast() = p1;
                        }
                    } else {
                        R14_ASSERT(kMarchingDirs[lastconfig] == kDown);
                        config = 8;
                        C2Vector p0 = ci.Local(boxcoords, 0.0f, 0.5f);
                        C2Vector p1 = ci.Local(boxcoords, 0.5f, 0.0f);
                        if (kConfigs[lastconfig] != eInnerCorner) {
                            if (kConfigs[lastconfig] == eOuterCorner)
                                points.GetLast() = p0;
                            else
                                points.Grow(p0);
                            points.Grow(p1);
                        } else {
                            points.GetLast() = p1;
                        }
                    }
                    break;
                }
                case 3:
                case 5:
                case 10:
                case 12:
                    break;
                default:
                    do { NWriteLog::WriteLog((NWriteLog::ELogLevel)8, 0, "[FUTURECUTTABLES] Invalid grid configuration. Let Pete know."); } while (0);
                    R14_ASSERT(false);
                    return;
                }
                coords += kMarchingDirs[config];
                lastconfig = config;
            } while (coords != startcoords);
            CUTTABLE_CHECK(points.Used() - startpidx > 3);
            if (points.Used() - startpidx > 3) {
                if (points[startpidx] == points.GetLast())
                    points.RemoveLast();
                segments.Grow(0, points.Used() - startpidx);
                for (unsigned int i = startpidx, n = uint32_(points.Used()); i < n; ++i) {
                    segments[i][0] = i;
                    segments[i][1] = i + 1;
                }
                segments.GetLast()[1] = startpidx;
                float area = 0.0f;
                for (unsigned __int64 pidx = startpidx + 1; pidx < points.Used(); ++pidx) {
                    const C2Vector &p0 = points[pidx - 1];
                    const C2Vector &p1 = points[pidx];
                    area += (p1.x - p0.x) * (p1.y + p0.y);
                }
                {
                    const C2Vector &p0 = points.GetLast();
                    const C2Vector &p1 = points[startpidx];
                    area += (p1.x - p0.x) * (p1.y + p0.y);
                }
                CUTTABLE_CHECK(area != 0.0f);
                if (area > 0.0f) {
                    C2Vector p0 = points[startpidx];
                    C2Vector p1 = points[startpidx + 1];
                    C2Vector e0 = (p1 - p0).Normalized();
                    holes.Grow(p0 + e0 * ci.grid.halfcellsz + C2Vector(e0.y, -e0.x) * ci.grid.halfcellsz);
                }
            } else {
                points.SetUsed(startpidx, 0);
            }
        }
        CUTTABLE_CHECK(points.Used() > 0);
        CUTTABLE_CHECK(segments.Used() > 0);
    }
    STriangulateOut out;
    {
        int e = Triangulate(in, out);
        if (e) {
            if (e != -1) {
                OutputError(e, (NWriteLog::ELogLevel)8);
            } else {
                do { NWriteLog::WriteLog((NWriteLog::ELogLevel)8, 0, "[FUTURECUTTABLES] Triangulation failed. Let Pete know."); } while (0);
                R14_ASSERT(false);
            }
            RemoveBody(hcomp, bodyidx);
            return;
        }
        do { if (e != 0) ProxyHandleError(e); } while (0);
    }
    {
        const unsigned int kNowInTwoPointFiveD = kTwoPointFiveDThicknessThreshold < ci.grid.thickness;
        if (kNowInTwoPointFiveD) {
            geof.particles.Reset(out.npoints * 2);
            for (unsigned int i = 0; i < out.npoints; ++i) {
                geof.particles[i].p.x = geof.particles[i + out.npoints].p.x = out.points[i].x;
                geof.particles[i].p.y = geof.particles[i + out.npoints].p.y = out.points[i].y;
                geof.particles[i].p.z = ci.grid.halfthickness;
                geof.particles[i + out.npoints].p.z = -ci.grid.halfthickness;
            }
            geof.triangles.Reset(out.ntriangles * 2 + out.nsegments * 2);
            for (unsigned int i = 0; i < out.ntriangles; ++i) {
                const unsigned int ofs = i * 3;
                const unsigned int pidx0 = out.triangles[ofs];
                const unsigned int pidx1 = out.triangles[ofs + 1];
                const unsigned int pidx2 = out.triangles[ofs + 2];
                geof.triangles[i].p0 = pidx0;
                geof.triangles[i].p1 = pidx1;
                geof.triangles[i].p2 = pidx2;
                geof.triangles[i + out.ntriangles].p0 = pidx2 + out.npoints;
                geof.triangles[i + out.ntriangles].p1 = pidx1 + out.npoints;
                geof.triangles[i + out.ntriangles].p2 = pidx0 + out.npoints;
            }
            for (unsigned int i = 0; i < out.nsegments; ++i) {
                const unsigned int ofs = i * 2;
                const unsigned int pidx0 = out.segments[ofs];
                const unsigned int pidx1 = out.segments[ofs + 1];
                const unsigned int pidx2 = pidx0 + out.npoints;
                const unsigned int pidx3 = pidx1 + out.npoints;
                geof.triangles[ofs + out.ntriangles * 2].p0 = pidx0;
                geof.triangles[ofs + out.ntriangles * 2].p1 = pidx2;
                geof.triangles[ofs + out.ntriangles * 2].p2 = pidx1;
                geof.triangles[ofs + out.ntriangles * 2 + 1].p0 = pidx1;
                geof.triangles[ofs + out.ntriangles * 2 + 1].p1 = pidx2;
                geof.triangles[ofs + out.ntriangles * 2 + 1].p2 = pidx3;
            }
        } else {
            geof.particles.Reset(out.npoints);
            for (unsigned int i = 0; i < out.npoints; ++i) {
                geof.particles[i].p.x = out.points[i].x;
                geof.particles[i].p.y = out.points[i].y;
                geof.particles[i].p.z = bodydata.isstatic ? ci.grid.halfthickness : 0.0f;
            }
            geof.triangles.Reset(out.ntriangles);
            for (unsigned int i = 0; i < out.ntriangles; ++i) {
                const unsigned int ofs = i * 3;
                geof.triangles[i].p0 = out.triangles[ofs];
                geof.triangles[i].p1 = out.triangles[ofs + 1];
                geof.triangles[i].p2 = out.triangles[ofs + 2];
            }
        }
        geof.bpartsn = geof.particles.Used();
        geof.btrisn = geof.triangles.Used();
        geof.bedgesn = 0;
        out.segments.Reset();
        out.triangles.Reset();
        out.points.Reset();
        R14_ASSERT(geof.bpartsn != 0);
        R14_ASSERT(geof.edges.Used() == 0);
        {
            CTable<CPhEdge> edges(CMemParmsT<unsigned __int64>(geof.triangles.Used() * 3, 0, CMemoryContext::CurrentPtr()));
            geof.topology.Flags(0) = 5;
            {
                CTable<CPhEdge> rawedges(CMemParmsT<unsigned __int64>(geof.triangles.Used() * 3, 0, CMemoryContext::CurrentPtr()));
                CPhEdge edge;
                for (unsigned int i = 0; i < geof.triangles.Used(); ++i) {
                    CPhTriangle &tri = geof.triangles[i];
                    edge.t0 = i;
                    edge.p0 = CMath::Min(tri.p0, tri.p1);
                    edge.p1 = CMath::Max(tri.p0, tri.p1);
                    edge.e0 = 0;
                    rawedges.Grow(edge);
                    edge.p0 = CMath::Min(tri.p1, tri.p2);
                    edge.p1 = CMath::Max(tri.p1, tri.p2);
                    edge.e0 = 1;
                    rawedges.Grow(edge);
                    edge.p0 = CMath::Min(tri.p2, tri.p0);
                    edge.p1 = CMath::Max(tri.p2, tri.p0);
                    edge.e0 = 2;
                    rawedges.Grow(edge);
                }
                rawedges.Sort<SEdgesSort>();
                for (unsigned __int64 i = 0; i < rawedges.Used(); ++i) {
                    CPhEdge edge0 = rawedges[i];
                    unsigned int sameedge = 1;
                    unsigned int foundopposite = 0;
                    CPhTriangle &tri0 = geof.triangles[edge0.t0];
                    switch (edge0.e0) {
                    case 0:
                        tri0.e0 = (unsigned int)edges.Used();
                        break;
                    case 1:
                        tri0.e1 = (unsigned int)edges.Used();
                        break;
                    case 2:
                        tri0.e2 = (unsigned int)edges.Used();
                        break;
                    }
                    while (sameedge) {
                        CPhEdge edge1 = i < rawedges.Last() ? rawedges[i + 1] : CPhEdge();
                        sameedge = edge1.p0 == edge0.p0 && edge1.p1 == edge0.p1;
                        if (sameedge) {
                            ++edge0.tcount;
                            R14_ASSERT(edge0.t0 < edge1.t0);
                            CPhTriangle &tri1 = geof.triangles[edge1.t0];
                            switch (edge1.e0) {
                            case 0:
                                tri1.e0 = (unsigned int)edges.Used();
                                break;
                            case 1:
                                tri1.e1 = (unsigned int)edges.Used();
                                break;
                            case 2:
                                tri1.e2 = (unsigned int)edges.Used();
                                break;
                            }
                            if (edge1.t0 < geof.btrisn) {
                                if (!foundopposite) {
                                    edge0.t1 = edge1.t0;
                                    edge0.e1 = edge1.e0;
                                    foundopposite = 1;
                                } else {
                                    edge0.t1 = edge0.e1 = 0xffffffff;
                                    geof.topology.Clear(4);
                                }
                            }
                            ++i;
                        }
                    }
                    if (!foundopposite && edge0.t0 < geof.btrisn) {
                        R14_ASSERT(edge0.t1 == 0xffffffff);
                        geof.topology.Clear(1);
                        geof.topology.Clear(2);
                    }
                    edges.Grow(edge0);
                }
            }
            geof.edges.ResetFrom(edges);
            geo.PrepareEdgesData();
            geof.topology.Set(2);
        }
        R14_ASSERT(geo.FullIsDynamic());
        geof.partown.Reset(geof.particles.Used());
        geof.edgeown.Reset(geof.edges.Used());
        for (unsigned __int64 i = geof.triangles.Used(); i > 0;) {
            --i;
            CPhTriangle &tri = geof.triangles[i];
            geof.edgeown[tri.e2] = (unsigned int)i;
            geof.edgeown[tri.e1] = (unsigned int)i;
            geof.edgeown[tri.e0] = (unsigned int)i;
            geof.partown[tri.p2] = (unsigned int)i;
            geof.partown[tri.p1] = (unsigned int)i;
            geof.partown[tri.p0] = (unsigned int)i;
        }
        geo.PrepareFeatureAdjacency();
        geo.PrepareIndependentSets();
        geo.PrepareCenterOfMass();
        geo.PrepareDistances();
        geof.pnormals.Reset(geof.bpartsn);
        if (kNowInTwoPointFiveD) {
            R14_ASSERT(geof.bpartsn == out.npoints * 2);
            for (unsigned int i = 0; i < out.npoints; ++i)
                geof.pnormals[i] = C3Vector::unitz;
            for (unsigned int i = out.npoints; i < geof.bpartsn; ++i)
                geof.pnormals[i] = -C3Vector::unitz;
        } else {
            for (unsigned __int64 i = 0; i < geof.bpartsn; ++i)
                geof.pnormals[i] = C3Vector::unitz;
        }
        {
            CGeoMath::SVectors parts(&geof.particles[0].p.x, sizeof(CPhParticle), geof.particles.Used());
            CGeoMath::STriangles<unsigned int> tris(&geof.triangles[0].p0, sizeof(CPhTriangle), geof.triangles.Used());
            geof.dop = CGeoMath::Bounds<3>(parts, 0.001f);
            if (geo.IsClosed()) {
                geof.volume = CGeoMath::Volume(parts, tris, 0);
            } else {
                body.BodyData().thickness = ci.grid.halfthickness * 2.0f;
                geof.volume = CGeoMath::Area(parts, tris) * body.BodyData().thickness;
            }
        }
        geo.PrepareSkinning();
        body.BodyType() = 2;
        body.BodyData().fx = ci.phfx;
        body.SetMass((float)bodydata.nboxes * ci.grid.masspercell, 0);
        body.SetAirResistance(0.0f);
        body.SetDeviationDamping(0.0f);
        body.SetRigidImpulses(1.0f);
        body.BodyData().flags0 = body.BodyData().flags1 = body.BodyData().flags2 = 0;
        body.BodyData().flags0.Set(0x80af000);
        body.BodyData().flags1.Set(0x6000000);
        body.SetSleepThreshold(kCuttableSleepThreshold);
        body.SetMotionThreshold(kCuttableSleepThreshold * 0.8f);
        if (bodydata.isstatic) {
            body.SetBounciness(1000000.0f);
            body.SetPriority(10.0f);
            body.BodyData().flags0.Set(4);
            pheventdata.collfailcb = phevtdb.RegisterListener<SPhSeparatedEventRecord>(
                SPhSeparatedEventRecord::MakeFilter((SPhSeparatedEventRecord::EEvent)1, body.Target()),
                CCallback<const SPhSeparatedEventRecord &, unsigned int>::Create<CR14FutureCuttableCS, &CR14FutureCuttableCS::PhCollisionFailureCb>(this));
        } else {
            body.BodyData().flags0.Set(0x10b30);
            body.BodyData().flags1.Set(0x1000050);
            body.BodyData().flags2.Set(0x100);
        }
        geo.SetFullMode();
        SPhBodyInstData phinitdata;
        phinitdata.transform = CTransfQ::Combine(phbodydata.xf, leveltoworld);
        if (!bodydata.isstatic) {
            phinitdata.velocity = vel;
            phinitdata.angularvelocity = angvel.Mag();
            if (phinitdata.angularvelocity > FLT_EPSILON)
                phinitdata.axis = angvel / phinitdata.angularvelocity;
        }
        body.Setup(0, phinitdata, 0);
        body.SetLocallyActive(SystemEnabled() && Enabled(hcomp), 1);
    }
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::RemoveBody(SCompactPoolHandle hcomp, unsigned int bodyidx)
{
    SR14FutureCuttableCI &ci = components.Get(hcomp);
    SR14FutureCuttableCI::SBodyData &bodydata = ci.bodies[bodyidx];
    const SR14FutureCuttableCI::SPhBodyData &phbodydata = ci.phbodies[bodyidx];
    SR14FutureCuttableCI::SPhEventData &pheventdata = ci.phevents[bodyidx];
    CR14PlayerNavCS::MT *playercs = hplayer.ComponentSystem<CR14PlayerNavCS>();
    const SCompactPoolHandle hplayernav = hplayer.Component();
    if (bodydata.nattach > 0) {
        attachgraph.Remove(zone->Body(phbodydata.body).Target());
        ci.attachments.Remove(bodydata.attachofs, bodydata.nattach);
        for (unsigned int i = bodyidx + 1, nbodies = uint32_(ci.bodies.Used()); i < nbodies; ++i)
            ci.bodies[i].attachofs -= bodydata.nattach;
        bodydata.attachofs = 0xffffffff;
        bodydata.nattach = 0;
    }
    for (unsigned int i = 0; i < bodydata.nboxes; ++i) {
        const unsigned int boxidx = ci.boxindices[bodydata.boxofs + i];
        ci.boxes[boxidx].bodyidx = 0xffffffff;
        if (ci.grid.bordercells.FindAndRemove(boxidx))
            ci.grid.borderflags[boxidx] = 0;
    }
    ci.boxindices.Remove(bodydata.boxofs, bodydata.nboxes);
    for (unsigned int i = bodyidx + 1, nbodies = uint32_(ci.bodies.Used()); i < nbodies; ++i) {
        SR14FutureCuttableCI::SBodyData &otherbodydata = ci.bodies[i];
        const SR14FutureCuttableCI::SPhBodyData &otherphbodydata = ci.phbodies[i];
        CPhBody &otherbody = zone->Body(otherphbodydata.body);
        otherbody.SetIntContext((otherbody.IntContext() & 0xffffffff00000000) | (i - 1));
        otherbodydata.boxofs -= bodydata.nboxes;
        for (unsigned int b = 0; b < otherbodydata.nboxes; ++b) {
            const unsigned int boxidx = ci.boxindices[otherbodydata.boxofs + b];
            --ci.boxes[boxidx].bodyidx;
        }
    }
    for (unsigned __int64 arm = 0; arm < 2; ++arm) {
        const CPhBody *heldbody = playercs->GetBodyHandIsHoldingOnto(hplayernav, (EArm)arm);
        if (heldbody && heldbody->Id() == phbodydata.body)
            playercs->DeferredForceReleaseHeldObject(hplayernav, (EArm)arm, 0);
    }
    CEventDB &events = CGlobal<CPhSystem>(0)->EventDB();
    if (pheventdata.collfailcb != (unsigned __int64)-1) {
        events.UnregisterListener<SPhSeparatedEventRecord>(pheventdata.collfailcb);
        pheventdata.collfailcb = (unsigned __int64)-1;
    }
    zone->DeleteBody(phbodydata.body);
    ci.bodies.Remove(bodyidx, 1);
    ci.phbodies.Remove(bodyidx, 1);
    ci.phevents.Remove(bodyidx, 1);
    if (ci.bodies.Used() == 0)
        todisable = hcomp;
    const SComponentID compid = components.Owner(hcomp);
    const SR14FutureCuttableCD::SBuilt &cd = (*datatable)[ci.dataidx];
    while (ci.cutevtidx != 0xffffffff)
        gamespace->SendComponentEventGlobal(cd.cutevts[ci.cutevtidx--], compid.actor, compid.componentname);
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::FloodFill(const SR14FutureCuttableCI &ci, const C2iVector &start)
{
    connected.ClearAll();
    floodfillstack.RemoveAll();
    C2iVector coords = start;
    const int &x = coords.x;
    const int &y = coords.y;
    floodfillstack.Push(start);
    while (floodfillstack.Pop(coords)) {
        int cy = y;
        while (cy >= 0 && ci.True(occupied, x, cy))
            --cy;
        ++cy;
        unsigned int spanleft = 0;
        unsigned int spanright = 0;
        while (cy < ci.grid.dims.y && ci.True(occupied, x, cy)) {
            ci.Set(connected, x, cy);
            ci.Clear(occupied, x, cy);
            if (!spanleft && x > 0 && ci.True(occupied, x - 1, cy)) {
                floodfillstack.Push(C2iVector(x - 1, cy));
                spanleft = 1;
            } else if (spanleft && x > 0 && ci.False(occupied, x - 1, cy)) {
                spanleft = 0;
            }
            if (!spanright && x < ci.grid.dims.x - 1 && ci.True(occupied, x + 1, cy)) {
                floodfillstack.Push(C2iVector(x + 1, cy));
                spanright = 1;
            } else if (spanright && x < ci.grid.dims.x - 1 && ci.False(occupied, x + 1, cy)) {
                spanright = 0;
            }
            ++cy;
        }
    }
}
}

namespace NRadEngine { namespace NRadGame {
inline void CR14FutureCuttableCS::FloodFill(const SR14FutureCuttableCI &ci, const CTable<unsigned int> &indices) {
    R14_ASSERT(indices.Used() > 0);
    occupied.ClearAll();
    for (unsigned __int64 i = 0; i < indices.Used(); ++i)
        occupied.Set(indices[i]);
    FloodFill(ci, ci.boxes[indices[0]].coords);
}
}}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::FloodFill(const SR14FutureCuttableCI &ci, unsigned int bodyidx)
{
    R14_ASSERT(bodyidx < ci.bodies.Used());
    const SR14FutureCuttableCI::SBodyData &bodydata = ci.bodies[bodyidx];
    CTable<unsigned int> localboxindices;
    localboxindices.SetExternalReadOnly(ci.boxindices.GetEntry(bodydata.boxofs), bodydata.nboxes);
    FloodFill(ci, localboxindices);
}
}
namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::CheckBodyForSplitting(SCompactPoolHandle hcomp, unsigned int bodyidx)
{
    SR14FutureCuttableCI &ci = components.Get(hcomp);
    SR14FutureCuttableCI::SBodyData &bodydata = ci.bodies[bodyidx];
    SR14FutureCuttableCI::SPhBodyData &phbodydata = ci.phbodies[bodyidx];
    CR14PlayerNavCS::MT *playercs = hplayer.ComponentSystem<CR14PlayerNavCS>();
    R14_ASSERT(bodydata.nboxes > 0);
    SCompactPoolHandle hplayernavpool = hplayer.Component();
    FloodFill(ci, bodyidx);
    oldboxindices.RemoveAll();
    for (unsigned __int64 i = 0, numpts = 3; i < numpts; ++i)
        splitboxindices[i].RemoveAll();
    for (unsigned int localboxidx = 0; localboxidx < bodydata.nboxes; ++localboxidx) {
        const unsigned int boxidx = ci.boxindices[bodydata.boxofs + localboxidx];
        if (connected.True(boxidx))
            oldboxindices.Grow(boxidx);
        else
            splitboxindices[0].Grow(boxidx);
    }
    for (unsigned __int64 i = 0, numpts = 2; i < numpts; ++i) {
        if (splitboxindices[i].Used() > 0) {
            FloodFill(ci, splitboxindices[i]);
            for (unsigned __int64 j = 0; j < splitboxindices[i].Used();) {
                const unsigned int boxidx = splitboxindices[i][j];
                if (connected.False(boxidx)) {
                    splitboxindices[i + 1].Grow(boxidx);
                    splitboxindices[i].Remove(j, 1);
                } else {
                    ++j;
                }
            }
        } else {
            break;
        }
    }
    unsigned int splitboxcnt = 0;
    for (unsigned __int64 i = 0, numpts = 3; i < numpts; ++i)
        splitboxcnt += uint32_(splitboxindices[i].Used());
    if (splitboxcnt > 0) {
        unsigned int newbodyindices[3] = {0xffffffff, 0xffffffff, 0xffffffff};
        CPhId bodyids[4];
        const unsigned int noldboxes = uint32_(oldboxindices.Used());
        ci.boxindices.Remove(bodydata.boxofs + noldboxes, splitboxcnt);
        for (unsigned int i = 0; i < noldboxes; ++i)
            ci.boxindices[bodydata.boxofs + i] = oldboxindices[i];
        bodydata.nboxes = noldboxes;
        for (unsigned int i = bodyidx + 1, nbodies = uint32_(ci.bodies.Used()); i < nbodies; ++i)
            ci.bodies[i].boxofs -= splitboxcnt;
        C3Vector oldvel = zone->Body(phbodydata.body).Velocity();
        C3Vector oldangvel = zone->Body(phbodydata.body).AngularVelocity();
        C3Vector oldcom = zone->Body(phbodydata.body).COMImmediate();
        for (unsigned __int64 i = 0, numpts = 3; i < numpts; ++i) {
            const CTable<unsigned int> &newboxindices = splitboxindices[i];
            unsigned int &newbodyidx = newbodyindices[i];
            CPhId &newbodyid = bodyids[i];
            const unsigned int newboxcnt = uint32_(newboxindices.Used());
            if (ci.BigEnough(newboxcnt)) {
                ci.bodies.Grow();
                ci.phbodies.Grow();
                ci.phevents.Grow();
                SR14FutureCuttableCI::SBodyData &newbodydata = ci.bodies.GetLast();
                SR14FutureCuttableCI::SPhBodyData &newphbodydata = ci.phbodies.GetLast();
                newbodyidx = uint32_(ci.bodies.Last());
                newphbodydata.xf = phbodydata.xf;
                newphbodydata.ixf = phbodydata.ixf;
                newphbodydata.body = zone->CreateBody();
                newbodyid = newphbodydata.body;
                newbodydata.boxofs = uint32_(ci.boxindices.Used());
                newbodydata.nboxes = newboxcnt;
                for (unsigned int b = 0; b < newboxcnt; ++b)
                    { const unsigned int boxidx = newboxindices[b]; ci.boxes[boxidx].bodyidx = newbodyidx; }
                ci.boxindices.Append(newboxindices);
            } else {
                for (unsigned int b = 0; b < newboxcnt; ++b) {
                    const unsigned int boxidx = newboxindices[b];
                    ci.boxes[boxidx].bodyidx = 0xffffffff;
                    if (ci.grid.bordercells.FindAndRemove(boxidx))
                        ci.grid.borderflags[boxidx] = 0;
                }
            }
        }
        unsigned int isholding[2];
        if (ci.BigEnough(bodydata.nboxes)) {
            isholding[0] = playercs->IsHoldingBody(hplayernavpool, eLeftArm, phbodydata.body);
            isholding[1] = playercs->IsHoldingBody(hplayernavpool, eRightArm, phbodydata.body);
            UpdateBody(hcomp, bodyidx);
            bodyids[3] = phbodydata.body;
            if (!bodydata.isstatic) {
                CThreadData<CRandom, 0> rng;
                CPhBody &body = zone->Body(phbodydata.body);
                C3Vector newcom = body.COMImmediate();
                C3Vector newdir = (newcom - oldcom).Normalized();
                body.SetVelocity(body.Velocity() + newdir * kCutBreakAwayVelocity, 0);
                body.SetAngularVelocity(body.AngularVelocity() + kCutBreakAwayVelocity * C3Vector(rng->reals_(), rng->reals_(), rng->reals_()));
            }
        }
        for (unsigned __int64 i = 0, numpts = 3; i < numpts; ++i) {
            if (ci.BigEnough(uint32_(splitboxindices[i].Used()))) {
                const unsigned int newbodyidx = newbodyindices[i];
                const SR14FutureCuttableCI::SBodyData &newbodydata = ci.bodies[newbodyidx];
                const SR14FutureCuttableCI::SPhBodyData &newphbodydata = ci.phbodies[newbodyidx];
                UpdateBody(hcomp, newbodyindices[i]);
                if (!newbodydata.isstatic) {
                    zone->Body(newphbodydata.body).SetVelocity(oldvel, 0);
                    zone->Body(newphbodydata.body).SetAngularVelocity(oldangvel);
                    CThreadData<CRandom, 0> rng;
                    CPhBody &body = zone->Body(newphbodydata.body);
                    C3Vector newcom = body.COMImmediate();
                    C3Vector newdir = (newcom - oldcom).Normalized();
                    body.SetVelocity(body.Velocity() + newdir * kCutBreakAwayVelocity, 0);
                    body.SetAngularVelocity(body.AngularVelocity() + kCutBreakAwayVelocity * C3Vector(rng->reals_(), rng->reals_(), rng->reals_()));
                }
            }
        }
        if (isholding[0])
            playercs->DeferredForceGrab<4>(hplayernavpool, eLeftArm, bodyids, 0);
        if (isholding[1])
            playercs->DeferredForceGrab<4>(hplayernavpool, eRightArm, bodyids, 0);
        if (!ci.BigEnough(bodydata.nboxes))
            RemoveBody(hcomp, bodyidx);
    } else {
        unsigned int isholding[2];
        isholding[0] = playercs->IsHoldingBody(hplayernavpool, eLeftArm, phbodydata.body);
        isholding[1] = playercs->IsHoldingBody(hplayernavpool, eRightArm, phbodydata.body);
        UpdateBody(hcomp, bodyidx);
        if (isholding[0])
            playercs->DeferredForceGrab(hplayernavpool, eLeftArm, phbodydata.body, 0);
        if (isholding[1])
            playercs->DeferredForceGrab(hplayernavpool, eRightArm, phbodydata.body, 0);
    }
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::RemoveBoxFromBody(SCompactPoolHandle hcomp, unsigned int bodyidx, unsigned int boxidx)
{
    SR14FutureCuttableCI &ci = components.Get(hcomp);
    SR14FutureCuttableCI::SBodyData &bodydata = ci.bodies[bodyidx];
    ci.removedboxes.Grow(boxidx);
    if (!ci.BigEnough(bodydata.nboxes - 1)) {
        RemoveBody(hcomp, bodyidx);
        return;
    }
    ci.boxes[boxidx].bodyidx = 0xffffffff;
    if (ci.grid.bordercells.FindAndRemove(boxidx))
        ci.grid.borderflags[boxidx] = 0;
    const C2iVector &coords = ci.boxes[boxidx].coords;
    for (unsigned int ndir = 0; ndir < 4; ++ndir) {
        C2iVector ncoords = coords + kNeighborDir[ndir];
        if (ncoords.x < 0 || ncoords.x >= ci.grid.dims.x || ncoords.y < 0 || ncoords.y >= ci.grid.dims.y || !ci.IsBoxPartOfBody(bodyidx, ncoords))
            continue;
        const unsigned int nboxidx = ncoords.y * ci.grid.dims.x + ncoords.x;
        unsigned char &bflags = ci.grid.borderflags[nboxidx];
        bflags = 0xf;
        for (unsigned int nndir = 0; nndir < 4; ++nndir) {
            const C2iVector nncoords = ncoords + kNeighborDir[nndir];
            if (nncoords.x < 0 || nncoords.x >= ci.grid.dims.x || nncoords.y < 0 || nncoords.y >= ci.grid.dims.y || !ci.IsBoxPartOfBody(bodyidx, nncoords))
                continue;
            bflags &= ~(1 << nndir);
        }
        ci.grid.bordercells.Add(nboxidx);
    }
    const unsigned int localboxidx = ci.LocalBoxIndex(bodyidx, boxidx);
    const unsigned int listidx = bodydata.boxofs + localboxidx;
    ci.boxindices.Remove(listidx, 1);
    for (unsigned int b = bodyidx + 1, nbodies = uint32_(ci.bodies.Used()); b < nbodies; ++b)
        ci.bodies[b].boxofs--;
    --bodydata.nboxes;
    CheckBodyForSplitting(hcomp, bodyidx);
    const SComponentID &compid = components.Owner(hcomp);
    const SR14FutureCuttableCD::SBuilt &cd = (*datatable)[ci.dataidx];
    const float percent = Progress(hcomp);
    while (ci.cutevtidx != 0xffffffff && CMath::FuzzyCmpLE(cd.cutpercents[ci.cutevtidx], percent, FLT_EPSILON))
        gamespace->SendComponentEventGlobal(cd.cutevts[ci.cutevtidx--], compid.actor, compid.componentname);
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::DetectStaticBox(const SR14FutureCuttableCI &ci, const SR14FutureCuttableCD::SBuilt &data, const CTransfQ &bodyxf, SR14FutureCuttableCI::SBoxData &boxdata) const
{
    if (data.DetectStaticRegions()) {
        boxdata.isstatic = 0;
        if (data.staticdetectdist >= 0.0f) {
            const float kOffset = 0.01f;
            const C3Vector center = ci.Local(boxdata.coords);
            const CRay detectray = CRay(center + C3Vector::unitz * kOffset, -C3Vector::unitz * (kOffset + data.staticdetectdist)).Transform(bodyxf);
            SBVHHit hit;
            boxdata.isstatic = gamespace->LocalStaticRaycast(detectray, hit);
        }
    } else {
        boxdata.isstatic = data.StaticRegionExclusionMode();
        if (data.staticregions.Used() > 0) {
            CBox box;
            for (unsigned __int64 i = 0; i < data.staticregions.Used(); ++i) {
                const CBox &region = data.staticregions[i];
                box.b = box.t = C3Vector(ci.Local(boxdata.coords));
                box.Stretch(C3Vector(ci.grid.halfcellsz, ci.grid.halfcellsz, ci.grid.halfthickness));
                if (region.Encloses(box)) {
                    boxdata.isstatic = data.StaticRegionInclusionMode();
                    break;
                }
            }
        }
    }
}
}
namespace NRadEngine {
unsigned int NRadGame::CR14FutureCuttableCS::ShapeMatchConstraint(const SPhCustomConstraintEventRecord &rec)
{
    CUTTABLE_CHECK(attachgraph.dirty == false);
    unsigned int attachofs = 0;
    for (unsigned __int64 frameidx = 0; frameidx < attachframes.Used(); ++frameidx) {
        SAttachFrame &frame = attachframes[frameidx];
        R14_ASSERT(frame.nattach > 0);
        unsigned int skip = 1;
        for (unsigned int i = 0; i < frame.nattach; ++i) {
            const unsigned int attachidx = attachofs + i;
            const SAttach &att = attachments[attachidx];
            const CPhBody *body = att.body.ResolveBody();
            R14_ASSERT(body != 0);
            R14_ASSERT(body->Active());
            R14_ASSERT(body->DynamicMode());
            R14_ASSERT(body->EarlyFailure() == false);
            if (!body->Asleep()) {
                skip = 0;
                break;
            }
        }
        if (!skip) {
            for (unsigned int i = 0; i < frame.nattach; ++i) {
                const unsigned int attachidx = attachofs + i;
                const SAttach &att = attachments[attachidx];
                CPhBody *body = att.body.ResolveBody();
                body->WakeUp_(0);
            }
            for (unsigned int i = 0; i < frame.nattach; ++i) {
                const unsigned int attachidx = attachofs + i;
                const SAttach &att = attachments[attachidx];
                CPhBody *body = att.body.ResolveBody();
                body->GoToTimeT_(body->ItemZone().SubstepTimeRatioInv());
                body->BeginSubstep(rec.inviter);
            }
            frame.com = C3Vector::zero;
            float combinedmass = 0.0f;
            for (unsigned int i = 0; i < frame.nattach; ++i) {
                const unsigned int attachidx = attachofs + i;
                const SAttach &att = attachments[attachidx];
                const CPhBody *body = att.body.ResolveBody();
                if (body->Priority() == frame.priority) {
                    const float mass = body->DefMass();
                    combinedmass += mass;
                    frame.com += CGeoMath::CenterOfMassParticle(body->PRange()) * mass;
                }
            }
            if (combinedmass > FLT_EPSILON)
                frame.com /= combinedmass;
            C34Matrix oepm(0.0f);
            for (unsigned int i = 0; i < frame.nattach; ++i) {
                const unsigned int attachidx = attachofs + i;
                const SAttach &att = attachments[attachidx];
                const CPhBody *body = att.body.ResolveBody();
                if (body->Priority() == frame.priority) {
                    CGeoMath::SVectors offrange(&att.poffsets[0].x, sizeof(C3Vector), att.poffsets.Used());
                    const float mass = body->DefMass();
                    CGeoMath::PrepareOrientation(oepm, frame.com, body->PRange(), offrange, att.comoff, mass, CGeoMath::SCluster(), 0);
                }
            }
            frame.ori = CGeoMath::FinalizeOrientation(oepm, frame.eigen);
            C33Matrix ori(false);
            ToRotation_(frame.ori, ori);
            const float strength = CGeoMath::LinearizeStrength(1.0f, rec.inviter);
            for (unsigned int i = 0; i < frame.nattach; ++i) {
                const unsigned int attachidx = attachofs + i;
                const SAttach &att = attachments[attachidx];
                CPhBody *body = att.body.ResolveBody();
                for (unsigned __int64 pidx = 0; pidx < body->Particles().Used(); ++pidx) {
                    const C3Vector goal = frame.com + (att.poffsets[pidx] + att.comoff) * ori;
                    CPhParticle &particle = body->Particles()[pidx];
                    particle.p = CMath::Lerp(strength, particle.p, goal);
                }
                body->GoToTimeT_(body->ItemZone().SubstepTimeRatio());
            }
        }
        attachofs += frame.nattach;
    }
    return 0;
}
}

namespace NRadEngine {
int NRadGame::CR14FutureCuttableCS::InitFutureCuttableCI(SR14FutureCuttableCI &ci, const SR14FutureCuttableCD::SBuilt &data, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *userdata)
{
    ci.dataidx = uint16_(dataidx);
    ci.cancut = data.cancut;
    ci.grid.min = data.grid.min;
    ci.grid.dims = data.grid.dims;
    ci.grid.idims = data.grid.idims;
    ci.grid.cellsz = data.grid.cellsz;
    ci.grid.icellsz = data.grid.icellsz;
    ci.grid.halfcellsz = data.grid.halfcellsz;
    ci.grid.thickness = data.grid.thickness;
    ci.grid.halfthickness = data.grid.halfthickness;
    ci.grid.volumepercell = data.grid.volumepercell;
    ci.grid.masspercell = data.grid.masspercell;
    ci.grid.cellhp = data.grid.cellhp;
    const unsigned int ncells = ci.grid.dims.x * ci.grid.dims.y;
    ci.grid.bordercells.Setup(CMemParmsT<unsigned __int64>(ncells, 0, mspace));
    ci.grid.borderflags.Setup(CMemParmsT<unsigned __int64>(ncells, 0, mspace));
    ci.grid.bordercells.SetUsed(data.grid.bordercells.Used(), 0);
    ci.grid.borderflags.GrowAll();
    CMemory::Copy(ci.grid.bordercells.Get(), data.grid.bordercells.Get(), data.grid.bordercells.UsedSize());
    CMemory::Copy(ci.grid.borderflags.Get(), data.grid.borderflags.Get(), data.grid.borderflags.UsedSize());
    ci.staticthreshold = data.staticthreshold;
    ci.phfx = data.phfx;
    ci.cutevtidx = uint32_(data.cutevts.Used()) - 1;
    ci.boxes.Setup(CMemParmsT<unsigned __int64>(ncells, 0, mspace));
    ci.bodies.Setup(CMemParmsT<unsigned __int64>((ncells + 1) / 2, 0, mspace), 0);
    ci.phbodies.Setup(CMemParmsT<unsigned __int64>((ncells + 1) / 2, 0, mspace), 0);
    ci.phevents.Setup(CMemParmsT<unsigned __int64>((ncells + 1) / 2, 0, mspace), 0);
    ci.boxindices.Setup(CMemParmsT<unsigned __int64>(ncells, 0, mspace));
    ci.boxes.GrowAll();
    ci.bodies.Grow();
    ci.phbodies.Grow();
    ci.phevents.Grow();
    SR14FutureCuttableCI::SBodyData &bodydata = ci.bodies.GetLast();
    SR14FutureCuttableCI::SPhBodyData &phbodydata = ci.phbodies.GetLast();
    bodydata.boxofs = 0;
    phbodydata.xf = data.initialxf;
    phbodydata.ixf = phbodydata.xf.Inverse();
    ci.nboxes = bodydata.nboxes = uint32_(data.startingcells.Used());
    ci.inboxes = 1.0f / ci.nboxes;
    ci.removedboxes.Setup(CMemParmsT<unsigned __int64>(ci.nboxes, 0, mspace));
    ci.hp = 0.0f;
    for (unsigned int y = 0; y < (unsigned int)ci.grid.dims.y; ++y) {
        for (unsigned int x = 0; x < (unsigned int)ci.grid.dims.x; ++x) {
            const unsigned int boxidx = y * ci.grid.dims.x + x;
            SR14FutureCuttableCI::SBoxData &boxdata = ci.boxes[boxidx];
            boxdata.coords.x = x;
            boxdata.coords.y = y;
            CMemory::Fill(boxdata.connectedbodies, 0xff, sizeof(boxdata.connectedbodies));
            if (data.startingcells.Contains(boxidx)) {
                boxdata.bodyidx = 0;
                boxdata.hp = ci.grid.cellhp;
                ci.hp += ci.grid.cellhp;
                DetectStaticBox(ci, data, phbodydata.xf, boxdata);
                ci.boxindices.Grow(boxidx);
            } else {
                boxdata.bodyidx = 0xffffffff;
                boxdata.hp = 0.0f;
            }
        }
    }
    ci.maxhp = ci.hp;
    ci.sparks = RAD_NEW_IN_(*mspace, CGPUParticleSystemNode)(CGPUParticleSystemNode::DefaultInit());
    RAD_CHECK(ci.sparks->LoadAndInit(data.sparks, CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f)));
    ci.sparks->LinkToParent(CGlobal<CEngine>::Instance()->RootNode3D());
    ci.sparks->ParticleEffect().SetEmissionRateScale(0.0f);
    ci.model = RAD_NEW_IN_(*mspace, CModel)(0, CModel::DefaultInit());
    ci.model->SetVisible(0);
    CModelLoadOptions options;
    options.SetHasPhysics(0);
    while (!ci.model->Initialized()) {
        RAD_CHECK(ci.model->LoadHeartbeat(data.model, options));
        CFiber::Suspend(0);
    }
    ci.model->LinkToParent(CGlobal<CEngine>::Instance()->RootNode3D());
    ci.rendercontext = cuttingrenderer->CreateContext(ci.model, ci.grid.dims.x, ci.grid.dims.y, data.texeldensity);
    if (!ci.rendercontext)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(0x11ff, 0x1200), RAD_SYM("RAD:CODE ERROR"), "Failed to create a cutting render context for actor '%s'", gamespace->ActorDisplayName(compid.actor));
    ci.uvmode = data.uvmode;
    ci.ustart = data.ustart;
    ci.umag = data.umag;
    ci.vstart = data.vstart;
    ci.vmag = data.vmag;
    ci.rendercontext->enabled = 0;
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
void CR14FutureCuttableCS::OnEnabledAfterComponents() { UpdateAttachments(); }
}}
namespace NRadEngine { namespace NRadGame {
void CR14FutureCuttableCS::OnDisabledAfterComponents() { UpdateAttachments(); }
}}
namespace NRadEngine {

}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::OnComponentEnabled(SCompactPoolHandle hcomp)
{
    SR14FutureCuttableCI &ci = components.Get(hcomp);
    for (unsigned int bodyidx = 0, nbodies = uint32_(ci.bodies.Used()); bodyidx < nbodies; ++bodyidx) {
        const SR14FutureCuttableCI::SBodyData &bodydata = ci.bodies[bodyidx];
        const SR14FutureCuttableCI::SPhBodyData &phbodydata = ci.phbodies[bodyidx];
        CPhBody &body = zone->Body(phbodydata.body);
        body.SetLocallyActive(1, 1);
        for (unsigned int i = 0; i < bodydata.nattach; ++i) {
            const unsigned int attachidx = bodydata.attachofs + i;
            const SR14FutureCuttableCI::SAttach &attach = ci.attachments[attachidx];
            if (attach.body.Id() == phbodydata.body)
                continue;
            attachgraph.Link(body.Target(), attach.body);
        }
    }
    ci.model->SetVisible(1);
    ci.rendercontext->enabled = 1;
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::OnComponentDisabled(SCompactPoolHandle hcomp)
{
    SR14FutureCuttableCI &ci = components.Get(hcomp);
    for (unsigned int bodyidx = 0, nbodies = uint32_(ci.bodies.Used()); bodyidx < nbodies; ++bodyidx) {
        const SR14FutureCuttableCI::SBodyData &bodydata = ci.bodies[bodyidx];
        const SR14FutureCuttableCI::SPhBodyData &phbodydata = ci.phbodies[bodyidx];
        CPhBody &body = zone->Body(phbodydata.body);
        body.SetLocallyActive(0, 1);
        if (bodydata.nattach > 0 && attachgraph.IDs().Used() > 0)
            attachgraph.Remove(body.Target());
    }
    ci.model->SetVisible(0);
    ci.rendercontext->enabled = 0;
}
}

namespace NRadEngine {
int NRadGame::CR14FutureCuttableCS::SaveLoadInternal(CGameSaveStream &stream)
{
    stream.Copy(cutindices);
    if (stream.Loading())
        attachgraph.RemoveAll();
    RAD_CHECK(SaveLoadComponentInstances(stream, components));
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
int CR14FutureCuttableCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::UpdateBodies()
{
    unsigned int ncuts = CMath::Min<unsigned int>(1, uint32_(cutindices.Used()));
    SPendingCut cut;
    while (ncuts > 0 && cutindices.Dequeue(cut)) {
        if (components.Enabled(cut.hcomp) && RemoveBox(cut.hcomp, cut.boxidx)) {
            --ncuts;
        } else {
            const SR14FutureCuttableCI &ci = components.Get(cut.hcomp);
            if (ci.bodies.Used() > 0)
                cutindices.Enqueue(cut);
        }
    }
    if (todisable.Valid()) {
        DisableComponentT(components, todisable, eEnableComponent);
        todisable.Invalidate();
    }
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14FutureCuttableCS::WantsToBeStatic(const CPhBody &body) const {
    if (body.Context())
    {
        if (body.Context()->IsType<CPhysicsCS::MT>())
            return static_cast<CPhysicsCS::MT *>(body.Context())->StaticOnInit(SCompactPoolHandle((unsigned int)body.IntContext()));
        else if (body.Context()->IsType<MT>())
        {
            SCompactPoolHandle hcomp((unsigned int)(body.IntContext() >> 32));
            const unsigned int bodyidx = (unsigned int)body.IntContext();
            return components.Get(hcomp).bodies[bodyidx].wantsstatic;
        }
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14FutureCuttableCS::SetBodyMode(const CPhBody &body, unsigned int isstatic) {
    if (body.Context())
    {
        if (body.Context()->IsType<CPhysicsCS::MT>())
        {
            CPhysicsCS::MT *cs = static_cast<CPhysicsCS::MT *>(body.Context());
            SCompactPoolHandle hcomp((unsigned int)body.IntContext());
            isstatic ? cs->DeferredSetStaticMode(hcomp) : cs->DeferredSetDynamicMode(hcomp);
        }
        else if (body.Context()->IsType<MT>())
        {
            SCompactPoolHandle hcomp((unsigned int)(body.IntContext() >> 32));
            const unsigned int bodyidx = (unsigned int)body.IntContext();
            isstatic ? SetStaticMode(hcomp, bodyidx) : SetDynamicMode(hcomp, bodyidx);
        }
    }
}
}}
namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::UpdateAttachments()
{
    if (!attachgraph.dirty)
        return;
    CPhBody *body;
    unsigned int isstatic;
    const CGraphT<CAttachGraph::SVertex, CEdge> &graph = attachgraph.Graph();
    const CMap<CPhTarget, unsigned int> &ids = attachgraph.IDs();
    for (unsigned __int64 i = ids.Used() - 1; i != (unsigned __int64)-1; --i) {
        unsigned int vhandle = ids.GetValue(i);
        if (graph.IsSourceLeaf(vhandle)) {
            R14_ASSERT(graph.IsTargetLeaf(vhandle));
            const CPhTarget &id = ids.GetKeyID(i);
            body = id.ResolveBody();
            R14_ASSERT(body != 0);
            if (!WantsToBeStatic(*body))
                body->SetDynamicMode();
            attachgraph.Remove(id);
        }
    }
    attachgraph.dirty = 0;
    const unsigned int nids = uint32_(ids.Used());
    if (nids == 0) {
        if (shapematchhandle != (unsigned __int64)-1) {
            CEventDB &phevtdb = CGlobal<CPhSystem>(0)->EventDB();
            phevtdb.UnregisterListener<SPhCustomConstraintEventRecord>(shapematchhandle);
            shapematchhandle = (unsigned __int64)-1;
        }
        return;
    }
    if (shapematchhandle == (unsigned __int64)-1) {
        CEventDB &phevtdb = CGlobal<CPhSystem>(0)->EventDB();
        CSymbol64 filter = SPhCustomConstraintEventRecord::MakeFilter(SPhCustomConstraintEventRecord::eBeforeExternalConstraints, *zone);
        shapematchhandle = phevtdb.RegisterListener<SPhCustomConstraintEventRecord>(filter,
            CCallback<const SPhCustomConstraintEventRecord &, unsigned int>::Create<CR14FutureCuttableCS, &CR14FutureCuttableCS::ShapeMatchConstraint>(this));
    }
    CSet<CPhBody *, CTable> visited;
    CSet<CPhBody *, CTable> visiting;
    CStack<unsigned int, CTable> stack;
    visited.Setup(CMemParmsT<unsigned __int64>(nids, 0, CThreadData<CStackAllocator, 0>::Instance()));
    visiting.Setup(CMemParmsT<unsigned __int64>(nids, 0, CThreadData<CStackAllocator, 0>::Instance()));
    stack.Setup(CMemParmsT<unsigned __int64>(nids - 1, 0, CThreadData<CStackAllocator, 0>::Instance()));
    attachframes.RemoveAll();
    attachments.RemoveAll();
    for (unsigned int vidx = 0; vidx < nids; ++vidx) {
        unsigned int vhandle = ids.GetValue(vidx);
        body = graph.Vertex(vhandle).body.ResolveBody();
        R14_ASSERT(body != 0);
        if (visited.Contains(body))
            continue;
        isstatic = 0;
        stack.Push(vhandle);
        while (stack.Pop(vhandle)) {
            const CAttachGraph::SVertex &v = graph.Vertex(vhandle);
            body = v.body.ResolveBody();
            R14_ASSERT(body != 0);
            R14_ASSERT(!visited.Contains(body) && !visiting.Contains(body));
            isstatic = isstatic || WantsToBeStatic(*body);
            visiting.Add(body);
            for (CGraphT<CAttachGraph::SVertex, CEdge>::CIterator it = graph.BeginIter(v, graph.eTargetIterator); it != graph.EndIter(); ++it) {
                body = graph.Vertex(it->ID()).body.ResolveBody();
                R14_ASSERT(body != 0);
                if (!visiting.Contains(body)) {
                    R14_ASSERT(!visited.Contains(body));
                    stack.Push(it->ID());
                }
            }
        }
        for (unsigned __int64 i = 0; i < visiting.Used(); ++i)
            SetBodyMode(*visiting[i], isstatic);
        if (visiting.Used() > 1 && !isstatic) {
            attachframes.Grow();
            SAttachFrame &frame = attachframes.GetLast();
            frame.nattach = uint32_(visiting.Used());
            frame.priority = -INFINITY;
            for (unsigned int i = 0; i < frame.nattach; ++i) {
                body = visiting[i];
                frame.priority = CMath::Max(frame.priority, body->Priority());
            }
            R14_ASSERT(frame.priority != kRealMInf);
            float combinedmass = 0.0f;
            for (unsigned int i = 0; i < frame.nattach; ++i) {
                body = visiting[i];
                if (body->Priority() == frame.priority) {
                    const float mass = body->DefMass();
                    combinedmass += mass;
                    frame.com += body->COMImmediate() * mass;
                }
            }
            if (combinedmass > FLT_EPSILON)
                frame.com /= combinedmass;
            for (unsigned int i = 0; i < frame.nattach; ++i) {
                body = visiting[i];
                R14_ASSERT(body->NumParticles() > 0);
                attachments.Grow();
                SAttach &attach = attachments.GetLast();
                attach.body = body->Target();
                attach.comoff = body->COMImmediate() - frame.com;
                const CStreamTable<C3Vector> &poffsets = body->Geo().ParticleOffsets();
                attach.poffsets.Setup(CMemParmsT<unsigned __int64>(poffsets.Used(), 0, body->ItemZone().Allocator()));
                attach.poffsets.GrowAll();
                for (unsigned __int64 pidx = 0; pidx < poffsets.Used(); ++pidx)
                    attach.poffsets[pidx] = poffsets[pidx] * body->OrientImmediate();
            }
        }
        visited.AddSet(visiting);
        visiting.RemoveAll();
    }
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14FutureCuttableCS::PhCollisionFailureCb(const SPhSeparatedEventRecord &event)
{
    zone->AddUniqueRecoverableExclusionRecord(event.collider, event.collidee, 0.0f, 0xffff);
    return 0;
}
}}

namespace NRadEngine {
int NRadGame::CR14FutureCuttableCS::Initialize()
{
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    zone = gamespace->ResolveZone();
    R14_ASSERT(zone != 0);
    cuttingrenderer = CGlobal<CR14Game>(0)->CuttingRenderer();
    R14_ASSERT(cuttingrenderer != 0);
    hplayer.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    R14_ASSERT(hplayer.Valid());
    hcutter.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14FutureCuttableCS::InitFutureCuttableCI, 0));
    RAD_RETURN_ON_ERROR(InitializePhysics());
    UpdateAttachments();
    attachgraph.dirty = 1;
    unsigned int maxgridsz = 0;
    for (unsigned short i = 0; i < components.numitems; ++i) {
        const SR14FutureCuttableCI &ci = components.entries[i];
        maxgridsz = CMath::Max(maxgridsz, ci.NCells());
    }
    cutindices.Setup(CMemParmsT<unsigned __int64>(maxgridsz, 0, mspace));
    oldboxindices.Setup(CMemParmsT<unsigned __int64>(maxgridsz, 0, mspace));
    for (unsigned __int64 i = 0; i < 3; ++i)
        splitboxindices[i].Setup(CMemParmsT<unsigned __int64>(maxgridsz, 0, mspace));
    occupied.Setup(mspace, maxgridsz);
    connected.Setup(mspace, maxgridsz);
    floodfillstack.Setup(CMemParmsT<unsigned __int64>(maxgridsz, 0, mspace));
    damagerecords.Initialize(2);
    return 0;
}
}

namespace NRadEngine {
int NRadGame::CR14FutureCuttableCS::InitializePhysics()
{
    shapematchhandle = (unsigned __int64)-1;
    unsigned int nedges = 0;
    unsigned int nverts = 0;
    for (unsigned short i = 0; i < components.numitems; ++i) {
        const SR14FutureCuttableCI &ci = components.entries[i];
        nverts += uint32_((ci.grid.bordercells.Used() + 1) / 2 * 4);
        nedges += nverts * 2;
    }
    attachgraph.Prealloc(*mspace, nverts, nedges);
    attachframes.Setup(CMemParmsT<unsigned __int64>(nverts / 2, 0, mspace), 0);
    attachments.Setup(CMemParmsT<unsigned __int64>(nverts, 0, mspace), 0);
    for (unsigned short idx = 0; idx < components.numitems; ++idx) {
        const SCompactPoolHandle hcomp = components.HandleFromCompactIndex(idx);
        SR14FutureCuttableCI &ci = components.entries[idx];
        const SR14FutureCuttableCD::SBuilt &cd = (*datatable)[ci.dataidx];
        SR14FutureCuttableCI::SPhBodyData &phbodydata = ci.phbodies[0];
        phbodydata.body = zone->CreateBody();
        const unsigned int nconnectedbodies = uint32_(cd.connectedbodies.Used());
        if (nconnectedbodies > 0) {
            ci.connectedbodies.Setup(CMemParmsT<unsigned __int64>(nconnectedbodies, 0, mspace));
            ci.attachments.Setup(CMemParmsT<unsigned __int64>((ci.grid.bordercells.Used() + 1) / 2 * 4, 0, mspace));
            ci.connectedbodies.GrowAll();
            CLocalComponentHandle<CPhysicsCS> hphysics;
            for (unsigned int i = 0; i < nconnectedbodies; ++i) {
                const CSymbol64 actorname = cd.connectedbodies[i].actor.NodeID();
                const CSymbol64 componentname = cd.connectedbodies[i].component;
                hphysics.Find(gamespace, actorname, componentname);
                if (!hphysics.Valid())
                    return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(5265, 5266), RAD_SYM("RAD:DATA ERROR"), "Couldn't find a physics component named '%s' on actor '%s'", componentname.String(), actorname.String());
                ci.connectedbodies[i] = hphysics.ComponentSystem<CPhysicsCS>()->GetST()->PrimaryBody(hphysics.Component());
                const CPhBody *body = ci.connectedbodies[i].ResolveBody();
                if (!body)
                    return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(5275, 5276), RAD_SYM("RAD:DATA ERROR"), "Physics component named '%s' on actor '%s' has no primary body", componentname.String(), actorname.String());
                if (body->EffectBody())
                    return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(5280, 5281), RAD_SYM("RAD:DATA ERROR"), "Physics component named '%s' on actor '%s' is for a sphere effect body", componentname.String(), actorname.String());
            }
            for (unsigned __int64 i = 0; i < ci.grid.bordercells.Used(); ++i) {
                SR14FutureCuttableCI::SBoxData &boxdata = ci.boxes[ci.grid.bordercells[i]];
                for (unsigned __int64 dir = 0; dir < 4; ++dir)
                    boxdata.connectedbodies[dir] = cd.bordercellconnections[i * 4 + dir];
            }
        }
        UpdateBody(hcomp, 0);
        CFiber::Suspend(0);
    }
    return 0;
}
}

namespace NRadEngine {
int NRadGame::CR14FutureCuttableCS::RemoveReferences()
{
    if (shapematchhandle != (unsigned __int64)-1) {
        CGlobal<CPhSystem>(0)->EventDB().UnregisterListener<SPhCustomConstraintEventRecord>(shapematchhandle);
        shapematchhandle = (unsigned __int64)-1;
    }
    return CComponentSystem::RemoveReferences();
}
}

namespace NRadEngine {
int NRadGame::CR14FutureCuttableCS::Shutdown()
{
    oldboxindices.Reset();
    for (unsigned __int64 i = 0; i < 3; ++i)
        splitboxindices[i].Reset();
    occupied.Reset();
    connected.Reset();
    floodfillstack.Reset();
    damagerecords.Shutdown();
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14FutureCuttableCI &ci = components.entries[i];
        for (unsigned int bodyidx = 0, nbodies = uint32_(ci.bodies.Used()); bodyidx < nbodies; ++bodyidx) {
            const SR14FutureCuttableCI::SPhBodyData &phbodydata = ci.phbodies[bodyidx];
            SR14FutureCuttableCI::SPhEventData &pheventdata = ci.phevents[bodyidx];
            CEventDB &events = CGlobal<CPhSystem>(0)->EventDB();
            if (pheventdata.collfailcb != (unsigned __int64)-1) {
                events.UnregisterListener<SPhSeparatedEventRecord>(pheventdata.collfailcb);
                pheventdata.collfailcb = (unsigned __int64)-1;
            }
            if (phbodydata.body != 0xffffffff)
                zone->DeleteBody(phbodydata.body);
        }
        cuttingrenderer->DestroyContext(ci.rendercontext);
        ci.rendercontext = nullptr;
        ci.model->LinkToParent(nullptr);
        while (!ci.model->ShutdownComplete()) {
            RAD_CHECK(ci.model->UnloadHeartbeat());
            CFiber::Suspend(0);
        }
        RAD_DELETE_IN_(*mspace, ci.model);
        ci.model = nullptr;
        CFiber::Suspend(0);
        RAD_CHECK(ci.sparks->UnloadAndShutdown());
        RAD_DELETE_IN_(*mspace, ci.sparks);
        ci.sparks = nullptr;
    }
    cuttingrenderer = nullptr;
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}
namespace NRadEngine {
int NRadGame::CR14FutureCuttableCS::SaveLoadCI(CGameSaveStream &s, SCompactPoolHandle hcomp)
{
    SR14FutureCuttableCI &ci = components.Get(hcomp);
    const SR14FutureCuttableCD::SBuilt &cd = (*datatable)[ci.dataidx];
    if (s.Saving() && ci.grid.dims != cd.grid.dims)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(0x151b, 0x151c), RAD_SYM("RAD:DATA ERROR"), "Cuttables that have been tweaked can't be saved");
    s.CopyTable(ci.grid.bordercells);
    s.CopyTable(ci.grid.borderflags);
    s.Copy(ci.misc);
    if (s.Loading()) {
        CLocalComponentHandle<CPhysicsCS> hphysics;
        for (unsigned int bidx = 0, nconnectedbodies = uint32_(ci.connectedbodies.Used()); bidx < nconnectedbodies; ++bidx) {
            CSymbol64 actornodeid = cd.connectedbodies[bidx].actor.NodeID();
            CSymbol64 componentname = cd.connectedbodies[bidx].component;
            hphysics.Find(gamespace, actornodeid, componentname);
            if (!hphysics.Valid())
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(5424, 5425), RAD_SYM("RAD:DATA ERROR"), "Couldn't find a physics component named '%s' on actor '%s'", componentname.String(), actornodeid.String());
            ci.connectedbodies[bidx] = hphysics.ComponentSystem<CPhysicsCS>()->GetST()->PrimaryBody_(hphysics.Component());
            const CPhBody *body = ci.connectedbodies[bidx].ResolveBody();
            if (!body)
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(5433, 5434), RAD_SYM("RAD:DATA ERROR"), "Physics component named '%s' on actor '%s' has no primary body", componentname.String(), actornodeid.String());
            if (body->EffectBody())
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14futurecuttablecs.cpp", RAD_BUILD_LINE(5438, 5439), RAD_SYM("RAD:DATA ERROR"), "Physics component named '%s' on actor '%s' is for a sphere effect body", componentname.String(), actornodeid.String());
        }
    }
    s.Copy(ci.hp);
    s.CopyTable(ci.boxes);
    s.CopyTable(ci.boxindices);
    s.CopyTable(ci.removedboxes);
    if (s.Loading())
        ci.attachments.RemoveAll();
    {
        unsigned int nbodies = uint32_(ci.bodies.Used());
        s.Copy(nbodies);
        R14_ASSERT(components.Enabled(hcomp) == false || nbodies > 0);
        if (s.Loading()) {
            while ((int)(ci.bodies.Used() - nbodies) > 0) {
                SR14FutureCuttableCI::SPhBodyData &phbodydata = ci.phbodies.GetLast();
                SR14FutureCuttableCI::SPhEventData &pheventdata = ci.phevents.GetLast();
                CEventDB &phevtdb = CGlobal<CPhSystem>(0)->EventDB();
                if (pheventdata.collfailcb != (unsigned __int64)-1) {
                    phevtdb.UnregisterListener<SPhSeparatedEventRecord>(pheventdata.collfailcb);
                    pheventdata.collfailcb = (unsigned __int64)-1;
                }
                zone->DeleteBody(phbodydata.body);
                ci.bodies.RemoveLast();
                ci.phbodies.RemoveLast();
                ci.phevents.RemoveLast();
            }
            while ((int)(nbodies - ci.bodies.Used()) > 0) {
                ci.bodies.Grow();
                ci.phbodies.Grow();
                ci.phevents.Grow();
                ci.phbodies.GetLast().body = zone->CreateBody();
            }
            R14_ASSERT(ci.bodies.Used() == nbodies);
            R14_ASSERT(ci.phbodies.Used() == nbodies);
        }
        for (unsigned int i = 0; i < nbodies; ++i) {
            SR14FutureCuttableCI::SBodyData &bodydata = ci.bodies[i];
            SR14FutureCuttableCI::SPhBodyData &phbodydata = ci.phbodies[i];
            s.Copy(bodydata.wantsstatic);
            s.Copy(bodydata.isstatic);
            s.Copy(bodydata.boxofs);
            s.Copy(bodydata.nboxes);
            s.Copy(phbodydata.xf);
            if (s.Loading()) {
                phbodydata.ixf = phbodydata.xf.Inverse();
                bodydata.nattach = 0xffffffff;
                bodydata.attachofs = 0xffffffff;
            }
            CPhBody &body = zone->Body(phbodydata.body);
            if (!bodydata.isstatic) {
                C3Vector vel = body.Velocity();
                C3Vector angvel = body.AngularVelocity();
                s.Copy(vel);
                s.Copy(angvel);
                if (s.Loading()) {
                    body.SetVelocity(vel, 0);
                    body.SetAngularVelocity(angvel);
                }
            }
        }
        if (s.Loading()) {
            for (unsigned int i = nbodies - 1; i != 0xffffffff; --i) {
                SR14FutureCuttableCI::SPhBodyData &phbodydata = ci.phbodies[i];
                unsigned int updatebody = 1;
                for (unsigned __int64 cutidx = 0; cutidx < cutindices.Used(); ++cutidx) {
                    const SPendingCut &cut = cutindices[cutidx];
                    if (SCompactPoolHandle::Compare(cut.hcomp, hcomp) == 0 && ci.boxes[cut.boxidx].bodyidx == i) {
                        updatebody = 0;
                        break;
                    }
                }
                if (!updatebody) {
                    CPhBody &body = zone->Body(phbodydata.body);
                    body.SetLocallyActive(SystemEnabled() && Enabled(hcomp), 1);
                } else {
                    UpdateBody(hcomp, i);
                }
            }
        }
    }
    s.Copy(ci.cutevtidx);
    if (s.Loading()) {
        cuttingrenderer->DestroyContext(ci.rendercontext);
        ci.rendercontext = cuttingrenderer->CreateContext(ci.model, ci.grid.dims.x, ci.grid.dims.y, cd.texeldensity);
        for (unsigned __int64 i = 0; i < ci.removedboxes.Used(); ++i) {
            const unsigned int boxidx = ci.removedboxes[i];
            const unsigned int y = boxidx / ci.grid.dims.x;
            const unsigned int x = boxidx % ci.grid.dims.x;
            ci.rendercontext->cutdecals.Grow();
            SCuttingDecal &cutdecal = ci.rendercontext->cutdecals.GetLast();
            cutdecal.position = C2Vector(x + 0.5f, y + 0.5f);
            cutdecal.rotation = CThreadData<CRandom, 0>::Instance_().real_() * 6.28318548f;
            cutdecal.fadetime = kCutDecalFadeTime;
        }
        const unsigned int enabled = SystemEnabled() && Enabled(hcomp);
        ci.model->SetVisible(enabled);
        ci.rendercontext->enabled = enabled;
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14FutureCuttableCS::BodiesAreAttached(SCompactPoolHandle hcomp, const CPhTarget &t0, const CPhTarget &t1) const
{
    if (!t0.ResolveBody() || !t1.ResolveBody())
        return 0;
    const SR14FutureCuttableCI &ci = components.Get(hcomp);
    for (unsigned int i = 0, nbodies = uint32_(ci.bodies.Used()); i < nbodies; ++i) {
        const SR14FutureCuttableCI::SBodyData &bodydata = ci.bodies[i];
        if (bodydata.nattach == 0)
            continue;
        CTable<SR14FutureCuttableCI::SAttach> attachments;
        attachments.SetExternalReadOnly(ci.attachments.Get() + bodydata.attachofs, bodydata.nattach);
        if (attachments.BinarySearch(t0) == (unsigned __int64)-1)
            continue;
        if (attachments.BinarySearch(t1) == (unsigned __int64)-1)
            continue;
        return 1;
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14FutureCuttableCS::BodiesAreAttached(const CPhTarget &t0, const CPhTarget &t1) const
{
    if (!t0.ResolveBody() || !t1.ResolveBody())
        return 0;
    const CGraphT<CAttachGraph::SVertex, CEdge> &graph = attachgraph.Graph();
    const CMap<CPhTarget, unsigned int> &ids = attachgraph.IDs();
    unsigned __int64 idx;
    if (ids.FindKey(t0, idx)) {
        unsigned int vhandle = ids.GetValue(idx);
        CSet<CPhTarget, CTable> connected;
        CStack<unsigned int, CTable> stack;
        connected.Setup(CMemParmsT<unsigned __int64>(ids.Used(), 0, CThreadData<CStackAllocator, 0>::Instance()));
        stack.Setup(CMemParmsT<unsigned __int64>(ids.Used(), 0, CThreadData<CStackAllocator, 0>::Instance()));
        stack.Push(vhandle);
        while (stack.Pop(vhandle)) {
            const CAttachGraph::SVertex &v = graph.Vertex(vhandle);
            const CPhTarget &body = v.body;
            if (connected.Contains(body))
                continue;
            if (body == t1)
                return 1;
            connected.Add(body);
            for (CGraphT<CAttachGraph::SVertex, CEdge>::CIterator it = graph.BeginIter(v, graph.eTargetIterator); it != graph.EndIter(); ++it)
                stack.Push(it->ID());
        }
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14FutureCuttableCS::BodyIsAttached(SCompactPoolHandle hcomp, const CPhTarget &target) const
{
    if (!target.ResolveBody())
        return 0;
    const SR14FutureCuttableCI &ci = components.Get(hcomp);
    for (unsigned int i = 0, nbodies = uint32_(ci.bodies.Used()); i < nbodies; ++i) {
        const SR14FutureCuttableCI::SBodyData &bodydata = ci.bodies[i];
        if (bodydata.nattach == 0)
            continue;
        CTable<SR14FutureCuttableCI::SAttach> attachments;
        attachments.SetExternalReadOnly(ci.attachments.Get() + bodydata.attachofs, bodydata.nattach);
        if (attachments.BinarySearch(target) == (unsigned __int64)-1)
            continue;
        return 1;
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14FutureCuttableCS::BodyIsAttached(const CPhTarget &target) const
{
    if (!target.ResolveBody())
        return 0;
    unsigned __int64 idx;
    return attachgraph.IDs().FindKey(target, idx);
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14FutureCuttableCS::UpdateRenderingTaskCount() const
{
    unsigned int ntasks = 0;
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        const SR14FutureCuttableCI &ci = components.entries[i];
        for (unsigned int bodyidx = 0, nbodies = uint32_(ci.bodies.Used()); bodyidx < nbodies; ++bodyidx) {
            const SR14FutureCuttableCI::SBodyData &bodydata = ci.bodies[bodyidx];
            ntasks += (bodydata.nboxes + 255) / 256;
        }
    }
    return ntasks;
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::ApplyDamage(SCompactPoolHandle hcomp, unsigned int bodyidx, float dmg, C3Vector poc)
{
    CTransfQ worldtolevel;
    gamespace->ComputeWorldToLevel(worldtolevel);
    SDamageRecord rec;
    rec.hcomp = hcomp;
    rec.bodyidx = bodyidx;
    rec.dmg = dmg;
    rec.poc = poc * worldtolevel;
    damagerecords.Enqueue(rec);
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::Update()
{
    for (unsigned short i = 0; i < components.numenabled; ++i)
        components.entries[i].sparks->ParticleEffect().SetEmissionRateScale(0.0f);
    if (components.numitems - components.numenabled > 0)
        components.entries[components.numenabled].sparks->ParticleEffect().SetEmissionRateScale(0.0f);
    SDamageRecord rec;
    while (damagerecords.Dequeue(rec)) {
        SR14FutureCuttableCI &ci = components.Get(rec.hcomp);
        const C2Vector local = ci.LevelToLocal(rec.bodyidx, rec.poc);
        const C2iVector coords = ci.BoxCoords(local);
        const unsigned int boxidx = ci.BoxIndex(coords);
        if (boxidx < ci.boxes.Used() && ci.boxes[boxidx].bodyidx == rec.bodyidx) {
            SCuttingScorchDecal &scorchdecal = ci.rendercontext->scorchdecal;
            scorchdecal.position = (local - ci.grid.min) * ci.grid.icellsz;
            scorchdecal.rotation = CThreadData<CRandom, 0>::Instance_().real_() * 6.28318548f;
            scorchdecal.scorchintensity = kCutScorchRate;
            scorchdecal.glowintensity = kCutGlowRate;
            ci.sparks->ParticleEffect().SetEmissionRateScale(1.0f);
            ci.sparks->SetT(rec.poc);
            float &hp = ci.boxes[boxidx].hp;
            if (hp > FLT_EPSILON) {
                hp -= rec.dmg;
                ci.hp -= rec.dmg;
                if (hp <= FLT_EPSILON) {
                    ci.hp -= hp;
                    hp = 0.0f;
                    SPendingCut &cut = cutindices.Enqueue();
                    cut.hcomp = rec.hcomp;
                    cut.boxidx = boxidx;
                    ci.rendercontext->cutdecals.Grow();
                    SCuttingDecal &cutdecal = ci.rendercontext->cutdecals.GetLast();
                    cutdecal.position = C2Vector(coords.x + 0.5f, coords.y + 0.5f);
                    cutdecal.rotation = scorchdecal.rotation;
                    cutdecal.fadetime = kCutDecalFadeTime;
                }
            }
        }
    }
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::UpdateGlobal()
{
    CTable<CR14FutureCuttableCS *> systems(CMemParmsT<unsigned __int64>(gamespace->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance()));
    GlobalGetST(systems);
    const unsigned __int64 nsystems = systems.Used();
    if (!nsystems)
        return;
    for (unsigned __int64 i = 0; i < nsystems; ++i) {
        systems[i]->UpdateBodies();
        systems[i]->UpdateAttachments();
    }
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::UpdateAfterPhysics()
{
    CTransfQ worldtolevel;
    gamespace->ComputeWorldToLevel(worldtolevel);
    for (unsigned short entryidx = 0; entryidx < components.numenabled; ++entryidx) {
        SR14FutureCuttableCI &ci = components.entries[entryidx];
        CBox box;
        for (unsigned int bodyidx = 0, nbodies = uint32_(ci.phbodies.Used()); bodyidx < nbodies; ++bodyidx) {
            SR14FutureCuttableCI::SPhBodyData &phbodydata = ci.phbodies[bodyidx];
            const CPhBody &body = zone->Body(phbodydata.body);
            if (body.LocallyActive() && body.DynamicMode() && !body.Asleep()) {
                phbodydata.xf.SetT(body.PosImmediate() * worldtolevel);
                phbodydata.xf.SetR(worldtolevel.R() * body.OrientImmediate());
                phbodydata.ixf = phbodydata.xf.Inverse();
            }
            box.Unite(body.Bounds());
        }
        ci.model->SetT(box.Center());
        ci.model->Scene().SetBoundingSphere(CSphere(C3Vector(0.0f), box.DiagonalMag() * 0.5f));
    }
}
}

namespace NRadEngine {
void NRadGame::SUpdateRenderingTaskData::Main()
{
    CGlobal<CEngine> engine(0);
    const CCameraNode *camera = engine->CameraNode(0);
    const C3Vector campos = camera->FullLocalTransform().T();
    const float cellsz = gridhalfcellsz * 2.0f;
    const C2Vector icelldims(1.0f / griddims.x, 1.0f / griddims.y);
    for (unsigned int i = 0; i < nboxes; ++i) {
        const unsigned int boxidx = boxindices[i];
        const unsigned int y = boxidx / griddims.x;
        const unsigned int x = boxidx % griddims.x;
        const C3Vector pos(C2Vector(gridmin.x + (x + 0.5f) * cellsz, gridmin.y + (y + 0.5f) * cellsz));
        const unsigned int bodyidx = boxes[boxidx].bodyidx;
        const CTransfQ &xf = CTransfQ::Combine(phbodies[bodyidx].xf, leveltoworld);
        const float dist = (campos - xf.T()).Mag();
        SCuttingInstanceData &instdata = instdatamem[i];
        instdata.pos = pos * xf;
        instdata.orientation = xf.R();
        instdata.halfdims = C3Vector(gridhalfcellsz, gridhalfcellsz, gridhalfthickness);
        if (uvmode == eCuttableUVPreserve) {
            instdata.texuvstart = C2Vector(ustart + umag * x * cellsz, vstart + vmag * y * cellsz);
            instdata.texuvsize = C2Vector(cellsz * umag, cellsz * vmag);
        } else if (uvmode == eCuttableUVScale) {
            instdata.texuvstart = C2Vector(ustart + umag * x * icelldims.x, vstart + vmag * y * icelldims.y);
            instdata.texuvsize = C2Vector(icelldims.x * umag, icelldims.y * vmag);
        } else if (uvmode == eCuttableUVTile) {
            instdata.texuvstart = C2Vector(0.0f, 0.0f);
            instdata.texuvsize = C2Vector(1.0f, 1.0f);
        } else {
            do {
            } while (0);
        }
        instdata.cutuvstart = C2Vector(x * icelldims.x, y * icelldims.y);
        instdata.cutuvsize = C2Vector(icelldims.x, icelldims.y);
        if (kCutARFadeMax > kCutARFadeMin) {
            const float fade = 1.0f - CMath::Saturate((dist - kCutARFadeMin) / (kCutARFadeMax - kCutARFadeMin));
            instdata.arlayerblend = (float)cancut * fade;
        } else {
            instdata.arlayerblend = (float)cancut;
        }
    }
}
}

namespace NRadEngine {
namespace NRadGame {
void Task_UpdateRendering(CTaskKernel &, const STask &task) { static_cast<SUpdateRenderingTaskData *>(task.mem)->Main(); }
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::UpdateRenderingBegin(CTaskScheduler &taskscheduler, TTaskGroup *taskgroup, CTable<SUpdateRenderingTaskData> &tasks)
{
    CTransfQ leveltoworld;
    gamespace->ComputeLevelToWorld(leveltoworld);
    for (unsigned short i = 0, iused = components.numenabled; i < iused; ++i) {
        SR14FutureCuttableCI &ci = components.entries[i];
        unsigned int nboxes = uint32_(ci.boxindices.Used());
        CGBuffer &buffer = ci.rendercontext->instancebuffer;
        SCuttingInstanceData *instdatamem = (SCuttingInstanceData *)buffer.Map();
        unsigned int numinstances = nboxes;
        const unsigned int *boxindices = ci.boxindices.Get();
        while (nboxes > 256) {
            tasks.Grow();
            SUpdateRenderingTaskData &taskdata = tasks.GetLast();
            taskdata.cancut = ci.cancut;
            taskdata.uvmode = ci.uvmode;
            taskdata.nboxes = 256;
            taskdata.boxindices = boxindices;
            taskdata.boxes = ci.boxes.Get();
            taskdata.phbodies = ci.phbodies.Get();
            taskdata.leveltoworld = leveltoworld;
            taskdata.gridhalfcellsz = ci.grid.halfcellsz;
            taskdata.gridhalfthickness = ci.grid.halfthickness;
            taskdata.gridmin = ci.grid.min;
            taskdata.griddims = ci.grid.dims;
            taskdata.ustart = ci.ustart;
            taskdata.umag = ci.umag;
            taskdata.vstart = ci.vstart;
            taskdata.vmag = ci.vmag;
            taskdata.instdatamem = instdatamem;
            boxindices += 256;
            nboxes -= 256;
            instdatamem += 256;
            taskscheduler.AddTask(Task_UpdateRendering, &taskdata, sizeof(taskdata), taskgroup, nullptr, 0xffffffff, 0xffffffff, (ETaskPriority)1, "<task>", 0x800000ff);
        }
        tasks.Grow();
        SUpdateRenderingTaskData &taskdata = tasks.GetLast();
        taskdata.cancut = ci.cancut;
        taskdata.uvmode = ci.uvmode;
        taskdata.nboxes = nboxes;
        taskdata.boxindices = boxindices;
        taskdata.boxes = ci.boxes.Get();
        taskdata.phbodies = ci.phbodies.Get();
        taskdata.leveltoworld = leveltoworld;
        taskdata.gridhalfcellsz = ci.grid.halfcellsz;
        taskdata.gridhalfthickness = ci.grid.halfthickness;
        taskdata.gridmin = ci.grid.min;
        taskdata.griddims = ci.grid.dims;
        taskdata.ustart = ci.ustart;
        taskdata.umag = ci.umag;
        taskdata.vstart = ci.vstart;
        taskdata.vmag = ci.vmag;
        taskdata.instdatamem = instdatamem;
        instdatamem += nboxes;
        taskscheduler.AddTask(Task_UpdateRendering, &taskdata, sizeof(taskdata), taskgroup, nullptr, 0xffffffff, 0xffffffff, (ETaskPriority)1, "<task>", 0x800000ff);
        CGScene &scene = ci.model->Scene();
        const unsigned __int64 nummeshes = scene.Meshes().Used();
        for (unsigned __int64 j = 0; j < nummeshes; ++j) {
            CGMesh &mesh = scene.Meshes()[j];
            mesh.SetInstanceCount(numinstances, 0);
        }
        const unsigned int enabled = numinstances > 0;
        ci.model->SetVisible(enabled);
        ci.rendercontext->enabled = enabled;
    }
}
}

namespace NRadEngine {
void NRadGame::CR14FutureCuttableCS::UpdateRenderingGlobal()
{
    CTable<CR14FutureCuttableCS *> systems(CMemParmsT<unsigned __int64>(gamespace->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance()));
    GlobalGetST(systems);
    const unsigned __int64 nsystems = systems.Used();
    if (nsystems == 0)
        return;
    CThreadData<CTaskKernel, 0> taskkernel;
    CTaskScheduler &taskscheduler = taskkernel->Scheduler();
    TTaskGroup *taskgroup = taskscheduler.AddGroup();
    CTable<SUpdateRenderingTaskData> tasks{CMemParmsT<unsigned __int64>()};
    unsigned int ntasks = 0;
    for (unsigned __int64 sysidx = 0; sysidx < nsystems; ++sysidx)
        ntasks += systems[sysidx]->UpdateRenderingTaskCount();
    tasks.Setup(CMemParmsT<unsigned __int64>(ntasks, 0, CThreadData<CStackAllocator, 0>::Instance()));
    for (unsigned __int64 sysidx = 0; sysidx < nsystems; ++sysidx)
        systems[sysidx]->UpdateRenderingBegin(taskscheduler, taskgroup, tasks);
    taskkernel->SyncOnGroup(taskgroup, eTaskGroupSyncGroupOnly, "<sync>");
    for (unsigned __int64 sysidx = 0; sysidx < nsystems; ++sysidx)
        systems[sysidx]->UpdateRenderingEnd();
    taskscheduler.RemoveGroup(taskgroup);
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14FutureCuttableCS::PhysicsBodyToCuttableBody(const CPhBody &body, CComponentHandle<CR14FutureCuttableCS> &hcuttable, unsigned int &bodyidx)
{
    hcuttable.Invalidate();
    bodyidx = 0xffffffff;
    if (body.Context() && body.Context()->IsType<CR14FutureCuttableCS::MT>()) {
        CR14FutureCuttableCS::MT *cs = static_cast<CR14FutureCuttableCS::MT *>(body.Context());
        const SCompactPoolHandle hcomp((unsigned int)(body.IntContext() >> 32));
        bodyidx = (unsigned int)body.IntContext();
        hcuttable.Set(cs, hcomp);
    }
    return hcuttable.Valid();
}
}
