#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14components/cr14slidercs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/simulation/cclock.h"
namespace NRadEngine {
namespace NRadGame {
int CR14SliderCS::InitSliderCI(SR14SliderCI &ci, const SR14SliderCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    ci.t = cd.sliderinitialprogresspercentage;
    ci.intersectedlastframe[0] = 0;
    ci.intersectedlastframe[1] = 0;
    ci.indexposlastframe[0] = C3Vector::zero;
    ci.indexposlastframe[1] = C3Vector::zero;
    ci.speed = 0.0f;
    ci.xform.Find(gamespace, compid.actor, kEmptySymbol);
    if (!ci.xform.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14slidercs.cpp", 51, RAD_SYM("RAD:DATA ERROR"), "Failed to find transform component on the actor for the slider component.");
    ci.sliderxform.Find(gamespace, cd.slidertransformactor.NodeID(), kEmptySymbol);
    if (ci.sliderxform.Valid()) {
        CTransformCS *xfcs = ci.xform.ComponentSystem<CTransformCS>()->GetST();
        xfcs->AttachToTransform(ci.sliderxform.Component(), ci.xform, (EAttachOffsetType)1, CTransfQ::identity, 1);
    }
    return 0;
}
}
}

namespace NRadEngine {
NRadGame::CR14SliderCS::CR14SliderCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), components(), playercshandle() {}
}

