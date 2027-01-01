#include "game/r14/r14components/data/sr14acknowledgementflags.h"
#include "engine/libs/essentials/csymbol.h"
namespace NRadEngine { namespace NRadGame {
const CSymbol64 SR14AcknowledgementFlags::kAcknowledgementFlagList[] = {RAD_SYM("LeftHandOccupied"), RAD_SYM("RightHandOccupied"), RAD_SYM("LegsOccupied"), RAD_SYM("ReactToLeftSide"), kEmptySymbol};
}}

namespace NRadEngine { namespace NRadGame {
unsigned int SR14AcknowledgementFlags::GetFlagBitFromFlagName(CSymbol64 flagname) {
    int flagindex = 0;
    CSymbol64 currflag = kAcknowledgementFlagList[0];
    while (currflag != kEmptySymbol && currflag != flagname) {
        ++flagindex;
        currflag = kAcknowledgementFlagList[flagindex];
    }
    if (currflag == flagname)
        return 1 << flagindex;
    return (unsigned int)-1;
}
}}
