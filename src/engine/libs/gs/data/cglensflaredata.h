#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine {
class CGLensFlareSplat {
public:
    ::NRadEngine::C3Vector color;
    float intensity;
    float scale;
    CGLensFlareSplat();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CGLensFlareSplat) == 20, "sizeof NRadEngine::CGLensFlareSplat");
static_assert(offsetof(::NRadEngine::CGLensFlareSplat, color) == 0, "offsetof NRadEngine::CGLensFlareSplat::color");
static_assert(offsetof(::NRadEngine::CGLensFlareSplat, intensity) == 12, "offsetof NRadEngine::CGLensFlareSplat::intensity");
static_assert(offsetof(::NRadEngine::CGLensFlareSplat, scale) == 16, "offsetof NRadEngine::CGLensFlareSplat::scale");
namespace NRadEngine {
class CGLensFlareShape {
public:
    ::NRadEngine::CSymbol64 textureid;
    float intensity;
    float scalex;
    float scaley;
    unsigned int numsplats;
    ::NRadEngine::CGLensFlareSplat splats[16];
    CGLensFlareShape();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CGLensFlareShape) == 344, "sizeof NRadEngine::CGLensFlareShape");
static_assert(offsetof(::NRadEngine::CGLensFlareShape, textureid) == 0, "offsetof NRadEngine::CGLensFlareShape::textureid");
static_assert(offsetof(::NRadEngine::CGLensFlareShape, intensity) == 8, "offsetof NRadEngine::CGLensFlareShape::intensity");
static_assert(offsetof(::NRadEngine::CGLensFlareShape, scalex) == 12, "offsetof NRadEngine::CGLensFlareShape::scalex");
static_assert(offsetof(::NRadEngine::CGLensFlareShape, scaley) == 16, "offsetof NRadEngine::CGLensFlareShape::scaley");
static_assert(offsetof(::NRadEngine::CGLensFlareShape, numsplats) == 20, "offsetof NRadEngine::CGLensFlareShape::numsplats");
static_assert(offsetof(::NRadEngine::CGLensFlareShape, splats) == 24, "offsetof NRadEngine::CGLensFlareShape::splats");
namespace NRadEngine {
class CGLensFlareData {
public:
    float windowstartx;
    float windowstarty;
    float windowfadex;
    float windowfadey;
    unsigned int numshapes;
    unsigned int pad_;
    ::NRadEngine::CGLensFlareShape shapes[8];
    CGLensFlareData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CGLensFlareData) == 2776, "sizeof NRadEngine::CGLensFlareData");
static_assert(offsetof(::NRadEngine::CGLensFlareData, windowstartx) == 0, "offsetof NRadEngine::CGLensFlareData::windowstartx");
static_assert(offsetof(::NRadEngine::CGLensFlareData, windowstarty) == 4, "offsetof NRadEngine::CGLensFlareData::windowstarty");
static_assert(offsetof(::NRadEngine::CGLensFlareData, windowfadex) == 8, "offsetof NRadEngine::CGLensFlareData::windowfadex");
static_assert(offsetof(::NRadEngine::CGLensFlareData, windowfadey) == 12, "offsetof NRadEngine::CGLensFlareData::windowfadey");
static_assert(offsetof(::NRadEngine::CGLensFlareData, numshapes) == 16, "offsetof NRadEngine::CGLensFlareData::numshapes");
static_assert(offsetof(::NRadEngine::CGLensFlareData, pad_) == 20, "offsetof NRadEngine::CGLensFlareData::pad_");
static_assert(offsetof(::NRadEngine::CGLensFlareData, shapes) == 24, "offsetof NRadEngine::CGLensFlareData::shapes");
