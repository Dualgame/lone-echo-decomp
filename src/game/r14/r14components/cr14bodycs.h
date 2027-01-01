#pragma once

#include "engine/libs/animation/canimphysics.h"
#include "engine/libs/animation/cblendertransf.h"
#include "engine/libs/animation/clinearblend.h"
#include "engine/libs/animation/data/canimpose.h"
#include "engine/libs/animation/data/sanimiddata.h"
#include "engine/libs/animation/splayanimspec.h"
#include "engine/libs/components/canimtreetarget.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/clinearramp.h"
#include "engine/libs/numerics/cneuralnet.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/cspring.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CLinearBlend; }
namespace NRadEngine { template <class T0> class CLinearRamp; }
namespace NRadEngine { namespace NRadGame { class CBodyAnimBlender; }}
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { namespace NRadGame { class CBodyIKBlender; }}
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { namespace NRadGame { class CR14HandAnimatorCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14BodyCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CAnimSetResource; }
namespace NRadEngine { struct CAnimData; }
namespace NRadEngine { struct SAnimIdData; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CAnimPose; }
namespace NRadEngine { namespace NRadGame { struct SR14BodyJoint; }}
namespace NRadEngine { namespace NRadGame { struct SR14BodyConstraintPoses; }}
namespace NRadEngine { class CSpringQ; }
namespace NRadEngine { namespace NRadGame { enum EArm : unsigned int; } }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { namespace NRadGame { struct SR14GripSurfaceEstimate; }}
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14BodyCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { struct STransitionParms; }
namespace NRadEngine { class CNode3D; }
namespace NRadEngine { namespace NRadGame {
struct SR14BodyConstraintPoses {
public:
    ::NRadEngine::CAnimPose bindpose;
    ::NRadEngine::CTempAnimPose minpitchpose;
    ::NRadEngine::CTempAnimPose maxpitchpose;
    ::NRadEngine::CTempAnimPose minyawpose;
    ::NRadEngine::CTempAnimPose maxyawpose;
    ::NRadEngine::CTempAnimPose minrollpose;
    ::NRadEngine::CTempAnimPose maxrollpose;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14BodyConstraintPoses) == 1680, "sizeof NRadEngine::NRadGame::SR14BodyConstraintPoses");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyConstraintPoses, bindpose) == 0, "offsetof NRadEngine::NRadGame::SR14BodyConstraintPoses::bindpose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyConstraintPoses, minpitchpose) == 240, "offsetof NRadEngine::NRadGame::SR14BodyConstraintPoses::minpitchpose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyConstraintPoses, maxpitchpose) == 480, "offsetof NRadEngine::NRadGame::SR14BodyConstraintPoses::maxpitchpose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyConstraintPoses, minyawpose) == 720, "offsetof NRadEngine::NRadGame::SR14BodyConstraintPoses::minyawpose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyConstraintPoses, maxyawpose) == 960, "offsetof NRadEngine::NRadGame::SR14BodyConstraintPoses::maxyawpose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyConstraintPoses, minrollpose) == 1200, "offsetof NRadEngine::NRadGame::SR14BodyConstraintPoses::minrollpose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyConstraintPoses, maxrollpose) == 1440, "offsetof NRadEngine::NRadGame::SR14BodyConstraintPoses::maxrollpose");
namespace NRadEngine { namespace NRadGame {
enum ER14BodyJoint : int { eNeck2 = 0, eNeck1 = 1, eSpine3 = 2, eSpine2 = 3, eSpine1 = 4, ePelvis1 = 5, ePelvis2 = 6, eLeftLeg1 = 7, eLeftLeg2 = 8, eLeftFoot1 = 9, eRightLeg1 = 10, eRightLeg2 = 11, eRightFoot1 = 12, eNumJoints = 13 };
}}
namespace NRadEngine { namespace NRadGame {
struct SR14BodyJoint {
public:
    ::NRadEngine::CSpringQ spring;
    ::NRadEngine::CQuaternion prevworldrot;
    ::NRadEngine::C3Vector prevparentworldpos;
    int parentidx;
    int idx;
    int childidx;
    int childbidx;
    unsigned int framedelay;
    float height;
    float smoothtime;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::C3Vector fixupaxis;
    ::NRadEngine::CQuaternion bindrot;
    ::NRadEngine::CQuaternion minpitch;
    ::NRadEngine::CQuaternion maxdeltapitch;
    ::NRadEngine::C3Vector pitchaxis;
    ::NRadEngine::CQuaternion minyaw;
    ::NRadEngine::CQuaternion maxdeltayaw;
    ::NRadEngine::C3Vector yawaxis;
    ::NRadEngine::CQuaternion minroll;
    ::NRadEngine::CQuaternion maxdeltaroll;
    ::NRadEngine::C3Vector rollaxis;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14BodyJoint) == 272, "sizeof NRadEngine::NRadGame::SR14BodyJoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, spring) == 0, "offsetof NRadEngine::NRadGame::SR14BodyJoint::spring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, prevworldrot) == 52, "offsetof NRadEngine::NRadGame::SR14BodyJoint::prevworldrot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, prevparentworldpos) == 68, "offsetof NRadEngine::NRadGame::SR14BodyJoint::prevparentworldpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, parentidx) == 80, "offsetof NRadEngine::NRadGame::SR14BodyJoint::parentidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, idx) == 84, "offsetof NRadEngine::NRadGame::SR14BodyJoint::idx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, childidx) == 88, "offsetof NRadEngine::NRadGame::SR14BodyJoint::childidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, childbidx) == 92, "offsetof NRadEngine::NRadGame::SR14BodyJoint::childbidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, framedelay) == 96, "offsetof NRadEngine::NRadGame::SR14BodyJoint::framedelay");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, height) == 100, "offsetof NRadEngine::NRadGame::SR14BodyJoint::height");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, smoothtime) == 104, "offsetof NRadEngine::NRadGame::SR14BodyJoint::smoothtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, flags) == 108, "offsetof NRadEngine::NRadGame::SR14BodyJoint::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, fixupaxis) == 112, "offsetof NRadEngine::NRadGame::SR14BodyJoint::fixupaxis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, bindrot) == 124, "offsetof NRadEngine::NRadGame::SR14BodyJoint::bindrot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, minpitch) == 140, "offsetof NRadEngine::NRadGame::SR14BodyJoint::minpitch");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, maxdeltapitch) == 156, "offsetof NRadEngine::NRadGame::SR14BodyJoint::maxdeltapitch");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, pitchaxis) == 172, "offsetof NRadEngine::NRadGame::SR14BodyJoint::pitchaxis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, minyaw) == 184, "offsetof NRadEngine::NRadGame::SR14BodyJoint::minyaw");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, maxdeltayaw) == 200, "offsetof NRadEngine::NRadGame::SR14BodyJoint::maxdeltayaw");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, yawaxis) == 216, "offsetof NRadEngine::NRadGame::SR14BodyJoint::yawaxis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, minroll) == 228, "offsetof NRadEngine::NRadGame::SR14BodyJoint::minroll");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, maxdeltaroll) == 244, "offsetof NRadEngine::NRadGame::SR14BodyJoint::maxdeltaroll");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyJoint, rollaxis) == 260, "offsetof NRadEngine::NRadGame::SR14BodyJoint::rollaxis");
