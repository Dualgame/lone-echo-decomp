#include "game/r14/r14components/r14scriptnodes/cr14saveslotcountexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
void CR14SaveSlotCountExpression::operator()(SOutput &output, SScriptThread &thread) const {
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(thread, kEmptySymbol);
    const CTableXT<SR14SaveSlot> &slots = static_cast<CR14Game *>(static_cast<CncaGame *>(gs->GameMT()))->SaveSlots();
    output.numslots = 0;
    for (unsigned __int64 i = 0; i < slots.Used(); ++i) {
        if (slots[i].saves.Used())
            ++output.numslots;
    }
}
}}
