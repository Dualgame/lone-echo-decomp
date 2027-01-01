#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgscenesetsdata.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine {
class CGRenderParams {
public:
    ::NRadEngine::SSceneSetMask scenemask;
    unsigned int materialidx;
    unsigned int shadersetidx;
    unsigned int depthonlyshaderidx;
    unsigned int ditherdepthonlyidx;
    unsigned int prepassidx;
    unsigned int ditherprepassidx;
    unsigned int primtype;
    unsigned int idxstart;
    unsigned int idxcount;
    unsigned int permutation;
    int sortpriority;
    float sortbias;
    unsigned int lodprimsetidx;
    unsigned int lodchildrenstart;
    unsigned int lodchildrencount;
    ::NRadEngine::SPad<4> pad0;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CGRenderParams) == 104, "sizeof NRadEngine::CGRenderParams");
static_assert(offsetof(::NRadEngine::CGRenderParams, scenemask) == 0, "offsetof NRadEngine::CGRenderParams::scenemask");
static_assert(offsetof(::NRadEngine::CGRenderParams, materialidx) == 40, "offsetof NRadEngine::CGRenderParams::materialidx");
static_assert(offsetof(::NRadEngine::CGRenderParams, shadersetidx) == 44, "offsetof NRadEngine::CGRenderParams::shadersetidx");
static_assert(offsetof(::NRadEngine::CGRenderParams, depthonlyshaderidx) == 48, "offsetof NRadEngine::CGRenderParams::depthonlyshaderidx");
static_assert(offsetof(::NRadEngine::CGRenderParams, ditherdepthonlyidx) == 52, "offsetof NRadEngine::CGRenderParams::ditherdepthonlyidx");
static_assert(offsetof(::NRadEngine::CGRenderParams, prepassidx) == 56, "offsetof NRadEngine::CGRenderParams::prepassidx");
static_assert(offsetof(::NRadEngine::CGRenderParams, ditherprepassidx) == 60, "offsetof NRadEngine::CGRenderParams::ditherprepassidx");
static_assert(offsetof(::NRadEngine::CGRenderParams, primtype) == 64, "offsetof NRadEngine::CGRenderParams::primtype");
static_assert(offsetof(::NRadEngine::CGRenderParams, idxstart) == 68, "offsetof NRadEngine::CGRenderParams::idxstart");
static_assert(offsetof(::NRadEngine::CGRenderParams, idxcount) == 72, "offsetof NRadEngine::CGRenderParams::idxcount");
static_assert(offsetof(::NRadEngine::CGRenderParams, permutation) == 76, "offsetof NRadEngine::CGRenderParams::permutation");
static_assert(offsetof(::NRadEngine::CGRenderParams, sortpriority) == 80, "offsetof NRadEngine::CGRenderParams::sortpriority");
static_assert(offsetof(::NRadEngine::CGRenderParams, sortbias) == 84, "offsetof NRadEngine::CGRenderParams::sortbias");
static_assert(offsetof(::NRadEngine::CGRenderParams, lodprimsetidx) == 88, "offsetof NRadEngine::CGRenderParams::lodprimsetidx");
static_assert(offsetof(::NRadEngine::CGRenderParams, lodchildrenstart) == 92, "offsetof NRadEngine::CGRenderParams::lodchildrenstart");
static_assert(offsetof(::NRadEngine::CGRenderParams, lodchildrencount) == 96, "offsetof NRadEngine::CGRenderParams::lodchildrencount");
static_assert(offsetof(::NRadEngine::CGRenderParams, pad0) == 100, "offsetof NRadEngine::CGRenderParams::pad0");
