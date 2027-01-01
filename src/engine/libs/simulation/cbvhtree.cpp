#include "engine/libs/simulation/cbvhtree.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/simulation/sbvhtreedata.h"
#include <intrin.h>
#include <limits>
#include <ostream>
#include <smmintrin.h>

#include <emmintrin.h>
static const __m128 _mm_lookupmask_ps[16] = {
    _mm_castsi128_ps(_mm_set_epi32(0, 0, 0, 0)),
    _mm_castsi128_ps(_mm_set_epi32(0, 0, 0, -1)),
    _mm_castsi128_ps(_mm_set_epi32(0, 0, -1, 0)),
    _mm_castsi128_ps(_mm_set_epi32(0, 0, -1, -1)),
    _mm_castsi128_ps(_mm_set_epi32(0, -1, 0, 0)),
    _mm_castsi128_ps(_mm_set_epi32(0, -1, 0, -1)),
    _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, 0)),
    _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, -1)),
    _mm_castsi128_ps(_mm_set_epi32(-1, 0, 0, 0)),
    _mm_castsi128_ps(_mm_set_epi32(-1, 0, 0, -1)),
    _mm_castsi128_ps(_mm_set_epi32(-1, 0, -1, 0)),
    _mm_castsi128_ps(_mm_set_epi32(-1, 0, -1, -1)),
    _mm_castsi128_ps(_mm_set_epi32(-1, -1, 0, 0)),
    _mm_castsi128_ps(_mm_set_epi32(-1, -1, 0, -1)),
    _mm_castsi128_ps(_mm_set_epi32(-1, -1, -1, 0)),
    _mm_castsi128_ps(_mm_set_epi32(-1, -1, -1, -1)),
};

