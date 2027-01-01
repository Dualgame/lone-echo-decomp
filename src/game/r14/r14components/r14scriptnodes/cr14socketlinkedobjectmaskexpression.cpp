#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/r14scriptnodes/cr14socketlinkedobjectmaskexpression.h"
#include "game/r14/r14components/cr14socketcs.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14SocketLinkedObjectMaskExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14SocketCS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actor, component);
    if (comphandle.Valid()) {
        CR14SocketCS::MT *cs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->FindComponentSystemMT<CR14SocketCS>();
        output.output = static_cast<float>(cs->LinkedObjectsMaskType(comphandle.Component()));
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14SocketLinkedObjectMaskExpression couldn't find valid component on actor %s", actor.String()); } while (0);
    }
}
}}
