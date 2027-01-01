#include "game/r14/r14components/r14scriptnodes/cr14saveslotexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
void CR14SaveSlotExpression::operator()(SOutput &output, SScriptThread &thread) const {
    output.name = "Empty";
    output.numentries = 0;
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(thread, kEmptySymbol);
    const CTableXT<SR14SaveSlot> &slots = static_cast<CR14Game *>(static_cast<CncaGame *>(gs->GameMT()))->SaveSlots();
    int slotindex = 0;
    for (unsigned __int64 i = 0; i < slots.Used(); ++i) {
        const SR14SaveSlot &slot = slots[i];
        if (slot.saves.Used()) {
            if (slotindex == index) {
                output.name = slot.name;
                output.numentries = (int)slot.saves.Used();
                break;
            }
            ++slotindex;
        }
    }
}
}}
