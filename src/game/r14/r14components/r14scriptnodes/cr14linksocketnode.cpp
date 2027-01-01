#include "game/r14/r14components/r14scriptnodes/cr14linksocketnode.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14socketcs.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include "game/r14/r14components/cr14socketplugcs.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::NRadGame::CR14LinkSocketNode::CR14LinkSocketNode() : framecount(0) {}
namespace NRadEngine { namespace NRadGame {
void CR14LinkSocketNode::Enter(const SR14LinkSocketNodeData &data) {
    ComponentHandle(hsocket, data.socketactor, data.socketcomponent);
    ComponentHandle(hsocketplug, data.socketplugactor, data.socketplugcomponent);
    const unsigned int socketvalid = hsocket.Valid();
    const unsigned int plugvalid = hsocketplug.Valid();
    if (data.link) {
        if (!socketvalid) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "R14LinkSocketNode couldn't find R14Socket on source actor '%s'",
                                    data.socketactor.String());
            } while (0);
            return;
        }
        if (!plugvalid) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "R14LinkSocketNode couldn't find R14SocketPlug on target actor '%s'",
                                    data.socketplugactor.String());
            } while (0);
            return;
        }
        CR14SocketCS::MT *socketcs = hsocket.ComponentSystem<CR14SocketCS>();
        CR14SocketPlugCS::MT *plugcs = hsocketplug.ComponentSystem<CR14SocketPlugCS>();
        if (socketcs->Linked(hsocket.Component()) || socketcs->ReservedForLink(hsocket.Component())) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "R14LinkSocketNode trying to link socket actor '%s' which is already linked.",
                                    data.socketactor.String());
            } while (0);
            return;
        }
        if (plugcs->Linked(hsocketplug.Component())) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "R14LinkSocketNode trying to link socketplug actor '%s' which is already linked.",
                                    data.socketplugactor.String());
            } while (0);
            return;
        }
        plugcs->DeferredLink(hsocketplug.Component(), hsocket, CR14SocketPlugCS::eLinkedByScript);
    } else if (socketvalid) {
        hsocket.ComponentSystem<CR14SocketCS>()->DeferredUnlink(hsocket.Component(), CR14SocketPlugCS::eLinkedByScript);
    } else if (plugvalid) {
        hsocketplug.ComponentSystem<CR14SocketPlugCS>()->DeferredUnlink(hsocketplug.Component(), CR14SocketPlugCS::eLinkedByScript);
    } else {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "R14LinkSocketNode trying to unlink without a valid socket or plug.");
        } while (0);
    }
}
}}

void NRadEngine::NRadGame::CR14LinkSocketNode::Exit(const ::NRadEngine::NRadGame::SR14LinkSocketNodeData &) {}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14LinkSocketNode::Update(const SR14LinkSocketNodeData &) {
    if (hsocketplug.Valid())
        return !hsocketplug.ComponentSystem<CR14SocketPlugCS>()->FinishedLinkChange(hsocketplug.Component());
    if (hsocket.Valid())
        return !hsocket.ComponentSystem<CR14SocketCS>()->FinishedLinkChange(hsocket.Component());
    return 0;
}
}}
