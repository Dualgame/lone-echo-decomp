#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kQualityLevel = RAD_SYM("Quality Level");
}}
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14components/r14scriptnodes/cr14applysettingnode.h"
#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14ApplySettingNode::CR14ApplySettingNode() {}
void NRadEngine::NRadGame::CR14ApplySettingNode::Enter(const ::NRadEngine::NRadGame::SR14ApplySettingNodeData &) {}

void NRadEngine::NRadGame::CR14ApplySettingNode::Exit(const ::NRadEngine::NRadGame::SR14ApplySettingNodeData &) {}

namespace NRadEngine { namespace NRadGame {
__int64 CR14ApplySettingNode::Update(const SR14ApplySettingNodeData &data) {
    CR14Game::MT *game = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>();
    if (data.valuetype == SR14ApplySettingNodeData::eUint)
        game->DeferredApplySettingValue(data.categoryname, data.settingname, data.uintvalue);
    else if (data.valuetype == SR14ApplySettingNodeData::eReal)
        game->DeferredApplySettingValue(data.categoryname, data.settingname, data.realvalue);
    return 0;
}
}}
