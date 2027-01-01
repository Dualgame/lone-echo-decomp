#include "numerics/cmath.h"
#include "numerics/ccolortransform.h"

namespace NRadEngine {

static CColorTransform gColTransStk[32];
static unsigned int gColTransIndex;

void CColorTransformStack::Push() {
    ++gColTransIndex;
    gColTransStk[gColTransIndex] = gColTransStk[gColTransIndex - 1];
}

void CColorTransformStack::Pop() {
    --gColTransIndex;
}

void CColorTransformStack::Get(CColorTransform *t) {
    *t = gColTransStk[gColTransIndex];
}

void CColorTransformStack::ApplyTrans(const CColorTransform *t) {
    gColTransStk[gColTransIndex].alpha = CMath::Clamp(gColTransStk[gColTransIndex].alpha * t->alpha, 0.0f, 1.0f);
}

}
