#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/numerics/c3vector.h"
namespace NRadEngine {
const C3Vector C3Vector::unitx(1.0f, 0.0f, 0.0f);
const C3Vector C3Vector::unity(0.0f, 1.0f, 0.0f);
const C3Vector C3Vector::unitz(0.0f, 0.0f, 1.0f);
const C3Vector C3Vector::one(1.0f, 1.0f, 1.0f);
const C3Vector C3Vector::realmax(3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f);
const C3Vector C3Vector::zero(0.0f, 0.0f, 0.0f);
}