namespace NRadEngine { namespace NRadGame {
class CBodyAnimBlender {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CLinearBlend blender;
    float val;
    ::NRadEngine::CLinearRamp<float> ramp;
    unsigned int manual;
    int disabledcnt;
    float smoothin;
    float smoothout;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> animcomphandle;
    CBodyAnimBlender();
    void Initialize(::NRadEngine::CSymbol64, const ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> &);
    void CleanUp();
    void Update(float);
    void StartBlend(float, float, float, float);
    unsigned int IsBlending();
    unsigned int Manual() const;
    unsigned int Disabled() const;
    float BlendValue() const;
    const ::NRadEngine::CLinearBlend & Blender() const;
    ::NRadEngine::CLinearBlend & Blender();
    const ::NRadEngine::CLinearRamp<float> & Ramp() const;
    ::NRadEngine::CLinearRamp<float> & Ramp();
    void SetBlendValue(float);
    void SetManual(unsigned int);
    void SetDisabled(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CBodyAnimBlender) == 72, "sizeof NRadEngine::NRadGame::CBodyAnimBlender");
static_assert(offsetof(::NRadEngine::NRadGame::CBodyAnimBlender, name) == 0, "offsetof NRadEngine::NRadGame::CBodyAnimBlender::name");
static_assert(offsetof(::NRadEngine::NRadGame::CBodyAnimBlender, blender) == 8, "offsetof NRadEngine::NRadGame::CBodyAnimBlender::blender");
static_assert(offsetof(::NRadEngine::NRadGame::CBodyAnimBlender, val) == 24, "offsetof NRadEngine::NRadGame::CBodyAnimBlender::val");
static_assert(offsetof(::NRadEngine::NRadGame::CBodyAnimBlender, ramp) == 28, "offsetof NRadEngine::NRadGame::CBodyAnimBlender::ramp");
static_assert(offsetof(::NRadEngine::NRadGame::CBodyAnimBlender, manual) == 40, "offsetof NRadEngine::NRadGame::CBodyAnimBlender::manual");
static_assert(offsetof(::NRadEngine::NRadGame::CBodyAnimBlender, disabledcnt) == 44, "offsetof NRadEngine::NRadGame::CBodyAnimBlender::disabledcnt");
static_assert(offsetof(::NRadEngine::NRadGame::CBodyAnimBlender, smoothin) == 48, "offsetof NRadEngine::NRadGame::CBodyAnimBlender::smoothin");
static_assert(offsetof(::NRadEngine::NRadGame::CBodyAnimBlender, smoothout) == 52, "offsetof NRadEngine::NRadGame::CBodyAnimBlender::smoothout");
static_assert(offsetof(::NRadEngine::NRadGame::CBodyAnimBlender, animcomphandle) == 56, "offsetof NRadEngine::NRadGame::CBodyAnimBlender::animcomphandle");
namespace NRadEngine { namespace NRadGame {
class CBodyIKBlender {
public:
    ::NRadEngine::NRadGame::CBodyAnimBlender posblender;
    ::NRadEngine::NRadGame::CBodyAnimBlender oriblender;
    ::NRadEngine::CSymbol64 effectorname;
    ::NRadEngine::CBlenderTransfQ effector;
    ::NRadEngine::CSymbol64 effectorpolename;
    ::NRadEngine::CBlenderTransfQ effectorpole;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> animcomphandle;
    CBodyIKBlender();
    void Initialize(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> &);
    void CleanUp();
    void Update(float);
    void StartBlend(float, float, float, float);
    const ::NRadEngine::NRadGame::CBodyAnimBlender & PosBlender() const;
    ::NRadEngine::NRadGame::CBodyAnimBlender & PosBlender();
    const ::NRadEngine::NRadGame::CBodyAnimBlender & OriBlender() const;
    ::NRadEngine::NRadGame::CBodyAnimBlender & OriBlender();
    const ::NRadEngine::CTransfQ & Effector() const;
    ::NRadEngine::CTransfQ & Effector();
    const ::NRadEngine::CTransfQ & EffectorPole() const;
    ::NRadEngine::CTransfQ & EffectorPole();
    void SetManual(unsigned int);
    void SetBlendValue(float);
    void SetDisabled(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CBodyIKBlender) == 256, "sizeof NRadEngine::NRadGame::CBodyIKBlender");
static_assert(offsetof(::NRadEngine::NRadGame::CBodyIKBlender, posblender) == 0, "offsetof NRadEngine::NRadGame::CBodyIKBlender::posblender");
static_assert(offsetof(::NRadEngine::NRadGame::CBodyIKBlender, oriblender) == 72, "offsetof NRadEngine::NRadGame::CBodyIKBlender::oriblender");
static_assert(offsetof(::NRadEngine::NRadGame::CBodyIKBlender, effectorname) == 144, "offsetof NRadEngine::NRadGame::CBodyIKBlender::effectorname");
static_assert(offsetof(::NRadEngine::NRadGame::CBodyIKBlender, effector) == 152, "offsetof NRadEngine::NRadGame::CBodyIKBlender::effector");
static_assert(offsetof(::NRadEngine::NRadGame::CBodyIKBlender, effectorpolename) == 192, "offsetof NRadEngine::NRadGame::CBodyIKBlender::effectorpolename");
static_assert(offsetof(::NRadEngine::NRadGame::CBodyIKBlender, effectorpole) == 200, "offsetof NRadEngine::NRadGame::CBodyIKBlender::effectorpole");
static_assert(offsetof(::NRadEngine::NRadGame::CBodyIKBlender, animcomphandle) == 240, "offsetof NRadEngine::NRadGame::CBodyIKBlender::animcomphandle");
namespace NRadEngine { namespace NRadGame {
struct SR14BodyCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14BodyCD) == 1, "sizeof NRadEngine::NRadGame::SR14BodyCD");
struct NRadEngine::NRadGame::SR14BodyCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 animcomponentname;
    ::NRadEngine::SAnimIdData neutralanim;
    ::NRadEngine::SAnimIdData restneutralanim;
    ::NRadEngine::SAnimIdData restfd45anim;
    ::NRadEngine::SAnimIdData restfd90anim;
    ::NRadEngine::SAnimIdData restbk45anim;
    ::NRadEngine::SAnimIdData restbk90anim;
    ::NRadEngine::SAnimIdData restlt45anim;
    ::NRadEngine::SAnimIdData restlt90anim;
    ::NRadEngine::SAnimIdData restrt45anim;
    ::NRadEngine::SAnimIdData restrt90anim;
    ::NRadEngine::SAnimIdData minpitchanim;
    ::NRadEngine::SAnimIdData maxpitchanim;
    ::NRadEngine::SAnimIdData minyawanim;
    ::NRadEngine::SAnimIdData maxyawanim;
    ::NRadEngine::SAnimIdData minrollanim;
    ::NRadEngine::SAnimIdData maxrollanim;
    SProperties() : animcomponentname(::NRadEngine::CSymbol64((__int64)-1)) {}
    unsigned int Primary() const;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(animcomponentname);
        RAD_INSPECT(neutralanim);
        RAD_INSPECT(restneutralanim);
        RAD_INSPECT(restfd45anim);
        RAD_INSPECT(restfd90anim);
        RAD_INSPECT(restbk45anim);
        RAD_INSPECT(restbk90anim);
        RAD_INSPECT(restlt45anim);
        RAD_INSPECT(restlt90anim);
        RAD_INSPECT(restrt45anim);
        RAD_INSPECT(restrt90anim);
        RAD_INSPECT(minpitchanim);
        RAD_INSPECT(maxpitchanim);
        RAD_INSPECT(minyawanim);
        RAD_INSPECT(maxyawanim);
        RAD_INSPECT(minrollanim);
        RAD_INSPECT(maxrollanim);
        RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "Primary");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14BodyCD::SProperties) == 296, "sizeof NRadEngine::NRadGame::SR14BodyCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, animcomponentname) == 32, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::animcomponentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, neutralanim) == 40, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::neutralanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, restneutralanim) == 56, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::restneutralanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, restfd45anim) == 72, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::restfd45anim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, restfd90anim) == 88, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::restfd90anim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, restbk45anim) == 104, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::restbk45anim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, restbk90anim) == 120, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::restbk90anim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, restlt45anim) == 136, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::restlt45anim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, restlt90anim) == 152, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::restlt90anim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, restrt45anim) == 168, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::restrt45anim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, restrt90anim) == 184, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::restrt90anim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, minpitchanim) == 200, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::minpitchanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, maxpitchanim) == 216, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::maxpitchanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, minyawanim) == 232, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::minyawanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, maxyawanim) == 248, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::maxyawanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, minrollanim) == 264, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::minrollanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCD::SProperties, maxrollanim) == 280, "offsetof NRadEngine::NRadGame::SR14BodyCD::SProperties::maxrollanim");
namespace NRadEngine { namespace NRadGame {
struct SR14BodyCI {
    static const float kMinJointSmoothFactor;
    static const float kMaxJointSmoothFactor;
    unsigned __int64 dataidx;
    ::NRadEngine::CTransfQ rightctrltohand;
    ::NRadEngine::CTransfQ leftctrltohand;
    ::NRadEngine::CQuaternion localhelmetrot;
    ::NRadEngine::CTransfQS helmetoffset;
    unsigned __int64 curvelidx;
    float jointsmoothfactor;
    float restweight;
    float restweightvel;
    float minrestyweight;
    ::NRadEngine::C3Vector bufferedvel[20];
    ::NRadEngine::CPersistentAnimPose basepose;
    ::NRadEngine::CPersistentAnimPose cachedpose;
    ::NRadEngine::CPersistentAnimPose neutralpose;
    ::NRadEngine::CPersistentAnimPose prevpose;
    ::NRadEngine::CPersistentAnimPose restneutralpose;
    ::NRadEngine::CPersistentAnimPose restfd45pose;
    ::NRadEngine::CPersistentAnimPose restfd90pose;
    ::NRadEngine::CPersistentAnimPose restbk45pose;
    ::NRadEngine::CPersistentAnimPose restbk90pose;
    ::NRadEngine::CPersistentAnimPose restlt45pose;
    ::NRadEngine::CPersistentAnimPose restlt90pose;
    ::NRadEngine::CPersistentAnimPose restrt45pose;
    ::NRadEngine::CPersistentAnimPose restrt90pose;
    ::NRadEngine::NRadGame::SR14BodyJoint joints[13];
    unsigned int jntidx;
    unsigned int zerojntidx;
    unsigned int rootjntidx;
    unsigned int headjntidx;
    unsigned int spine3jntidx;
    unsigned int rightctrljntidx;
    unsigned int leftctrljntidx;
    unsigned int righthandjntidx;
    unsigned int lefthandjntidx;
    unsigned int rightindexfingerjntidx;
    unsigned int leftindexfingerjntidx;
    unsigned int rightarm2jntidx;
    unsigned int leftarm2jntidx;
    unsigned int righthandikjntidx;
    unsigned int lefthandikjntidx;
    unsigned int rightarm1jntidx;
    unsigned int leftarm1jntidx;
    unsigned int neckjntidx;
    int redsetidx;
    int bluesetidx;
    int whitesetidx;
    int redhelmetsetidx;
    int bluehelmetsetidx;
    int whitehelmetsetidx;
    int headsetidx;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPlayAnimSpec idlespec;
    ::NRadEngine::SPlayAnimSpec ikspec;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CBodyIKBlender *> ikcontrols;
    ::NRadEngine::CTransfQS modeltransform;
    ::NRadEngine::CSpringQ bodyspring;
    ::NRadEngine::CSpringQ helmetyawspring;
    ::NRadEngine::CSpringQ helmetpitchspring;
    unsigned int enableorispring;
    unsigned int onlydospringyaw;
    float orismoothtime;
    unsigned int prevattached[2];
    ::NRadEngine::CTransfQS startingcontactik[2];
    ::NRadEngine::CTransfQS lastcontactdelta[2];
    float startingcontactheight[2];
    float startingcontactdist[2];
    float syncgrabblendouttime[2];
    ::NRadEngine::NRadGame::CBodyAnimBlender * lookweightblender;
    ::NRadEngine::NRadGame::CBodyAnimBlender * lookpitchblender;
    ::NRadEngine::NRadGame::CBodyAnimBlender * lookyawblender;
    ::NRadEngine::NRadGame::CBodyAnimBlender * lookrollblender;
    ::NRadEngine::NRadGame::CBodyAnimBlender * stretchoriblender;
    ::NRadEngine::NRadGame::CBodyAnimBlender * xyboostblender;
    ::NRadEngine::NRadGame::CBodyAnimBlender * yboostblender;
    ::NRadEngine::NRadGame::CBodyAnimBlender * leftrightboostblender;
    ::NRadEngine::NRadGame::CBodyAnimBlender * updownboostblender;
    ::NRadEngine::NRadGame::CBodyAnimBlender * kickweightblender;
    ::NRadEngine::NRadGame::CBodyAnimBlender * clavicleweightblender[2];
    ::NRadEngine::NRadGame::CBodyAnimBlender * claviclerotationblender[2];
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> anim;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> model;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> helmetmodel;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CPhysicsCS> phys;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14HandAnimatorCS> handanimator;
    ::NRadEngine::CAnimTreeTarget lefthandtgt;
    ::NRadEngine::CAnimTreeTarget righthandtgt;
    void Transfer(::NRadEngine::NRadGame::SR14BodyCI &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14BodyCI) == 8368, "sizeof NRadEngine::NRadGame::SR14BodyCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14BodyCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, rightctrltohand) == 8, "offsetof NRadEngine::NRadGame::SR14BodyCI::rightctrltohand");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, leftctrltohand) == 40, "offsetof NRadEngine::NRadGame::SR14BodyCI::leftctrltohand");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, localhelmetrot) == 72, "offsetof NRadEngine::NRadGame::SR14BodyCI::localhelmetrot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, helmetoffset) == 88, "offsetof NRadEngine::NRadGame::SR14BodyCI::helmetoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, curvelidx) == 136, "offsetof NRadEngine::NRadGame::SR14BodyCI::curvelidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, jointsmoothfactor) == 144, "offsetof NRadEngine::NRadGame::SR14BodyCI::jointsmoothfactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, restweight) == 148, "offsetof NRadEngine::NRadGame::SR14BodyCI::restweight");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, restweightvel) == 152, "offsetof NRadEngine::NRadGame::SR14BodyCI::restweightvel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, minrestyweight) == 156, "offsetof NRadEngine::NRadGame::SR14BodyCI::minrestyweight");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, bufferedvel) == 160, "offsetof NRadEngine::NRadGame::SR14BodyCI::bufferedvel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, basepose) == 400, "offsetof NRadEngine::NRadGame::SR14BodyCI::basepose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, cachedpose) == 648, "offsetof NRadEngine::NRadGame::SR14BodyCI::cachedpose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, neutralpose) == 896, "offsetof NRadEngine::NRadGame::SR14BodyCI::neutralpose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, prevpose) == 1144, "offsetof NRadEngine::NRadGame::SR14BodyCI::prevpose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, restneutralpose) == 1392, "offsetof NRadEngine::NRadGame::SR14BodyCI::restneutralpose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, restfd45pose) == 1640, "offsetof NRadEngine::NRadGame::SR14BodyCI::restfd45pose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, restfd90pose) == 1888, "offsetof NRadEngine::NRadGame::SR14BodyCI::restfd90pose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, restbk45pose) == 2136, "offsetof NRadEngine::NRadGame::SR14BodyCI::restbk45pose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, restbk90pose) == 2384, "offsetof NRadEngine::NRadGame::SR14BodyCI::restbk90pose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, restlt45pose) == 2632, "offsetof NRadEngine::NRadGame::SR14BodyCI::restlt45pose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, restlt90pose) == 2880, "offsetof NRadEngine::NRadGame::SR14BodyCI::restlt90pose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, restrt45pose) == 3128, "offsetof NRadEngine::NRadGame::SR14BodyCI::restrt45pose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, restrt90pose) == 3376, "offsetof NRadEngine::NRadGame::SR14BodyCI::restrt90pose");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, joints) == 3624, "offsetof NRadEngine::NRadGame::SR14BodyCI::joints");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, jntidx) == 7160, "offsetof NRadEngine::NRadGame::SR14BodyCI::jntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, zerojntidx) == 7164, "offsetof NRadEngine::NRadGame::SR14BodyCI::zerojntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, rootjntidx) == 7168, "offsetof NRadEngine::NRadGame::SR14BodyCI::rootjntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, headjntidx) == 7172, "offsetof NRadEngine::NRadGame::SR14BodyCI::headjntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, spine3jntidx) == 7176, "offsetof NRadEngine::NRadGame::SR14BodyCI::spine3jntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, rightctrljntidx) == 7180, "offsetof NRadEngine::NRadGame::SR14BodyCI::rightctrljntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, leftctrljntidx) == 7184, "offsetof NRadEngine::NRadGame::SR14BodyCI::leftctrljntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, righthandjntidx) == 7188, "offsetof NRadEngine::NRadGame::SR14BodyCI::righthandjntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, lefthandjntidx) == 7192, "offsetof NRadEngine::NRadGame::SR14BodyCI::lefthandjntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, rightindexfingerjntidx) == 7196, "offsetof NRadEngine::NRadGame::SR14BodyCI::rightindexfingerjntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, leftindexfingerjntidx) == 7200, "offsetof NRadEngine::NRadGame::SR14BodyCI::leftindexfingerjntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, rightarm2jntidx) == 7204, "offsetof NRadEngine::NRadGame::SR14BodyCI::rightarm2jntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, leftarm2jntidx) == 7208, "offsetof NRadEngine::NRadGame::SR14BodyCI::leftarm2jntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, righthandikjntidx) == 7212, "offsetof NRadEngine::NRadGame::SR14BodyCI::righthandikjntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, lefthandikjntidx) == 7216, "offsetof NRadEngine::NRadGame::SR14BodyCI::lefthandikjntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, rightarm1jntidx) == 7220, "offsetof NRadEngine::NRadGame::SR14BodyCI::rightarm1jntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, leftarm1jntidx) == 7224, "offsetof NRadEngine::NRadGame::SR14BodyCI::leftarm1jntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, neckjntidx) == 7228, "offsetof NRadEngine::NRadGame::SR14BodyCI::neckjntidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, redsetidx) == 7232, "offsetof NRadEngine::NRadGame::SR14BodyCI::redsetidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, bluesetidx) == 7236, "offsetof NRadEngine::NRadGame::SR14BodyCI::bluesetidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, whitesetidx) == 7240, "offsetof NRadEngine::NRadGame::SR14BodyCI::whitesetidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, redhelmetsetidx) == 7244, "offsetof NRadEngine::NRadGame::SR14BodyCI::redhelmetsetidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, bluehelmetsetidx) == 7248, "offsetof NRadEngine::NRadGame::SR14BodyCI::bluehelmetsetidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, whitehelmetsetidx) == 7252, "offsetof NRadEngine::NRadGame::SR14BodyCI::whitehelmetsetidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, headsetidx) == 7256, "offsetof NRadEngine::NRadGame::SR14BodyCI::headsetidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, flags) == 7260, "offsetof NRadEngine::NRadGame::SR14BodyCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, idlespec) == 7264, "offsetof NRadEngine::NRadGame::SR14BodyCI::idlespec");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, ikspec) == 7456, "offsetof NRadEngine::NRadGame::SR14BodyCI::ikspec");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, ikcontrols) == 7648, "offsetof NRadEngine::NRadGame::SR14BodyCI::ikcontrols");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, modeltransform) == 7704, "offsetof NRadEngine::NRadGame::SR14BodyCI::modeltransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, bodyspring) == 7752, "offsetof NRadEngine::NRadGame::SR14BodyCI::bodyspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, helmetyawspring) == 7804, "offsetof NRadEngine::NRadGame::SR14BodyCI::helmetyawspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, helmetpitchspring) == 7856, "offsetof NRadEngine::NRadGame::SR14BodyCI::helmetpitchspring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, enableorispring) == 7908, "offsetof NRadEngine::NRadGame::SR14BodyCI::enableorispring");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, onlydospringyaw) == 7912, "offsetof NRadEngine::NRadGame::SR14BodyCI::onlydospringyaw");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, orismoothtime) == 7916, "offsetof NRadEngine::NRadGame::SR14BodyCI::orismoothtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, prevattached) == 7920, "offsetof NRadEngine::NRadGame::SR14BodyCI::prevattached");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, startingcontactik) == 7928, "offsetof NRadEngine::NRadGame::SR14BodyCI::startingcontactik");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, lastcontactdelta) == 8024, "offsetof NRadEngine::NRadGame::SR14BodyCI::lastcontactdelta");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, startingcontactheight) == 8120, "offsetof NRadEngine::NRadGame::SR14BodyCI::startingcontactheight");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, startingcontactdist) == 8128, "offsetof NRadEngine::NRadGame::SR14BodyCI::startingcontactdist");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, syncgrabblendouttime) == 8136, "offsetof NRadEngine::NRadGame::SR14BodyCI::syncgrabblendouttime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, lookweightblender) == 8144, "offsetof NRadEngine::NRadGame::SR14BodyCI::lookweightblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, lookpitchblender) == 8152, "offsetof NRadEngine::NRadGame::SR14BodyCI::lookpitchblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, lookyawblender) == 8160, "offsetof NRadEngine::NRadGame::SR14BodyCI::lookyawblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, lookrollblender) == 8168, "offsetof NRadEngine::NRadGame::SR14BodyCI::lookrollblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, stretchoriblender) == 8176, "offsetof NRadEngine::NRadGame::SR14BodyCI::stretchoriblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, xyboostblender) == 8184, "offsetof NRadEngine::NRadGame::SR14BodyCI::xyboostblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, yboostblender) == 8192, "offsetof NRadEngine::NRadGame::SR14BodyCI::yboostblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, leftrightboostblender) == 8200, "offsetof NRadEngine::NRadGame::SR14BodyCI::leftrightboostblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, updownboostblender) == 8208, "offsetof NRadEngine::NRadGame::SR14BodyCI::updownboostblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, kickweightblender) == 8216, "offsetof NRadEngine::NRadGame::SR14BodyCI::kickweightblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, clavicleweightblender) == 8224, "offsetof NRadEngine::NRadGame::SR14BodyCI::clavicleweightblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, claviclerotationblender) == 8240, "offsetof NRadEngine::NRadGame::SR14BodyCI::claviclerotationblender");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, anim) == 8256, "offsetof NRadEngine::NRadGame::SR14BodyCI::anim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, model) == 8272, "offsetof NRadEngine::NRadGame::SR14BodyCI::model");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, helmetmodel) == 8288, "offsetof NRadEngine::NRadGame::SR14BodyCI::helmetmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, phys) == 8304, "offsetof NRadEngine::NRadGame::SR14BodyCI::phys");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, handanimator) == 8320, "offsetof NRadEngine::NRadGame::SR14BodyCI::handanimator");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, lefthandtgt) == 8336, "offsetof NRadEngine::NRadGame::SR14BodyCI::lefthandtgt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BodyCI, righthandtgt) == 8352, "offsetof NRadEngine::NRadGame::SR14BodyCI::righthandtgt");
