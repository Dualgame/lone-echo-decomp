#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14nettouchinteractexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14net/r14netcomponents/cr14nettouchinteractcs.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetTouchInteractExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14NetTouchInteractCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actor, component);
    if (!comphandle.Valid()) {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "NetTouchInteract", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
            } while (0);
        } while (0);
        return;
    }
    const CR14NetTouchInteractCS::MT *nettics = comphandle.ComponentSystem<CR14NetTouchInteractCS>();
    output.ownerid = nettics->OwnerID(comphandle.Component()).ToSymbol();
    output.ownerteamid = nettics->OwnerTeamID(comphandle.Component());
    output.timesincelastheld = nettics->TimeSinceLastHeld(comphandle.Component());
    output.held = nettics->Held(comphandle.Component()) != 0;
    output.canmove = nettics->CanPlayerMoveObject(comphandle.Component()) != 0;
    output.lastheldposition = nettics->LastHeldWorldPosition(comphandle.Component());
    output.lastownerteamid = nettics->LastOwnerTeamID(comphandle.Component());
}
}}
