#include "engine/libs/components/scriptnodes/ccenterworldnode.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/script/scriptutils.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagamespace.h"

NRadEngine::CCenterWorldNode::CCenterWorldNode() : nodedata(nullptr), executed(0) {}

namespace NRadEngine {
void CCenterWorldNode::Enter(const SCenterWorldNodeData &data) {
    ComponentHandle(hxf, data.actor, kEmptySymbol);
    if (!hxf.Valid())
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CenterWorldNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), CTransformCS::Identity_().String());
            } while (0);
        } while (0);
    else {
        nodedata = &data;
        executed = 0;
    }
}
}

namespace NRadEngine {
void CCenterWorldNode::Exit(const SCenterWorldNodeData &) {
    nodedata = 0;
    executed = 0;
}
}

namespace NRadEngine {
unsigned int CCenterWorldNode::Update(const SCenterWorldNodeData &data) {
    if (executed)
        return 0;
    if (data.mode == 0 && !hxf.Valid())
        return 0;
    if (GameSpaceMT(kEmptySymbol)->LoadingLevels())
        return 1;
    if (data.mode == 1 && !GameSpaceMT(kEmptySymbol)->GameMT()->IsGameSpaceLoaded(data.level))
        return 0;
    RegisterExclusiveUpdate(&CCenterWorldNode::UpdateExclusive, eExclusiveUpdatePriorityNormal);
    return 1;
}
}

namespace NRadEngine {
void CCenterWorldNode::UpdateExclusive() {
    C3Vector offset = C3Vector::zero;
    if (nodedata->mode == 0) {
        CTransformCS::MT *transformcs = hxf.ComponentSystem<CTransformCS>();
        offset = -transformcs->ComputeLocalToWorldTransfQ(hxf.Component()).T();
    } else if (nodedata->mode == 1) {
        CncaGameSpace::MT *gs = GameSpaceMT(kEmptySymbol)->GameSpaceMT(nodedata->level);
        offset = -CNode3D::ComputeLocalToWorldTransfQ(gs->LevelMT()).T();
    }
    executed = 1;
    GameSpaceMT(kEmptySymbol)->GameMT()->GetST()->Translate(offset);
}
}
