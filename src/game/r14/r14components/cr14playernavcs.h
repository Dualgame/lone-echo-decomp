#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sactor.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "game/r14/r14components/cr14gripsurfacecs.h"
#include "game/r14/r14components/sr14deathrecord.h"
#include "game/r14/r14prencasystems/r14playercontroller/sholdingstate.h"
#include "game/r14/r14prencasystems/r14playercontroller/splayerforce.h"
#include "game/r14/r14utils/sr14dangerutils.h"
#include "game/r14/r14utils/sr14playerutils.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { enum ER14PlayerDisableCategory : unsigned char; } }
namespace NRadEngine { namespace NRadGame { struct SR14IronmanMultipliers; }}
namespace NRadEngine { struct SInputActionData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAnimController; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerPhysics; }}
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { namespace NRadGame { class CR14RadiationShieldsCS; }}
namespace NRadEngine { namespace NRadGame { class CR14BodyCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RumbleCS; }}
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { namespace NRadGame { struct SPlayerForce; }}
namespace NRadEngine { struct SModelEntry; }
namespace NRadEngine { class CModelLoader; }
namespace NRadEngine { namespace NRadGame { class CR14BatteryPackCS; }}
namespace NRadEngine { class CSoundPlayer; }
namespace NRadEngine { struct SListenerHandle; }
namespace NRadEngine { struct SListenerLocatorHandle; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { namespace NRadGame { class CR14HandController; }}
namespace NRadEngine { namespace NRadGame { class CR14LinearPositionConstraintCS; }}
namespace NRadEngine { namespace NRadGame { class CR14OrientationConstraintCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14PlayerNavCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { namespace NRadGame { enum EArm : unsigned int; } }
namespace NRadEngine { class CNode3D; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { namespace NRadGame { enum ER14DamageType : int; } }
namespace NRadEngine { namespace NRadGame { enum ER14DamageLimb : int; } }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CncaGameSpace; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { namespace NRadGame { struct SR14GrabOffset; }}
namespace NRadEngine { struct SActorGUID; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine { namespace NRadGame { struct SGrabAttachInfo; }}
namespace NRadEngine { namespace NRadGame { enum EGrabTarget : unsigned int; } }
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { enum ER14PlayerFeature : int; } }
namespace NRadEngine { struct SComponentEvent; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CRay; }
namespace NRadEngine { namespace NRadGame { struct SR14DeathRecord; }}
namespace NRadEngine { namespace NRadGame { struct SR14MovementSettings; }}
namespace NRadEngine { namespace NRadGame {
enum ER14PlayerFeature : int { eR14PCFAll = 0, eR14PCFGrabLeft = 1, eR14PCFGrabRight = 2, eR14PCFIronManLeft = 3, eR14PCFIronManRight = 4, eR14PCFAnalogLeft = 5, eR14PCFAnalogRight = 6, eR14PCFSync = 7, eR14PCFDetach = 8, eR14PCFBumpers = 9, eR14PCFSpeedBoost = 10, eR14PCFMovement = 11, eR14PCFBrake = 12, eR14PCFCount = 13 };
}}
namespace NRadEngine { namespace NRadGame {
enum ER14PlayerDisableCategory : unsigned char { eR14PDCScript = 1, eR14PDCCinematic = 2, eR14PDCTutorial = 4, eR14PDCJackPod = 8, eR14PDCDeath = 16, eR14PDCToolManager = 32, eR14PDCLoading = 64, eR14PDCConfig = 128, eR14PDCAllFlags = 255 };
}}
namespace NRadEngine { namespace NRadGame {
struct SR14PlayerFeatureState {
public:
    ::NRadEngine::CFlagsT<unsigned char,1> disabled;
    void Enable(::NRadEngine::NRadGame::ER14PlayerDisableCategory, unsigned int);
    unsigned int Enabled() const;
    unsigned int Enabled(::NRadEngine::NRadGame::ER14PlayerDisableCategory) const;
    unsigned int Disabled() const;
    unsigned int Disabled(::NRadEngine::NRadGame::ER14PlayerDisableCategory) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlayerFeatureState) == 1, "sizeof NRadEngine::NRadGame::SR14PlayerFeatureState");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerFeatureState, disabled) == 0, "offsetof NRadEngine::NRadGame::SR14PlayerFeatureState::disabled");
namespace NRadEngine { namespace NRadGame {
struct SR14IronmanMultipliers {
public:
    float singlehandmaxvel[2];
    float doublehandmaxvel[2];
    float accel[2];
    SR14IronmanMultipliers();
    ::NRadEngine::NRadGame::SR14IronmanMultipliers & operator=(const ::NRadEngine::NRadGame::SR14IronmanMultipliers &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14IronmanMultipliers) == 24, "sizeof NRadEngine::NRadGame::SR14IronmanMultipliers");
static_assert(offsetof(::NRadEngine::NRadGame::SR14IronmanMultipliers, singlehandmaxvel) == 0, "offsetof NRadEngine::NRadGame::SR14IronmanMultipliers::singlehandmaxvel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14IronmanMultipliers, doublehandmaxvel) == 8, "offsetof NRadEngine::NRadGame::SR14IronmanMultipliers::doublehandmaxvel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14IronmanMultipliers, accel) == 16, "offsetof NRadEngine::NRadGame::SR14IronmanMultipliers::accel");
namespace NRadEngine { namespace NRadGame {
struct SR14PlayerNavCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlayerNavCD) == 1, "sizeof NRadEngine::NRadGame::SR14PlayerNavCD");
struct NRadEngine::NRadGame::SR14PlayerNavCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::SInputActionData> inputs;
    ::NRadEngine::NRadGame::SR14PlayerEvents eventnames;
    ::NRadEngine::NRadGame::SR14PlayerSounds soundnames;
    float cursoroffsetmin;
    float cursoroffsetmax;
    ::NRadEngine::CSymbol64 cursortransform;
    ::NRadEngine::CTransfQ initialxf;
    ::NRadEngine::CSymbol64 defaultdrivername;
    SProperties()
        : inputs(), eventnames(), soundnames(), cursortransform(), initialxf(C3Vector(0.0f), CQuaternion()), defaultdrivername() {}
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT_TABLE(inputs, "inputs");
        RAD_INSPECT(eventnames);
        RAD_INSPECT(soundnames);
        RAD_INSPECT(cursoroffsetmin);
        RAD_INSPECT(cursoroffsetmax);
        RAD_INSPECT(cursortransform);
        RAD_INSPECT(initialxf);
        RAD_INSPECT(defaultdrivername);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlayerNavCD::SProperties) == 232, "sizeof NRadEngine::NRadGame::SR14PlayerNavCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCD::SProperties, inputs) == 32, "offsetof NRadEngine::NRadGame::SR14PlayerNavCD::SProperties::inputs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCD::SProperties, eventnames) == 88, "offsetof NRadEngine::NRadGame::SR14PlayerNavCD::SProperties::eventnames");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCD::SProperties, soundnames) == 144, "offsetof NRadEngine::NRadGame::SR14PlayerNavCD::SProperties::soundnames");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCD::SProperties, cursoroffsetmin) == 176, "offsetof NRadEngine::NRadGame::SR14PlayerNavCD::SProperties::cursoroffsetmin");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCD::SProperties, cursoroffsetmax) == 180, "offsetof NRadEngine::NRadGame::SR14PlayerNavCD::SProperties::cursoroffsetmax");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCD::SProperties, cursortransform) == 184, "offsetof NRadEngine::NRadGame::SR14PlayerNavCD::SProperties::cursortransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCD::SProperties, initialxf) == 192, "offsetof NRadEngine::NRadGame::SR14PlayerNavCD::SProperties::initialxf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCD::SProperties, defaultdrivername) == 224, "offsetof NRadEngine::NRadGame::SR14PlayerNavCD::SProperties::defaultdrivername");
