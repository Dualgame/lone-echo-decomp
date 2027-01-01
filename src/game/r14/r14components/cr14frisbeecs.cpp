#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
#include "numerics/c3vector.h"
#include "components/ccomponentsystem.h"
#include "game/r14/r14components/cr14frisbeecs.h"
#include "physics/cphbody.h"
#include "physics/cphcontact.h"
#include "physics/cphid.h"
#include "containers/ccompactpool.h"
#include "physics/phevents.h"
#include "engine/libs/physics/cphcontact.h"
#include "engine/libs/physics/phevents.h"
namespace NRadEngine { namespace NRadGame {
struct SDiscState {
public:
    ::NRadEngine::CQuaternion rotation;
    ::NRadEngine::C3Vector vel;
    ::NRadEngine::C3Vector angvel;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SDiscState) == 40, "sizeof NRadEngine::NRadGame::SDiscState");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState, rotation) == 0, "offsetof NRadEngine::NRadGame::SDiscState::rotation");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState, vel) == 16, "offsetof NRadEngine::NRadGame::SDiscState::vel");
static_assert(offsetof(::NRadEngine::NRadGame::SDiscState, angvel) == 28, "offsetof NRadEngine::NRadGame::SDiscState::angvel");

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/physics/cphsystem.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/simulation/cclock.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "game/r14net/r14netcomponents/cr14nettouchinteractcs.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
extern const float kParallelCoeffRestitution;
extern const float kPerpendicularCoeffRestitution;
extern const unsigned __int64 kUseNewDynamics;
extern const unsigned __int64 kEnableFrisbeeFlightDynamics;
extern const float kGravityMultiplier;
extern const float kDragMultiplier;
extern const float kLiftMultiplier;
extern const float kLiftSpeedMultiplier;
extern const float kVerticalAccelMultiplier;
extern const unsigned __int64 kDynamicsOnlyChangeDir;
extern const unsigned __int64 kFrisbeeUseStandardThrowVel;
extern const unsigned __int64 kEnableFrisbeeDynamicGrip;
extern const float kThrowSpeedMult;
extern const unsigned __int64 kEnablePhysicsPredictionDebug;
extern const unsigned __int64 kEnableDiscTimeOffset;
extern const unsigned __int64 kEnablePlayerPhysicsTimeOffset;
extern const float kPlayerPhysicsDebugTimeOffset;
extern const float kDiscDebugTimeOffset;
extern const unsigned __int64 kEnableFilteredExtrapTime;
extern const float kDiscExtraTimeOffset;
extern const unsigned __int64 kFrisbeeSetBodyVelDirectly;
extern const unsigned __int64 kUseAToCurveShot;
extern const unsigned __int64 kEnablePlayerHandsTimeOffset;
extern const float kPlayerHandsDebugTimeOffset;
extern const unsigned __int64 kR14ForceHeldDiscToRemoteHand;
extern const float kR14DiscHeldPredictSmoothFactor;
extern const float kR14DiscHeldPredictSmoothDist;
}

namespace NRadEngine { namespace NRadGame {
static float kParallelCoeffRestitutionOverride = 1.0f;
static float kPerpendicularCoeffRestitutionOverride = 1.0f;
static unsigned __int64 kUseNewDynamicsOverride = 0;
static unsigned int kOverrideThisFrame = 0;
static float kOverrideAngVel = 5.0f;
static unsigned int kUseCurveShotAlways = 0;
static float kOverridePitch = 0.0f;
static float kOverrideRoll = 0.0f;
static float kLiftMultiplier2 = 1.0f;
static float kDragMultiplier2 = 0.0f;
static C3Vector kOverrideInitVelocity(0.0f, 0.0f, 0.0f);
static float kPitchMultiplier2 = 1.0f;
static float kRollMultiplier2 = 1.0f;
static float kYawMultiplier2 = 1.0f;
static bool kUseParameterizedLiftModel = false;
static bool kUseParameterizedPitchModel = false;
static float kLiftStartAngle = 0.122173049f;
static float kLiftEndAngle = 0.17453292f;
static float kLiftStartStrength = 0.0f;
static float kLiftEndStrength = 1.0f;
static float kPitchStartAngle = 0.122173049f;
static float kPitchEndAngle = 0.17453292f;
static float kPitchStartStrength = 0.0f;
static float kPitchEndStrength = 0.1f;
}}

namespace NRadEngine {
namespace NRadGame {
static C33Matrix InverseInertiaTensor(const SDiscState2::SConstantState &c, const SDiscState2::SIntegratedState &i)
{
    C33Matrix orim = C33Matrix(i.ori);
    return orim.Transpose() * c.invibody * orim;
}
}
}

namespace NRadEngine {
namespace NRadGame {
static C3Vector ExtractAngularVelocity(const SDiscState2::SConstantState &c, const SDiscState2::SIntegratedState &i)
{
    return i.angularmomentum * InverseInertiaTensor(c, i);
}
}
}

namespace NRadEngine {
namespace NRadGame {
static void SetAngularVelocity(const SDiscState2::SConstantState &c, SDiscState2::SIntegratedState &i, C3Vector angvel)
{
    PH_VALIDATE(angvel);
    C33Matrix orim = C33Matrix(i.ori);
    C3Vector angmomentum = angvel * orim.Transpose() * c.ibody * orim;
    i.angularmomentum = angmomentum;
}

static void SetLinearVelocity(const SDiscState2::SConstantState &c, SDiscState2::SIntegratedState &i, C3Vector vel)
{
    i.linearmomentum = vel * c.mass;
}
}
}

namespace NRadEngine {
namespace NRadGame {
static C3Vector CalculateExternalForces(const SDiscState2::SConstantState &c, const SDiscState2::SIntegratedState &i, const SDiscState2::SDerivatives &d,
                                        SDiscState2::SAux &aux)
{
    float vsqr = d.vel.SquaredMag();
    if (vsqr <= 4.76837158e-07f)
        return C3Vector::zero;

    const float maxvel = 50.0f;
    vsqr = CMath::Min(vsqr, CMath::Square(maxvel));
    C3Vector vdir = d.vel * CMath::InvSqrt(vsqr);

    const float area = 0.057f;
    const float airdensity = 1.23f;
    const float dynamicairpressure = 0.5f * airdensity * area * vsqr;
    const float cl0 = -0.4f;
    const float cla = 1.89f;
    const float cd0 = 0.83f;
    const float cda = 0.83f;

    float a = aux.angleofattack;
    float a2 = a * a;
    float dragstrength = dynamicairpressure * (cd0 + cda * a2);
    float liftstrength = 0.0f;
    if (kUseParameterizedLiftModel) {
        float s = CMath::Saturate((CMath::Abs(a) - kLiftStartAngle) / (kLiftEndAngle - kLiftStartAngle));
        float strength = CMath::Lerp(s, kLiftStartStrength, kLiftEndStrength);
        strength *= 0.01f;
        liftstrength = CMath::Sign(a) * strength * vsqr;
    } else {
        liftstrength = dynamicairpressure * (cl0 + cla * a);
    }

    C3Vector dragforce = dragstrength * -vdir * kDragMultiplier2;
    C3Vector liftforce = liftstrength * C3Vector::Cross(vdir, aux.discright) * kLiftMultiplier2 * c.enablecurveshot;
    liftforce = (liftforce + d.vel).Normalized() * d.vel.Mag() - d.vel;
    C3Vector localforces = dragforce + liftforce;
    aux.dragstrength = dragstrength;
    aux.liftstrength = liftstrength;
    return localforces;
}
}
}

