#include "game/r14/r14components/r14scriptnodes/cr14setdampenernode.h"
#include "game/r14/r14components/cr14dampenercs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::NRadGame::CR14SetDampenerNode::CR14SetDampenerNode() {}

namespace NRadEngine { namespace NRadGame {
void CR14SetDampenerNode::Enter(const SR14SetDampenerNodeData &data) {
    ComponentHandle(hdampener, data.actorname, data.componentname);
}
}}

void NRadEngine::NRadGame::CR14SetDampenerNode::Exit(const ::NRadEngine::NRadGame::SR14SetDampenerNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14SetDampenerNode::Update(const SR14SetDampenerNodeData &data) {
    if (hdampener.Valid()) {
        CR14DampenerCS::MT *cs = hdampener.ComponentSystem<CR14DampenerCS>();
        SCompactPoolHandle component = hdampener.Component();
        if (data.setlinear)
            cs->SetLinearDecel(component, data.linear);
        if (data.setangular)
            cs->SetAngularDecel(component, data.angular);
    } else
        do {
            CFixedStringT<256> actorname_(data.actorname.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CR14SetDampenerNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.componentname.String());
            } while (0);
        } while (0);
    return 0;
}
}}