namespace embree {

void alignedFree(const void *ptr);

struct ZeroTy {
    operator float() const { return 0.0f; }
};
struct PosInfTy {
    operator float() const { return std::numeric_limits<float>::infinity(); }
};

struct Atomic {
    Atomic(const __int64 v) : data(v) {}
    volatile __int64 data;
};
inline __int64 operator++(Atomic &v, int) { return _InterlockedExchangeAdd64(&v.data, 1); }
inline __int64 operator--(Atomic &v) { return _InterlockedExchangeAdd64(&v.data, -1) - 1; }

template <class T> class Ref;

class RefCount {
public:
    RefCount() : deleteme(true), refCounter(0) {}
    virtual ~RefCount() {}
    bool deleteme;
private:
    virtual void refInc() { refCounter++; }
    virtual void refDec() {
        if (--refCounter == 0 && deleteme)
            delete this;
    }
public:
    Atomic refCounter;
private:
    template <class T> friend class Ref;
};

template <class T> class Ref {
public:
    T *const ptr;
    Ref(const Ref &input) : ptr(input.ptr) {
        if (ptr)
            ptr->refInc();
    }
    Ref(T *const input) : ptr(input) {
        if (ptr)
            ptr->refInc();
    }
    ~Ref() {
        if (ptr)
            ptr->refDec();
    }
};

template <class T> struct Vec3;
template <> struct Vec3<float> {
    union {
        __m128 m128;
        struct {
            float x;
            float y;
            float z;
            int dummy;
        };
    };
    Vec3(const __m128 a) : m128(a) {}
    Vec3(const Vec3 &other) : m128(other.m128) {}
    explicit Vec3(const float a) : m128(_mm_set1_ps(a)) {}
    Vec3(const float ax, const float ay, const float az) : m128(_mm_set_ps(az, az, ay, ax)) {}
};
inline const Vec3<float> operator/(const float a, const Vec3<float> &b) { return _mm_div_ps(_mm_set1_ps(a), b.m128); }
inline const Vec3<float> set_if_zero(const Vec3<float> &a, const Vec3<float> &b) {
    return _mm_blendv_ps(a.m128, b.m128, _mm_cmpeq_ps(a.m128, _mm_setzero_ps()));
}

struct Ray {
    Ray(const Vec3<float> &o, const Vec3<float> &d, const float &n, const float &f)
        : org(o), dir(d), rdir(1.0f / set_if_zero(d, Vec3<float>(std::numeric_limits<float>::min()))), near(n), far(f) {}
    Vec3<float> org;
    Vec3<float> dir;
    Vec3<float> rdir;
    float near;
    float far;
};

struct Hit {
    Hit() : id0(-1), id1(-1) {}
    int id0;
    int id1;
    float u, v, t;
    float nx, ny, nz;
    float v0x, v0y, v0z;
    float e1x, e1y, e1z;
    float e2x, e2y, e2z;
};
inline std::ostream &operator<<(std::ostream &os, const Hit &hit) { return os << hit.id0 << hit.id1 << hit.u << hit.v << hit.t; }

class Intersector : public RefCount {
public:
    virtual ~Intersector() {}
    virtual void intersect(const Ray &ray, Hit &hit) const = 0;
    virtual bool occluded(const Ray &ray) const = 0;
};

struct Triangle4;

template <class T> class BVH2 : public RefCount {
public:
    struct Node;
    BVH2()
        : root(0x80000000), nodes(NULL), allocatedNodes(0), triangles(NULL), allocatedTriangles(0), modified(true), bvhSAH(0.0f),
          numNodes(0), numLeaves(0), numPrimBlocks(0), numPrims(0) {}
    virtual ~BVH2() {
        if (nodes)
            alignedFree(nodes);
        nodes = NULL;
        if (triangles)
            alignedFree(triangles);
        triangles = NULL;
    }
    void SetupFromMemory(void *triangles_, size_t numTriangles_, void *nodes_, size_t numNodes_, int rootid_) {
        triangles = (T *)triangles_;
        nodes = (Node *)nodes_;
        allocatedNodes = numNodes_;
        allocatedTriangles = numTriangles_;
        root = rootid_;
    }
    void DetatchFromMemory() {
        triangles = NULL;
        nodes = NULL;
        allocatedNodes = 0;
        allocatedTriangles = 0;
        root = 0x80000000;
    }
    size_t AllocatedNodes() const { return allocatedNodes; }
    size_t AllocatedTriangles() const { return allocatedTriangles; }
    int root;
    Node *nodes;
    size_t allocatedNodes;
    T *triangles;
    size_t allocatedTriangles;
    bool modified;
    float bvhSAH;
    size_t numNodes;
    size_t numLeaves;
    size_t numPrimBlocks;
    size_t numPrims;
};

class BVH2Traverser : public Intersector {
public:
    BVH2Traverser(const Ref<BVH2<Triangle4> > &bvh_) : bvh(bvh_) {}
    virtual void intersect(const Ray &ray, Hit &hit) const;
    virtual bool occluded(const Ray &ray) const;
    Ref<BVH2<Triangle4> > bvh;
};

}
static_assert(sizeof(embree::Ref<embree::BVH2<embree::Triangle4> >) == 8, "sizeof embree::Ref");
static_assert(sizeof(embree::BVH2<embree::Triangle4>) == 0x68, "sizeof embree::BVH2");
static_assert(sizeof(embree::BVH2Traverser) == 0x20, "sizeof embree::BVH2Traverser");
static_assert(sizeof(embree::Ray) == 0x40 && sizeof(embree::Hit) == 0x44, "sizeof embree::Ray, embree::Hit");

namespace NRadEngine {
unsigned short CBVHHitUserData::ID16(unsigned int i) const { return id16[i]; }
}

namespace NRadEngine {
unsigned char CBVHHitUserData::ID8(unsigned int i) const { return id8[i]; }
}

namespace NRadEngine {
inline void CBVHHitUserData::FromEmbreeHitIDs(const int id0, const int id1) {
    id16[0] = (unsigned short)(id0 & 0xffff);
    id16[1] = (unsigned short)((id0 >> 16) & 0xffff);
    id16[2] = (unsigned short)(id1 & 0xffff);
    id8[0] = (unsigned char)((id1 >> 16) & 0xff);
    id8[1] = (unsigned char)((id1 >> 24) & 0xff);
}
}

