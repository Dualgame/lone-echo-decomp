#pragma once
#include "engine/libs/numerics/halfvectors.h"

namespace NRadEngine {
enum EBasisType : int { eSH4Basis = 0, eSH9Basis = 1, eSG5Basis = 2, eSG6Basis = 3, eSG9Basis = 4, eSG12Basis = 5, eMaxBasis = 6, eBasisNone = 7 };
}
namespace NRadEngine {
static const unsigned int kBasisCount[] = {4, 9, 5, 6, 9, 12, 12, 0xffffffff};
static const unsigned int kBasisSize[] = {kBasisCount[0] * 6, kBasisCount[1] * 6, kBasisCount[2] * 6, kBasisCount[3] * 6, kBasisCount[4] * 6, kBasisCount[5] * 6, kBasisCount[6] * 6, 0xffffffff};
}
