#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/numerics/c2vector.h"
#include <float.h>
namespace NRadEngine {
const C2Vector C2Vector::zero(0.0f, 0.0f);
}

namespace NRadEngine {
const C2Vector C2Vector::unitx(1.0f, 0.0f);
const C2Vector C2Vector::unity(0.0f, 1.0f);
const C2Vector C2Vector::one(1.0f, 1.0f);
const C2Vector C2Vector::realmax(FLT_MAX, FLT_MAX);
}
