#include "engine/libs/components/scriptnodes/ctranslateworldnode.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagamespace.h"

NRadEngine::CTranslateWorldNode::CTranslateWorldNode() : executed(0) {}

namespace NRadEngine {
void CTranslateWorldNode::Enter(const STranslateWorldNodeData &data) {
    nodedata = &data;
    executed = 0;
}
void CTranslateWorldNode::Exit(const STranslateWorldNodeData &) {
    nodedata = 0;
    executed = 0;
}
}

namespace NRadEngine {
unsigned int CTranslateWorldNode::Update(const STranslateWorldNodeData &) {
    if (executed)
        return 0;
    if (GameSpaceMT(kEmptySymbol)->LoadingLevels())
        return 1;
    RegisterExclusiveUpdate(&CTranslateWorldNode::UpdateExclusive, eExclusiveUpdatePriorityNormal);
    return 1;
}
}

namespace NRadEngine {
void CTranslateWorldNode::UpdateExclusive() {
    executed = 1;
    GameSpaceMT(kEmptySymbol)->GameMT()->GetST()->Translate(nodedata->offset);
}
}
