#include "game/r14/r14components/r14scriptnodes/cr14settingsexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/cmemory.h"
namespace NRadEngine { namespace NRadGame {
void CR14SettingsExpression::operator()(SOutput &output, SScriptThread &thread) const {
    CMemory::Fill(&output, 0, sizeof(output));
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(thread, kEmptySymbol);
    const CR14Game::MT *game = gs->GameMT<CR14Game>();
    if (!game->SettingValue(category, settingname, output.uintval))
        game->SettingValue(category, settingname, output.realval);
}
}}
