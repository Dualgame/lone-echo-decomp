#include "game/r14/r14components/r14scriptnodes/cr14sliderexpression.h"
#include "game/r14/r14components/cr14slidercs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14SliderExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14SliderCS> comphnd;
    SComponentNodeUtils::ComponentHandle(context, comphnd, actorname, kEmptySymbol);
    if (!comphnd.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14SliderExpression couldn't find R14Slider component on actor '%s'", actorname.String()); } while (0);
        return;
    }
    const CR14SliderCS::MT *scs = comphnd.ComponentSystem<CR14SliderCS>();
    SCompactPoolHandle hnd = comphnd.Component();
    output.leftfingerintersecting = scs->LeftFingerIntersecting(hnd) ? true : false;
    output.rightfingerintersecting = scs->RightFingerIntersecting(hnd) ? true : false;
    output.fingerintersecting = scs->FingerIntersecting(hnd) ? true : false;
    output.percentagealongpath = scs->PercentageAlongPath(hnd);
    output.tickamountalongpath = scs->TickAmountAlongPath(hnd);
    output.tickcount = scs->TickCount(hnd);
    output.speed = scs->Speed(hnd);
    output.sliderposition = scs->SliderWorldPosition(hnd);
    output.closestfingerposition = scs->ClosestFingerWorldPosition(hnd);
    output.closestfingerdistance = scs->ClosestFingerDistance(hnd);
}
}}
