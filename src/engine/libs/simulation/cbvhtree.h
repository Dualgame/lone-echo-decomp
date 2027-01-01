#pragma once

#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { struct SBVHTreeInternal; }
namespace NRadEngine { struct SBVHTreeData; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CRay; }
namespace NRadEngine { struct SBVHHit; }
namespace NRadEngine {
class CBVHHitUserData {
public:
    unsigned short id16[3];
    unsigned char id8[2];
    static const unsigned short kInvalidIndex16;
    static const unsigned char kInvalidIndex8;
    static const unsigned short kMaxIndex16;
    static const unsigned char kMaxIndex8;
    static const unsigned int kNumID16s;
    static const unsigned int kNumID8s;
    CBVHHitUserData();
    unsigned short & ID16(unsigned int);
    unsigned short ID16(unsigned int) const;
    unsigned char & ID8(unsigned int);
    unsigned char ID8(unsigned int) const;
    void FromEmbreeHitIDs(const int, const int);
    void ToEmbreeHitIDs(int &, int &) const;
    unsigned int Valid() const;
    void Invalidate();
    void MakeValid();
};
}
static_assert(sizeof(::NRadEngine::CBVHHitUserData) == 8, "sizeof NRadEngine::CBVHHitUserData");
static_assert(offsetof(::NRadEngine::CBVHHitUserData, id16) == 0, "offsetof NRadEngine::CBVHHitUserData::id16");
static_assert(offsetof(::NRadEngine::CBVHHitUserData, id8) == 6, "offsetof NRadEngine::CBVHHitUserData::id8");
namespace NRadEngine {
struct SBVHHit {
public:
    ::NRadEngine::CBVHHitUserData userdata;
    float u;
    float v;
    float t;
    ::NRadEngine::C3Vector v0;
    ::NRadEngine::C3Vector v1;
    ::NRadEngine::C3Vector v2;
    ::NRadEngine::C3Vector n;
    SBVHHit();
};
}
static_assert(sizeof(::NRadEngine::SBVHHit) == 68, "sizeof NRadEngine::SBVHHit");
static_assert(offsetof(::NRadEngine::SBVHHit, userdata) == 0, "offsetof NRadEngine::SBVHHit::userdata");
static_assert(offsetof(::NRadEngine::SBVHHit, u) == 8, "offsetof NRadEngine::SBVHHit::u");
static_assert(offsetof(::NRadEngine::SBVHHit, v) == 12, "offsetof NRadEngine::SBVHHit::v");
static_assert(offsetof(::NRadEngine::SBVHHit, t) == 16, "offsetof NRadEngine::SBVHHit::t");
static_assert(offsetof(::NRadEngine::SBVHHit, v0) == 20, "offsetof NRadEngine::SBVHHit::v0");
static_assert(offsetof(::NRadEngine::SBVHHit, v1) == 32, "offsetof NRadEngine::SBVHHit::v1");
static_assert(offsetof(::NRadEngine::SBVHHit, v2) == 44, "offsetof NRadEngine::SBVHHit::v2");
static_assert(offsetof(::NRadEngine::SBVHHit, n) == 56, "offsetof NRadEngine::SBVHHit::n");
namespace NRadEngine {
class CBVHTree {
public:
    ::NRadEngine::SBVHTreeInternal * internal;
    CBVHTree();
    ~CBVHTree();
    void Initialize(const ::NRadEngine::SBVHTreeData &);
    void Shutdown();
    unsigned int Intersect(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, ::NRadEngine::C3Vector &) const;
    unsigned int Intersect(const ::NRadEngine::CRay &, ::NRadEngine::SBVHHit &) const;
    unsigned int Occluded(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &) const;
};
}
static_assert(sizeof(::NRadEngine::CBVHTree) == 8, "sizeof NRadEngine::CBVHTree");
static_assert(offsetof(::NRadEngine::CBVHTree, internal) == 0, "offsetof NRadEngine::CBVHTree::internal");
namespace NRadEngine {
inline CBVHHitUserData::CBVHHitUserData() { id16[0] = id16[1] = id16[2] = 0xfffe; id8[0] = id8[1] = 0xfe; }
inline SBVHHit::SBVHHit() : v0(0.0f), v1(0.0f), v2(0.0f), n(0.0f) {}
}

namespace NRadEngine {
inline void CBVHHitUserData::ToEmbreeHitIDs(int &id0, int &id1) const {
    id0 = id16[0] | (id16[1] << 16);
    id1 = id16[2] | (id8[0] << 16) | (id8[1] << 24);
}
}
