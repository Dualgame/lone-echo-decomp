#include "game/r14/r14components/r14scriptnodes/cr14enablesocketlinksnode.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14socketcs.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/logging/writelog.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::NRadGame::CR14EnableSocketLinksNode::CR14EnableSocketLinksNode() {}

namespace NRadEngine { namespace NRadGame {
void CR14EnableSocketLinksNode::Enter(const SR14EnableSocketLinksNodeData &data) {
    ComponentHandle(hsocket, data.actor, data.component);
    if (!hsocket.Valid())
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14EnableSocketLinks couldn't find socket actor '%s' component '%s'", data.actor.String(), data.component.String()); } while (0);
}
}}

void NRadEngine::NRadGame::CR14EnableSocketLinksNode::Exit(const ::NRadEngine::NRadGame::SR14EnableSocketLinksNodeData &) {}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14EnableSocketLinksNode::Update(const SR14EnableSocketLinksNodeData &data) {
    if (!hsocket.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14EnableSocketLinksNode couldn't find R14Socket on source actor '%s'", data.actor.String()); } while (0);
        return 0;
    }
    CR14SocketCS::MT *socketcs = hsocket.ComponentSystem<CR14SocketCS>();
    if (data.link != 2)
        socketcs->DeferredEnableLinking(hsocket.Component(), data.link);
    if (data.unlink != 2)
        socketcs->DeferredEnableUnlinking(hsocket.Component(), data.unlink);
    return 0;
}
}}
