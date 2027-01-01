#pragma once

#include "engine/libs/numerics/c3ivector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/crange.h"
#include "engine/libs/essentials/cstream.h"

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/cstreamtable.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> class CStreamTable; }
namespace NRadEngine { template <class T0> class CPointer64; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
class CGrid3D {
public:
    C3iVector dims;
    int pad0;
    CStreamTable<float> cells;
    CBox bounds;
    C3Vector csize;
    C3Vector csize_;
    C3Vector hcsize;
    CRange range;
    float hcdiag;
    CGrid3D() : dims(0), pad0(0), cells(0), csize(0.0f), csize_(0.0f), hcsize(0.0f), range(0.0f), hcdiag(0.0f) {}
    unsigned int ValidAt(const C3Vector &at) const { return bounds.InOpenR(at); }
    unsigned __int64 Map(int x, int y, int z) const
    {
        const unsigned __int64 blockx = x >> 1;
        const unsigned __int64 blocky = y >> 1;
        const unsigned __int64 blockz = z >> 1;
        const unsigned __int64 nblocksx = (dims.x + 1) >> 1;
        const unsigned __int64 nblocksy = (dims.y + 1) >> 1;
        const unsigned __int64 blockidx = blockx + blocky * nblocksx + blockz * nblocksy * nblocksx;
        const unsigned __int64 index = (blockidx << 3) | ((unsigned __int64)(z & 1) << 2) | ((unsigned __int64)(y & 1) << 1) | (unsigned __int64)(x & 1);
        return index;
    }
    float Filter(const C3Vector &) const;
    C3Vector Gradient(const C3Vector &, float &, float, unsigned int) const;
    float SampleAnywhere(const C3Vector &, C3Vector &, float, unsigned int) const;
    int AttachToStream(CStream &);
    int SerializeHeader(class CSerializer &);
    int SerializeData(class CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CGrid3D) == 104, "sizeof NRadEngine::CGrid3D");
static_assert(offsetof(::NRadEngine::CGrid3D, dims) == 0, "offsetof NRadEngine::CGrid3D::dims");
static_assert(offsetof(::NRadEngine::CGrid3D, pad0) == 12, "offsetof NRadEngine::CGrid3D::pad0");
static_assert(offsetof(::NRadEngine::CGrid3D, cells) == 16, "offsetof NRadEngine::CGrid3D::cells");
static_assert(offsetof(::NRadEngine::CGrid3D, bounds) == 32, "offsetof NRadEngine::CGrid3D::bounds");
static_assert(offsetof(::NRadEngine::CGrid3D, csize) == 56, "offsetof NRadEngine::CGrid3D::csize");
static_assert(offsetof(::NRadEngine::CGrid3D, csize_) == 68, "offsetof NRadEngine::CGrid3D::csize_");
static_assert(offsetof(::NRadEngine::CGrid3D, hcsize) == 80, "offsetof NRadEngine::CGrid3D::hcsize");
static_assert(offsetof(::NRadEngine::CGrid3D, range) == 92, "offsetof NRadEngine::CGrid3D::range");
static_assert(offsetof(::NRadEngine::CGrid3D, hcdiag) == 100, "offsetof NRadEngine::CGrid3D::hcdiag");
