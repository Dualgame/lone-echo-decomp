#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/numerics/c4vector.h"
namespace NRadEngine {
const C4Vector C4Vector::unitx(1.0f, 0.0f, 0.0f, 0.0f);
const C4Vector C4Vector::unity(0.0f, 1.0f, 0.0f, 0.0f);
const C4Vector C4Vector::unitz(0.0f, 0.0f, 1.0f, 0.0f);
const C4Vector C4Vector::one(1.0f, 1.0f, 1.0f, 1.0f);
const C4Vector C4Vector::zero(0.0f, 0.0f, 0.0f, 0.0f);
}

namespace NRadEngine {
const C4Vector C4Vector::unitw(0.0f, 0.0f, 0.0f, 1.0f);
}
