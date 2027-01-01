#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14/r14components/cr14junctiontouchinteractcs.h"
#include "numerics/c3vector.h"
#include "numerics/cquaternion.h"
#include "numerics/ctransf.h"
#include "components/canimationcs.h"
#include <float.h>
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "components/ccomponentsystem.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/r14playershareddata.h"
#include "game/r14/r14utils/sr14touchinteractutils.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine {
int NRadGame::SR14JunctionTouchInteractCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp) {
    s.Copy(couldrotlastframe);
    s.Copy(notouchnextoutputidx);
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
int CR14JunctionTouchInteractCS::InitJunctionTouchInteractCI(SR14JunctionTouchInteractCI &ci, const SR14JunctionTouchInteractCD::SResource &data, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    const SR14JunctionTouchInteractCD::SInitData &cd = data.inittable[dataidx];
    SActor actor = compid.actor;
    ci.dataidx = dataidx;
    ci.notouchnextoutputidx = 0;
    ci.touchinteract.Find(gamespace, actor, compid.componentname);
    if (!ci.touchinteract.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14junctiontouchinteractcs.cpp", 61, RAD_SYM("RAD:DATA ERROR"), "Could not find R14TouchInteract on %s required by R14JunctionTouchInteract", gamespace->ActorDisplayName(actor));
    ci.interactoutput.Find(gamespace, actor, compid.componentname);
    if (!ci.interactoutput.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14junctiontouchinteractcs.cpp", 67, RAD_SYM("RAD:DATA ERROR"), "Could not find R14InteractOutput on %s required by R14LinearConstraintTouchInteract", gamespace->ActorDisplayName(actor));
    CR14TouchInteractCS *tics = ci.touchinteract.ComponentSystem<CR14TouchInteractCS>()->GetST();
    RAD_ASSERT(tics != nullptr);
    CLocalComponentHandle<CTransformCS> hxf = tics->Transform(ci.touchinteract.Component());
    CLocalComponentHandle<CPhysicsCS> physics = tics->Physics(ci.touchinteract.Component());
    CTransformCS *tcs = hxf.ComponentSystem<CTransformCS>()->GetST();

    ci.initialori = tcs->LocalRotation(hxf.Component());
    physics.ComponentSystem<CPhysicsCS>()->GetST()->EnableIntegration(physics.Component(), 0);
    tics->EnableDefaultUpdate(ci.touchinteract.Component(), 0, 1);
    tics->OverrideCanMoveObject(ci.touchinteract.Component(), 1);

    const CTransfQ leveltoparent = tcs->ComputeLevelToParentTransfQ(hxf.Component());
    ci.lockedposparentspace = cd.lockedpos * leveltoparent;
    ci.openposparentspace = cd.openpos * leveltoparent;
    CTransfQ leveltolocal = tcs->ComputeLevelToLocalTransfQ(hxf.Component());
    C3Vector handleleveldir = cd.openpos - cd.lockedpos;
    const float extentsmag = handleleveldir.Mag();
    if (extentsmag != 0.0f)
        handleleveldir *= 1.0f / extentsmag;
    ci.handlemag = extentsmag;
    ci.localaxis = (handleleveldir * leveltolocal.R()).Normalized();
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14JunctionTouchInteractCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14JunctionTouchInteractCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine { namespace NRadGame {
CR14JunctionTouchInteractCS::CR14JunctionTouchInteractCS(const CComponentSystemInit &init)
    : CComponentSystem(init), data(nullptr), components(), inputhandle() {}
}}

namespace NRadEngine { namespace NRadGame {
CR14JunctionTouchInteractCS::~CR14JunctionTouchInteractCS() {}
}}

namespace NRadEngine {
namespace NRadGame {

int CR14JunctionTouchInteractCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval == 0) {
        erval = InitializeComponentsFromData(data, components, &CR14JunctionTouchInteractCS::InitJunctionTouchInteractCI, 0);
    }
    return erval;
}

}
}

namespace NRadEngine { namespace NRadGame {
int CR14JunctionTouchInteractCS::Finalize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Finalize());
    inputhandle.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    gamepadactivateinput = SR14TouchInteractUtils::BindSinglePressInput(inputhandle, RAD_SYM("FaceButton3"), RAD_SYM("GamepadActivate"), (unsigned __int64)this);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14JunctionTouchInteractCS::MoveToOutput(SCompactPoolHandle hcomp, float t) { MoveToOutputInternal(components.Get(hcomp), t); }
}}

namespace NRadEngine {
namespace NRadGame {

void CR14JunctionTouchInteractCS::MoveToOutputInternal(SR14JunctionTouchInteractCI &comp, float output) {
    const SR14JunctionTouchInteractCD::SInitData &cd = data->inittable[comp.dataidx];
    float outputangle = FLT_MAX;
    for (unsigned __int64 i = 0, used = cd.angleranges.Used(); i < used; i++) {
        const SR14JunctionTouchInteractCD::SAngleRangeD &range = cd.angleranges[i];
        if (output == range.output) {
            comp.notouchnextoutputidx = (i + 1) % used;
            outputangle = range.startangle + (range.endangle - range.startangle) / 2.0f;
            break;
        }
    }
    if (outputangle != FLT_MAX) {
        C3Vector axis = comp.localaxis.Normalized();
        CQuaternion rotto;
        rotto.FromAngleAxis(0.0174532924f * outputangle, axis);
        CQuaternion newrot = comp.initialori * rotto;
        CTransfQ trans(comp.lockedposparentspace, newrot, 1.0f);
        comp.touchinteract.ComponentSystem<CR14TouchInteractCS>()->DeferredSetLocalTransform(comp.touchinteract.Component(), trans);
    }
}

}
}

namespace NRadEngine { namespace NRadGame {
void CR14JunctionTouchInteractCS::UpdateAfterPlayer()
{
    static float kNoTouchMaxButtonPressDistance = 1.0f;
    static float kNoTouchMaxButtonPressAngle = 45.0f;
    for (unsigned short i = 0; i < components.numenabled; ++i)
    {
        SR14JunctionTouchInteractCI &comp = components.entries[i];
        const SR14JunctionTouchInteractCD::SInitData &cd = data->inittable[comp.dataidx];
        CR14TouchInteractCS::MT *touchinteractcs = comp.touchinteract.ComponentSystem<CR14TouchInteractCS>();
        const unsigned int held = touchinteractcs->Held(comp.touchinteract.Component());
        unsigned __int64 validangleidx = 0xffffffffffffffff;
        float newoutput = 0.0f;
        float pctonconstraintaxis;
        CR14TouchInteractCS::MT *tics = comp.touchinteract.ComponentSystem<CR14TouchInteractCS>();
        SCompactPoolHandle tih = comp.touchinteract.Component();
        CQuaternion ori = tics->LocalOrientation(tih).Normalized();
        float currentangle = 57.2957802f * SR14TouchInteractUtils::AngleAroundAxis(ori, comp.initialori, comp.localaxis);
        for (unsigned __int64 anglerangeidx = 0, used = cd.angleranges.Used(); anglerangeidx < used; ++anglerangeidx)
        {
            const SR14JunctionTouchInteractCD::SAngleRangeD &range = cd.angleranges[anglerangeidx];
            unsigned int inrange = 0;
            if (range.startangle <= range.endangle)
            {
                if (currentangle >= range.startangle && currentangle <= range.endangle)
                    inrange = 1;
            }
            else if (currentangle >= range.startangle && currentangle <= 180.0f)
                inrange = 1;
            else if (currentangle >= -180.0f && currentangle < range.endangle)
                inrange = 1;
            if (inrange)
            {
                validangleidx = anglerangeidx;
                break;
            }
        }

        if (CGlobal<CR14Game>(nullptr)->UseTouchControls())
        {
            if (held)
            {
                const EArm grabbingarm = touchinteractcs->GrabbedByArm(comp.touchinteract.Component(), eLeftArm) ? eLeftArm : eRightArm;
                CTransfQ handtrans = touchinteractcs->HandParentTransform(comp.touchinteract.Component(), grabbingarm);
                C3Vector targetpos = handtrans.T();
                C3Vector constraintaxis = comp.localaxis * comp.initialori;
                C3Vector tonewpos = targetpos - comp.lockedposparentspace;
                float onconstraintaxis = tonewpos.Dot(constraintaxis);
                float clampedonconstraintaxis = CMath::Clamp<float>(onconstraintaxis, 0.0f, comp.handlemag);
                if (validangleidx != 0xffffffffffffffff)
                {
                    C3Vector constrainednewpos = comp.lockedposparentspace + clampedonconstraintaxis * constraintaxis;
                    tics->DeferredSetLocalPosition(tih, constrainednewpos);
                }
                pctonconstraintaxis = clampedonconstraintaxis / comp.handlemag;
                unsigned int canrot = pctonconstraintaxis >= cd.minrotatedistance && pctonconstraintaxis <= cd.maxrotatedistance;
                if (canrot)
                {
                    if (!comp.couldrotlastframe)
                    {
                        comp.startrotationhandori = handtrans.R().Normalized();
                        comp.startgrabori = ori;
                    }
                    else
                    {
                        CQuaternion handori = handtrans.R().Normalized();
                        CQuaternion handorideltasincegrab = handori * comp.startrotationhandori.UnitInverse();
                        C3Vector ra(handorideltasincegrab.x, handorideltasincegrab.y, handorideltasincegrab.z);
                        C3Vector p = ra.Dot(constraintaxis) * constraintaxis;
                        CQuaternion twist(handorideltasincegrab.w, p.x, p.y, p.z);
                        CQuaternion newori = twist * comp.startgrabori;
                        tics->DeferredSetLocalOrientation(tih, newori.Normalized());
                    }
                }
                comp.couldrotlastframe = canrot;
            }
            else
                comp.couldrotlastframe = 0;

            if (validangleidx != 0xffffffffffffffff)
                newoutput = cd.angleranges[validangleidx].output;
            comp.interactoutput.ComponentSystem<CR14InteractOutputCS>()->SetOutput(comp.interactoutput.Component(), newoutput);
        }
        else
        {
            C3Vector position = tics->LocalPosition(tih);
            CLocalComponentHandle<CTransformCS> hxf = comp.touchinteract.ComponentSystem<CR14TouchInteractCS>()->Transform(comp.touchinteract.Component());
            CTransformCS::MT *xfcs = hxf.ComponentSystem<CTransformCS>();
            CComponentHandle<CR14PlayerNavCS> player(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
            CTransfQS playertrans = player.ComponentSystem<CR14PlayerNavCS>()->FinalTransform(player.Component());
            playertrans.Append(xfcs->ComputeWorldToParentTransfQ(hxf.Component()));
            C3Vector lookdir = playertrans.Q().LeftMultUnitZ().Normalized();
            C3Vector tobutton = position - playertrans.T();
            float tobuttondotlookdir = tobutton.Dot(lookdir);
            unsigned int withindistance = tobuttondotlookdir <= kNoTouchMaxButtonPressDistance;
            float cosmaxangle = CMath::Cos(0.0174532924f * kNoTouchMaxButtonPressAngle);
            unsigned int withinangle = tobuttondotlookdir > 0.0f && tobuttondotlookdir / tobutton.Mag() >= cosmaxangle;
            if (withindistance && withinangle)
            {
                unsigned int activatepressed = inputhandle.ComponentSystem<CInputCS>()->Pressed(inputhandle.Component(), (unsigned __int64)this, gamepadactivateinput, nullptr);
                if (activatepressed)
                {
                    float output = cd.angleranges[comp.notouchnextoutputidx].output;
                    MoveToOutputInternal(comp, output);
                    comp.interactoutput.ComponentSystem<CR14InteractOutputCS>()->SetOutput(comp.interactoutput.Component(), output);
                }
            }
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14JunctionTouchInteractCS::RemoveReferences() {
    if (inputhandle.Valid()) {
        CInputCS *inputcs = inputhandle.ComponentSystem<CInputCS>()->GetST();
        inputcs->ClearAllBindingsForUser(inputhandle.Component(), (unsigned __int64)this);
    }
    return CComponentSystem::RemoveReferences();
}
int CR14JunctionTouchInteractCS::Shutdown() {
    components.Shutdown();
    data = nullptr;
    return CComponentSystem::Shutdown();
}
}}
