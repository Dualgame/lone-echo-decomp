#include "numerics/c2vector.h"
#include "numerics/c2ivector.h"

namespace NRadEngine {

C2iVector::C2iVector(const C2Vector &v) : x((int)v.x), y((int)v.y) {}

}
