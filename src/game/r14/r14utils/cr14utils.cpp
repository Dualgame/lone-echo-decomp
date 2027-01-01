#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14Utils::kActorIDPlayer = RAD_SYM("player");
CSymbol64 CR14Utils::kActorIDSandy = RAD_SYM("sandy");
}}

namespace NRadEngine { namespace NRadGame {
const C4Vector CR14Utils::kBlack(0.0f, 0.0f, 0.0f, 1.0f);
const C4Vector CR14Utils::kWhite(1.0f, 1.0f, 1.0f, 1.0f);
const C4Vector CR14Utils::kGray(0.5019608f, 0.5019608f, 0.5019608f, 1.0f);
const C4Vector CR14Utils::kRed(1.0f, 0.0f, 0.0f, 1.0f);
const C4Vector CR14Utils::kGreen(0.0f, 1.0f, 0.0f, 1.0f);
const C4Vector CR14Utils::kBlue(0.0f, 0.0f, 1.0f, 1.0f);
const C4Vector CR14Utils::kYellow(1.0f, 1.0f, 0.0f, 1.0f);
const C4Vector CR14Utils::kCyan(0.0f, 1.0f, 1.0f, 1.0f);
const C4Vector CR14Utils::kMagenta(1.0f, 0.0f, 1.0f, 1.0f);
const C4Vector CR14Utils::kOrange(1.0f, 0.5019608f, 0.0f, 1.0f);
const C4Vector CR14Utils::kLime(0.5019608f, 1.0f, 0.0f, 1.0f);
const C4Vector CR14Utils::kPink(1.0f, 0.0f, 0.5019608f, 1.0f);
const C4Vector CR14Utils::kPurple(0.5019608f, 0.0f, 1.0f, 1.0f);
const C4Vector CR14Utils::kTeal(0.0f, 1.0f, 0.5019608f, 1.0f);
const C4Vector CR14Utils::kSkyBlue(0.0f, 0.5019608f, 1.0f, 1.0f);
}}