namespace NRadEngine { namespace NRadGame {
struct SR14PlayerNavCI {
    enum EPlayerState : int { ePushedOffWall = 0, eFreeFloat = 1, eHoldingWall = 2, eHoldingWallLunging = 3 };
    struct SSyncGrabBlendOutData;
    struct GhostBlendData;
    unsigned __int64 dataidx;
    ::NRadEngine::NRadGame::CR14PlayerPhysics * playerphysics;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> htransform;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> hmodel;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14RadiationShieldsCS> hshields;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14BodyCS> hbody;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hself;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14RumbleCS> hrumble;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> hvrcamera;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> hcursortransform;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> ghostxform;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> ghostmodel;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14BodyCS> ghostbody;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> ghostanim;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> toolmodel[2];
    struct GhostBlendData {
    public:
        ::NRadEngine::CAnimController * controller;
        unsigned __int64 emissiveanimators[6];
        unsigned __int64 rimanimators[6];
        unsigned __int64 blendmaskscaleanimators[6];
    };
    ::NRadEngine::NRadGame::SR14PlayerNavCI::GhostBlendData ghostblenddata;
    struct SSyncGrabBlendOutData {
    public:
        ::NRadEngine::CTransfQ delta;
        float blendouttime;
        SSyncGrabBlendOutData();
    };
    ::NRadEngine::NRadGame::SR14PlayerNavCI::SSyncGrabBlendOutData syncgrabblendoutdata[2];
    float ghosthanddist[2];
    ::NRadEngine::C3Vector ghosthandoffset[2];
    ::NRadEngine::SActor playeractor;
    ::NRadEngine::NRadGame::SR14DeathRecord deathrecord;
    ::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger previousdanger;
    ::NRadEngine::CFlagsT<unsigned int,1> ciflags;
    struct {
    public:
        unsigned __int64 thrusterspeedboost;
        unsigned __int64 thrusterspeedbrake;
        unsigned __int64 thrusterironmanleft;
        unsigned __int64 thrusterironmanright;
        unsigned __int64 thrustervert;
        unsigned __int64 thrustergamepadup;
        unsigned __int64 thrustergamepaddown;
        unsigned __int64 thrusterhoriz;
        unsigned __int64 thrusterforward;
        unsigned __int64 rotcampitchup;
        unsigned __int64 rotcampitchdown;
        unsigned __int64 rotcamyawleft;
        unsigned __int64 rotcamyawright;
        unsigned __int64 headrotatecam;
        unsigned __int64 complexrotatecam;
        unsigned __int64 barrelrollleft;
        unsigned __int64 barrelrollright;
        unsigned __int64 barrelrollgamepadleft;
        unsigned __int64 barrelrollgamepadright;
        unsigned __int64 pushoffleft;
        unsigned __int64 pushoffright;
        unsigned __int64 releasewall;
        unsigned __int64 calibrate;
    } inputs;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CInputCS> hinput;
    ::NRadEngine::CTransfQS debugtransform;
    ::NRadEngine::CTransfQS transform;
    ::NRadEngine::CTransfQS vrtransf;
    ::NRadEngine::CTransfQS vroffset;
    ::NRadEngine::CTransfQS prevhandtransf[2];
    ::NRadEngine::C3Vector velocity;
    ::NRadEngine::CQuaternion complexrotatehandstart;
    float complexrotatetimer;
    float braketimer;
    float brakestartspeed;
    ::NRadEngine::NRadGame::SR14GripSurfaceEstimate gripsurface[2];
    ::NRadEngine::CTable<::NRadEngine::CPair<::NRadEngine::SActor,::NRadEngine::NRadGame::SPlayerForce> > externalforces;
    ::NRadEngine::NRadGame::SPlayerForce pushforce;
    ::NRadEngine::NRadGame::SPlayerForce boostforce;
    ::NRadEngine::NRadGame::SPlayerForce thrustupforce;
    ::NRadEngine::NRadGame::SPlayerForce thrustleftforce;
    ::NRadEngine::NRadGame::SPlayerForce ironmanforce;
    ::NRadEngine::NRadGame::SPlayerForce brakingforce;
    float boosttimer;
    float boostrechargetimer;
    float ironmantimer[2];
    float ironmanrechargetimer[2];
    float shooterpitchang;
    ::NRadEngine::C3Vector shooterpitchaxis;
    float timetillrotate;
    float rotspeedroll;
    float rotspeedyaw;
    float rotspeedpitch;
    ::NRadEngine::C3Vector rotlast;
    ::NRadEngine::SPad<4> pad2_;
    float pushmaxspeed;
    float clampmaxspeed;
    ::NRadEngine::C3Vector extramomentum;
    ::NRadEngine::C3Vector lastrefvel[2];
    ::NRadEngine::NRadGame::SHoldingState holdingstate[2];
    float blinktimer;
    ::NRadEngine::SModelEntry * touchcontrollermodels[2];
    ::NRadEngine::CModelLoader * loader;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14BatteryPackCS> hbattery;
    ::NRadEngine::CSoundPlayer * soundplayer;
    ::NRadEngine::SListenerHandle * listenerhandle;
    ::NRadEngine::SListenerLocatorHandle * listenerlocatorhandle;
    ::NRadEngine::C3Vector cursorpos;
    ::NRadEngine::C3Vector cursorposoffset;
    float cursoroffset;
    float cursoroffsetmin;
    float cursoroffsetmax;
    float cursoroffsetdistance;
    ::NRadEngine::C3Vector cursornormal;
    unsigned int vrcamerajoint;
    ::NRadEngine::C3Vector lungedir;
    ::NRadEngine::NRadGame::SR14PlayerFeatureState featurestates[13];
    ::NRadEngine::SPad<7> pad_;
    ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> hphysics;
    ::NRadEngine::NRadGame::CR14HandController * handcontroller;
    ::NRadEngine::NRadGame::SR14PlayerNavCI::EPlayerState playerstate;
    ::NRadEngine::SPad<4> somepad_;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14LinearPositionConstraintCS> socketdynamiclinearpositionconstraint[2];
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14OrientationConstraintCS> socketdynamicorientationconstraint[2];
    SR14PlayerNavCI();
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
    unsigned int DebugCamOn() const;
    void SetDebugCamOn(unsigned int);
    unsigned int KilledThisFrame() const;
    void SetKilledThisFrame(unsigned int);
    unsigned int ComplexRotateActive() const;
    void SetComplexRotateActive(unsigned int);
    unsigned int BrakeActive() const;
    void SetBrakeActive(unsigned int);
    unsigned int UseFixedRate() const;
    void SetUseFixedRate(unsigned int);
    unsigned int ThrusterActive() const;
    void SetThrusterActive(unsigned int);
    unsigned int SmoothRotation() const;
    void SetSmoothRotation(unsigned int);
    unsigned int SmoothRotationNoAccel() const;
    void SetSmoothRotationNoAccel(unsigned int);
    unsigned int SmoothRoll() const;
    void SetSmoothRoll(unsigned int);
    unsigned int DisableInputRotation() const;
    void SetDisableInputRotation(unsigned int);
    unsigned int HeadRotateActive() const;
    void SetHeadRotateActive(unsigned int);
    unsigned int BigChinRaising() const;
    void SetBigChinRaising(unsigned int);
    unsigned int Invulnerable() const;
    void SetInvulnerable(unsigned int);
    unsigned int Dying() const;
    void SetDying(unsigned int);
    unsigned int BoostActive() const;
    void SetBoostActive(unsigned int);
    unsigned int RefVelOverrided() const;
    void SetRefVelOverrided(unsigned int);
    unsigned int RecenterRequested() const;
    void SetRecenterRequested(unsigned int);
    unsigned int Recentering() const;
    void SetRecentering(unsigned int);
    unsigned int BoostRequested() const;
    void SetBoostRequested(unsigned int);
    unsigned int BrakeRequested() const;
    void SetBrakeRequested(unsigned int);
    unsigned int EnablingAfterLoad() const;
    void SetEnablingAfterLoad(unsigned int);
    unsigned int CameraDisabled() const;
    void SetCameraDisabled(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlayerNavCI) == 2440, "sizeof NRadEngine::NRadGame::SR14PlayerNavCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, playerphysics) == 8, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::playerphysics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, htransform) == 16, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::htransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, hmodel) == 32, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::hmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, hshields) == 48, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::hshields");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, hbody) == 64, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::hbody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, hself) == 80, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::hself");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, hrumble) == 96, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::hrumble");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, hvrcamera) == 112, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::hvrcamera");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, hcursortransform) == 128, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::hcursortransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, ghostxform) == 144, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::ghostxform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, ghostmodel) == 160, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::ghostmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, ghostbody) == 176, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::ghostbody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, ghostanim) == 192, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::ghostanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, toolmodel) == 208, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::toolmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, ghostblenddata) == 240, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::ghostblenddata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, syncgrabblendoutdata) == 392, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::syncgrabblendoutdata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, ghosthanddist) == 464, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::ghosthanddist");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, ghosthandoffset) == 472, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::ghosthandoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, playeractor) == 496, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::playeractor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, deathrecord) == 504, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::deathrecord");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, previousdanger) == 784, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::previousdanger");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, ciflags) == 788, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::ciflags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, inputs) == 792, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::inputs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, hinput) == 976, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::hinput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, debugtransform) == 992, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::debugtransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, transform) == 1040, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, vrtransf) == 1088, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::vrtransf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, vroffset) == 1136, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::vroffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, prevhandtransf) == 1184, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::prevhandtransf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, velocity) == 1280, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::velocity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, complexrotatehandstart) == 1292, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::complexrotatehandstart");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, complexrotatetimer) == 1308, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::complexrotatetimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, braketimer) == 1312, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::braketimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, brakestartspeed) == 1316, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::brakestartspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, gripsurface) == 1320, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::gripsurface");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, externalforces) == 1560, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::externalforces");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, pushforce) == 1616, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::pushforce");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, boostforce) == 1656, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::boostforce");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, thrustupforce) == 1696, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::thrustupforce");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, thrustleftforce) == 1736, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::thrustleftforce");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, ironmanforce) == 1776, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::ironmanforce");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, brakingforce) == 1816, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::brakingforce");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, boosttimer) == 1856, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::boosttimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, boostrechargetimer) == 1860, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::boostrechargetimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, ironmantimer) == 1864, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::ironmantimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, ironmanrechargetimer) == 1872, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::ironmanrechargetimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, shooterpitchang) == 1880, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::shooterpitchang");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, shooterpitchaxis) == 1884, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::shooterpitchaxis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, timetillrotate) == 1896, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::timetillrotate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, rotspeedroll) == 1900, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::rotspeedroll");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, rotspeedyaw) == 1904, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::rotspeedyaw");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, rotspeedpitch) == 1908, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::rotspeedpitch");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, rotlast) == 1912, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::rotlast");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, pad2_) == 1924, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::pad2_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, pushmaxspeed) == 1928, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::pushmaxspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, clampmaxspeed) == 1932, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::clampmaxspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, extramomentum) == 1936, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::extramomentum");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, lastrefvel) == 1948, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::lastrefvel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, holdingstate) == 1972, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::holdingstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, blinktimer) == 2124, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::blinktimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, touchcontrollermodels) == 2128, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::touchcontrollermodels");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, loader) == 2144, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::loader");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, hbattery) == 2152, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::hbattery");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, soundplayer) == 2200, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::soundplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, listenerhandle) == 2208, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::listenerhandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, listenerlocatorhandle) == 2216, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::listenerlocatorhandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, cursorpos) == 2224, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::cursorpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, cursorposoffset) == 2236, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::cursorposoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, cursoroffset) == 2248, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::cursoroffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, cursoroffsetmin) == 2252, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::cursoroffsetmin");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, cursoroffsetmax) == 2256, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::cursoroffsetmax");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, cursoroffsetdistance) == 2260, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::cursoroffsetdistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, cursornormal) == 2264, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::cursornormal");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, vrcamerajoint) == 2276, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::vrcamerajoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, lungedir) == 2280, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::lungedir");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, featurestates) == 2292, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::featurestates");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, pad_) == 2305, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, hphysics) == 2312, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::hphysics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, handcontroller) == 2360, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::handcontroller");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, playerstate) == 2368, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::playerstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, somepad_) == 2372, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::somepad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, socketdynamiclinearpositionconstraint) == 2376, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::socketdynamiclinearpositionconstraint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI, socketdynamicorientationconstraint) == 2408, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::socketdynamicorientationconstraint");
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlayerNavCI::SSyncGrabBlendOutData) == 36, "sizeof NRadEngine::NRadGame::SR14PlayerNavCI::SSyncGrabBlendOutData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI::SSyncGrabBlendOutData, delta) == 0, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::SSyncGrabBlendOutData::delta");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI::SSyncGrabBlendOutData, blendouttime) == 32, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::SSyncGrabBlendOutData::blendouttime");
static_assert(sizeof(::NRadEngine::NRadGame::SR14PlayerNavCI::GhostBlendData) == 152, "sizeof NRadEngine::NRadGame::SR14PlayerNavCI::GhostBlendData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI::GhostBlendData, controller) == 0, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::GhostBlendData::controller");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI::GhostBlendData, emissiveanimators) == 8, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::GhostBlendData::emissiveanimators");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI::GhostBlendData, rimanimators) == 56, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::GhostBlendData::rimanimators");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PlayerNavCI::GhostBlendData, blendmaskscaleanimators) == 104, "offsetof NRadEngine::NRadGame::SR14PlayerNavCI::GhostBlendData::blendmaskscaleanimators");
namespace NRadEngine { namespace NRadGame {
class CR14PlayerNavCS : public ::NRadEngine::CComponentSystem {
public:
    enum ERotateDir : int { eRotCamRoll = 0, eRotCamPitch = 1, eRotCamYaw = 2 };
    enum EThrustDir : int { eThrusterVert = 0, eThrusterHoriz = 1, eThrusterForward = 2, eThrusterGamepadUp = 3, eThrusterGamepadDown = 4 };
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PlayerNavCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14PlayerNavCI,::NRadEngine::SComponentID> components;
    unsigned __int64 eventcbid;
    ::NRadEngine::CModelLoader * loader;
protected:
    int InitPlayerNavCI(::NRadEngine::NRadGame::SR14PlayerNavCI &, const ::NRadEngine::NRadGame::SR14PlayerNavCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    void ApplyPlayerCamera(::NRadEngine::NRadGame::SR14PlayerNavCI &);
    void BindInput(::NRadEngine::NRadGame::SR14PlayerNavCI &, ::NRadEngine::CLocalComponentHandle<::NRadEngine::CInputCS> &, const ::NRadEngine::CTableXT<::NRadEngine::SInputActionData> *);
    unsigned int Pressed(const ::NRadEngine::NRadGame::SR14PlayerNavCI &, unsigned __int64) const;
    unsigned int Released(const ::NRadEngine::NRadGame::SR14PlayerNavCI &, unsigned __int64) const;
    __int64 Digital(const ::NRadEngine::NRadGame::SR14PlayerNavCI &, unsigned __int64) const;
    float Analog(const ::NRadEngine::NRadGame::SR14PlayerNavCI &, unsigned __int64) const;
    void UpdateDanger(::NRadEngine::NRadGame::SR14PlayerNavCI &);
    void UpdateCursorRaycast(::NRadEngine::NRadGame::SR14PlayerNavCI &);
    void SetNewPushDir(::NRadEngine::NRadGame::SR14PlayerNavCI &, ::NRadEngine::C3Vector);
    void FreeArms(::NRadEngine::NRadGame::SR14PlayerNavCI &);
    void HandleRotation(::NRadEngine::NRadGame::SR14PlayerNavCI &, float, ::NRadEngine::NRadGame::CR14PlayerNavCS::ERotateDir);
    void HandleShooterRotation(::NRadEngine::NRadGame::SR14PlayerNavCI &, float, ::NRadEngine::NRadGame::CR14PlayerNavCS::ERotateDir);
    void HandleComplexRotation(::NRadEngine::NRadGame::SR14PlayerNavCI &, float);
    void HandlePlayerRoll(::NRadEngine::NRadGame::SR14PlayerNavCI &, float);
    void ControllerArmDistanceConstraints(::NRadEngine::NRadGame::SR14PlayerNavCI &, float);
    void UpdatePlayerMovementBeforeRaycasts(::NRadEngine::NRadGame::SR14PlayerNavCI &, float);
    void UpdatePlayerMovementAfterRaycasts(::NRadEngine::NRadGame::SR14PlayerNavCI &, float);
    void UpdatePlayerListeners(::NRadEngine::NRadGame::SR14PlayerNavCI &);
    void UpdatePlayerState(::NRadEngine::NRadGame::SR14PlayerNavCI &, ::NRadEngine::NRadGame::SR14PlayerNavCI::EPlayerState, float);
    void ApplyThrusterForce(::NRadEngine::NRadGame::SR14PlayerNavCI &, float);
    void ApplyIronManThrusterForce(::NRadEngine::NRadGame::SR14PlayerNavCI &, float);
    void ApplyBoostForce(::NRadEngine::NRadGame::SR14PlayerNavCI &, float);
    void ApplyBrake(::NRadEngine::NRadGame::SR14PlayerNavCI &, float);
    void ApplyBigChin(::NRadEngine::NRadGame::SR14PlayerNavCI &);
    void BeginWallLunge(::NRadEngine::NRadGame::SR14PlayerNavCI &, ::NRadEngine::NRadGame::EArm, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    void BeginWallPushOff(::NRadEngine::NRadGame::SR14PlayerNavCI &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    unsigned int ReleaseWallButtonHeld(const ::NRadEngine::NRadGame::SR14PlayerNavCI &) const;
    int SetupSoundListeners(::NRadEngine::NRadGame::SR14PlayerNavCI &, ::NRadEngine::CNode3D *);
    int ShutdownSoundListeners(::NRadEngine::NRadGame::SR14PlayerNavCI &);
    unsigned int BothHandsAttachedToStatic(const ::NRadEngine::NRadGame::SR14PlayerNavCI &) const;
    unsigned int AttachedToCollision(const ::NRadEngine::NRadGame::SR14PlayerNavCI &) const;
    unsigned int AttachedToCollision(const ::NRadEngine::NRadGame::SR14PlayerNavCI &, ::NRadEngine::NRadGame::EArm) const;
public:
    unsigned int AttachedToCollision(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
protected:
    unsigned __int64 ArmGrabInputControl(const ::NRadEngine::NRadGame::SR14PlayerNavCI &, ::NRadEngine::NRadGame::EArm) const;
    float ArmGrabInput(const ::NRadEngine::NRadGame::SR14PlayerNavCI &, ::NRadEngine::NRadGame::EArm) const;
    unsigned int ArmGrabInputReleased(const ::NRadEngine::NRadGame::SR14PlayerNavCI &, ::NRadEngine::NRadGame::EArm) const;
    float ThrusterInput(const ::NRadEngine::NRadGame::SR14PlayerNavCI &, ::NRadEngine::NRadGame::CR14PlayerNavCS::EThrustDir) const;
    float RotateInput(const ::NRadEngine::NRadGame::SR14PlayerNavCI &, ::NRadEngine::NRadGame::CR14PlayerNavCS::ERotateDir) const;
    ::NRadEngine::NRadGame::EArm NewestAttachedHand(const ::NRadEngine::NRadGame::SR14PlayerNavCI &) const;
    ::NRadEngine::NRadGame::EArm OtherHand(::NRadEngine::NRadGame::EArm) const;
    void TouchControlAdjustWallPushOff(::NRadEngine::NRadGame::SR14PlayerNavCI &, unsigned __int64);
    void UpdateFloatingControllerPositions(::NRadEngine::NRadGame::SR14PlayerNavCI &, float);
    ::NRadEngine::C3Vector GetBodyRelativeHandVel(const ::NRadEngine::NRadGame::SR14PlayerNavCI &, ::NRadEngine::NRadGame::EArm, float) const;
    void DrainBattery(::NRadEngine::NRadGame::SR14PlayerNavCI &, float, unsigned int);
    void CalibrateTransform(::NRadEngine::NRadGame::SR14PlayerNavCI &, const ::NRadEngine::CTransfQ &);
    void CalibrateTransform(::NRadEngine::NRadGame::SR14PlayerNavCI &);
    void RecenterTransform(::NRadEngine::NRadGame::SR14PlayerNavCI &);
    ::NRadEngine::CTransfQS FinalTransformNoVR(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS FinalTransformNoVRRot(const ::NRadEngine::NRadGame::SR14PlayerNavCI &) const;
    ::NRadEngine::CTransfQS HeadOffsetTransform(const ::NRadEngine::NRadGame::SR14PlayerNavCI &) const;
    ::NRadEngine::CTransfQS HeadTransform(const ::NRadEngine::NRadGame::SR14PlayerNavCI &) const;
    unsigned int AttachedToStaticCollision(const ::NRadEngine::NRadGame::SR14PlayerNavCI &, ::NRadEngine::NRadGame::EArm) const;
    unsigned int AttachedToStaticCollision(const ::NRadEngine::NRadGame::SR14PlayerNavCI &) const;
public:
    unsigned int AttachedToStaticCollision(::NRadEngine::SCompactPoolHandle) const;
    unsigned int AttachedToStaticCollision(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
protected:
    unsigned int IsHoldingObject(const ::NRadEngine::NRadGame::SR14PlayerNavCI &, ::NRadEngine::NRadGame::EArm) const;
public:
    unsigned int IsHoldingObject(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
protected:
    unsigned int HoldingDynamicCollision(const ::NRadEngine::NRadGame::SR14PlayerNavCI &, ::NRadEngine::NRadGame::EArm) const;
public:
    unsigned int HoldingDynamicCollision(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
protected:
    void UpdateVRTransform(::NRadEngine::NRadGame::SR14PlayerNavCI &);
    void UpdateGhostHandsBlend(::NRadEngine::NRadGame::SR14PlayerNavCI &, float, float);
    void UpdateModels(::NRadEngine::NRadGame::SR14PlayerNavCI &, float, __int64);
    void EnableSmoothRotation(::NRadEngine::NRadGame::SR14PlayerNavCI &, unsigned int);
    void EnableSmoothRoll(::NRadEngine::NRadGame::SR14PlayerNavCI &, unsigned int);
    void DisableInputRotation(::NRadEngine::NRadGame::SR14PlayerNavCI &, unsigned int);
    unsigned int ShouldRotateHelmet(const ::NRadEngine::NRadGame::SR14PlayerNavCI &) const;
    unsigned int IsBoosting(const ::NRadEngine::NRadGame::SR14PlayerNavCI &) const;
    unsigned int IsBraking(const ::NRadEngine::NRadGame::SR14PlayerNavCI &) const;
    unsigned int IsLeftThrusting(const ::NRadEngine::NRadGame::SR14PlayerNavCI &) const;
    unsigned int IsRightThrusting(const ::NRadEngine::NRadGame::SR14PlayerNavCI &) const;
    unsigned int ResetHeld(const ::NRadEngine::NRadGame::SR14PlayerNavCI &) const;
    ::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger Danger(const ::NRadEngine::NRadGame::SR14PlayerNavCI &, ::NRadEngine::NRadGame::EArm) const;
    void UpdateDebugHistory(::NRadEngine::NRadGame::SR14PlayerNavCI &);
    unsigned int IsGenericGripAllowedOnBody(::NRadEngine::CPhBody *);
    void GenerateRealAnims(::NRadEngine::NRadGame::SR14PlayerNavCI &);
    void UpdateDeathRecord(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::ER14DamageType, ::NRadEngine::NRadGame::ER14DamageLimb, ::NRadEngine::CSymbol64);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static CSymbol64 Identity_() { return SR14PlayerNavCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PlayerNavCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14PlayerNavCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const MT *GetMT() const { return (const MT *)this; }
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14PlayerNavCS::MT *> &);
    ::NRadEngine::NRadGame::CR14PlayerNavCS * GetST();
    const ::NRadEngine::NRadGame::CR14PlayerNavCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14PlayerNavCS *> &);
    ::NRadEngine::NRadGame::CR14PlayerNavCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14PlayerNavCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14PlayerNavCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14PlayerNavCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14PlayerNavCD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PlayerNavCD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14PlayerNavCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14PlayerNavCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PlayerNavCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14PlayerNavCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14PlayerNavCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PlayerNavCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14PlayerNavCD, 0>::SaveLoadData(data, s); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp) const { return components.Enabled(hcomp); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp, EComponentEnableCategory category) const { return components.disabled[components.GetEntryIndex(hcomp)].False(category); }
    virtual void EnableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { EnableComponentT(components, hcomp, category); }
    virtual void DisableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { DisableComponentT(components, hcomp, category); }
    virtual void Enable() { EnableT(components); }
    virtual void Disable() { DisableT(components); }
    virtual void AllocatePooledComponents(SActor actor) { AllocatePooledComponentsT(components, actor); }
    virtual void FreePooledComponents(SActor actor) { FreePooledComponentsT(components, actor); }
    virtual void ResetActorGenerations() { ResetActorGenerationsT(components); }
    virtual void SaveLoadEnabledComponents(CGameSaveStream &s) { SaveLoadEnabledComponentsT(s, components); }
    virtual int SaveLoadComponent(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentT(s, components, compid); }
    virtual unsigned int FirstActorComponent(SActor actor, SComponentID &compid) const { return FirstActorComponentT(components, actor, compid); }
    virtual unsigned int NextActorComponent(SComponentID &compid) const { return NextActorComponentT(components, compid); }
    virtual SCompactPoolHandle Component(SComponentID id) const { if (id.componentname == kEmptySymbol) id.componentname = Identity(); return components.HandleFromOwner(id); }
    virtual SCompactPoolHandle Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
    virtual SCompactPoolHandle AnyComponent(SActor actor) const {
        SComponentID id(actor, kEmptySymbol);
        if (FirstActorComponentT(components, actor, id))
            return components.HandleFromOwner(id);
        return SCompactPoolHandle();
    }
    virtual SCompactPoolHandle AnyEnabledComponent(SActor actor) const {
        SComponentID compid(actor, kEmptySymbol);
        if (FirstActorComponentT(components, actor, compid) && Enabled(Component(actor, compid.componentname)))
            return components.HandleFromOwner(compid);
        while (NextActorComponentT(components, compid)) {
            if (Enabled(Component(actor, compid.componentname)))
                return components.HandleFromOwner(compid);
        }
        return SCompactPoolHandle();
    }
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle handle) const { return SComponentGUID(gamespace->LevelName(), components.Owner(handle)); }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual ::NRadEngine::SActor ComponentOwner(::NRadEngine::SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14PlayerNavCD>(*(CTableXT<SR14PlayerNavCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14PlayerNavCD>(*(CTableXT<SR14PlayerNavCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PlayerNavCD::SProperties> * p) { datatable = p; }
    CR14PlayerNavCS(const ::NRadEngine::CComponentSystemInit &);
    virtual int Initialize();
    virtual int Finalize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    virtual void OnEnabledBeforeComponents();
    virtual void OnDisabledAfterComponents();
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    void RegisterPhysicsConstraintUpdateExclusive();
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    void UpdateBeginFrame();
    void UpdateBeforeRaycasts();
    void UpdateAfterRaycasts();
    void UpdateCursorRaycasts();
    void UpdateAfterPlayerPhysics();
    virtual void OnGamespaceUnload(::NRadEngine::CncaGameSpace *);
    virtual void OnGamespaceDisabled(::NRadEngine::CncaGameSpace *);
    void SetVelocity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void AddExternalForce(::NRadEngine::SCompactPoolHandle, ::NRadEngine::SActor, ::NRadEngine::C3Vector, float, float, float);
    void DeferredAddExternalForce(SCompactPoolHandle a1, SActor a2, C3Vector a3, float a4, float a5, float a6) { CDeferredMethodQueue::SFunctor6<void, CR14PlayerNavCS, SCompactPoolHandle, SActor, C3Vector, float, float, float>::QueueMethod(__MethodQueue(), this, &CR14PlayerNavCS::AddExternalForce, a1, a2, a3, a4, a5, a6); }
    void RemoveExternalForce(::NRadEngine::SCompactPoolHandle, ::NRadEngine::SActor);
    void DeferredRemoveExternalForce(SCompactPoolHandle hpool, SActor actor) {
        CDeferredMethodQueue::SFunctor2<void,CR14PlayerNavCS,SCompactPoolHandle,SActor>::QueueMethod(__MethodQueue(), this, &CR14PlayerNavCS::RemoveExternalForce, hpool, actor);
    }
    void UpdateExternalForce(::NRadEngine::SCompactPoolHandle, ::NRadEngine::SActor, ::NRadEngine::C3Vector, float, float, float);
    void DeferredUpdateExternalForce(SCompactPoolHandle a1, SActor a2, C3Vector a3, float a4, float a5, float a6) { CDeferredMethodQueue::SFunctor6<void, CR14PlayerNavCS, SCompactPoolHandle, SActor, C3Vector, float, float, float>::QueueMethod(__MethodQueue(), this, &CR14PlayerNavCS::UpdateExternalForce, a1, a2, a3, a4, a5, a6); }
    void ClearExternalForces(::NRadEngine::SCompactPoolHandle);
    void OverrideRefVelocity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, ::NRadEngine::C3Vector);
    float Priority(::NRadEngine::SCompactPoolHandle) const;
    void KillPlayer(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::ER14DamageType, ::NRadEngine::NRadGame::ER14DamageLimb, ::NRadEngine::CSymbol64);
    unsigned int KilledThisFrame(::NRadEngine::SCompactPoolHandle) const;
    void ResetPlayer(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CTransfQ);
    void RecalibrateVR(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
    void RecalibrateVR(::NRadEngine::SCompactPoolHandle);
    void ForceReleaseHeldObject(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, unsigned int);
    void ForceReleaseHeldObjects(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int IsDying(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::SActor PlayerActor(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS HelmetTransform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS VRTransform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS Transform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS FinalTransform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS FinalDebugTransform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ FinalTransformLevelSpace(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CncaGameSpace::MT *) const;
    ::NRadEngine::CTransfQS FinalLeftHandTransform(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    ::NRadEngine::CTransfQS FinalRightHandTransform(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    ::NRadEngine::CTransfQS FinalLeftHandPrevTransform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS FinalRightHandPrevTransform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS FinalLeftIndexFingerTransform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS FinalRightIndexFingerTransform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector FinalLeftIndexFingerTip(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector FinalRightIndexFingerTip(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS FinalHandTransform(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQS &) const;
    ::NRadEngine::CTransfQS FinalHandTransform(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, unsigned int) const;
    ::NRadEngine::CTransfQS FinalHandTransformImmediate(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CTransfQS FinalHandTransformImmediate(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQS &) const;
    ::NRadEngine::CTransfQS FinalLeftHandTransformImmediate(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS FinalRightHandTransformImmediate(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::C3Vector & Velocity(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::C3Vector & ReferenceVelocity(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CPhBody * GetBodyHandIsHoldingOnto(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    unsigned int PalmCollides(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CPhTarget PalmBody(::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CTransfQ GrabOffset(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CTransfQ LatestGrabbedObjectToHandTransform(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::C3Vector LatestGrabbedObjectAttachToHandWorld(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CQuaternion LatestGrabbedObjectAttachToHandWorldRotation(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    void AddGrabOffset(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::SR14GrabOffset &);
    void RemoveGrabOffset(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::SR14GrabOffset &);
    void RemoveAllGrabOffsets(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm);
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14LinearPositionConstraintCS> SocketDynamicLinearPositionConstraint(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14OrientationConstraintCS> SocketDynamicOrientationConstraint(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::C3Vector HandVelWorld(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, float, unsigned int) const;
    ::NRadEngine::C3Vector HandAngVelWorld(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, float, unsigned int) const;
    ::NRadEngine::C3Vector HandVel(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, float, unsigned int) const;
    ::NRadEngine::C3Vector HandAngVel(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, float, unsigned int) const;
    ::NRadEngine::C3Vector HandPalmDirWorld(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::C3Vector HandThumbDirWorld(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::C3Vector HandFingerDirWorld(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::C3Vector HandPosWorld(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CPhTarget DriverBodyTarget(::NRadEngine::SCompactPoolHandle) const;
    unsigned int CanMoveBody(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CPhBody &) const;
    unsigned int IsHoldingActor(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, ::NRadEngine::CSymbol64, ::NRadEngine::CncaGameSpace::MT *) const;
    unsigned int IsHoldingActor(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, ::NRadEngine::SActorGUID) const;
    unsigned int IsHoldingBody(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, ::NRadEngine::CPhId) const;
    ::NRadEngine::NRadGame::EArm IsHoldingBody(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CPhId) const;
    unsigned int IsHoldingAnyObject(::NRadEngine::SCompactPoolHandle) const;
    unsigned int IsHoldingAnyObject(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::NRadGame::SGrabAttachInfo HeldGrabAttachInfo(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    unsigned int CanGrabObject(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm);
    template <__int64 N0> struct SForceGrabBodyIds {
        ::NRadEngine::CPhId ids[N0];
        SForceGrabBodyIds() { ::NRadEngine::CMemory::Fill(this, 0xff, sizeof(*this)); }
        SForceGrabBodyIds(const ::NRadEngine::CPhId (&a)[N0]) { ::NRadEngine::CMemory::Copy(this, a, sizeof(*this)); }
    };
    unsigned int ForceGrab(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, ::NRadEngine::CPhId, unsigned int);
    unsigned int ForceGrab(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, ::NRadEngine::NRadGame::EGrabTarget, unsigned int);
    void RefreshGrab(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm);
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> HoldableObject(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    const ::NRadEngine::NRadGame::CR14HandController & HandController(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::NRadGame::CR14HandController & HandControllerST(::NRadEngine::SCompactPoolHandle);
    void DeferredSpawnHusk(::NRadEngine::SCompactPoolHandle h) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor1<void, CR14PlayerNavCS, ::NRadEngine::SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14PlayerNavCS::SpawnHusk, h);
    }
    void DeferredForceReleaseHeldObjects(SCompactPoolHandle h, unsigned int forced)
    {
        CDeferredMethodQueue::SFunctor2<void, CR14PlayerNavCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14PlayerNavCS::ForceReleaseHeldObjects, h, forced);
    }
    void EnableFeature(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::ER14PlayerFeature, ::NRadEngine::NRadGame::ER14PlayerDisableCategory, unsigned int);
    unsigned int FeatureEnabled(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::ER14PlayerFeature) const;
    ::NRadEngine::NRadGame::ER14DamageType LastDeathReason(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::NRadGame::ER14DamageLimb LastDeathLimb(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Boosting(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Braking(::NRadEngine::SCompactPoolHandle) const;
    unsigned int LeftThrusting(::NRadEngine::SCompactPoolHandle) const;
    unsigned int RightThrusting(::NRadEngine::SCompactPoolHandle) const;
    virtual void Translate(const ::NRadEngine::C3Vector &);
    virtual void Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
    void RotatePlayer(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CQuaternion, unsigned int);
    unsigned int EventCB(const ::NRadEngine::SComponentEvent &);
    void SetCursorPosOffset(::NRadEngine::SCompactPoolHandle, float);
    void SetClampMaxSpeed(::NRadEngine::SCompactPoolHandle, float);
    const ::NRadEngine::C3Vector & CursorPos(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::C3Vector & CursorPosOffset(::NRadEngine::SCompactPoolHandle) const;
    float CursorPosDistance(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::SListenerHandle * ListenerHandle(::NRadEngine::SCompactPoolHandle);
    ::NRadEngine::SListenerLocatorHandle * ListenerLocatorHandle(::NRadEngine::SCompactPoolHandle);
    unsigned int HoldingWall(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::CSphere & BoundingSphere(::NRadEngine::SCompactPoolHandle) const;
    void SetInvulnerable(::NRadEngine::SCompactPoolHandle, unsigned int);
    void AttachToArmJoint(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CNode3D *, ::NRadEngine::CSymbol64, unsigned int);
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> ClosestIntersect(const ::NRadEngine::CRay &, float &) const;
    const ::NRadEngine::NRadGame::SR14DeathRecord & DeathRecord(::NRadEngine::SCompactPoolHandle) const;
    void SpawnHusk(::NRadEngine::SCompactPoolHandle);
    void DeferredSetVelocity(SCompactPoolHandle h, C3Vector velocity)
    {
        CDeferredMethodQueue::SFunctor2<void, CR14PlayerNavCS, SCompactPoolHandle, C3Vector>::QueueMethod(__MethodQueue(), this, &CR14PlayerNavCS::SetVelocity, h, velocity);
    }
    void EnableOutline(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredEnableOutline(::NRadEngine::SCompactPoolHandle, unsigned int);
    void EnableCamera(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredEnableCamera(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int CameraEnabled(::NRadEngine::SCompactPoolHandle) const;
    static void InitializeTweaks();
    static void OverrideTweaks(const ::NRadEngine::NRadGame::SR14MovementSettings &);
    static void OverrideMovementControls(unsigned int, unsigned int, unsigned int);
    static void IronManMultipliers(::NRadEngine::NRadGame::SR14IronmanMultipliers &);
    static void SetIronManMultipliers(const ::NRadEngine::NRadGame::SR14IronmanMultipliers &);
    static void SetSmoothRotationNoAccel(unsigned int);
    static void SetSmoothRotationSpeed(float);
    void DeferredKillPlayer(SCompactPoolHandle hpool, ER14DamageType damagetype, ER14DamageLimb limb, CSymbol64 gs_) {
        CDeferredMethodQueue::SFunctor4<void,CR14PlayerNavCS,SCompactPoolHandle,ER14DamageType,ER14DamageLimb,CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14PlayerNavCS::KillPlayer, hpool, damagetype, limb, gs_);
    }
    void DeferredResetPlayer(SCompactPoolHandle hpool, CTransfQ xf) {
        CDeferredMethodQueue::SFunctor2<void, CR14PlayerNavCS, SCompactPoolHandle, CTransfQ>::QueueMethod(__MethodQueue(), this, &CR14PlayerNavCS::ResetPlayer, hpool, xf);
    }
    void DeferredForceReleaseHeldObject(SCompactPoolHandle h, EArm arm, unsigned int forced)
    {
        CDeferredMethodQueue::SFunctor3<void, CR14PlayerNavCS, SCompactPoolHandle, EArm, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14PlayerNavCS::ForceReleaseHeldObject, h, arm, forced);
    }
    void DeferredSetClampMaxSpeed(SCompactPoolHandle a0, float a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14PlayerNavCS, SCompactPoolHandle, float>::QueueMethod(__MethodQueue(), this, &CR14PlayerNavCS::SetClampMaxSpeed, a0, a1);
    }
    CFuture<unsigned int> DeferredForceGrab(SCompactPoolHandle component, NRadGame::EArm value, CPhId value2, unsigned int value3) {
        return CDeferredMethodQueue::SFunctor4<unsigned int,NRadGame::CR14PlayerNavCS,SCompactPoolHandle,NRadGame::EArm,CPhId,unsigned int>::QueueMethod(__MethodQueue(), this, &NRadGame::CR14PlayerNavCS::ForceGrab, component, value, value2, value3);
    }
    ::NRadEngine::CFuture<unsigned int> DeferredForceGrab(::NRadEngine::SCompactPoolHandle a1, ::NRadEngine::NRadGame::EArm a2, ::NRadEngine::NRadGame::EGrabTarget a3, unsigned int a4)
    {
        return ::NRadEngine::CDeferredMethodQueue::SFunctor4<unsigned int, ::NRadEngine::NRadGame::CR14PlayerNavCS, ::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, ::NRadEngine::NRadGame::EGrabTarget, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14PlayerNavCS::ForceGrab, a1, a2, a3, a4);
    }
    void DeferredRefreshGrab(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm);
    void DeferredEnableFeature(SCompactPoolHandle h, ER14PlayerFeature feature, ER14PlayerDisableCategory category, unsigned int enable)
    {
        CDeferredMethodQueue::SFunctor4<void, CR14PlayerNavCS, SCompactPoolHandle, ER14PlayerFeature, ER14PlayerDisableCategory, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14PlayerNavCS::EnableFeature, h, feature, category, enable);
    }
    void DeferredSetCursorPosOffset(::NRadEngine::SCompactPoolHandle, float);
    void DeferredRotatePlayer(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CQuaternion, unsigned int);
    void DeferredSetInvulnerable(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredAttachToArmJoint(SCompactPoolHandle h, CNode3D * node, CSymbol64 joint, unsigned int value) {
        CDeferredMethodQueue::SFunctor4<void,CR14PlayerNavCS,SCompactPoolHandle,CNode3D *,CSymbol64,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14PlayerNavCS::AttachToArmJoint, h, node, joint, value);
    }
    void DeferredOverrideRefVelocity(SCompactPoolHandle a0, EArm a1, C3Vector a2) {
        CDeferredMethodQueue::SFunctor3<void, CR14PlayerNavCS, SCompactPoolHandle, EArm, C3Vector>::QueueMethod(__MethodQueue(), this, &CR14PlayerNavCS::OverrideRefVelocity, a0, a1, a2);
    }
    void EmitKilled(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Killed"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitHuskSpawned(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_HuskSpawned"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitTouchedInactiveCyst(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_TouchedInactiveCyst"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitTouchedInactiveCreep(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_TouchedInactiveCreep"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitTouchedActiveCyst(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_TouchedActiveCyst"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitTouchedActiveCreep(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_TouchedActiveCreep"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitBoostOn(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_BoostOn"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitBoostOff(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_BoostOff"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitBoostFailed(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_BoostFailed"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitTeleported(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Teleported"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitForceReleaseLeft(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_ForceReleaseLeft"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitForceReleaseRight(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_ForceReleaseRight"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    template <__int64 N0> ::NRadEngine::CFuture<unsigned int> DeferredForceGrab(::NRadEngine::SCompactPoolHandle hcomp, ::NRadEngine::NRadGame::EArm arm, SForceGrabBodyIds<N0> bodies, unsigned int a4) {
        return ::NRadEngine::CDeferredMethodQueue::SFunctor4<unsigned int, ::NRadEngine::NRadGame::CR14PlayerNavCS, ::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, SForceGrabBodyIds<N0>, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14PlayerNavCS::template ForceGrab<N0>, hcomp, arm, bodies, a4);
    }
    template <__int64 N0> unsigned int ForceGrab(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, ::NRadEngine::CPhId [N0], unsigned int);
    template <__int64 N0> unsigned int ForceGrab(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, SForceGrabBodyIds<N0>, unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerNavCS) == 304, "sizeof NRadEngine::NRadGame::CR14PlayerNavCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerNavCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14PlayerNavCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerNavCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14PlayerNavCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerNavCS, eventcbid) == 288, "offsetof NRadEngine::NRadGame::CR14PlayerNavCS::eventcbid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PlayerNavCS, loader) == 296, "offsetof NRadEngine::NRadGame::CR14PlayerNavCS::loader");
struct NRadEngine::NRadGame::CR14PlayerNavCS::MT : public ::NRadEngine::NRadGame::CR14PlayerNavCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14PlayerNavCS::MT) == 304, "sizeof NRadEngine::NRadGame::CR14PlayerNavCS::MT");
namespace NRadEngine { namespace NRadGame {
inline SActor CR14PlayerNavCS::PlayerActor(SCompactPoolHandle hcomp) const { return components.Get(hcomp).playeractor; }
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14PlayerFeatureState::Enabled() const { return disabled.False(NRadGame::eR14PDCAllFlags); }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14PlayerNavCI::DebugCamOn() const { return ciflags.True(1); }
}}

namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline void SR14PlayerNavCI::SetRefVelOverrided(unsigned int on) { ciflags.SetTo(0x10000, on); }
}}

#include "game/r14/r14components/r14playershareddata.h"
namespace NRadEngine { namespace NRadGame {
inline SR14IronmanMultipliers::SR14IronmanMultipliers()
{
    singlehandmaxvel[1] = 1.0f;
    singlehandmaxvel[0] = 1.0f;
    doublehandmaxvel[1] = 1.0f;
    doublehandmaxvel[0] = 1.0f;
    accel[1] = 1.0f;
    accel[0] = 1.0f;
}
inline CTransfQ CR14PlayerNavCS::FinalTransformLevelSpace(SCompactPoolHandle hpool, CncaGameSpace::MT *gs) const
{
    CTransfQS finaltransform = FinalTransform(hpool);
    CTransfQ worldxf(finaltransform.T(), finaltransform.R(), 1.0f);
    CTransfQ worldtolevel(C3Vector(0.0f), CQuaternion(), 1.0f);
    gs->ComputeWorldToLevel(worldtolevel);
    return CTransfQ::Combine(worldxf, worldtolevel);
}
inline unsigned int CR14PlayerNavCS::AttachedToStaticCollision(const SR14PlayerNavCI &ci, EArm arm) const { RAD_ASSERT(arm < eArmCount); return AttachedToCollision(ci, arm) && !HoldingDynamicCollision(ci, arm); }
inline unsigned int CR14PlayerNavCS::AttachedToStaticCollision(const SR14PlayerNavCI &ci) const { return AttachedToStaticCollision(ci, eLeftArm) || AttachedToStaticCollision(ci, eRightArm); }
inline unsigned int CR14PlayerNavCS::ReleaseWallButtonHeld(const SR14PlayerNavCI &ci) const {
    const SCompactPoolHandle hpool = Component(ci.playeractor, kEmptySymbol);
    return FeatureEnabled(hpool, eR14PCFDetach) && Digital(ci, ci.inputs.releasewall);
}
}}

namespace NRadEngine { namespace NRadGame {
template <__int64 N0> unsigned int CR14PlayerNavCS::ForceGrab(::NRadEngine::SCompactPoolHandle hcomp, ::NRadEngine::NRadGame::EArm arm, ::NRadEngine::CPhId bodies[N0], unsigned int a4) {
    for (unsigned __int64 i = 0; i < N0; ++i) {
        if (bodies[i] != 0xffffffff && ForceGrab(hcomp, arm, bodies[i], a4))
            return 1;
    }
    return 0;
}
template <__int64 N0> unsigned int CR14PlayerNavCS::ForceGrab(::NRadEngine::SCompactPoolHandle hcomp, ::NRadEngine::NRadGame::EArm arm, SForceGrabBodyIds<N0> bodies, unsigned int a4) {
    return ForceGrab<N0>(hcomp, arm, bodies.ids, a4);
}
}}
namespace NRadEngine { namespace NRadGame {

}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14PlayerNavCS::AttachedToStaticCollision(::NRadEngine::SCompactPoolHandle hcomp, ::NRadEngine::NRadGame::EArm arm) const {
    const ::NRadEngine::NRadGame::SR14PlayerNavCI &ci = components.Get(hcomp);
    return AttachedToStaticCollision(ci, arm);
}
}}

namespace NRadEngine {
namespace NRadGame {

inline EArm CR14PlayerNavCS::IsHoldingBody(SCompactPoolHandle hpool, CPhId bodyid) const
{
    for (unsigned int armidx = 0; armidx < 2; ++armidx) {
        EArm arm = (EArm)armidx;
        if (IsHoldingBody(hpool, arm, bodyid)) {
            return arm;
        }
    }
    return (EArm)-1;
}

}
}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14PlayerNavCS::LeftThrusting(SCompactPoolHandle h) const { return IsLeftThrusting(components.Get(h)); }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14PlayerNavCS::RightThrusting(SCompactPoolHandle h) const { return IsRightThrusting(components.Get(h)); }
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14PlayerNavCI::BrakeActive() const { return ciflags.True(0x8); }
inline void SR14PlayerNavCI::SetBrakeActive(unsigned int on) { ciflags.SetTo(0x8, on); }
inline unsigned int SR14PlayerNavCI::UseFixedRate() const { return ciflags.True(0x10); }
inline void SR14PlayerNavCI::SetUseFixedRate(unsigned int on) { ciflags.SetTo(0x10, on); }
inline void SR14PlayerNavCI::SetThrusterActive(unsigned int on) { ciflags.SetTo(0x20, on); }
inline unsigned int SR14PlayerNavCI::SmoothRotation() const { return ciflags.True(0x40); }
inline unsigned int SR14PlayerNavCI::Recentering() const { return ciflags.True(0x40000); }
inline unsigned int SR14PlayerNavCI::BrakeRequested() const { return ciflags.True(0x100000); }
inline void SR14PlayerNavCI::SetBrakeRequested(unsigned int on) { ciflags.SetTo(0x100000, on); }
inline unsigned int CR14PlayerNavCS::FeatureEnabled(SCompactPoolHandle h, ER14PlayerFeature feature) const { RAD_ASSERT(feature < eR14PCFCount); return components.Get(h).featurestates[feature].Enabled(); }
}}
#include "engine/libs/input/data/sinputdata.h"

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14PlayerNavCS::IsDying(SCompactPoolHandle h) const { return components.Get(h).Dying(); }
inline const SR14DeathRecord & CR14PlayerNavCS::DeathRecord(SCompactPoolHandle h) const { return components.Get(h).deathrecord; }
inline const C3Vector & CR14PlayerNavCS::Velocity(SCompactPoolHandle h) const { return components.Get(h).velocity; }
inline EArm CR14PlayerNavCS::OtherHand(EArm arm) const { RAD_ASSERT(arm < eArmCount); return static_cast<EArm>(1 - arm); }
inline void CR14PlayerNavCS::EnableSmoothRotation(SR14PlayerNavCI &ci, unsigned int on) { ci.SetSmoothRotation(on); }
inline void CR14PlayerNavCS::EnableSmoothRoll(SR14PlayerNavCI &ci, unsigned int on) { ci.SetSmoothRoll(on); }
inline CTransfQS CR14PlayerNavCS::Transform(SCompactPoolHandle h) const { return components.Get(h).transform; }
inline void CR14PlayerNavCS::DeferredRotatePlayer(SCompactPoolHandle h, CQuaternion delta, unsigned int a2)
{
    CDeferredMethodQueue::SFunctor3<void, CR14PlayerNavCS, SCompactPoolHandle, CQuaternion, unsigned int>::QueueMethod(GameSpaceMT()->MethodQueue(), this, &CR14PlayerNavCS::RotatePlayer, h, delta, a2);
}
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14PlayerNavCS::Boosting(SCompactPoolHandle h) const { return IsBoosting(components.Get(h)); }
inline unsigned int CR14PlayerNavCS::Braking(SCompactPoolHandle h) const { return IsBraking(components.Get(h)); }
}}
namespace NRadEngine { namespace NRadGame {
inline const CR14HandController &CR14PlayerNavCS::HandController(SCompactPoolHandle hcomp) const {
    RAD_ASSERT(components.Get(hcomp).handcontroller != nullptr);
    return *components.Get(hcomp).handcontroller;
}
}}
namespace NRadEngine { namespace NRadGame { inline CR14HandController &CR14PlayerNavCS::HandControllerST(SCompactPoolHandle hcomp) { RAD_ASSERT(components.Get(hcomp).handcontroller != nullptr); return *components.Get(hcomp).handcontroller; } }}

namespace NRadEngine { namespace NRadGame { inline CR14PlayerNavCS *CR14PlayerNavCS::GetST() { return GetSTInternal<CR14PlayerNavCS>(); } }}

namespace NRadEngine { namespace NRadGame { inline SListenerHandle *CR14PlayerNavCS::ListenerHandle(SCompactPoolHandle hcomp) { return components.Get(hcomp).listenerhandle; }
inline SListenerLocatorHandle *CR14PlayerNavCS::ListenerLocatorHandle(SCompactPoolHandle hcomp) { return components.Get(hcomp).listenerlocatorhandle; } }}

namespace NRadEngine {
inline void NRadGame::SR14PlayerFeatureState::Enable(ER14PlayerDisableCategory category, unsigned int on) { disabled.SetTo(category, !on); }
}

namespace NRadEngine { namespace NRadGame {
inline const C3Vector &CR14PlayerNavCS::CursorPos(SCompactPoolHandle component) const { return components.Get(component).cursorpos; }
inline CR14PlayerNavCS *CR14PlayerNavCS::UnsafeGetST() { return this; }
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14PlayerNavCS::AttachedToStaticCollision(SCompactPoolHandle hcomp) const {
    const SR14PlayerNavCI &ci = components.Get(hcomp);
    return AttachedToStaticCollision(ci);
}
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14PlayerNavCS::HoldingWall(SCompactPoolHandle h) const {
    const SR14PlayerNavCI &ci = components.Get(h);
    return ci.playerstate == SR14PlayerNavCI::eHoldingWall || ci.playerstate == SR14PlayerNavCI::eHoldingWallLunging;
}
}}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "game/r14/r14utils/cr14damagetypes.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/sactor.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
} }
namespace NRadEngine { namespace NRadGame {
inline ER14DamageType CR14PlayerNavCS::LastDeathReason(SCompactPoolHandle component) const { return components.Get(component).deathrecord.reason; }
inline ER14DamageLimb CR14PlayerNavCS::LastDeathLimb(SCompactPoolHandle component) const { return components.Get(component).deathrecord.limb; }
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "engine/libs/numerics/ctransf.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/cinputcs.h"
namespace NRadEngine { namespace NRadGame {
inline float CR14PlayerNavCS::CursorPosDistance(SCompactPoolHandle hpool) const { return components.Get(hpool).cursoroffsetdistance; }
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14PlayerNavCI::SSyncGrabBlendOutData::SSyncGrabBlendOutData() : blendouttime(0.0f) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14PlayerNavCD::SProperties::ComponentType() { return RAD_SYM("R14PlayerNav"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14PlayerNavCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14PlayerNavCD::SProperties::ComponentType(); }
inline unsigned int NRadEngine::NRadGame::SR14PlayerNavCI::BigChinRaising() const { return ciflags.True(2048); }
inline unsigned int NRadEngine::NRadGame::SR14PlayerNavCI::BoostActive() const { return ciflags.True(16384); }
inline unsigned int NRadEngine::NRadGame::SR14PlayerNavCI::BoostRequested() const { return ciflags.True(524288); }
inline unsigned int NRadEngine::NRadGame::SR14PlayerNavCI::CameraDisabled() const { return ciflags.True(4194304); }
inline unsigned int NRadEngine::NRadGame::SR14PlayerNavCI::ComplexRotateActive() const { return ciflags.True(4); }
inline unsigned int NRadEngine::NRadGame::SR14PlayerNavCI::DisableInputRotation() const { return ciflags.True(512); }
inline unsigned int NRadEngine::NRadGame::SR14PlayerNavCI::Dying() const { return ciflags.True(8192); }
inline unsigned int NRadEngine::NRadGame::SR14PlayerNavCI::EnablingAfterLoad() const { return ciflags.True(2097152); }
inline unsigned int NRadEngine::NRadGame::SR14PlayerNavCI::Invulnerable() const { return ciflags.True(4096); }
inline unsigned int NRadEngine::NRadGame::SR14PlayerNavCI::KilledThisFrame() const { return ciflags.True(2); }
inline unsigned int NRadEngine::NRadGame::SR14PlayerNavCI::RecenterRequested() const { return ciflags.True(131072); }
inline unsigned int NRadEngine::NRadGame::SR14PlayerNavCI::RefVelOverrided() const { return ciflags.True(65536); }
inline void NRadEngine::NRadGame::SR14PlayerNavCI::SetBigChinRaising(unsigned int a0) { ciflags.SetTo(2048, a0); }
inline void NRadEngine::NRadGame::SR14PlayerNavCI::SetBoostActive(unsigned int a0) { ciflags.SetTo(16384, a0); }
inline void NRadEngine::NRadGame::SR14PlayerNavCI::SetBoostRequested(unsigned int a0) { ciflags.SetTo(524288, a0); }
inline void NRadEngine::NRadGame::SR14PlayerNavCI::SetCameraDisabled(unsigned int a0) { ciflags.SetTo(4194304, a0); }
inline void NRadEngine::NRadGame::SR14PlayerNavCI::SetComplexRotateActive(unsigned int a0) { ciflags.SetTo(4, a0); }
inline void NRadEngine::NRadGame::SR14PlayerNavCI::SetDebugCamOn(unsigned int a0) { ciflags.SetTo(1, a0); }
inline void NRadEngine::NRadGame::SR14PlayerNavCI::SetDying(unsigned int a0) { ciflags.SetTo(8192, a0); }
inline void NRadEngine::NRadGame::SR14PlayerNavCI::SetEnablingAfterLoad(unsigned int a0) { ciflags.SetTo(2097152, a0); }
inline void NRadEngine::NRadGame::SR14PlayerNavCI::SetHeadRotateActive(unsigned int a0) { ciflags.SetTo(1024, a0); }
inline void NRadEngine::NRadGame::SR14PlayerNavCI::SetInvulnerable(unsigned int a0) { ciflags.SetTo(4096, a0); }
inline void NRadEngine::NRadGame::SR14PlayerNavCI::SetKilledThisFrame(unsigned int a0) { ciflags.SetTo(2, a0); }
inline void NRadEngine::NRadGame::SR14PlayerNavCI::SetRecenterRequested(unsigned int a0) { ciflags.SetTo(131072, a0); }
inline void NRadEngine::NRadGame::SR14PlayerNavCI::SetRecentering(unsigned int a0) { ciflags.SetTo(262144, a0); }
inline void NRadEngine::NRadGame::SR14PlayerNavCI::SetSmoothRoll(unsigned int a0) { ciflags.SetTo(256, a0); }
inline void NRadEngine::NRadGame::SR14PlayerNavCI::SetSmoothRotation(unsigned int a0) { ciflags.SetTo(64, a0); }
inline void NRadEngine::NRadGame::SR14PlayerNavCI::SetSmoothRotationNoAccel(unsigned int a0) { ciflags.SetTo(128, a0); }
inline unsigned int NRadEngine::NRadGame::SR14PlayerNavCI::SmoothRoll() const { return ciflags.True(256); }
inline unsigned int NRadEngine::NRadGame::SR14PlayerNavCI::ThrusterActive() const { return ciflags.True(32); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