namespace NRadEngine {
unsigned int CBVHHitUserData::Valid() const {
    int id0, id1;
    ToEmbreeHitIDs(id0, id1);
    return id0 != -1 || id1 != -1;
}
}

namespace NRadEngine {
void CBVHHitUserData::Invalidate() {
    for (unsigned __int64 i = 0; i < 3; ++i)
        id16[i] = 0xffff;
    for (unsigned __int64 i = 0; i < 2; ++i)
        id8[i] = 0xff;
}
}

namespace NRadEngine {

struct SBVHTreeInternal {
    embree::BVH2Traverser *bvhtrav;
    embree::BVH2<embree::Triangle4> bvhtree;
};
static_assert(sizeof(SBVHTreeInternal) == 112, "sizeof NRadEngine::SBVHTreeInternal");

CBVHTree::CBVHTree() {
    internal = RAD_NEW(SBVHTreeInternal)();
    internal->bvhtrav = NULL;
}

CBVHTree::~CBVHTree() {
    RAD_DELETE(internal);
    internal = NULL;
}

void CBVHTree::Initialize(const SBVHTreeData &treedata) {
    internal->bvhtree.deleteme = false;
    internal->bvhtree.SetupFromMemory(treedata.triangles.Get(), treedata.triangles.Size(), treedata.nodes.Get(), treedata.nodes.Size(),
                                      treedata.root);
    embree::Ref<embree::BVH2<embree::Triangle4> > reftree(&internal->bvhtree);
    internal->bvhtrav = RAD_NEW(embree::BVH2Traverser)(reftree);
    internal->bvhtrav->deleteme = false;
}

void CBVHTree::Shutdown() {
    internal->bvhtree.DetatchFromMemory();
    RAD_DELETE(internal->bvhtrav);
    internal->bvhtrav = NULL;
}

unsigned int CBVHTree::Intersect(const CRay &r, SBVHHit &hit) const {
    embree::Vec3<float> o(r.origin.x, r.origin.y, r.origin.z);
    embree::Vec3<float> d(r.dir.x, r.dir.y, r.dir.z);
    embree::Ray ray(o, d, embree::ZeroTy(), embree::PosInfTy());
    if (CMath::FuzzyCmpNE(r.dir.Mag(), 1.0f, 2.38418579e-07f))
        ray.far = 1.0f;
    embree::Hit h;
    h.id0 = -1;
    h.id1 = -1;
    if (internal->bvhtree.AllocatedTriangles())
        internal->bvhtrav->intersect(ray, h);
    if (h.id1 == -1) {
        h.id0 = -1;
        return 0;
    }
    hit.userdata.FromEmbreeHitIDs(h.id0, h.id1);
    hit.t = h.t;
    hit.u = h.u;
    hit.v = h.v;
    hit.n = C3Vector(h.nx, h.ny, h.nz);
    hit.n.Normalize();
    hit.v0 = C3Vector(h.v0x, h.v0y, h.v0z);
    C3Vector e1(h.e1x, h.e1y, h.e1z);
    C3Vector e2(h.e2x, h.e2y, h.e2z);
    hit.v1 = hit.v0 - e1;
    hit.v2 = hit.v0 + e2;
    return 1;
}

}

namespace NRadEngine {
unsigned int CBVHTree::Occluded(const C3Vector &origin, const C3Vector &target) const {
    if (!internal->bvhtree.AllocatedNodes()) return 0;
    C3Vector dir = target - origin;
    float mag = dir.Mag();
    dir /= mag;
    embree::Vec3<float> o(origin.x, origin.y, origin.z);
    embree::Vec3<float> d(dir.x, dir.y, dir.z);
    embree::Ray ray(o, d, embree::ZeroTy(), mag);
    return internal->bvhtrav->occluded(ray);
}
}
