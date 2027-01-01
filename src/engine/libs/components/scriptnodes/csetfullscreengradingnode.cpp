#include "engine/libs/components/scriptnodes/csetfullscreengradingnode.h"
#include "engine/libs/numerics/ccolor3f.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"

namespace NRadEngine {
void CSetFullScreenGradingNode::Enter(const SSetFullScreenGradingNodeData &data) {
    CGlobal<CGFullScreenEffectSettings> settings(0);
    if (settings.Valid()) {
        prevoffsetlow = settings->screentint.offsetlow;
        prevoffsetmid = settings->screentint.offsetmid;
        prevoffsethigh = settings->screentint.offsethigh;
        prevoffsetcenter = settings->screentint.offsetcenter;
    }
}
}

namespace NRadEngine {
void CSetFullScreenGradingNode::Exit(const SSetFullScreenGradingNodeData &data) {
    if (data.restore)
        GameSpaceMT(kEmptySymbol)->DeferredSetFullScreenGrading(prevoffsetlow, prevoffsetmid, prevoffsethigh, prevoffsetcenter);
}
}

namespace NRadEngine {
__int64 CSetFullScreenGradingNode::Update(const SSetFullScreenGradingNodeData &data) {
    GameSpaceMT(kEmptySymbol)->DeferredSetFullScreenGrading(data.offsetlow, data.offsetmid, data.offsethigh, data.offsetcenter);
    return 0;
}
}