namespace NRadEngine { namespace NRadGame {
class CR14BodyCS : public ::NRadEngine::CComponentSystem {
public:
    enum { eLeftArmSyncGrab = 1, eRightArmSyncGrab = 2, eLeftArmSyncHandToObj = 4, eRightArmSyncHandToObj = 8, eHasPoseHistory = 16, ePrevUpdateGrabbing = 32 };
    enum { eFlipVel = 1, eReposeToHead = 2, eRestPoseOnly = 4, eSingleAxisConstraint = 8, eUseFixup = 16 };
    struct MT;
    struct SQueuedAnim;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14BodyCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14BodyCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CNeuralNet elbowaznn;
    ::NRadEngine::CNeuralNet elbowelnn;
    ::NRadEngine::CNeuralNet handaznn;
    ::NRadEngine::CNeuralNet handelnn;
    enum EQueuedAnimType : int { eIdle = 0, eSetNameLayer = 1 };
protected:
    int LoadPoseAnim(::NRadEngine::CResourceInstanceT<::NRadEngine::CAnimSetResource> &, const ::NRadEngine::CAnimData * &, const ::NRadEngine::SAnimIdData &, const ::NRadEngine::SComponentID &);
    int InitBodyCI(::NRadEngine::NRadGame::SR14BodyCI &, const ::NRadEngine::NRadGame::SR14BodyCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    ::NRadEngine::C3Vector GetJointPos(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    ::NRadEngine::CQuaternion GetJointRot(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    ::NRadEngine::CTransfQ GetJointTransform(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    void EnableSceneSet(::NRadEngine::SCompactPoolHandle, ::NRadEngine::SCompactPoolHandle, int, unsigned int, unsigned int);
    void RemoveAnimatedRotation(::NRadEngine::CAnimPose &, const ::NRadEngine::NRadGame::SR14BodyCI &) const;
    void TranslateToHead(::NRadEngine::CAnimPose &, const ::NRadEngine::NRadGame::SR14BodyCI &) const;
    void ReposeToHead(::NRadEngine::CAnimPose &, const ::NRadEngine::NRadGame::SR14BodyCI &) const;
    void InitJoint(::NRadEngine::NRadGame::SR14BodyJoint &, const ::NRadEngine::NRadGame::SR14BodyConstraintPoses &, unsigned int, float, float, unsigned int, unsigned int, unsigned int, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void SetJointFixup(::NRadEngine::NRadGame::SR14BodyJoint &, const ::NRadEngine::C3Vector &);
    void ResetJoint(::NRadEngine::NRadGame::SR14BodyJoint &, const ::NRadEngine::CAnimPose &);
    void ConstrainJoint(::NRadEngine::NRadGame::SR14BodyJoint &, ::NRadEngine::CQuaternion &);
    void UpdateJoint(::NRadEngine::NRadGame::SR14BodyJoint &, ::NRadEngine::CAnimPose &, const ::NRadEngine::CQuaternion &, ::NRadEngine::NRadGame::SR14BodyCI &, float);
    void ApplyProceduralJoint(::NRadEngine::NRadGame::SR14BodyJoint &, ::NRadEngine::CAnimPose &, const ::NRadEngine::CAnimPose &, ::NRadEngine::NRadGame::SR14BodyCI &);
    virtual void OnComponentRecycled(::NRadEngine::SCompactPoolHandle);
    void UpdateHelmetSpring(::NRadEngine::CSpringQ &, const ::NRadEngine::CQuaternion &, float, float, float, unsigned int, float);
    ::NRadEngine::CQuaternion UpdateHelmetFacing(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CQuaternion &, float);
    void UpdateHandGrabIK(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, const ::NRadEngine::CTransfQS &, const ::NRadEngine::CTransfQS &, unsigned int, const ::NRadEngine::NRadGame::SR14GripSurfaceEstimate &);
    void ShoulderPlanarCoords(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQS &, ::NRadEngine::NRadGame::EArm, float &, float &);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static CSymbol64 Identity_() { return SR14BodyCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14BodyCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14BodyCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14BodyCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14BodyCS::MT *> &);
    ::NRadEngine::NRadGame::CR14BodyCS * GetST();
    const ::NRadEngine::NRadGame::CR14BodyCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14BodyCS *> &);
    ::NRadEngine::NRadGame::CR14BodyCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14BodyCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14BodyCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14BodyCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14BodyCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14BodyCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14BodyCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14BodyCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14BodyCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14BodyCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14BodyCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14BodyCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14BodyCD, 0>::SaveLoadData(data, s); }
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
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14BodyCD>(*(CTableXT<SR14BodyCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14BodyCD>(*(CTableXT<SR14BodyCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14BodyCD::SProperties> * p) { datatable = p; }
    CR14BodyCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14BodyCS();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
    enum EIKBlends : int { eLHandToWorldIK = 0, eRHandToWorldIK = 1, eLHandToControllerIK = 2, eRHandToControllerIK = 3, eLStretchHandToWorldIK = 4, eRStretchHandToWorldIK = 5, eLStretchArmToWorldIK = 6, eRStretchArmToWorldIK = 7, eNumIKBlends = 8 };
    ::NRadEngine::CTransfQ HelmetTransform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ GetSyncJoint(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ GetZeroJoint(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ GetSpine3Joint(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ GetRightHandJoint(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ GetLeftHandJoint(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ GetRightHandIKJoint(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ GetLeftHandIKJoint(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ GetRightArm1Joint(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ GetLeftArm1Joint(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ GetRightArm2Joint(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ GetLeftArm2Joint(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS GetRightIndexFingerWorld(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS GetLeftIndexFingerWorld(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CQuaternion LocalHelmetRotation(::NRadEngine::SCompactPoolHandle) const;
    void PlayAnimation(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void PlayIdle(::NRadEngine::SCompactPoolHandle);
    void PlayBoost(::NRadEngine::SCompactPoolHandle);
    void PlayKick(::NRadEngine::SCompactPoolHandle);
    void DeferredPlayAnimation(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void DeferredPlayIdle(SCompactPoolHandle h)
    {
        CDeferredMethodQueue::SFunctor1<void, CR14BodyCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14BodyCS::PlayIdle, h);
    }
    void DeferredPlayBoost(SCompactPoolHandle h)
    {
        CDeferredMethodQueue::SFunctor1<void, CR14BodyCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14BodyCS::PlayBoost, h);
    }
    void DeferredPlayKick(::NRadEngine::SCompactPoolHandle);
    ::NRadEngine::CTransfQ GetAnimDelta(::NRadEngine::SCompactPoolHandle) const;
    void UpdateBodyFacing(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CQuaternion &, const ::NRadEngine::CTransfQS &, const ::NRadEngine::CTransfQS &, const ::NRadEngine::CTransfQS &, float);
    void UpdateTouchArmIK(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQS &, const ::NRadEngine::CTransfQS &, unsigned int, const ::NRadEngine::NRadGame::SR14GripSurfaceEstimate &, unsigned int, const ::NRadEngine::NRadGame::SR14GripSurfaceEstimate &);
    void UpdateGamepadArmIK(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    void UpdateAnimation(::NRadEngine::SCompactPoolHandle, unsigned int, float, __int64);
    void UpdateAnimBlenders(::NRadEngine::SCompactPoolHandle, float);
    void UpdateIKBlenders(::NRadEngine::SCompactPoolHandle, float);
    void UpdatePosePrePhysics(::NRadEngine::SCompactPoolHandle);
    void UpdatePosePostPhysics(::NRadEngine::SCompactPoolHandle);
    void CachePosePostAnim(::NRadEngine::SCompactPoolHandle);
    void CopyAnimPoseFromBody(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14BodyCS> &);
    const ::NRadEngine::CTransfQS & ToLocal(::NRadEngine::SCompactPoolHandle);
    void ResetBodySprings(::NRadEngine::SCompactPoolHandle);
    void SetBodyVisible(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredResetBodySprings(SCompactPoolHandle h) {
        CDeferredMethodQueue::SFunctor1<void, CR14BodyCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14BodyCS::ResetBodySprings, h);
    }
    void DeferredSetBodyVisible(SCompactPoolHandle h, unsigned int visible) {
        CDeferredMethodQueue::SFunctor2<void, CR14BodyCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14BodyCS::SetBodyVisible, h, visible);
    }
    void EnableRedSceneSet(::NRadEngine::SCompactPoolHandle);
    void DeferredEnableRedSceneSet(::NRadEngine::SCompactPoolHandle);
    void EnableBlueSceneSet(::NRadEngine::SCompactPoolHandle);
    void DeferredEnableBlueSceneSet(::NRadEngine::SCompactPoolHandle);
    void EnableWhiteSceneSet(::NRadEngine::SCompactPoolHandle);
    void DeferredEnableWhiteSceneSet(::NRadEngine::SCompactPoolHandle);
    void EnableHeadSceneSet(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredEnableHeadSceneSet(::NRadEngine::SCompactPoolHandle, unsigned int);
    const ::NRadEngine::NRadGame::CBodyIKBlender & IKControl(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::CR14BodyCS::EIKBlends) const;
    void SetIKBlend(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::CR14BodyCS::EIKBlends, float, float, float, float);
    void SetIKOriBlend(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::CR14BodyCS::EIKBlends, float, float, float, float);
    void SetIKEffector(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::CR14BodyCS::EIKBlends, const ::NRadEngine::CTransfQ &);
    void SetIKEffectorPole(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::CR14BodyCS::EIKBlends, const ::NRadEngine::CTransfQ &);
    void PlayGripAnim(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned int, unsigned __int64);
    void PlayGripAnim(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned int, const ::NRadEngine::STransitionParms &);
    void PlayDefaultGripAnim(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int);
    void PlayDefaultGripAnim(::NRadEngine::SCompactPoolHandle, unsigned int, const ::NRadEngine::STransitionParms &);
    void AttachToArmJoint(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CNode3D *, ::NRadEngine::CSymbol64);
    void DeferredAttachToArmJoint(SCompactPoolHandle a1, CNode3D *a2, CSymbol64 a3) { CDeferredMethodQueue::SFunctor3<void, CR14BodyCS, SCompactPoolHandle, CNode3D *, CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14BodyCS::AttachToArmJoint, a1, a2, a3); }
    void DetachFromArmJoint(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CNode3D *);
    void DeferredDetachFromArmJoint(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CNode3D *);
    void UpdateSetAnimPoseDirty();
    void SetSyncGrabActive(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int);
    unsigned int SyncGrabActive(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetSyncGrabHandToObj(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int);
    unsigned int SyncGrabHandToObj(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetSyncGrabBlendOutTime(::NRadEngine::SCompactPoolHandle, unsigned int, float);
    float SyncGrabBlendOutTime(::NRadEngine::SCompactPoolHandle, unsigned int);
    const ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> & Anim(::NRadEngine::SCompactPoolHandle);
    void ControllerToHandJointOffset(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, ::NRadEngine::C3Vector &, ::NRadEngine::CQuaternion &) const;
    void DeferredPlayGripAnim(SCompactPoolHandle h, CSymbol64 animset, CSymbol64 anim, CSymbol64 level, unsigned int leftarm, unsigned __int64 blendtime) {
        CDeferredMethodQueue::SFunctor6<void, CR14BodyCS, SCompactPoolHandle, CSymbol64, CSymbol64, CSymbol64, unsigned int, unsigned __int64>::QueueMethod(
            __MethodQueue(), this, &CR14BodyCS::PlayGripAnim, h, animset, anim, level, leftarm, blendtime);
    }
    void DeferredPlayDefaultGripAnim(SCompactPoolHandle h, unsigned int arm, unsigned int force) {
        CDeferredMethodQueue::SFunctor3<void, CR14BodyCS, SCompactPoolHandle, unsigned int, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14BodyCS::PlayDefaultGripAnim, h, arm, force);
    }
    void DeferredSetSyncGrabActive(SCompactPoolHandle h, unsigned int active, unsigned int leftarm) {
        CDeferredMethodQueue::SFunctor3<void, CR14BodyCS, SCompactPoolHandle, unsigned int, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14BodyCS::SetSyncGrabActive, h, active, leftarm);
    }
    void DeferredSetSyncGrabHandToObj(SCompactPoolHandle h, unsigned int handtoobj, unsigned int leftarm) {
        CDeferredMethodQueue::SFunctor3<void, CR14BodyCS, SCompactPoolHandle, unsigned int, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14BodyCS::SetSyncGrabHandToObj, h, handtoobj, leftarm);
    }
    void DeferredSetSyncGrabBlendOutTime(SCompactPoolHandle h, unsigned int leftarm, float time) {
        CDeferredMethodQueue::SFunctor3<void, CR14BodyCS, SCompactPoolHandle, unsigned int, float>::QueueMethod(__MethodQueue(), this, &CR14BodyCS::SetSyncGrabBlendOutTime, h, leftarm, time);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BodyCS) == 544, "sizeof NRadEngine::NRadGame::CR14BodyCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BodyCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14BodyCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BodyCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14BodyCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BodyCS, elbowaznn) == 288, "offsetof NRadEngine::NRadGame::CR14BodyCS::elbowaznn");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BodyCS, elbowelnn) == 352, "offsetof NRadEngine::NRadGame::CR14BodyCS::elbowelnn");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BodyCS, handaznn) == 416, "offsetof NRadEngine::NRadGame::CR14BodyCS::handaznn");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BodyCS, handelnn) == 480, "offsetof NRadEngine::NRadGame::CR14BodyCS::handelnn");
struct NRadEngine::NRadGame::CR14BodyCS::SQueuedAnim {
public:
    ::NRadEngine::NRadGame::CR14BodyCS::EQueuedAnimType type;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CSymbol64 animset;
    ::NRadEngine::CSymbol64 animname;
    ::NRadEngine::CSymbol64 layer;
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14BodyCS::SQueuedAnim) == 32, "sizeof NRadEngine::NRadGame::CR14BodyCS::SQueuedAnim");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BodyCS::SQueuedAnim, type) == 0, "offsetof NRadEngine::NRadGame::CR14BodyCS::SQueuedAnim::type");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BodyCS::SQueuedAnim, pad_) == 4, "offsetof NRadEngine::NRadGame::CR14BodyCS::SQueuedAnim::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BodyCS::SQueuedAnim, animset) == 8, "offsetof NRadEngine::NRadGame::CR14BodyCS::SQueuedAnim::animset");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BodyCS::SQueuedAnim, animname) == 16, "offsetof NRadEngine::NRadGame::CR14BodyCS::SQueuedAnim::animname");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BodyCS::SQueuedAnim, layer) == 24, "offsetof NRadEngine::NRadGame::CR14BodyCS::SQueuedAnim::layer");
struct NRadEngine::NRadGame::CR14BodyCS::MT : public ::NRadEngine::NRadGame::CR14BodyCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14BodyCS::MT) == 544, "sizeof NRadEngine::NRadGame::CR14BodyCS::MT");
namespace NRadEngine { namespace NRadGame {
inline CR14BodyCS *CR14BodyCS::GetST() { return GetSTInternal<CR14BodyCS>(); }
}}
namespace NRadEngine { namespace NRadGame {
inline const CLocalComponentHandle<CAnimationCS> &CR14BodyCS::Anim(SCompactPoolHandle hcomp) { return components.Get(hcomp).anim; }
}}

namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine {
namespace NRadGame {
inline CBodyIKBlender::CBodyIKBlender() : effectorname(kEmptySymbol) {}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14BodyCD::SProperties::Primary() const { return flags.True(2); }
inline unsigned int CBodyAnimBlender::Disabled() const { return disabledcnt > 0; }
inline const CTransfQ &CBodyIKBlender::Effector() const { return effector.TransfQ(); }
inline CTransfQ &CBodyIKBlender::Effector() { return effector.TransfQ(); }
inline const CTransfQ &CBodyIKBlender::EffectorPole() const { return effectorpole.TransfQ(); }
inline CTransfQ &CBodyIKBlender::EffectorPole() { return effectorpole.TransfQ(); }
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/canimationcs.h"
#include "components/cmodelcs.h"
#include "components/cphysicscs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::NRadGame::CBodyAnimBlender & NRadEngine::NRadGame::CBodyIKBlender::OriBlender() { return oriblender; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14BodyCD::SProperties::ComponentType() { return RAD_SYM("R14Body"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
