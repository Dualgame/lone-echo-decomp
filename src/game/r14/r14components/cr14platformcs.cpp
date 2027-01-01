#include "game/r14/r14components/cr14platformcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "components/ccomponentsystem.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "essentials/csymbol64.h"
#include "components/ctransformcs.h"
#include "components/cphysicscs.h"
#include "engine/libs/error/cerrordb.h"
#include "numerics/cmath.h"
#include "engine/libs/simulation/cclock.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/game/cncagamespace.h"
#include <stddef.h>
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitPlatformCI {
public:
    ::NRadEngine::CPhysicsCS * phcs;
    ::NRadEngine::CTransformCS * xfcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitPlatformCI) == 16, "sizeof NRadEngine::NRadGame::SInitPlatformCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitPlatformCI, phcs) == 0, "offsetof NRadEngine::NRadGame::SInitPlatformCI::phcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitPlatformCI, xfcs) == 8, "offsetof NRadEngine::NRadGame::SInitPlatformCI::xfcs");
#include "engine/libs/game/cgamesavestream.h"

namespace NRadEngine { namespace NRadGame {
int SR14PlatformCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hpool) {
    s.Copy(prevtransf);
    s.Copy(t);
    s.Copy(d);
    s.Copy(currdelay);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PlatformCS::InitPlatformCI(SR14PlatformCI &ci, const SR14PlatformCD::SResource &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    const SInitPlatformCI *compinit = (const SInitPlatformCI *)context;
    const SR14PlatformCD::SInitData &initdata = cd.inittable[dataidx];
    const SR14PlatformCD::SUpdateData &updatedata = cd.updatetable[dataidx];
    ci.dataidx = dataidx;

    ci.xfhandle = compinit->xfcs->Component(compid.actor, kEmptySymbol);
    if (!compinit->xfcs->IsComponentValid(ci.xfhandle))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14platformcs.cpp", 72, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize R14Platform because couldn't find the transform component on the actor");
    ci.starttransf = compinit->xfcs->LocalTransform(ci.xfhandle);

    if (compinit->phcs)
    {
        SCompactPoolHandle ph = compinit->phcs->Component(compid.actor, kEmptySymbol);
        if (compinit->phcs->IsComponentValid(ph))
            compinit->phcs->EnableIntegration(ph, 0);
    }

    ci.t = initdata.initialpercent;
    ci.d = initdata.initialdirection == RAD_SYM("Forwards") ? 1.0f : -1.0f;
    ci.currdelay = updatedata.delaystart;
    ci.prevtransf = CTransfQ(C3Vector(FLT_MAX, FLT_MAX, FLT_MAX), CQuaternion(FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX));

    if (initdata.flags.True(1))
    {
        const CTransfQ toparent = compinit->xfcs->ComputeLevelToParentTransfQ(ci.xfhandle);
        const C3Vector beginpoint = updatedata.beginpoint * toparent;
        const C3Vector endpoint = updatedata.endpoint * toparent;
        const C3Vector delta = endpoint - beginpoint;
        C3Vector newp = beginpoint + delta * ci.t;
        ApplyLocalPosition(compinit->xfcs->GetMT(), ci, newp);
    }

    if (updatedata.pathtype == RAD_SYM("spline"))
    {
        ci.curve = CNurbsCurve();
        initdata.spline.SetupNurbsCurve(ci.curve);
        RAD_CHECK_RETURN(ci.curve.Validate());
    }

    if (updatedata.useoutput)
    {
        ci.io.Find(gamespace, initdata.outputactor.actor.NodeID(), initdata.outputactor.component);
        if (!ci.io.Valid())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14platformcs.cpp", 115, RAD_SYM("RAD:DATA ERROR"), "Platform comp on actor %s failed to find interact output comp %s on actor %s",
                                              gamespace->ActorDisplayName(compid.actor), initdata.outputactor.component.String(), initdata.outputactor.actor.NodeID().String());
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PlatformCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14PlatformCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlatformCS::UpdatePlatformPosition(SR14PlatformCI& p, const SR14PlatformCD::SUpdateData& updatedata, float tanmag, float totaldist, float dt)
{
    if (p.currdelay > 0.0f)
        p.currdelay = CMath::Max(p.currdelay - dt, 0.0f);
    else
        p.t = dt * updatedata.speed / tanmag * p.d / totaldist + p.t;
    if (p.t > 1.0f)
    {
        if (updatedata.cyclemode == RAD_SYM("Bounce Back"))
        {
            p.d = -1.0f;
            p.t = 1.0f;
        }
        else if (updatedata.cyclemode == RAD_SYM("One Way"))
            p.t = 1.0f;
        else
        {
            p.d = 1.0f;
            p.t = 0.0f;
            p.currdelay = updatedata.delaystart;
        }
    }
    if (p.t < 0.0f)
    {
        if (updatedata.cyclemode == RAD_SYM("Bounce Back"))
        {
            p.d = 1.0f;
            p.t = 0.0f;
            p.currdelay = updatedata.delaystart;
        }
        else if (updatedata.cyclemode == RAD_SYM("One Way"))
            p.t = 0.0f;
        else
        {
            p.d = -1.0f;
            p.t = 1.0f;
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlatformCS::ApplyLocalPosition(CTransformCS::MT* xfcs, SR14PlatformCI& p, C3Vector t)
{
    if (t != p.prevtransf.T())
    {
        p.prevtransf.T() = t;
        xfcs->DeferredSetLocalPosition(p.xfhandle, t);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlatformCS::ApplyLocalRotation(CTransformCS::MT *xfcs, SR14PlatformCI &p, CQuaternion r)
{
    if (r != p.prevtransf.R())
    {
        p.prevtransf.R() = r;
        xfcs->DeferredSetLocalRotation(p.xfhandle, r);
    }
}
}}

namespace NRadEngine {

template <>
CComponentHandle<NRadGame::CR14PlayerNavCS>::CComponentHandle()
    : game(nullptr), gamespace(CSymbol64(-1LL)), compsys(CSymbol64(-1LL)), actor(), comp(), compname(CSymbol64(-1LL)) {}

}

namespace NRadEngine {
namespace NRadGame {

CR14PlatformCS::CR14PlatformCS(const CComponentSystemInit & init)
    : CComponentSystem(init), data(nullptr), components(), playercshandle() {}

}
}

namespace NRadEngine { namespace NRadGame {
CR14PlatformCS::~CR14PlatformCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PlatformCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    SInitPlatformCI compinit;
    compinit.xfcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    if (!compinit.xfcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14platformcs.cpp", 220, RAD_SYM("RAD:CODE ERROR"), "CTransformCS not found in game space during CR14PlatformCS::Initialize");
    compinit.phcs = gamespace->GetST()->FindComponentSystem<CPhysicsCS>();
    return InitializeComponentsFromData(data, components, &CR14PlatformCS::InitPlatformCI, &compinit);
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14PlatformCS::Update()
{
    float dt = GameSpaceClock()->TimeDelta();
    CTransformCS::MT *xfcs = gamespace->FindComponentSystemMT<CTransformCS>();
    unsigned short numcomps = components.numenabled;
    for (size_t i = 0; i < numcomps; ++i)
    {
        SR14PlatformCI &p = components.entries[i];
        const SR14PlatformCD::SInitData &initdata = data->inittable[p.dataidx];
        const SR14PlatformCD::SUpdateData &updatedata = data->updatetable[p.dataidx];
        CTransfQ toparent = xfcs->ComputeLevelToParentTransfQ(p.xfhandle);
        C3Vector endpoint = updatedata.endpoint * toparent;
        C3Vector beginpoint = updatedata.beginpoint * toparent;
        C3Vector t(0.0f);
        float output = updatedata.useoutput ? p.io.ComponentSystem<CR14InteractOutputCS>()->OutputValue(p.io.Component()) : 0.0f;
        unsigned int applyposition = 1;
        if (updatedata.pathtype == RAD_SYM("point") || updatedata.pathtype == kEmptySymbol)
        {
            C3Vector delta = endpoint - beginpoint;
            C3Vector dir = delta;
            float dist = delta.Mag();
            if (dist == 0.0f)
                applyposition = 0;
            else
            {
                dir = delta.Normalized();
                if (dist == 0.0f)
                    dist = 1.0f;
                if (updatedata.useoutput)
                    p.t = output;
                else
                    UpdatePlatformPosition(p, updatedata, 1.0f, dist, dt);
                t = dir * dist * p.t;
            }
        }
        else if (updatedata.pathtype == RAD_SYM("spline"))
        {
            float dend = p.curve.GetDomainEnd();
            float dstart = p.curve.GetDomainStart();
            float totaldist = dend - dstart;
            C3Vector tangent(0.0f);
            p.curve.Derive(p.t, tangent);
            float tanmag = tangent.Mag();
            if (updatedata.useoutput)
                p.t = output;
            else
                UpdatePlatformPosition(p, updatedata, tanmag, totaldist, dt);
            p.curve.Evaluate(p.t * totaldist, t);
            t = t * toparent - beginpoint;
        }

        if (updatedata.useoutput)
        {
            C3Vector rot = output * updatedata.maxrotation;
            CQuaternion quat;
            quat.FromEulerAngles(rot.y, rot.x, rot.z);
            ApplyLocalRotation(xfcs, p, p.starttransf.R() * quat);
        }
        else
        {
            CTransfQ trans = xfcs->LocalTransform(p.xfhandle);
            float rx = updatedata.rotationx * 0.0174532924f * dt;
            float ry = updatedata.rotationy * 0.0174532924f * dt;
            float rz = updatedata.rotationz * 0.0174532924f * dt;
            CQuaternion quat;
            quat.FromEulerAngles(ry, rx, rz);
            ApplyLocalRotation(xfcs, p, trans.R() * quat);
        }
        if (applyposition)
        {
            C3Vector newp = beginpoint + t;
            ApplyLocalPosition(xfcs, p, newp);
        }

        if (updatedata.cyclemode == RAD_SYM("One Way") &&
            ((p.d < 0.0f && CMath::FuzzyCmpEQ(p.t, 0.0f, 4.76837158e-07f)) || (p.d > 0.0f && CMath::FuzzyCmpEQ(p.t, 1.0f, 4.76837158e-07f))))
        {
            SComponentID compid = components.owners[i];
            if (updatedata.disableonend)
            {
                p.t = initdata.initialpercent;
                p.currdelay = 0.0f;
                DeferredDisableComponent(components.HandleFromOwner(compid), eEnableComponent);
            }
            if (updatedata.onendevent != kEmptySymbol)
                gamespace->SendComponentEvent(updatedata.onendevent, compid.actor, compid.componentname);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PlatformCS::Shutdown() {
    components.Shutdown();
    data = nullptr;
    return CComponentSystem::Shutdown();
}
}}
