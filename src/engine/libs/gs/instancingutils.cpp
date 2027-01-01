#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/halfvectors.h"
#include <stddef.h>
#include <cstring>
#include "numerics/halfvectors.h"
#include "numerics/c4vector.h"
#include "numerics/ctransf.h"
#include "engine/libs/numerics/ctransf.h"
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine {
struct SGPackedInstanceData {
public:
    ::NRadEngine::C3Vector pos;
    ::NRadEngine::C4VectorS16N orientation;
    ::NRadEngine::C3HVector scale;
    unsigned short lightmapidx;
    unsigned int probeidx_lmask_dlmask;
    ::NRadEngine::C4HVector color;
    unsigned int lodfadeidx;
};
}
static_assert(sizeof(::NRadEngine::SGPackedInstanceData) == 44, "sizeof NRadEngine::SGPackedInstanceData");
static_assert(offsetof(::NRadEngine::SGPackedInstanceData, pos) == 0, "offsetof NRadEngine::SGPackedInstanceData::pos");
static_assert(offsetof(::NRadEngine::SGPackedInstanceData, orientation) == 12, "offsetof NRadEngine::SGPackedInstanceData::orientation");
static_assert(offsetof(::NRadEngine::SGPackedInstanceData, scale) == 20, "offsetof NRadEngine::SGPackedInstanceData::scale");
static_assert(offsetof(::NRadEngine::SGPackedInstanceData, lightmapidx) == 26, "offsetof NRadEngine::SGPackedInstanceData::lightmapidx");
static_assert(offsetof(::NRadEngine::SGPackedInstanceData, probeidx_lmask_dlmask) == 28, "offsetof NRadEngine::SGPackedInstanceData::probeidx_lmask_dlmask");
static_assert(offsetof(::NRadEngine::SGPackedInstanceData, color) == 32, "offsetof NRadEngine::SGPackedInstanceData::color");
static_assert(offsetof(::NRadEngine::SGPackedInstanceData, lodfadeidx) == 40, "offsetof NRadEngine::SGPackedInstanceData::lodfadeidx");
namespace NRadEngine {
struct SGPackedTransform {
public:
    ::NRadEngine::C3Vector pos;
    ::NRadEngine::C4VectorS16N orientation;
    ::NRadEngine::C3HVector scale;
    ::NRadEngine::SPad<2> pad;
    SGPackedTransform();
    SGPackedTransform(const ::NRadEngine::CTransfQS &);
};
}
static_assert(sizeof(::NRadEngine::SGPackedTransform) == 28, "sizeof NRadEngine::SGPackedTransform");
static_assert(offsetof(::NRadEngine::SGPackedTransform, pos) == 0, "offsetof NRadEngine::SGPackedTransform::pos");
static_assert(offsetof(::NRadEngine::SGPackedTransform, orientation) == 12, "offsetof NRadEngine::SGPackedTransform::orientation");
static_assert(offsetof(::NRadEngine::SGPackedTransform, scale) == 20, "offsetof NRadEngine::SGPackedTransform::scale");
static_assert(offsetof(::NRadEngine::SGPackedTransform, pad) == 26, "offsetof NRadEngine::SGPackedTransform::pad");
#include "engine/libs/gs/cgrenderconfig.h"

namespace NRadEngine {
SGPackedTransform::SGPackedTransform(const CTransfQS &t) : pos(t.T()), orientation(t.Q()), scale(t.S()) {}
}

namespace NRadEngine {
void PackPerInstanceData(unsigned int* output, const CTransfQS& transform, unsigned int probeidx, unsigned int lightmask, unsigned int dirlightmask, unsigned int lightmapidx, const C4Vector& color, unsigned int lodfadeidx)
{
    SGPackedInstanceData* data = (SGPackedInstanceData*)output;
    data->pos = transform.T();
    data->orientation = C4VectorS16N(transform.R());
    data->scale = C3HVector(transform.S());
    data->lightmapidx = lightmapidx == 0xffffffffu ? 0 : (unsigned short)lightmapidx;
    data->probeidx_lmask_dlmask = (probeidx & 0xff) | ((dirlightmask & 0xff) << 8) | (lightmask << 16);
    C4HVector hcolor(color);
    data->color = hcolor;
    data->lodfadeidx = lodfadeidx;
}
}

namespace NRadEngine {
void PackTransformData(unsigned int* out, const CTransfQS& transform)
{
    SGPackedTransform packed(transform);
    std::memcpy(out, &packed, sizeof packed);
}
}

namespace NRadEngine {
unsigned int GetNumInstanceVisBuffers()
{
    const unsigned int numcacadelights = CGRenderConfig::NumShadowCascadeMaps();
    const unsigned int maxvps = CGRenderConfig::MaxViewports();
    return (numcacadelights * 4 + 1) * maxvps + 16;
}
}

namespace NRadEngine {
unsigned int GetInstanceVisIndexShadow(unsigned __int64 shadowmapidx)
{
    return (unsigned int)shadowmapidx;
}
}

namespace NRadEngine {
extern const unsigned __int64 kPackedInstanceDataSize = 11;
extern const unsigned __int64 kPackedTransformDataSize = 7;
}

namespace NRadEngine {
unsigned int GetInstanceVisIndexCascade(unsigned __int64 viewportidx, unsigned __int64 shadowmapidx, unsigned __int64 cascadeidx)
{
    return (unsigned int)(16 + (CGRenderConfig::NumShadowCascadeMaps() * 4 + 1) * viewportidx + cascadeidx + shadowmapidx * 4);
}
}

namespace NRadEngine {
unsigned int GetInstanceVisIndexMain(unsigned __int64 viewportidx)
{
    const unsigned int numcascadebuffers = CGRenderConfig::NumShadowCascadeMaps() * 4;
    return (unsigned int)(16 + (numcascadebuffers + 1) * viewportidx + numcascadebuffers);
}
}

namespace NRadEngine {
extern const unsigned __int64 kInstanceGIDataSize = 2;
extern const unsigned __int64 kInstanceVtxDataSize = 2;
}
