#pragma once

#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine {
struct SGAreaLightParams {
public:
    ::NRadEngine::C3Vector position;
    unsigned int type;
    ::NRadEngine::C3Vector primarycolor;
    ::NRadEngine::C4Vector customa;
    ::NRadEngine::C4Vector customb;
    ::NRadEngine::C3Vector forwarddir;
    ::NRadEngine::C3Vector rightdir;
    ::NRadEngine::C3Vector updir;
    SGAreaLightParams();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGAreaLightParams) == 96, "sizeof NRadEngine::SGAreaLightParams");
static_assert(offsetof(::NRadEngine::SGAreaLightParams, position) == 0, "offsetof NRadEngine::SGAreaLightParams::position");
static_assert(offsetof(::NRadEngine::SGAreaLightParams, type) == 12, "offsetof NRadEngine::SGAreaLightParams::type");
static_assert(offsetof(::NRadEngine::SGAreaLightParams, primarycolor) == 16, "offsetof NRadEngine::SGAreaLightParams::primarycolor");
static_assert(offsetof(::NRadEngine::SGAreaLightParams, customa) == 28, "offsetof NRadEngine::SGAreaLightParams::customa");
static_assert(offsetof(::NRadEngine::SGAreaLightParams, customb) == 44, "offsetof NRadEngine::SGAreaLightParams::customb");
static_assert(offsetof(::NRadEngine::SGAreaLightParams, forwarddir) == 60, "offsetof NRadEngine::SGAreaLightParams::forwarddir");
static_assert(offsetof(::NRadEngine::SGAreaLightParams, rightdir) == 72, "offsetof NRadEngine::SGAreaLightParams::rightdir");
static_assert(offsetof(::NRadEngine::SGAreaLightParams, updir) == 84, "offsetof NRadEngine::SGAreaLightParams::updir");
