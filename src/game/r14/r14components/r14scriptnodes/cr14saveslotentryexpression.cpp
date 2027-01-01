#include "game/r14/r14components/r14scriptnodes/cr14saveslotentryexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/os/csystime.h"
#include "game/r14/r14game/cr14game.h"
namespace NRadEngine { const char *TranslateText(const char *); }
namespace NRadEngine {
void NRadGame::CR14SaveSlotEntryExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.filename = "Empty";
    output.title = "";
    output.timestamp = "";
    output.duration = "";
    CR14Game *game = static_cast<CR14Game *>(static_cast<CncaGame *>(SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT()));
    const CTableXT<SR14SaveSlot> &slots = game->SaveSlots();
    int slotidx = 0;
    for (unsigned __int64 i = 0; i < slots.Used(); ++i) {
        const SR14SaveSlot &slot = slots[i];
        if (slot.saves.Used()) {
            if (slotidx == slotindex) {
                if (entryindex >= 0 && entryindex < (int)slot.saves.Used()) {
                    const SR14SaveSlotEntry &entry = slot.saves[entryindex];
                    output.filename = entry.filename;
                    output.title = entry.header.title;
                    CFixedStringT<64> timestr;
                    CSysTime::GetFileTimeString(entry.timestamp, timestr);
                    output.timestamp = timestr;
                    output.duration.Reset();
                    unsigned __int64 hours = entry.header.duration / 3600;
                    unsigned __int64 minutes = entry.header.duration % 3600 / 60;
                    if (hours)
                        output.duration += MakeTStrPrintF<512>("%d %s ", (int)hours, TranslateText("Hours")).Ascii();
                    output.duration += MakeTStrPrintF<512>("%d %s", (int)minutes, TranslateText("Minutes Played")).Ascii();
                }
                break;
            }
            ++slotidx;
        }
    }
}
}
