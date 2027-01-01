#pragma once

#include "engine/libs/io/serialize.h"
#include "engine/libs/numerics/ckdop.h"
namespace NRadEngine {
template <int N> int Serialize(CSerializer &s, CKDop<N> &v);
}