namespace NRadEngine {
namespace NRadGame {
static C3Vector CalculateExternalTorques(const SDiscState2::SConstantState &c, const SDiscState2::SIntegratedState &i, const SDiscState2::SDerivatives &d,
                                         const SDiscState2::SAux &a)
{
    float vsqr = d.vel.SquaredMag();
    if (vsqr <= 4.76837158e-07f)
        return C3Vector::zero;

    const float maxvel = 20.0f;
    vsqr = CMath::Min(vsqr, CMath::Square(maxvel));

    C3Vector rollaxis = a.discforward;
    C3Vector spinaxis = a.discup;
    C3Vector pitchaxis = a.discright * -1.0f;
    C3Vector angvel = ExtractAngularVelocity(c, i);
    float pitchrate = angvel.Dot(pitchaxis);
    float rollrate = angvel.Dot(rollaxis);
    float spinrate = angvel.Dot(a.discup);

    const float airdensity = 1.1f;
    const float area = 0.0571f;
    const float diameter = 0.269f;

    const float cm0 = -0.02f;
    const float cma = -0.13f;
    const float cmq = -0.029f;
    float pitchmoment = 0.0f;
    if (kUseParameterizedPitchModel) {
        float s = CMath::Saturate((CMath::Abs(a.angleofattack) - kPitchStartAngle) / (kPitchEndAngle - kPitchStartAngle));
        float strength = CMath::Lerp(s, kPitchStartStrength, kPitchEndStrength);
        strength *= -0.01f;
        pitchmoment = CMath::Sign(a.angleofattack) * strength * vsqr;
    } else {
        pitchmoment = 0.5f * airdensity * vsqr * area * diameter;
        pitchmoment *= (cm0 + cma * a.angleofattack + cmq * pitchrate) * kPitchMultiplier2;
    }

    const float crr = -0.0001f;
    const float crp = -0.029f;
    float rollmoment = 0.5f * airdensity * vsqr * area * diameter;
    rollmoment *= (crp * rollrate + crr * spinrate) * kRollMultiplier2;

    const float cnr = -7.4e-05f;
    float spinmoment = 0.5f * airdensity * vsqr * area * diameter;
    spinmoment *= cnr * spinrate * kYawMultiplier2;

    C3Vector moments = pitchmoment * pitchaxis + rollmoment * rollaxis + spinmoment * spinaxis;
    PH_VALIDATE(moments);
    return moments;
}
}
}

namespace NRadEngine {
namespace NRadGame {
static SDiscState2::SAux ComputeAuxiliaryState(const SDiscState2::SConstantState &c, const SDiscState2::SIntegratedState &i, C3Vector vel)
{
    SDiscState2::SAux a;
    a.discup = i.ori.LeftMultUnitY();
    a.discright = C3Vector::zero;
    a.discforward = C3Vector::zero;
    C3Vector vdir = C3Vector::zero;
    if (vel.SquaredMag() > 9.53674316e-07f) {
        vdir = vel.Normalized();
        float discupvel = vdir.Dot(a.discup);
        if (CMath::Abs(discupvel) < 0.999f) {
            a.discforward = vdir - discupvel * a.discup;
            a.discforward.Normalize();
            a.discright = a.discup.Cross(a.discforward).Normalized();
        }
    }
    a.localframe.Row0() = a.discright;
    a.localframe.Row1() = a.discup;
    a.localframe.Row2() = a.discforward;
    a.invframe = a.localframe.Transpose();
    a.angleofattack = C3Vector::AngleBetween(a.discforward, vdir);
    if (vdir.Cross(a.discforward).Dot(a.discright) > 0.0f)
        a.angleofattack *= -1.0f;
    return a;
}
}
}

namespace NRadEngine {
namespace NRadGame {
static SDiscState2::SDerivatives ComputeDerivatives(const SDiscState2::SConstantState &c, const SDiscState2::SIntegratedState &i, SDiscState2::SAux &a)
{
    SDiscState2::SDerivatives d;
    d.vel = i.linearmomentum / c.mass;
    C3Vector angvel = ExtractAngularVelocity(c, i);
    d.spin = 0.5f * CQuaternion(0.0f, angvel.x, angvel.y, angvel.z) * i.ori;
    a = ComputeAuxiliaryState(c, i, d.vel);
    d.force = CalculateExternalForces(c, i, d, a);
    d.torque = CalculateExternalTorques(c, i, d, a);
    return d;
}
}
}

namespace NRadEngine {
namespace NRadGame {
static SDiscState2::SIntegratedState IntegrateDisc(const SDiscState2::SIntegratedState &i, const SDiscState2::SDerivatives &d, float dt)
{
    SDiscState2::SIntegratedState out;
    out.position = i.position + d.vel * dt;
    out.ori = CQuaternion(i.ori + d.spin * dt);
    out.linearmomentum = i.linearmomentum + d.force * dt;
    out.angularmomentum = i.angularmomentum + d.torque * dt;
    float m = out.angularmomentum.Mag();
    if (m > 10.0f) {
        C3Vector dir = out.angularmomentum / m;
        out.angularmomentum = dir * 10.0f;
    }
    out.ori.Normalize();
    return out;
}
}
}

namespace NRadEngine {
namespace NRadGame {
static void IntegrateDiscForces2(SDiscState2 &s, float dt, SDiscState &discout)
{
    SDiscState2::SIntegratedState i2;
    SDiscState2::SIntegratedState i3;
    SDiscState2::SIntegratedState i4;
    SDiscState2::SDerivatives d1;
    SDiscState2::SDerivatives d2;
    SDiscState2::SDerivatives d3;
    SDiscState2::SDerivatives d4;
    SDiscState2::SAux a;

    d1 = ComputeDerivatives(s.cstate, s.istate, a);
    PH_VALIDATE(d1.spin);
    i2 = IntegrateDisc(s.istate, d1, dt / 2.0f);
    d2 = ComputeDerivatives(s.cstate, i2, a);
    PH_VALIDATE(d2.spin);
    i3 = IntegrateDisc(s.istate, d2, dt / 2.0f);
    d3 = ComputeDerivatives(s.cstate, i3, a);
    PH_VALIDATE(d3.spin);
    i4 = IntegrateDisc(s.istate, d3, dt);
    d4 = ComputeDerivatives(s.cstate, i4, a);
    PH_VALIDATE(d4.spin);
    s.istate = IntegrateDisc(s.istate, d1 + d2 * 2.0f + d3 * 2.0f + d4, dt / 6.0f);
    s.dstate = ComputeDerivatives(s.cstate, s.istate, s.aux);
    PH_VALIDATE(s.dstate.spin);

    C33Matrix invitensor = InverseInertiaTensor(s.cstate, s.istate);
    discout.rotation = s.istate.ori;
    discout.vel = s.dstate.vel;
    discout.angvel = s.istate.angularmomentum * invitensor;
}
}
}