namespace NRadEngine { namespace NRadGame {
CR14SliderCS::~CR14SliderCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14SliderCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    playercshandle.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    return InitializeComponentsFromData(datatable, components, &CR14SliderCS::InitSliderCI, 0);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14SliderCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
extern const float kButtonFingerTipRadius;
namespace NRadGame {
void CR14SliderCS::Update()
{
    CR14PlayerNavCS::MT *playercs = playercshandle.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayernavpool = playercshandle.Component();
    C3Vector indexpos[2] = {playercs->FinalRightIndexFingerTip(hplayernavpool), playercs->FinalLeftIndexFingerTip(hplayernavpool)};
    float dt = GameSpaceClock()->TimeDelta();
    for (unsigned short i = 0, numenabled = components.numenabled; i < numenabled; ++i) {
        const SR14SliderCD::SProperties &cd = (*datatable)[i];
        SR14SliderCI &ci = components.entries[i];
        SCompactPoolHandle hcomp = components.HandleFromCompactIndex(i);
        float prevt = ci.t;
        CTransformCS::MT *xfcs = ci.xform.ComponentSystem<CTransformCS>();
        RAD_ASSERT(xfcs != nullptr);
        CTransfQ localtoworld = xfcs->ComputeLocalToWorldTransfQ(ci.xform.Component());
        CTransfQ worldtolocal = localtoworld.Inverse();
        C3Vector beginpoint = cd.beginpoint.T();
        C3Vector endpoint = cd.endpoint.T();
        C3Vector currpos = beginpoint + (endpoint - beginpoint) * ci.t;
        COBB fingercollisionbox = cd.fingercollisionbox;
        fingercollisionbox.Translate(currpos - fingercollisionbox.Center());
        C3Vector line = endpoint - beginpoint;
        float mag = line.Mag();
        for (unsigned __int64 fingeridx = 0; fingeridx < 2; ++fingeridx) {
            C3Vector fingerpos = indexpos[fingeridx] * worldtolocal;
            C3Vector delta = fingerpos - ci.indexposlastframe[fingeridx];
            ci.speed = delta.Mag() / dt;
            CSphere fingersphere(fingerpos, kButtonFingerTipRadius);
            C3Vector newpos = currpos + delta;
            unsigned int intersected = 0;
            if (fingercollisionbox.Intersects(fingersphere)) {
                intersected = 1;
                C3Vector linen = line;
                if (mag != 0.0f)
                    linen *= 1.0f / mag;
                float newt = C3Vector::Dot(linen, newpos - beginpoint);
                if (mag != 0.0f)
                    newt *= 1.0f / mag;
                ci.t = CMath::Clamp<float>(newt, 0.0f, 1.0f);
            } else if (cd.snaptoclosesttickmark) {
                float tickcount = (float)cd.numberoftickmarks - 1.0f;
                float halfstep = 0.5f / tickcount;
                ci.t = (float)(unsigned __int64)((ci.t + halfstep) * tickcount) / tickcount;
            }
            if (intersected && !ci.intersectedlastframe[fingeridx])
                EmitOnContact(hcomp);
            if (!intersected && ci.intersectedlastframe[fingeridx])
                EmitOnSeperated(hcomp);
            if (prevt != ci.t)
                EmitOnChanged(hcomp);
            ci.indexposlastframe[fingeridx] = fingerpos;
            ci.intersectedlastframe[fingeridx] = intersected;
            if (intersected) {
                if (fingeridx == 0)
                    ci.intersectedlastframe[1] = 0;
                break;
            }
        }
        if (xfcs) {
            C3Vector localpos = beginpoint + (endpoint - beginpoint) * ci.t;
            if (ci.sliderxform.Valid())
                xfcs->DeferredSetLocalPosition(ci.sliderxform.Component(), localpos);
        }
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14SliderCS::LeftFingerIntersecting(SCompactPoolHandle hnd) const { return components.Get(hnd).intersectedlastframe[0]; }
unsigned int CR14SliderCS::RightFingerIntersecting(SCompactPoolHandle hnd) const { return components.Get(hnd).intersectedlastframe[1]; }
unsigned int CR14SliderCS::FingerIntersecting(SCompactPoolHandle hnd) const {
    const SR14SliderCI &ci = components.Get(hnd);
    return ci.intersectedlastframe[0] || ci.intersectedlastframe[1];
}
float CR14SliderCS::PercentageAlongPath(SCompactPoolHandle hnd) const { return components.Get(hnd).t; }
unsigned __int64 CR14SliderCS::TickAmountAlongPath(SCompactPoolHandle hnd) const {
    const SR14SliderCD::SProperties &cd = (*datatable)[components.GetEntryIndex(hnd)];
    const SR14SliderCI &ci = components.Get(hnd);
    const float tickcount = (float)cd.numberoftickmarks - 1.0f;
    return (unsigned __int64)((ci.t + 0.5f / tickcount) * tickcount);
}
unsigned __int64 CR14SliderCS::TickCount(SCompactPoolHandle hnd) const { return (*datatable)[components.GetEntryIndex(hnd)].numberoftickmarks; }
float CR14SliderCS::Speed(SCompactPoolHandle hnd) const { return components.Get(hnd).speed; }
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14SliderCS::SliderWorldPosition(SCompactPoolHandle hcomp) const {
    const SR14SliderCD::SProperties& data = (*datatable)[components.GetEntryIndex(hcomp)];
    const SR14SliderCI& comp = components.Get(hcomp);
    C3Vector localpos = data.beginpoint.T() + (data.endpoint.T() - data.beginpoint.T()) * comp.t;
    const CTransformCS::MT* xfcs = comp.xform.ComponentSystem<CTransformCS>();
    CTransfQ xf = xfcs->ComputeLocalToWorldTransfQ(comp.xform.Component());
    return localpos * xf;
}
}}

namespace NRadEngine {
namespace NRadGame {
C3Vector CR14SliderCS::ClosestFingerWorldPosition(SCompactPoolHandle hcomp) const
{
    const CR14PlayerNavCS::MT *playercs = playercshandle.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayernavpool = playercshandle.Component();
    C3Vector indexpos[2] = {playercs->FinalRightIndexFingerTip(hplayernavpool), playercs->FinalLeftIndexFingerTip(hplayernavpool)};
    C3Vector sliderpos = SliderWorldPosition(hcomp);
    if ((sliderpos - indexpos[0]).SquaredMag() < (sliderpos - indexpos[1]).SquaredMag())
        return indexpos[0];
    return indexpos[1];
}
}
}

namespace NRadEngine {
namespace NRadGame {
float CR14SliderCS::ClosestFingerDistance(SCompactPoolHandle hcomp) const
{
    CTransfQ leveltoworld(C3Vector(0.0f), CQuaternion(), 1.0f);
    gamespace->ComputeLevelToWorld(leveltoworld);
    const CR14PlayerNavCS::MT *playercs = playercshandle.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayernavpool = playercshandle.Component();
    C3Vector indexpos[2] = {playercs->FinalRightIndexFingerTip(hplayernavpool), playercs->FinalLeftIndexFingerTip(hplayernavpool)};
    C3Vector sliderpos = SliderWorldPosition(hcomp);
    float rightdist = (sliderpos - indexpos[0]).Mag();
    float leftdist = (sliderpos - indexpos[1]).Mag();
    if (rightdist < leftdist)
        return rightdist;
    return leftdist;
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14SliderCS::SetSliderPercentage(SCompactPoolHandle cmpt, float pct) {
    NRadGame::SR14SliderCI &ci = components.Get(cmpt);
    float old = ci.t;
    ci.t = CMath::Clamp(pct, 0.0f, 1.0f);
    if (ci.t != old)
        EmitOnChanged(cmpt);
}
}}
