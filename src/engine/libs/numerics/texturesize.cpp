#include "numerics/cmath.h"

namespace NRadEngine {

unsigned int CalculateTextureSizeRequirement(float area, float distance) {
    float pixels = 1080.0f / (CMath::Max(1e-6f, distance) * 1.37638199f);
    float texels = pixels * pixels * area;
    return (unsigned int)CMath::Ceil(CMath::Max(CMath::Log2(texels) * 0.5f, 0.0f));
}

}