namespace NRadEngine {
namespace NRadGame {
static void IntegrateDiscForces(float dt, const SDiscState &discin, SDiscState &discout)
{
    discout.vel = discin.vel;
    discout.angvel = discin.angvel;

    const float airdensity = 1.1f;
    const float area = 0.0571f;
    const float diameter = 0.269f;
    const float gravity = -9.81f;
    const C33Matrix kInertiaTensor(C3Vector(0.00122f, 0.0f, 0.0f), C3Vector(0.0f, 0.00235f, 0.0f), C3Vector(0.0f, 0.0f, 0.00122f));
    const C33Matrix kInvInertiaTensor = kInertiaTensor.Inverse();

    C3Vector veldir(0.0f, 0.0f, 0.0f);
    if (discin.vel.SquaredMag() > 4.76837158e-07f)
        veldir = discin.vel.Normalized();

    CQuaternion discrot = discin.rotation;
    C3Vector discup = discrot.LeftMultUnitY();
    C3Vector discright = C3Vector::zero;
    C3Vector discforward = C3Vector::zero;
    if (veldir.SquaredMag() > 9.53674316e-07f) {
        float discupvel = veldir.Dot(discup);
        if (CMath::Abs(discupvel) < 0.99f) {
            discforward = veldir - discupvel * discup;
            discforward.Normalize();
            discright = discup.Cross(discforward).Normalized();
        }
    }

    float vel = discin.vel.Mag();
    float forwardvelsq = vel * vel;
    float angleofattack = 0.0f;
    if (veldir.SquaredMag() > 9.53674316e-07f)
        angleofattack = C3Vector::AngleBetween(veldir, discforward);
    if (veldir.Cross(discforward).Dot(discright) > 0.0f)
        angleofattack *= -1.0f;

    C3Vector liftdir = discup - discup.Dot(veldir) * veldir;
    if (liftdir.SquaredMag() > 4.76837158e-07f)
        liftdir.Normalize();

    const float cd0 = 0.08f;
    const float cda = 2.72f;
    const float alpha0 = -0.0698131695f;
    float cd = cd0 + cda * CMath::Square(angleofattack - alpha0);
    float drag = 0.5f * cd * airdensity * area * forwardvelsq;
    drag = CMath::Abs(drag);
    drag *= kDragMultiplier;

    const float cl0 = 0.15f;
    const float cla = 1.4f;
    float cl = cl0 + cla * angleofattack;
    float liftvelsq = CMath::Square(vel * kLiftSpeedMultiplier);
    float lift = 0.5f * airdensity * liftvelsq * area * cl;
    lift *= kLiftMultiplier;

    C3Vector force = liftdir * lift + veldir * drag * -1.0f;
    float g = gravity * kGravityMultiplier;
    C3Vector accel = force / 0.175f * dt;
    accel += C3Vector::unity * g * dt;
    accel.y *= kVerticalAccelMultiplier;

    float velmag = discin.vel.Mag();
    discout.vel = discin.vel;
    discout.vel += accel;
    if (kDynamicsOnlyChangeDir && discout.vel.SquaredMag() > 9.53674316e-07f)
        discout.vel = discout.vel.Normalized() * velmag;

    if (veldir.SquaredMag() > 9.53674316e-07f && liftdir.SquaredMag() > 9.53674316e-07f && discin.angvel.SquaredMag() > 9.53674316e-07f &&
        discforward.SquaredMag() > 9.53674316e-07f) {
        C3Vector rollaxis = discforward;
        C3Vector spinaxis = discup;
        C3Vector pitchaxis = discright * -1.0f;
        float pitchrate = discin.angvel.Dot(pitchaxis);
        float rollrate = discin.angvel.Dot(rollaxis);
        float spinrate = discin.angvel.Dot(discup);

        const float cm0 = -0.02f;
        const float cma = -0.13f;
        const float cmq = -0.029f;
        float pitchmoment = 0.5f * airdensity * forwardvelsq * area * diameter;
        pitchmoment *= cm0 + cma * angleofattack + cmq * pitchrate;

        const float crr = -0.0001f;
        const float crp = -0.029f;
        float rollmoment = 0.5f * airdensity * forwardvelsq * area * diameter;
        rollmoment *= crp * rollrate + crr * spinrate;

        const float cnr = -7.4e-05f;
        float spinmoment = 0.5f * airdensity * forwardvelsq * area * diameter;
        spinmoment *= cnr * spinrate;

        C3Vector moments = spinmoment * spinaxis + rollmoment * rollaxis + pitchmoment * pitchaxis;
        C33Matrix localframe(pitchaxis, spinaxis, rollaxis);
        C33Matrix localframeinv = localframe.Inverse();
        C3Vector localangvel = localframeinv * discin.angvel;
        C3Vector localmoments = localframeinv * moments;
        C3Vector dampedangvel = localangvel;
        dampedangvel.y = 0.0f;
        C3Vector delta = kInvInertiaTensor * (localmoments - dampedangvel.Cross(kInertiaTensor * localangvel)) * dt;
        discout.angvel = localframe * (delta + localangvel);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14FrisbeeCS::PredictFutureState(SR14NetPhysicsPredictStep &predictStep)
{
    float stepsize = CMath::Min(1.0f / 90.0f, predictStep.extraptime);
    float currtime = 0.0f;
    SR14NetPhysicsSimState currstate = predictStep.in;
    while (currtime + 4.76837158e-07f < predictStep.extraptime) {
        SDiscState2 discstate;
        discstate.cstate.ibody = C33Matrix(C3Vector(0.00122f, 0.0f, 0.0f), C3Vector(0.0f, 0.00235f, 0.0f), C3Vector(0.0f, 0.0f, 0.00122f));
        discstate.cstate.invibody = discstate.cstate.ibody.Inverse();
        discstate.cstate.mass = 0.175f;
        discstate.cstate.enablecurveshot = 0.0f;
        discstate.istate.linearmomentum = C3Vector::zero;
        discstate.istate.angularmomentum = C3Vector::zero;
        discstate.istate.position = currstate.com;
        discstate.istate.ori = currstate.ori;
        SetAngularVelocity(discstate.cstate, discstate.istate, currstate.w);
        SetLinearVelocity(discstate.cstate, discstate.istate, currstate.v);
        SDiscState discout;
        IntegrateDiscForces2(discstate, stepsize, discout);
        currstate = predictStep.in;
        currstate.v = discout.vel;
        currstate.w = discout.angvel;
        PH_VALIDATE(currstate.w);
        currstate.ori = discstate.istate.ori;
        currstate.com = discstate.istate.position;
        currtime += stepsize;
        stepsize = CMath::Min(stepsize, predictStep.extraptime - currtime);
    }
    predictStep.out = currstate;
}

CTransfQ CR14FrisbeeCS::PredictRemoteHeldTrans(const SR14FrisbeeCI &ci)
{
    CPhBody *body = phcs->PrimaryBody(ci.phhandle).ResolveBody();
    CTransfQ heldtrans = body->Frame();
    if (nettics && netphcs->IsComponentValid(ci.netphhandle)) {
        const unsigned int heldbylocalplayer = tics->Held(ci.tihandle.Component());
        if (netphcs && netphcs->IsComponentValid(ci.netphhandle) && nettics && ci.netihandle.Valid() && nettics->Held(ci.netihandle) && !heldbylocalplayer) {
            const SActor owner = nettics->OwnerActor(ci.netihandle).actor;
            CComponentHandle<CR14NetPhysicsCS> ownerplayerphysics;
            ownerplayerphysics.Find(gamespace->GameMT<CR14Game>()->GlobalGameSpace()->GetMT(), owner, kEmptySymbol);
            if (ownerplayerphysics.Valid()) {
                CR14NetPhysicsCS::MT *ownernetphysics = ownerplayerphysics.ComponentSystem<CR14NetPhysicsCS>();
                SCompactPoolHandle ownerphycomp = ownerplayerphysics.Component();
                CPhBody *ownerbody = ownernetphysics->Target(ownerphycomp).ResolveBody();
                const float handtimeoffset = kEnablePlayerHandsTimeOffset ? kPlayerHandsDebugTimeOffset : 0.0f;
                const CTransfQ discathandtime = netphcs->GetStateHistoryAtTimeOffset(ci.netphhandle, handtimeoffset);
                const CTransfQ playerathandtime = ownernetphysics->GetStateHistoryAtTimeOffset(ownerphycomp, handtimeoffset);
                heldtrans = discathandtime;
                heldtrans.t += ownerbody->COMGoal() - playerathandtime.t;
            }
        }
    }
    return heldtrans;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14FrisbeeCS::InitFrisbeeCI(SR14FrisbeeCI &ci, const SR14FrisbeeCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;

    ci.xfhandle = xfcs->Component(compid.actor, kEmptySymbol);
    if (!xfcs->IsComponentValid(ci.xfhandle))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14frisbeecs.cpp", RAD_BUILD_LINE(0x497, 0x4dc), RAD_SYM("RAD:DATA ERROR"), "Failed to initialize because couldn't find the transform component on the actor");

    ci.tihandle.Set(tics, tics->Component(compid.actor, kEmptySymbol));
    if (!ci.tihandle.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14frisbeecs.cpp", RAD_BUILD_LINE(0x49c, 0x4e1), RAD_SYM("RAD:DATA ERROR"), "Failed to initialize Frisbee component because couldn't find the touch interact component on the actor");

    if (nettics)
        ci.netihandle = nettics->Component(compid.actor, kEmptySymbol);

    ci.phhandle = phcs->Component(compid.actor, kEmptySymbol);
    if (!phcs->IsComponentValid(ci.phhandle))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14frisbeecs.cpp", RAD_BUILD_LINE(0x4a4, 0x4e9), RAD_SYM("RAD:DATA ERROR"), "Failed to initialize Frisbee component because couldn't find the physics component on the actor");

    if (netphcs)
        ci.netphhandle = netphcs->Component(compid.actor, kEmptySymbol);

    ci.mhandle = mcs->Component(compid.actor, kEmptySymbol);
    if (!mcs->IsComponentValid(ci.mhandle))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14frisbeecs.cpp", RAD_BUILD_LINE(0x4ac, 0x4f1), RAD_SYM("RAD:DATA ERROR"), "Failed to initialize Frisbee component because couldn't find the model component on the actor");

    ci.ihandle = inputcs->Component(compid.actor, kEmptySymbol);
    if (!inputcs->IsComponentValid(ci.ihandle))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14frisbeecs.cpp", RAD_BUILD_LINE(0x4b1, 0x4f6), RAD_SYM("RAD:DATA ERROR"), "Failed to initialize Frisbee component because couldn't find the input component on the actor");

    const CTableXT<SInputActionData> &inputs = cd.inputs;
    inputcs->GetST()->BindInputs(ci.ihandle, (unsigned __int64)this, inputs, 0);
    for (unsigned __int64 i = 0, iused = inputs.Used(); i < iused; ++i) {
        if (inputs[i].action == RAD_SYM("CurveShot")) {
            ci.curveshotbinding = i;
            break;
        }
    }

    ci.vel = C3Vector::zero;
    ci.angvel = C3Vector::zero;
    ci.frame = CTransfQ(xfcs->LocalPosition(ci.xfhandle), CQuaternion(), 1.0f);
    ci.originalframe = xfcs->LocalTransform(ci.xfhandle);
    ci.meshtimer = 0.0f;
    ci.timesincelastheld = 0.0f;

    ci.discstate.cstate.ibody = C33Matrix(C3Vector(0.00122f, 0.0f, 0.0f), C3Vector(0.0f, 0.00235f, 0.0f), C3Vector(0.0f, 0.0f, 0.00122f));
    ci.discstate.cstate.invibody = ci.discstate.cstate.ibody.Inverse();
    ci.discstate.cstate.mass = 0.175f;
    ci.discstate.istate.position = ci.frame.T();
    ci.discstate.istate.ori = ci.originalframe.R();
    ci.discstate.istate.linearmomentum = C3Vector::zero;
    ci.discstate.istate.angularmomentum = C3Vector::zero;
    ci.SetColEvtOccurred(0);

    tics->DeferredSetCanBeGrabbed(ci.tihandle.Component(), 1);
    tics->DeferredSetCantMovePlayer(ci.tihandle.Component(), 1);
    ci.SetDiscIntegrationEnabled(1);

    if (netphcs && netphcs->IsComponentValid(ci.netphhandle))
        netphcs->DeferredSetPredictStepCB(ci.netphhandle, CCallback<SR14NetPhysicsPredictStep &, void>::Create<CR14FrisbeeCS, &CR14FrisbeeCS::PredictFutureState>(this));

    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14FrisbeeCS::InitialFrisbeeVelocity(SR14FrisbeeCI &ci)
{
    ci.frame = xfcs->LocalTransform(ci.xfhandle);
    EArm arm = tics->LastDetachedArm(ci.tihandle.Component());
    if (kFrisbeeUseStandardThrowVel) {
        CPhBody *body = phcs->PrimaryBody(ci.phhandle).ResolveBody();
        C3Vector linvel = C3Vector::zero;
        C3Vector angvel = C3Vector::zero;
        CR14TouchInteractCS::CalculateThrowVel(navcs, navhandle, arm, navcs->GrabOffset(navhandle, arm), body, kEnableFrisbeeDynamicGrip ? 1 : 0, linvel, angvel);
        ci.vel = linvel * kThrowSpeedMult;
        ci.angvel = angvel;
    } else {
        const float dt = 0.02f;
        C3Vector linvel = navcs->HandVelWorld(navhandle, arm, dt, 0);
        C3Vector angvel = navcs->HandAngVelWorld(navhandle, arm, 0.0f, 0);
        ci.vel = linvel * kThrowSpeedMult;
        ci.angvel = angvel;
    }
    if (kUseNewDynamicsOverride) {
        CPhBody *body = phcs->PrimaryBody(ci.phhandle).ResolveBody();
        ci.discstate.istate.position = body->Frame().T();
        ci.discstate.istate.ori = body->Frame().R();
        SetAngularVelocity(ci.discstate.cstate, ci.discstate.istate, ci.angvel);
        SetLinearVelocity(ci.discstate.cstate, ci.discstate.istate, ci.vel);
    }
    SetFrisbeeVelocity(ci, ci.vel, ci.angvel);
}
}
}

namespace NRadEngine { extern const unsigned __int64 kFrisbeeSetBodyVelDirectly; }
namespace NRadEngine { namespace NRadGame {

void CR14FrisbeeCS::SetFrisbeeVelocity(const SR14FrisbeeCI &ci, const C3Vector &vel, const C3Vector &angvel)
{
    PH_VALIDATE(angvel);
    if (kFrisbeeSetBodyVelDirectly) {
        CPhBody *body = phcs->PrimaryBody(ci.phhandle).ResolveBody();
        body->ClearVelocity();
        body->OffsetAngularVelocity(angvel - body->AngularVelocity());
        body->OffsetVelocity(vel - body->Velocity(), 0);
    } else {
        phcs->SetLocalVelocity(ci.phhandle, ci.vel);
        phcs->SetLocalAngularVelocity(ci.phhandle, ci.angvel);
    }
}

}}

namespace NRadEngine {
namespace NRadGame {
SCompactPoolHandle CR14FrisbeeCS::GetFrisbeeCompFromBody(CPhBody *body)
{
    if (!body)
        return SCompactPoolHandle();
    if (!body->Context() || !body->Context()->IsType<CPhysicsCS::MT>())
        return SCompactPoolHandle();
    CPhysicsCS::MT *physicscs = static_cast<CPhysicsCS::MT *>(body->Context());
    if (!physicscs)
        return SCompactPoolHandle();
    SCompactPoolHandle ph(uint32_(body->IntContext()));
    if (!ph.Valid())
        return SCompactPoolHandle();
    if (physicscs->PrimaryBody(ph).ResolveBody() != body)
        return SCompactPoolHandle();
    SActor actor = physicscs->ComponentOwner(ph);
    if (!actor.Valid())
        return SCompactPoolHandle();
    return Component(actor, kEmptySymbol);
}
}
}

namespace NRadEngine { extern const unsigned __int64 kEnableDiscTimeOffset; }

unsigned int NRadEngine::NRadGame::CR14FrisbeeCS::PhysicsBodyImpactCB(const NRadEngine::SPhCollisionEventRecord &rec)
{
    NRadEngine::CPhContact *contact = rec.contact.ResolveContact();
    if (!contact)
        return 0;
    NRadEngine::CPhBody *body0 = NRadEngine::CPhTarget(contact->b[0]).ResolveBody();
    NRadEngine::CPhBody *body1 = NRadEngine::CPhTarget(contact->b[1]).ResolveBody();
    if (!body0 || !body1)
        return 0;
    NRadEngine::SCompactPoolHandle fh0 = GetFrisbeeCompFromBody(body0);
    NRadEngine::SCompactPoolHandle fh1 = GetFrisbeeCompFromBody(body1);
    if (NRadEngine::SCompactPoolHandle::Compare(fh0, NRadEngine::SCompactPoolHandle()) == 0 &&
        NRadEngine::SCompactPoolHandle::Compare(fh1, NRadEngine::SCompactPoolHandle()) == 0)
        return 0;
    NRadEngine::SCompactPoolHandle fh = fh0;
    if (NRadEngine::SCompactPoolHandle::Compare(fh0, NRadEngine::SCompactPoolHandle()) == 0)
        fh = fh1;
    NRadEngine::NRadGame::SR14FrisbeeCI &ci = components.Get(fh);
    if (netphcs && netphcs->IsComponentValid(ci.netphhandle) && NRadEngine::kEnableDiscTimeOffset)
        netphcs->DeferredSetIgnoreSyncMarker(ci.netphhandle);
    if (NRadEngine::NRadGame::kUseNewDynamicsOverride)
        ci.flags.SetTo(1u, 1);
    return 0;
}
namespace NRadEngine { namespace NRadGame {

inline void CR14FrisbeeCS::SetDiscIntegrationEnabled(SR14FrisbeeCI &ci, unsigned int enable)
{
    if (ci.DiscIntegrationEnabled() == enable)
        return;
    phcs->UnsafeGetST()->EnableIntegration(ci.phhandle, enable);
    ci.SetDiscIntegrationEnabled(enable);
}
}}

namespace NRadEngine {
inline CFixedQueue<unsigned short, 4>::CFixedQueue()
    : current(0)
    , end(0)
    , count(0)
    , pad(0)
{
}
}

NRadEngine::NRadGame::CR14FrisbeeCS::CR14FrisbeeCS(const NRadEngine::CComponentSystemInit &init)
    : CComponentSystem(init)
    , datatable(nullptr)
    , components()
    , collcallback(0xFFFFFFFFFFFFFFFF)
    , navhandle()
    , updatedt(0.0f)
    , dbgreleasedthisframe(0)
    , usedbgrelease(0)
    , dbgreleasevel(NRadEngine::C3Vector::zero)
    , dbgreleaseangvel(NRadEngine::C3Vector::zero)
    , heldqueue()
{
}

namespace NRadEngine { namespace NRadGame {
CR14FrisbeeCS::~CR14FrisbeeCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14FrisbeeCS::Initialize()
{
    xfcs = gamespace->GetST()->FindComponentSystem<CTransformCS>()->GetMT();
    if (xfcs == nullptr)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14frisbeecs.cpp", RAD_BUILD_LINE(0x6c1, 0x706), RAD_SYM("RAD:CODE ERROR"), "CTransformCS not found in game space during Initialize");
    tics = gamespace->GetST()->FindComponentSystem<CR14TouchInteractCS>()->GetMT();
    if (tics == nullptr)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14frisbeecs.cpp", RAD_BUILD_LINE(0x6c6, 0x70b), RAD_SYM("RAD:CODE ERROR"), "CR14TouchInteractCS not found in game space during Initialize");
    nettics = gamespace->GetST()->FindComponentSystem<CR14NetTouchInteractCS>()->GetMT();
    phcs = gamespace->GetST()->FindComponentSystem<CPhysicsCS>()->GetMT();
    if (phcs == nullptr)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14frisbeecs.cpp", RAD_BUILD_LINE(0x6cd, 0x712), RAD_SYM("RAD:CODE ERROR"), "CPhysicsCS not found in game space during Initialize");
    netphcs = gamespace->GetST()->FindComponentSystem<CR14NetPhysicsCS>()->GetMT();
    mcs = gamespace->GetST()->FindComponentSystem<CModelCS>()->GetMT();
    if (mcs == nullptr)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14frisbeecs.cpp", RAD_BUILD_LINE(0x6d4, 0x719), RAD_SYM("RAD:CODE ERROR"), "CModelCS not found in game space during Initialize");
    inputcs = gamespace->GetST()->FindComponentSystem<CInputCS>()->GetMT();
    if (inputcs == nullptr)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14frisbeecs.cpp", RAD_BUILD_LINE(0x6d9, 0x71e), RAD_SYM("RAD:CODE ERROR"), "CInputCS not found in game space during Initialize");

    CComponentHandle<CR14PlayerNavCS> navcomphandle(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    navcs = navcomphandle.ComponentSystem<CR14PlayerNavCS>();
    navhandle = navcomphandle.Component();
    RAD_ASSERT(navcs != nullptr);

    kParallelCoeffRestitutionOverride = kParallelCoeffRestitution;
    kPerpendicularCoeffRestitutionOverride = kPerpendicularCoeffRestitution;
    kUseNewDynamicsOverride = kUseNewDynamics;

    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14FrisbeeCS::InitFrisbeeCI, 0));

    RAD_ASSERT(tics != nullptr);
    RAD_ASSERT(xfcs != nullptr);
    RAD_ASSERT(navcs != nullptr);
    RAD_ASSERT(mcs != nullptr);

    CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
    collcallback = eventdb.RegisterListener<SPhCollisionEventRecord>(RAD_SYM("collision"), CCallback<const SPhCollisionEventRecord &, unsigned int>::Create<CR14FrisbeeCS, &CR14FrisbeeCS::PhysicsBodyImpactCB>(this));
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14FrisbeeCS::PreUpdatePhysics()
{
    updatedt = GameSpaceClock()->TimeDelta();
    dbgreleasedthisframe = 0;
    usedbgrelease = 0;

    for (unsigned short i = 0, iused = components.numenabled; i < iused; ++i) {
        SR14FrisbeeCI &ci = components.entries[i];
        ci.SetGrabbedThisFrame(tics->AttachedThisFrame(ci.tihandle.Component()));
        ci.SetHeld(tics->Held(ci.tihandle.Component()));
        ci.SetReleasedThisFrame(tics->ReleasedThisFrame(ci.tihandle.Component()));

        unsigned int exists = 0;
        if (!heldqueue.IsEmpty()) {
            unsigned int index = heldqueue.GetFirstIndex();
            while (!heldqueue.IsEmpty() && index != 0xffffffff) {
                if (heldqueue.GetEntry(index) == i)
                    exists = 1;
                index = heldqueue.GetNextIndex(index);
            }
        }
        if (ci.GrabbedThisFrame() && !exists)
            heldqueue.Enqueue(i);
    }

    if (!heldqueue.IsEmpty()) {
        unsigned int index = heldqueue.GetFirstIndex();
        while (!heldqueue.IsEmpty() && index != 0xffffffff) {
            SR14FrisbeeCI &ci = components.entries[heldqueue.GetEntry(index)];
            if (!ci.Held())
                heldqueue.Remove(index);
            else
                index = heldqueue.GetNextIndex(index);
        }
    }

    if (heldqueue.IsEmpty())
        navcs->DeferredSetClampMaxSpeed(navhandle, 1000.0f);

    TaskedUpdate(&CR14FrisbeeCS::PreUpdatePhysicsDisc, components.numenabled, 1, "CR14FrisbeeCS");
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14FrisbeeCS::PreUpdatePhysicsDisc(unsigned int start, unsigned int end)
{
    for (unsigned int entryidx = start; entryidx < end; ++entryidx) {
        SR14FrisbeeCI &ci = components.entries[entryidx];
        const C3Vector frisbeepos = xfcs->LocalTransform(ci.xfhandle).T();
        ci.timesincelastheld += updatedt;

        if (ci.tweaks.flags.True(1)) {
            unsigned int grabbable = 0;
            for (unsigned int armidx = 0; armidx < 2; ++armidx) {
                const C3Vector handpos = navcs->FinalHandTransform(navhandle, (EArm)armidx, 1).T();
                const float handdist = (frisbeepos - handpos).Mag();
                if (handdist <= ci.tweaks.frisbeegrabrange && ci.tweaks.flags.True(2))
                    grabbable = 1;
            }
        }

        if (ci.GrabbedThisFrame()) {
            ci.originalspeed = navcs->Velocity(navhandle).Mag();
            ci.slowdowntimer = ci.tweaks.timetoslowdown;
            navcs->DeferredSetClampMaxSpeed(navhandle, ci.tweaks.firstslowdownspeed);
        }

        const unsigned int released = ci.ReleasedThisFrame();
        const unsigned int dbginputreleased = usedbgrelease && dbgreleasedthisframe;
        if (released || dbginputreleased) {
            if (usedbgrelease) {
                ci.vel = dbgreleasevel;
                ci.angvel = dbgreleaseangvel;
                PH_VALIDATE(ci.angvel);
                SetFrisbeeVelocity(ci, ci.vel, ci.angvel);
            } else {
                InitialFrisbeeVelocity(ci);
            }
            ci.slowdowntimer = ci.tweaks.timetoslowdown;
        }

        if (navcs->AttachedToStaticCollision(navhandle)) {
            ci.slowdowntimer = ci.tweaks.timetoslowdown;
            ci.startslowdowntimer = ci.tweaks.startslowdownafter;
        }

        const unsigned int heldbylocalplayer = ci.Held();
        if (heldbylocalplayer && heldqueue.GetFirst() == entryidx) {
            if (ci.startslowdowntimer < 0.0f) {
                ci.slowdowntimer -= updatedt;
                ci.slowdowntimer = CMath::Max(ci.slowdowntimer, 0.0f);
                float t = 0.0f;
                if (ci.tweaks.timetoslowdown != 0.0f)
                    t = CMath::Saturate(1.0f - ci.slowdowntimer / ci.tweaks.timetoslowdown);
                float p;
                if (ci.originalspeed < ci.tweaks.secondslowdownspeed)
                    p = ci.tweaks.secondslowdownspeed;
                else
                    p = CMath::Lerp(t, ci.originalspeed, ci.tweaks.secondslowdownspeed);
                navcs->DeferredSetClampMaxSpeed(navhandle, p);
                ci.startslowdowntimer = 0.0f;
            }
            ci.startslowdowntimer -= updatedt;
        } else {
            ci.startslowdowntimer += updatedt;
            ci.startslowdowntimer = CMath::Min(ci.startslowdowntimer, ci.tweaks.startslowdownafter);
        }

        unsigned int heldbyremote = 0;
        if (netphcs && netphcs->IsComponentValid(ci.netphhandle) && nettics && ci.netihandle.Valid() && nettics->Held(ci.netihandle) && !heldbylocalplayer)
            heldbyremote = 1;

        if (kUseNewDynamicsOverride && netphcs && netphcs->IsComponentValid(ci.netphhandle)) {
            netphcs->EnableDebugging(ci.netphhandle, kEnablePhysicsPredictionDebug ? 1 : 0);
            if (kEnableDiscTimeOffset && !netphcs->IsServer()) {
                if (heldbyremote) {
                    if (kEnablePlayerPhysicsTimeOffset) {
                        const SActor owner = nettics->OwnerActor(ci.netihandle).actor;
                        CComponentHandle<CR14NetPhysicsCS> ownerplayerphysics;
                        ownerplayerphysics.Find(gamespace->GameMT<CR14Game>()->GlobalGameSpace()->GetMT(), owner, kEmptySymbol);
                        const float goaloffset = ownerplayerphysics.ComponentSystem<CR14NetPhysicsCS>()->GoalTimeOffset(ownerplayerphysics.Component());
                        float currentoffset = ownerplayerphysics.ComponentSystem<CR14NetPhysicsCS>()->CurrentTimeOffset(ownerplayerphysics.Component());
                        currentoffset = currentoffset < 0.03333f ? currentoffset : 0.03333f;
                        if (ownerplayerphysics.Valid()) {
                            netphcs->DeferredSnapTimeOffset(ci.netphhandle, currentoffset);
                            netphcs->DeferredSetTimeOffsetGoal(ci.netphhandle, goaloffset < 0.03333f ? goaloffset : 0.03333f);
                            netphcs->DeferredSetTimeOffsetBlendSpeed(ci.netphhandle, ownerplayerphysics.ComponentSystem<CR14NetPhysicsCS>()->TimeOffsetBlendSpeed(ownerplayerphysics.Component()));
                        }
                    } else {
                        netphcs->DeferredSetTimeOffsetGoal(ci.netphhandle, 0.0f);
                    }
                    netphcs->DeferredEnableTimeOffset(ci.netphhandle, 1);
                    netphcs->DeferredClearIgnoreSyncMarker(ci.netphhandle);
                } else if (CMath::Abs(kDiscDebugTimeOffset) > 4.76837158e-07f) {
                    netphcs->DeferredSetTimeOffsetGoal(ci.netphhandle, kDiscDebugTimeOffset * 0.001f);
                    netphcs->DeferredEnableTimeOffset(ci.netphhandle, 1);
                } else {
                    float extraptime = netphcs->ServerPing(ci.netphhandle) * 0.001f;
                    if (kEnableFilteredExtrapTime)
                        extraptime = netphcs->PredictionOffset(ci.netphhandle);
                    extraptime += kDiscExtraTimeOffset * 0.001f;
                    netphcs->DeferredSetTimeOffsetGoal(ci.netphhandle, extraptime);
                    netphcs->DeferredEnableTimeOffset(ci.netphhandle, 1);
                    netphcs->DeferredSetTimeOffsetBlendSpeed(ci.netphhandle, 1.0f);
                }
            } else {
                netphcs->DeferredEnableTimeOffset(ci.netphhandle, 0);
            }
        }

        CPhBody *body = phcs->UnsafeGetST()->PrimaryBody(ci.phhandle).ResolveBody();
        if (kEnableFrisbeeFlightDynamics && !tics->Held(ci.tihandle.Component())) {
            SDiscState discin;
            discin.rotation = xfcs->LocalRotation(ci.xfhandle);
            if (kFrisbeeSetBodyVelDirectly) {
                discin.vel = body->Velocity();
                discin.angvel = body->AngularVelocity();
                PH_VALIDATE(discin.angvel);
            } else {
                discin.vel = phcs->UnsafeGetST()->LocalVelocity(ci.phhandle);
                discin.angvel = phcs->UnsafeGetST()->LocalAngularVelocity(ci.phhandle);
                PH_VALIDATE(discin.angvel);
            }

            SDiscState discout;
            discout.vel = body->Velocity();
            discout.angvel = body->AngularVelocity();
            if (kOverrideThisFrame) {
                kOverrideThisFrame = 0;
                ci.discstate.istate.linearmomentum = ci.discstate.cstate.mass * kOverrideInitVelocity;
                ci.discstate.istate.angularmomentum = ci.discstate.cstate.mass * kOverrideInitVelocity;
                C3Vector angvel = ci.discstate.istate.ori.LeftMultUnitY().Normalized();
                PH_VALIDATE(angvel);
                angvel = kOverrideAngVel * angvel;
                PH_VALIDATE(angvel);
                SetAngularVelocity(ci.discstate.cstate, ci.discstate.istate, angvel);
            }

            if (kUseNewDynamicsOverride) {
                ci.discstate.istate.position = body->Frame().T();
                ci.discstate.istate.ori = body->Frame().R();
                SetAngularVelocity(ci.discstate.cstate, ci.discstate.istate, body->AngularVelocity());
                SetLinearVelocity(ci.discstate.cstate, ci.discstate.istate, body->Velocity());
                ci.SetColEvtOccurred(0);
                RAD_ASSERT(inputcs != nullptr);
                unsigned int enablecurveshot = 0;
                if (kUseAToCurveShot)
                    enablecurveshot = (float)inputcs->Digital(ci.ihandle, (unsigned __int64)this, ci.curveshotbinding, nullptr) > 9.53674316e-07f ? 1 : 0;
                enablecurveshot = enablecurveshot || kUseCurveShotAlways;
                ci.discstate.cstate.enablecurveshot = enablecurveshot ? 1.0f : 0.0f;
                if (!heldbyremote)
                    IntegrateDiscForces2(ci.discstate, updatedt, discout);
                else if (!body->Warped()) {
                    if (kR14ForceHeldDiscToRemoteHand && netphcs && netphcs->IsComponentValid(ci.netphhandle) && !netphcs->IsServer() && netphcs->IsExtrapolating(ci.netphhandle)) {
                        const CTransfQ predictheldtrans = PredictRemoteHeldTrans(ci);
                        ci.discstate.istate.position = predictheldtrans.T();
                        ci.discstate.istate.ori = predictheldtrans.R();
                        if (kR14DiscHeldPredictSmoothFactor < 0.999999523f && (ci.discstate.istate.position - body->COMPrevious()).SquaredMag() > CMath::Square(kR14DiscHeldPredictSmoothDist))
                            ci.discstate.istate.position = CMath::Lerp(kR14DiscHeldPredictSmoothFactor, body->COMPrevious(), predictheldtrans.T());
                        body->SetInertiaFreeMotion(CTransfQ(C3Vector(0.0f), CQuaternion()));
                    }
                }
                SetDiscIntegrationEnabled(ci, 0);
                body->SetImpactVelocity(0.0f);
            } else {
                IntegrateDiscForces(updatedt, discin, discout);
            }

            ci.vel = discout.vel;
            ci.angvel = discout.angvel;
            PH_VALIDATE(discout.angvel);
            if (kUseNewDynamicsOverride) {
                body->SetCOMGoal(ci.discstate.istate.position);
                body->SetOrientGoal(ci.discstate.istate.ori);
            }
            SetFrisbeeVelocity(ci, ci.vel, ci.angvel);
            body->SetLinearDamping(0.0f);
            body->SetRotationDamping(0.0f);
            body->SetDeviationDamping(0.0f);
        }

        const unsigned int held = tics->Held(ci.tihandle.Component());
        if (held)
            ci.timesincelastheld = 0.0f;
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14FrisbeeCS::PostUpdatePhysics()
{
    if (!kUseNewDynamicsOverride)
        return;
    for (unsigned short compidx = 0; compidx < components.numenabled; ++compidx) {
        SR14FrisbeeCI &ci = components.entries[compidx];
        if (kEnableFrisbeeFlightDynamics && kUseNewDynamicsOverride && !tics->Held(ci.tihandle.Component())) {
            if (!ci.ColEvtOccurred())
                SetFrisbeeVelocity(ci, ci.vel, ci.angvel);
            ci.SetColEvtOccurred(0);
            SetDiscIntegrationEnabled(ci, 1);
        }
    }
}
}
}
namespace NRadEngine { namespace NRadGame {
unsigned short CR14FrisbeeCS::NumEnabledComps() const { return components.numenabled; }
}}
namespace NRadEngine { namespace NRadGame {
SCompactPoolHandle CR14FrisbeeCS::HandleFromCompactIndex(unsigned short compidx) const { return components.HandleFromCompactIndex(compidx); }
}}

namespace NRadEngine { namespace NRadGame {
SR14NetUserId CR14FrisbeeCS::Owner(SCompactPoolHandle handle) const {
    const SR14FrisbeeCI &ci = components.Get(handle);
    if (netphcs && netphcs->IsComponentValid(ci.netphhandle))
        return netphcs->Owner(ci.netphhandle);
    return SR14NetUserId(0xffff, 0xffff);
}
}}

namespace NRadEngine {
namespace NRadGame {
float CR14FrisbeeCS::TimeSinceLastHeldRemote(SCompactPoolHandle handle) const
{
    const SR14FrisbeeCI &ci = components.Get(handle);
    if (nettics && nettics->IsComponentValid(ci.netihandle))
        return nettics->TimeSinceLastHeld(ci.netihandle);
    return ci.timesincelastheld;
}
}
}

namespace NRadEngine { namespace NRadGame {
float CR14FrisbeeCS::Speed(SCompactPoolHandle handle) const {
    const SR14FrisbeeCI &ci = components.Get(handle);
    return phcs->LocalVelocity(ci.phhandle).Mag();
}
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14FrisbeeCS::Velocity(SCompactPoolHandle handle) const { return phcs->LocalVelocity(components.Get(handle).phhandle); }
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14FrisbeeCS::Transform(SCompactPoolHandle handle) const { return xfcs->LocalTransform(components.Get(handle).xfhandle); }
}}

namespace NRadEngine {
namespace NRadGame {
int CR14FrisbeeCS::Shutdown()
{
    components.Shutdown();
    datatable = nullptr;
    if (collcallback != 0xffffffffffffffff) {
        CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
        eventdb.UnregisterListener<SPhCollisionEventRecord>(collcallback);
    }
    return CComponentSystem::Shutdown();
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14FrisbeeCS::Teleport(SCompactPoolHandle component, const CTransfQ &xform) {
    SR14FrisbeeCI &ci = components.Get(component);
    ci.discstate.istate.position = xform.t;
    ci.discstate.istate.ori = xform.R();
    ci.discstate.istate.linearmomentum = C3Vector::zero;
    ci.discstate.istate.angularmomentum = C3Vector::zero;
    ci.vel = C3Vector::zero;
    ci.angvel = C3Vector::zero;
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14FrisbeeCS::OverrideTweaks(const SR14FrisbeeTweaks &tweaks)
{
    for (unsigned short compidx = 0; compidx < components.numenabled; ++compidx) {
        SR14FrisbeeCI &ci = components.entries[compidx];
        ci.tweaks = tweaks;
        tics->DeferredSetQueryDistance(ci.tihandle.Component(), tweaks.frisbeegrabrange);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14FrisbeeCS::ResetAllFrisbees()
{
    for (unsigned short compidx = 0; compidx < components.numenabled; ++compidx) {
        SR14FrisbeeCI &ci = components.entries[compidx];
        CTransfQ frame = ci.originalframe;
        frame.R() = frame.R() * CQuaternion::QFromAngleAxis(kOverridePitch * 0.0174532924f, C3Vector::unitx) * CQuaternion::QFromAngleAxis(kOverrideRoll * 0.0174532924f, C3Vector::unitz);
        phcs->DeferredWarpAllPhysics(ci.phhandle, frame, 1);
        phcs->DeferredSetForceWarp(ci.phhandle, 1);
        ci.vel = C3Vector::zero;
        ci.angvel = C3Vector::zero;
        ci.discstate.istate.ori = frame.R();
        ci.discstate.istate.position = frame.T();
        ci.discstate.istate.linearmomentum = C3Vector::zero;
        ci.discstate.istate.angularmomentum = C3Vector::zero;
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14FrisbeeCS::GlobalOverrideTweaks(CncaGameSpace::MT *gs, const SR14FrisbeeTweaks &tweaks)
{
    CMemParmsT<unsigned __int64> mparms(gs->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<CR14FrisbeeCS::MT *> comps(mparms);
    gs->GlobalFindComponentSystemMT<CR14FrisbeeCS>(&comps);
    for (unsigned __int64 i = 0, count = comps.Used(); i < count; ++i)
        comps[i]->OverrideTweaks(tweaks);
}
}
}

NRadEngine::NRadGame::SR14FrisbeeCD::SProperties::SProperties() {}
