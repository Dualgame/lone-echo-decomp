#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/numerics/cimvector.h"
namespace NRadEngine {
const CImVector CImVector::kWhite(0xffffffffu);
const CImVector CImVector::kClear(0u);
}

namespace NRadEngine {
const CImVector CImVector::kBlack(0, 0, 0, 255);
const CImVector CImVector::kGray(128, 128, 128, 255);
const CImVector CImVector::kRed(255, 0, 0, 255);
const CImVector CImVector::kGreen(0, 255, 0, 255);
const CImVector CImVector::kBlue(0, 0, 255, 255);
const CImVector CImVector::kYellow(255, 255, 0, 255);
const CImVector CImVector::kCyan(0, 255, 255, 255);
const CImVector CImVector::kMagenta(255, 0, 255, 255);
const CImVector CImVector::kOrange(255, 128, 0, 255);
const CImVector CImVector::kLime(128, 255, 0, 255);
const CImVector CImVector::kPink(255, 0, 128, 255);
const CImVector CImVector::kPurple(128, 0, 255, 255);
const CImVector CImVector::kTeal(0, 255, 128, 255);
const CImVector CImVector::kSkyBlue(0, 128, 255, 255);
}
