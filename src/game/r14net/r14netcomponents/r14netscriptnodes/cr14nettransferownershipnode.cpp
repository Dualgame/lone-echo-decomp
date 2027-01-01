#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14nettransferownershipnode.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/logging/writelog.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "game/r14net/r14netcomponents/cr14nettouchinteractcs.h"
#include "game/r14net/r14netgame/sr14netuserid.h"

#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14nettransferownershipnode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetTransferOwnershipNode::CR14NetTransferOwnershipNode() {}

namespace NRadEngine { namespace NRadGame {
void CR14NetTransferOwnershipNode::Enter(const SR14NetTransferOwnershipNodeData &data) {
    CComponentHandle<CR14NetTouchInteractCS> htouch;
    ComponentHandle(htouch, data.actorname, data.componentname);
    if (htouch.Valid()) {
        CR14NetTouchInteractCS::MT *touchcs = htouch.ComponentSystem<CR14NetTouchInteractCS>();
        if (data.toownerid == kEmptySymbol || data.toownerid == RAD_SYM("server"))
            touchcs->DeferredTransferOwnershipToServer(htouch.Component());
        else
            touchcs->DeferredTransferOwnershipRequest(htouch.Component(), SR14NetUserId(data.toownerid));
        marker = touchcs->DeferredMethodMarker();
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14NetTransferOwnershipNode couldn't find actor %s, component %s", data.actorname.String(), data.componentname.String()); } while (0);
    }
}
}}

void NRadEngine::NRadGame::CR14NetTransferOwnershipNode::Exit(const ::NRadEngine::NRadGame::SR14NetTransferOwnershipNodeData &) {}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetTransferOwnershipNode::Update(const SR14NetTransferOwnershipNodeData &) {
    return marker.Valid() && !marker.Ready();
}
}}
