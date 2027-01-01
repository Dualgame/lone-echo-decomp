#pragma once

#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cimvector.h"
#include "game/r14/r14game/r14settings.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
struct SR14MPGunSettings {
public:
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float speed;
    float maxdist;
    float lifetime;
    float dmg;
    unsigned int projpershot;
    float dmgdecpersec;
    float rateoffire;
    float powerpershot;
    float spread;
    float recoil;
    float exploderadius;
    float explodedmg;
    float thrownspeedboost;
    float stunslowdownspeed;
    float stunvisionstrength;
    float stunlength;
    unsigned int ricochetcnt;
    float forceblastdistance;
    float forceblasthalfangle;
    float forceradiusatbase;
    float force;
    float dbglasersightradius;
    ::NRadEngine::CImVector dbgt0color;
    ::NRadEngine::CImVector dbgt1color;
    float dbgradius;
    ::NRadEngine::SPad<4> pad;
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT_FLAG(flags, 0x1u, "use_projectile");
        RAD_INSPECT_FLAG(flags, 0x2u, "use_laser_sight");
        RAD_INSPECT(speed);
        RAD_INSPECT_FLAG(flags, 0x1000u, "inherit_velocity");
        RAD_INSPECT_AS(maxdist, "max_distance");
        RAD_INSPECT_AS(lifetime, "life_time");
        RAD_INSPECT_AS(dmg, "damage");
        RAD_INSPECT_AS(projpershot, "projectiles_per_shot");
        RAD_INSPECT_AS(dmgdecpersec, "dmg_decrease_per_sec");
        RAD_INSPECT_AS(rateoffire, "rate_of_fire");
        RAD_INSPECT_FLAG(flags, 0x4u, "semi_auto");
        RAD_INSPECT_FLAG(flags, 0x400u, "clip_style_reloading");
        RAD_INSPECT_AS(powerpershot, "power_per_shot");
        RAD_INSPECT(spread);
        RAD_INSPECT(recoil);
        RAD_INSPECT_AS(dbgradius, "radius");
        RAD_INSPECT_FLAG(flags, 0x8u, "dbg_render");
        RAD_INSPECT_AS(dbglasersightradius, "dbg_laser_sight_radius");
        RAD_INSPECT_AS(dbgt0color, "dbg_team0_color");
        RAD_INSPECT_AS(dbgt1color, "dbg_team1_color");
        RAD_INSPECT_FLAG(flags, 0x10u, "dbg_render_solid");
        RAD_INSPECT_FLAG(flags, 0x20u, "dbg_render_stretched");
        if (CJsonReadContext c_{inspector, "explosion"}) {
            RAD_INSPECT_FLAG(flags, 0x40u, "explode_on_release");
            RAD_INSPECT_FLAG(flags, 0x80u, "explode_on_impact");
            RAD_INSPECT_AS(exploderadius, "radius");
            RAD_INSPECT_AS(explodedmg, "dmg");
            RAD_INSPECT_FLAG(flags, 0x100u, "is_thrown");
            RAD_INSPECT_AS(thrownspeedboost, "speed_boost");
        }
        if (CJsonReadContext c_{inspector, "stun"}) {
            RAD_INSPECT_FLAG(flags, 0x2000u, "enable_stun");
            RAD_INSPECT_FLAG(flags, 0x4000u, "drop_items");
            RAD_INSPECT_FLAG(flags, 0x8000u, "disable_grab");
            RAD_INSPECT_FLAG(flags, 0x10000u, "disable_micro_thrusters");
            RAD_INSPECT_FLAG(flags, 0x20000u, "disable_boost");
            RAD_INSPECT_FLAG(flags, 0x40000u, "disable_attack");
            RAD_INSPECT_FLAG(flags, 0x80000u, "slow_down_player");
            RAD_INSPECT_AS(stunslowdownspeed, "slow_down_speed");
            RAD_INSPECT_AS(stunvisionstrength, "vision_strength");
            RAD_INSPECT_AS(stunlength, "stun_length");
        }
        if (CJsonReadContext c_{inspector, "ricochet"}) {
            RAD_INSPECT_FLAG(flags, 0x800u, "enable");
            RAD_INSPECT_AS(ricochetcnt, "count_till_death");
        }
        if (CJsonReadContext c_{inspector, "force_blast"}) {
            RAD_INSPECT_FLAG(flags, 0x200u, "enable");
            RAD_INSPECT_AS(forceblastdistance, "distance");
            RAD_INSPECT_AS(forceblasthalfangle, "half_angle");
            RAD_INSPECT_AS(forceradiusatbase, "radius_at_base");
            RAD_INSPECT(force);
        }
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14MPGunSettings) == 108, "sizeof NRadEngine::NRadGame::SR14MPGunSettings");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, flags) == 0, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, speed) == 4, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::speed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, maxdist) == 8, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::maxdist");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, lifetime) == 12, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::lifetime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, dmg) == 16, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::dmg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, projpershot) == 20, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::projpershot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, dmgdecpersec) == 24, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::dmgdecpersec");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, rateoffire) == 28, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::rateoffire");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, powerpershot) == 32, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::powerpershot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, spread) == 36, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::spread");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, recoil) == 40, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::recoil");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, exploderadius) == 44, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::exploderadius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, explodedmg) == 48, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::explodedmg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, thrownspeedboost) == 52, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::thrownspeedboost");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, stunslowdownspeed) == 56, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::stunslowdownspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, stunvisionstrength) == 60, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::stunvisionstrength");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, stunlength) == 64, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::stunlength");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, ricochetcnt) == 68, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::ricochetcnt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, forceblastdistance) == 72, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::forceblastdistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, forceblasthalfangle) == 76, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::forceblasthalfangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, forceradiusatbase) == 80, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::forceradiusatbase");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, force) == 84, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::force");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, dbglasersightradius) == 88, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::dbglasersightradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, dbgt0color) == 92, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::dbgt0color");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, dbgt1color) == 96, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::dbgt1color");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, dbgradius) == 100, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::dbgradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPGunSettings, pad) == 104, "offsetof NRadEngine::NRadGame::SR14MPGunSettings::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14MPSpectatorSettings {
public:
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::C3Vector followcamoffset;
    ::NRadEngine::C3Vector povoffset;
    float maxfollowcampitchangle;
    float smoothtimetranslation;
    float smoothtimerotation;
    float smoothtimecameralenout;
    float smoothtimecameralenin;
    float smoothtimewhileholdingfrisbee;
    float timebetweenheldcamandfollowcam;
    float fov;
    float endfov;
    float goalendfov;
    float fovblenddistance;
    float smoothtimefov;
    float collisionradius;
    float predicitioncollisionradius;
    float hideatdisttohead;
    float levelcameramintime;
    float levelcameramaxtime;
    float joustlevelcamtime;
    float basecamswitchspeed;
    float pointcamswitchspeed;
    float teamwaitingcamswitch;
    float baselaunchlevelcameratime;
    float baselaunchpodcameratime;
    float baselaunchfirstcameratime;
    float maingameminfollowtime;
    float maingamemaxfollowtime;
    float maingameminleveltime;
    float maingamemaxleveltime;
    float maingamemintimeafterlosesdisc;
    float maingamedisttodisctoswitchtolevel;
    float transsmoothtimetranslation;
    float transsmoothtimerotation;
    float cameracutangle;
    float switchfollowplayerafterxseconds;
    int maxfollowcamplayercount;
    float maingamedisttoplayer;
    int scrumcount;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14MPSpectatorSettings) == 176, "sizeof NRadEngine::NRadGame::SR14MPSpectatorSettings");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, flags) == 0, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, followcamoffset) == 4, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::followcamoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, povoffset) == 16, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::povoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, maxfollowcampitchangle) == 28, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::maxfollowcampitchangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, smoothtimetranslation) == 32, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::smoothtimetranslation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, smoothtimerotation) == 36, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::smoothtimerotation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, smoothtimecameralenout) == 40, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::smoothtimecameralenout");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, smoothtimecameralenin) == 44, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::smoothtimecameralenin");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, smoothtimewhileholdingfrisbee) == 48, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::smoothtimewhileholdingfrisbee");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, timebetweenheldcamandfollowcam) == 52, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::timebetweenheldcamandfollowcam");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, fov) == 56, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::fov");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, endfov) == 60, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::endfov");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, goalendfov) == 64, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::goalendfov");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, fovblenddistance) == 68, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::fovblenddistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, smoothtimefov) == 72, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::smoothtimefov");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, collisionradius) == 76, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::collisionradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, predicitioncollisionradius) == 80, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::predicitioncollisionradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, hideatdisttohead) == 84, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::hideatdisttohead");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, levelcameramintime) == 88, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::levelcameramintime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, levelcameramaxtime) == 92, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::levelcameramaxtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, joustlevelcamtime) == 96, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::joustlevelcamtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, basecamswitchspeed) == 100, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::basecamswitchspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, pointcamswitchspeed) == 104, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::pointcamswitchspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, teamwaitingcamswitch) == 108, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::teamwaitingcamswitch");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, baselaunchlevelcameratime) == 112, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::baselaunchlevelcameratime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, baselaunchpodcameratime) == 116, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::baselaunchpodcameratime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, baselaunchfirstcameratime) == 120, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::baselaunchfirstcameratime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, maingameminfollowtime) == 124, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::maingameminfollowtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, maingamemaxfollowtime) == 128, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::maingamemaxfollowtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, maingameminleveltime) == 132, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::maingameminleveltime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, maingamemaxleveltime) == 136, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::maingamemaxleveltime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, maingamemintimeafterlosesdisc) == 140, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::maingamemintimeafterlosesdisc");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, maingamedisttodisctoswitchtolevel) == 144, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::maingamedisttodisctoswitchtolevel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, transsmoothtimetranslation) == 148, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::transsmoothtimetranslation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, transsmoothtimerotation) == 152, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::transsmoothtimerotation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, cameracutangle) == 156, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::cameracutangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, switchfollowplayerafterxseconds) == 160, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::switchfollowplayerafterxseconds");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, maxfollowcamplayercount) == 164, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::maxfollowcamplayercount");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, maingamedisttoplayer) == 168, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::maingamedisttoplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSpectatorSettings, scrumcount) == 172, "offsetof NRadEngine::NRadGame::SR14MPSpectatorSettings::scrumcount");
namespace NRadEngine { namespace NRadGame {
struct SR14MPSettings {
public:
    enum : unsigned __int64 {
        eUseGrabBubble = 0x1, eEnableAimAssist = 0x2, eVulnerableWhenNearDisc = 0x4, eDbgDrawFrisbeeGrabRange = 0x8,
        eDbgDrawFrisbeeWhenInGrabRange = 0x10, eShowFrisbeeReflection = 0x20, eEnableDbgCuttableRendering = 0x40, eEnableDbgCutterRendering = 0x80,
        eHideBody = 0x100, eResetOnScore = 0x200, eFriendlyFire = 0x400, eDisplayStolenMsg = 0x800,
        eEnableStealing = 0x1000, eHoldBallToCap = 0x2000, eReturningFlagScores = 0x4000, eLettingGoResetsCapTimer = 0x8000,
        eFlagInEnemyBaseScores = 0x10000, eDbgRenderGoal = 0x20000, eSwitchTeamOnScore = 0x40000, eSwitchTeamsOnRoundOver = 0x80000,
        eSwitchTeamScoreMsg = 0x100000, eUseRoundTimer = 0x200000, eUseMaxScore = 0x400000, eDbgDrawHitCollisionGeo = 0x800000,
        eUsePunch = 0x1000000, eUsePunchSlowDownPercentage = 0x2000000, eUsePunchSlowDownFixedAmount = 0x4000000, eUsePunchSlownPunchVelocity = 0x8000000,
        eUsePunchSlownPunchForce = 0x10000000, eCanPunchWithDisc = 0x20000000, eUseNewPunchForceSettings = 0x40000000, eNewPunchApplyForceInOppositeDir = 0x80000000,
        eUsePunchBlocking = 0x100000000, eStunOnBlocked = 0x200000000, eCanPunchWhileBlocking = 0x400000000, ePositionalSphereBlocking = 0x800000000,
        eHalfDomeHandBlocking = 0x1000000000, eAllowOneHandedBlocking = 0x2000000000, eRequirePowerToBlock = 0x4000000000, eGesturePositionalHybrid = 0x8000000000,
        eEnableSuddenDeath = 0x10000000000, eUseFirstGoalWinsSuddenDeath = 0x20000000000
    };
    ::NRadEngine::CFlagsT<unsigned __int64,1> flags;
    float frisbeegrabrange;
    float frisbeepossessiontime;
    float frisbeeclearthrowdistance;
    float frisbeecleardistancefromhomegoal;
    float frisbeeinterceptionmindist;
    float aimassisthalfangle;
    float aimassistpassivepercent;
    float aimassistactivepercent;
    float aimassitminangle;
    float aimassitmaxangle;
    float aimassitminanglepercent;
    float aimassitmaxanglepercent;
    float vulnerabledisttodisc;
    ::NRadEngine::CImVector outlinefrisbeecolor;
    ::NRadEngine::CImVector outlinefrisbeespherecolor;
    ::NRadEngine::CImVector outlineorangeteamcolor;
    ::NRadEngine::CImVector outlineblueteamcolor;
    float outlinefrisbeeminfade;
    float outlinefrisbeemaxfade;
    float outlinefrisbeesphereminfade;
    float outlinefrisbeespheremaxfade;
    float dropshadowangle;
    float dropshadowstrength;
    float dropshadowdistance;
    float outlinemindistance;
    float outlinemaxdistance;
    float outlinemindistanceintensity;
    float outlinemaxdistanceintensity;
    float cuttingdistance;
    float cuttingdps;
    float cuttingpowerdrainrate;
    float cutrampupspeed;
    float cutrampdownspeed;
    float cutfadedelay;
    float headhitradius;
    float maxpower;
    float overchargemaxpower;
    float rechargerate;
    float rechargedelay;
    ::NRadEngine::NRadGame::SR14MovementSettings move;
    float detachforce;
    float radiationmaxsuregenrate;
    unsigned int maxscore;
    float roundtime;
    float startshowinghudtimer;
    float teamroomwaittime;
    float pointscorecelebrationtime;
    float pointscorereplaytime;
    float roundovertime;
    float suddendeathregulationovertime;
    float suddendeathroundovertime;
    float suddendeathpreroundwaittime;
    float suddendeathtypefirstgoalwins;
    float ballcaptimer;
    float balluncaptimer;
    ::NRadEngine::SPad<4> padding;
    unsigned __int64 zone0pointvalue;
    unsigned __int64 zone1pointvalue;
    unsigned __int64 zone2pointvalue;
    ::NRadEngine::CImVector tncolor;
    ::NRadEngine::CImVector t0coloractive;
    ::NRadEngine::CImVector t1coloractive;
    ::NRadEngine::NRadGame::SR14MPGunSettings gun;
    float punchstuntimingwindow;
    float punchspeedthreshold;
    float punchradius;
    float punchtimingwindow;
    unsigned __int64 punchschemeidx;
    float punchslowdownpercentage;
    float punchslowdownfixedamt;
    float punchslowdownpunchvelpercentage;
    float punchslowdownpunchforcepercentage;
    float punchslowdownpercentofpunchvelocity;
    float punchslowdownclampmaxpunchspeed;
    float punchslowdownclampmaxvelocity;
    float blockingdrainrate;
    float blockinstantcost;
    float blockingrequiredpower;
    float maximumblocktime;
    float blockcooldowntime;
    float blockpunchcooldowntime;
    float blockedpunchcooldowntime;
    float sphereblockingradius;
    float maxblockheaddist;
    float maxblockhandheight;
    float minblockhandheight;
    unsigned int changed;
    unsigned int loadoutchanged;
    ::NRadEngine::CFixedTable<float,64> punchforces;
    template <class I> int Inspect(I &inspector) {
        {
            CJsonReadContext c_(inspector, "frisbee");
            if (c_) {
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x1ull, RAD_INSPECT_NAME("use_grab_bubble")));
                RAD_INSPECT_AS(frisbeegrabrange, "grab_range");
                RAD_INSPECT_AS(frisbeepossessiontime, "possesion_time");
                RAD_INSPECT_AS(frisbeeclearthrowdistance, "clear_throw_distance");
                RAD_INSPECT_AS(frisbeecleardistancefromhomegoal, "clear_distance_from_home_goal");
                RAD_INSPECT_AS(frisbeeinterceptionmindist, "interception_min_distance");
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x8ull, RAD_INSPECT_NAME("dbg_draw_grab_range")));
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x10ull, RAD_INSPECT_NAME("dbg_draw_when_in_range")));
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x20ull, RAD_INSPECT_NAME("dbg_draw_frisbee_reflection")));
                {
                    CJsonReadContext c_(inspector, "aim_assist");
                    if (c_) {
                        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x2ull, RAD_INSPECT_NAME("enable")));
                        RAD_INSPECT_AS(aimassisthalfangle, "target_choice_half_angle");
                        RAD_INSPECT_AS(aimassitminangle, "min_angle");
                        RAD_INSPECT_AS(aimassitmaxangle, "max_angle");
                        RAD_INSPECT_AS(aimassitminanglepercent, "min_angle_strength");
                        RAD_INSPECT_AS(aimassitmaxanglepercent, "max_angle_strength");
                    }
                }
                {
                    CJsonReadContext c_(inspector, "vulnerable");
                    if (c_) {
                        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x4ull, RAD_INSPECT_NAME("enable_when_near_disc")));
                        RAD_INSPECT_AS(vulnerabledisttodisc, "distance_to_disc");
                    }
                }
            }
        }
        {
            CJsonReadContext c_(inspector, "outline");
            if (c_) {
                RAD_INSPECT_AS(outlinefrisbeecolor, "disc_color");
                RAD_INSPECT_AS(outlinefrisbeespherecolor, "disc_sphere_color");
                RAD_INSPECT_AS(outlineorangeteamcolor, "orange_team_color");
                RAD_INSPECT_AS(outlineblueteamcolor, "blue_team_color");
                RAD_INSPECT_AS(outlinefrisbeeminfade, "disc_min_fade");
                RAD_INSPECT_AS(outlinefrisbeemaxfade, "disc_max_fade");
                RAD_INSPECT_AS(outlinefrisbeesphereminfade, "disc_sphere_min_fade");
                RAD_INSPECT_AS(outlinefrisbeespheremaxfade, "disc_sphere_max_fade");
                RAD_INSPECT_AS(dropshadowangle, "drop_shadow_angle");
                RAD_INSPECT_AS(dropshadowstrength, "drop_shadow_strength");
                RAD_INSPECT_AS(dropshadowdistance, "drop_shadow_distance");
                RAD_INSPECT_AS(outlinemindistance, "min_distance");
                RAD_INSPECT_AS(outlinemaxdistance, "max_distance");
                RAD_INSPECT_AS(outlinemindistanceintensity, "min_dist_strength");
                RAD_INSPECT_AS(outlinemaxdistanceintensity, "max_dist_strength");
            }
        }
        {
            CJsonReadContext c_(inspector, "cutting");
            if (c_) {
                RAD_INSPECT_AS(cuttingdistance, "distance");
                RAD_INSPECT_AS(cuttingdps, "dps");
                RAD_INSPECT_AS(cuttingpowerdrainrate, "power_drain_rate");
                RAD_INSPECT_AS(cutrampupspeed, "ramp_up_speed");
                RAD_INSPECT_AS(cutrampdownspeed, "ramp_down_speed");
                RAD_INSPECT_AS(cutfadedelay, "fade_delay");
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x40ull, RAD_INSPECT_NAME("cuttable_rendering")));
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x80ull, RAD_INSPECT_NAME("cutter_rendering")));
            }
        }
        {
            CJsonReadContext c_(inspector, "projectile");
            if (c_) {
                RAD_CHECK_RETURN(::NRadEngine::Inspect(inspector, gun, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
            }
        }
        {
            CJsonReadContext c_(inspector, "punch");
            if (c_) {
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x1000000ull, RAD_INSPECT_NAME("use_punch")));
                RAD_INSPECT_AS(punchstuntimingwindow, "stun_timing_window");
                RAD_INSPECT_AS(punchspeedthreshold, "speed_threshold");
                RAD_INSPECT_AS(punchradius, "radius");
                RAD_INSPECT_AS(punchschemeidx, "punch_scheme_idx");
                RAD_INSPECT_AS(punchtimingwindow, "timing_window");
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x2000000ull, RAD_INSPECT_NAME("use_punch_slow_down_percentage")));
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x4000000ull, RAD_INSPECT_NAME("use_punch_slow_down_fixed_amt")));
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x8000000ull, RAD_INSPECT_NAME("use_punch_slow_down_punch_velocity")));
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x10000000ull, RAD_INSPECT_NAME("use_punch_slow_down_punch_force")));
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x20000000ull, RAD_INSPECT_NAME("can_punch_with_disc")));
                RAD_INSPECT_AS(punchslowdownpercentage, "punch_slow_down_percentage");
                RAD_INSPECT_AS(punchslowdownfixedamt, "punch_slow_down_fixed_amt");
                RAD_INSPECT_AS(punchslowdownpunchvelpercentage, "punch_slow_down_punch_vel_percentage");
                RAD_INSPECT_AS(punchslowdownpunchforcepercentage, "punch_slow_down_punch_force_percentage");
                {
                    CJsonReadContext c_(inspector, "new_force_settings");
                    if (c_) {
                        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x40000000ull, RAD_INSPECT_NAME("use_new_force_settings")));
                        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x80000000ull, RAD_INSPECT_NAME("force_acts_in_opposite_punch_and_movement_dir")));
                        RAD_INSPECT_AS(punchslowdownpercentofpunchvelocity, "punch_vel_contributes_x_percent");
                        RAD_INSPECT_AS(punchslowdownclampmaxpunchspeed, "clamp_max_punch_speed");
                        RAD_INSPECT_AS(punchslowdownclampmaxvelocity, "clamp_max_vel");
                        RAD_INSPECT_AS(punchforces, "force_piecewise_linear_curve");
                    }
                }
            }
        }
        {
            CJsonReadContext c_(inspector, "punch_blocking");
            if (c_) {
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x100000000ull, RAD_INSPECT_NAME("use_punch_blocking")));
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x200000000ull, RAD_INSPECT_NAME("stun_on_blocked")));
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x400000000ull, RAD_INSPECT_NAME("can_punch_while_blocking")));
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x1000000000ull, RAD_INSPECT_NAME("half_dome_hand_blocking")));
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x800000000ull, RAD_INSPECT_NAME("positional_sphere_blocking")));
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x8000000000ull, RAD_INSPECT_NAME("gesture_positional_hybrid")));
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x2000000000ull, RAD_INSPECT_NAME("allow_one_handed_blocking")));
                RAD_INSPECT_AS(blockinstantcost, "block_instant_cost");
                RAD_INSPECT_AS(blockingdrainrate, "blocking_drain_rate");
                RAD_INSPECT_AS(blockingrequiredpower, "blocking_required_power");
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x4000000000ull, RAD_INSPECT_NAME("require_power_to_block")));
                RAD_INSPECT_AS(maxblockheaddist, "max_block_head_dist");
                RAD_INSPECT_AS(maxblockhandheight, "max_block_hand_height");
                RAD_INSPECT_AS(minblockhandheight, "min_block_hand_height");
                RAD_INSPECT_AS(maximumblocktime, "maximum_block_time");
                RAD_INSPECT_AS(blockcooldowntime, "block_cooldown_time");
                RAD_INSPECT_AS(blockpunchcooldowntime, "block_punch_cooldown_time");
                RAD_INSPECT_AS(blockedpunchcooldowntime, "blocked_punch_cooldown_time");
                RAD_INSPECT_AS(sphereblockingradius, "sphere_blocking_radius");
            }
        }
        {
            CJsonReadContext c_(inspector, "player");
            if (c_) {
                RAD_INSPECT_AS(headhitradius, "head_hit_radius");
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x800000ull, RAD_INSPECT_NAME("dbg_draw_hit_collision_geo")));
                {
                    CJsonReadContext c_(inspector, "battery");
                    if (c_) {
                        RAD_INSPECT_AS(maxpower, "max_power");
                        RAD_INSPECT_AS(overchargemaxpower, "overcharge_max_power");
                        RAD_INSPECT_AS(rechargerate, "recharge_rate");
                        RAD_INSPECT_AS(rechargedelay, "recharge_delay");
                    }
                }
            }
        }
        {
            CJsonReadContext c_(inspector, "movement");
            if (c_) {
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x100ull, RAD_INSPECT_NAME("hide_body")));
                RAD_CHECK_RETURN(::NRadEngine::Inspect(inspector, move, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
            }
        }
        {
            CJsonReadContext c_(inspector, "ride");
            if (c_) {
                RAD_INSPECT_AS(detachforce, "detatch_force");
            }
        }
        {
            CJsonReadContext c_(inspector, "radiation");
            if (c_) {
                RAD_INSPECT_AS(radiationmaxsuregenrate, "max_su_regenrate");
            }
        }
        {
            CJsonReadContext c_(inspector, "game_rules");
            if (c_) {
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x200ull, RAD_INSPECT_NAME("reset_on_score")));
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x400ull, RAD_INSPECT_NAME("friendly_fire")));
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x800ull, RAD_INSPECT_NAME("display_stolen_msg")));
                RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x1000ull, RAD_INSPECT_NAME("enable_stealing")));
                RAD_INSPECT_AS(tncolor, "team_neutral_color");
                RAD_INSPECT_AS(t0coloractive, "team_0_color_active");
                RAD_INSPECT_AS(t1coloractive, "team_1_color_active");
                {
                    CJsonReadContext c_(inspector, "scoring_rules");
                    if (c_) {
                        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x2000ull, RAD_INSPECT_NAME("hold_ball_to_cap")));
                        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x8000ull, RAD_INSPECT_NAME("letting_go_resets_cap_timer")));
                        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x4000ull, RAD_INSPECT_NAME("returning_flag_scores")));
                        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x10000ull, RAD_INSPECT_NAME("flag_in_enemy_base_scores")));
                        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x20000ull, RAD_INSPECT_NAME("dbg_render_goal")));
                        RAD_INSPECT_AS(ballcaptimer, "ball_cap_timer");
                        RAD_INSPECT_AS(balluncaptimer, "ball_uncap_timer");
                        RAD_INSPECT_AS(zone0pointvalue, "zone_0_point_value");
                        RAD_INSPECT_AS(zone1pointvalue, "zone_1_point_value");
                        RAD_INSPECT_AS(zone2pointvalue, "zone_2_point_value");
                    }
                }
                {
                    CJsonReadContext c_(inspector, "team_rules");
                    if (c_) {
                        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x40000ull, RAD_INSPECT_NAME("switch_team_on_score")));
                        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x80000ull, RAD_INSPECT_NAME("switch_teams_on_round_over")));
                        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x100000ull, RAD_INSPECT_NAME("switch_team_score_msg")));
                    }
                }
                {
                    CJsonReadContext c_(inspector, "round_rules");
                    if (c_) {
                        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x200000ull, RAD_INSPECT_NAME("use_round_timer")));
                        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x400000ull, RAD_INSPECT_NAME("use_max_score")));
                        RAD_INSPECT_AS(maxscore, "max_score");
                        RAD_INSPECT_AS(startshowinghudtimer, "start_showing_hud_timer");
                        RAD_INSPECT_AS(roundtime, "round_time");
                        RAD_INSPECT_AS(startshowinghudtimer, "start_showing_hud_timer");
                        RAD_INSPECT_AS(teamroomwaittime, "team_room_wait_time");
                        RAD_INSPECT_AS(pointscorecelebrationtime, "point_score_celebration_time");
                        RAD_INSPECT_AS(pointscorereplaytime, "point_score_replay_time");
                        RAD_INSPECT_AS(roundovertime, "round_over_time");
                        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x10000000000ull, RAD_INSPECT_NAME("enable_sudden_death")));
                        RAD_CHECK_RETURN(::NRadEngine::InspectFlagBit(inspector, flags, 0x20000000000ull, RAD_INSPECT_NAME("sudden_death_type_first_goal_wins")));
                        RAD_INSPECT_AS(suddendeathregulationovertime, "sudden_death_regulation_over_time");
                        RAD_INSPECT_AS(suddendeathtypefirstgoalwins, "sudden_death_round_time");
                        RAD_INSPECT_AS(suddendeathroundovertime, "sudden_death_round_over_time");
                        RAD_INSPECT_AS(suddendeathpreroundwaittime, "sudden_death_pre_round_wait_time");
                    }
                }
            }
        }
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14MPSettings) == 832, "sizeof NRadEngine::NRadGame::SR14MPSettings");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, flags) == 0, "offsetof NRadEngine::NRadGame::SR14MPSettings::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, frisbeegrabrange) == 8, "offsetof NRadEngine::NRadGame::SR14MPSettings::frisbeegrabrange");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, frisbeepossessiontime) == 12, "offsetof NRadEngine::NRadGame::SR14MPSettings::frisbeepossessiontime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, frisbeeclearthrowdistance) == 16, "offsetof NRadEngine::NRadGame::SR14MPSettings::frisbeeclearthrowdistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, frisbeecleardistancefromhomegoal) == 20, "offsetof NRadEngine::NRadGame::SR14MPSettings::frisbeecleardistancefromhomegoal");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, frisbeeinterceptionmindist) == 24, "offsetof NRadEngine::NRadGame::SR14MPSettings::frisbeeinterceptionmindist");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, aimassisthalfangle) == 28, "offsetof NRadEngine::NRadGame::SR14MPSettings::aimassisthalfangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, aimassistpassivepercent) == 32, "offsetof NRadEngine::NRadGame::SR14MPSettings::aimassistpassivepercent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, aimassistactivepercent) == 36, "offsetof NRadEngine::NRadGame::SR14MPSettings::aimassistactivepercent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, aimassitminangle) == 40, "offsetof NRadEngine::NRadGame::SR14MPSettings::aimassitminangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, aimassitmaxangle) == 44, "offsetof NRadEngine::NRadGame::SR14MPSettings::aimassitmaxangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, aimassitminanglepercent) == 48, "offsetof NRadEngine::NRadGame::SR14MPSettings::aimassitminanglepercent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, aimassitmaxanglepercent) == 52, "offsetof NRadEngine::NRadGame::SR14MPSettings::aimassitmaxanglepercent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, vulnerabledisttodisc) == 56, "offsetof NRadEngine::NRadGame::SR14MPSettings::vulnerabledisttodisc");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, outlinefrisbeecolor) == 60, "offsetof NRadEngine::NRadGame::SR14MPSettings::outlinefrisbeecolor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, outlinefrisbeespherecolor) == 64, "offsetof NRadEngine::NRadGame::SR14MPSettings::outlinefrisbeespherecolor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, outlineorangeteamcolor) == 68, "offsetof NRadEngine::NRadGame::SR14MPSettings::outlineorangeteamcolor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, outlineblueteamcolor) == 72, "offsetof NRadEngine::NRadGame::SR14MPSettings::outlineblueteamcolor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, outlinefrisbeeminfade) == 76, "offsetof NRadEngine::NRadGame::SR14MPSettings::outlinefrisbeeminfade");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, outlinefrisbeemaxfade) == 80, "offsetof NRadEngine::NRadGame::SR14MPSettings::outlinefrisbeemaxfade");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, outlinefrisbeesphereminfade) == 84, "offsetof NRadEngine::NRadGame::SR14MPSettings::outlinefrisbeesphereminfade");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, outlinefrisbeespheremaxfade) == 88, "offsetof NRadEngine::NRadGame::SR14MPSettings::outlinefrisbeespheremaxfade");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, dropshadowangle) == 92, "offsetof NRadEngine::NRadGame::SR14MPSettings::dropshadowangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, dropshadowstrength) == 96, "offsetof NRadEngine::NRadGame::SR14MPSettings::dropshadowstrength");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, dropshadowdistance) == 100, "offsetof NRadEngine::NRadGame::SR14MPSettings::dropshadowdistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, outlinemindistance) == 104, "offsetof NRadEngine::NRadGame::SR14MPSettings::outlinemindistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, outlinemaxdistance) == 108, "offsetof NRadEngine::NRadGame::SR14MPSettings::outlinemaxdistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, outlinemindistanceintensity) == 112, "offsetof NRadEngine::NRadGame::SR14MPSettings::outlinemindistanceintensity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, outlinemaxdistanceintensity) == 116, "offsetof NRadEngine::NRadGame::SR14MPSettings::outlinemaxdistanceintensity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, cuttingdistance) == 120, "offsetof NRadEngine::NRadGame::SR14MPSettings::cuttingdistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, cuttingdps) == 124, "offsetof NRadEngine::NRadGame::SR14MPSettings::cuttingdps");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, cuttingpowerdrainrate) == 128, "offsetof NRadEngine::NRadGame::SR14MPSettings::cuttingpowerdrainrate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, cutrampupspeed) == 132, "offsetof NRadEngine::NRadGame::SR14MPSettings::cutrampupspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, cutrampdownspeed) == 136, "offsetof NRadEngine::NRadGame::SR14MPSettings::cutrampdownspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, cutfadedelay) == 140, "offsetof NRadEngine::NRadGame::SR14MPSettings::cutfadedelay");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, headhitradius) == 144, "offsetof NRadEngine::NRadGame::SR14MPSettings::headhitradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, maxpower) == 148, "offsetof NRadEngine::NRadGame::SR14MPSettings::maxpower");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, overchargemaxpower) == 152, "offsetof NRadEngine::NRadGame::SR14MPSettings::overchargemaxpower");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, rechargerate) == 156, "offsetof NRadEngine::NRadGame::SR14MPSettings::rechargerate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, rechargedelay) == 160, "offsetof NRadEngine::NRadGame::SR14MPSettings::rechargedelay");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, move) == 164, "offsetof NRadEngine::NRadGame::SR14MPSettings::move");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, detachforce) == 256, "offsetof NRadEngine::NRadGame::SR14MPSettings::detachforce");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, radiationmaxsuregenrate) == 260, "offsetof NRadEngine::NRadGame::SR14MPSettings::radiationmaxsuregenrate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, maxscore) == 264, "offsetof NRadEngine::NRadGame::SR14MPSettings::maxscore");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, roundtime) == 268, "offsetof NRadEngine::NRadGame::SR14MPSettings::roundtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, startshowinghudtimer) == 272, "offsetof NRadEngine::NRadGame::SR14MPSettings::startshowinghudtimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, teamroomwaittime) == 276, "offsetof NRadEngine::NRadGame::SR14MPSettings::teamroomwaittime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, pointscorecelebrationtime) == 280, "offsetof NRadEngine::NRadGame::SR14MPSettings::pointscorecelebrationtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, pointscorereplaytime) == 284, "offsetof NRadEngine::NRadGame::SR14MPSettings::pointscorereplaytime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, roundovertime) == 288, "offsetof NRadEngine::NRadGame::SR14MPSettings::roundovertime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, suddendeathregulationovertime) == 292, "offsetof NRadEngine::NRadGame::SR14MPSettings::suddendeathregulationovertime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, suddendeathroundovertime) == 296, "offsetof NRadEngine::NRadGame::SR14MPSettings::suddendeathroundovertime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, suddendeathpreroundwaittime) == 300, "offsetof NRadEngine::NRadGame::SR14MPSettings::suddendeathpreroundwaittime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, suddendeathtypefirstgoalwins) == 304, "offsetof NRadEngine::NRadGame::SR14MPSettings::suddendeathtypefirstgoalwins");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, ballcaptimer) == 308, "offsetof NRadEngine::NRadGame::SR14MPSettings::ballcaptimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, balluncaptimer) == 312, "offsetof NRadEngine::NRadGame::SR14MPSettings::balluncaptimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, padding) == 316, "offsetof NRadEngine::NRadGame::SR14MPSettings::padding");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, zone0pointvalue) == 320, "offsetof NRadEngine::NRadGame::SR14MPSettings::zone0pointvalue");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, zone1pointvalue) == 328, "offsetof NRadEngine::NRadGame::SR14MPSettings::zone1pointvalue");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, zone2pointvalue) == 336, "offsetof NRadEngine::NRadGame::SR14MPSettings::zone2pointvalue");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, tncolor) == 344, "offsetof NRadEngine::NRadGame::SR14MPSettings::tncolor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, t0coloractive) == 348, "offsetof NRadEngine::NRadGame::SR14MPSettings::t0coloractive");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, t1coloractive) == 352, "offsetof NRadEngine::NRadGame::SR14MPSettings::t1coloractive");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, gun) == 356, "offsetof NRadEngine::NRadGame::SR14MPSettings::gun");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, punchstuntimingwindow) == 464, "offsetof NRadEngine::NRadGame::SR14MPSettings::punchstuntimingwindow");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, punchspeedthreshold) == 468, "offsetof NRadEngine::NRadGame::SR14MPSettings::punchspeedthreshold");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, punchradius) == 472, "offsetof NRadEngine::NRadGame::SR14MPSettings::punchradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, punchtimingwindow) == 476, "offsetof NRadEngine::NRadGame::SR14MPSettings::punchtimingwindow");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, punchschemeidx) == 480, "offsetof NRadEngine::NRadGame::SR14MPSettings::punchschemeidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, punchslowdownpercentage) == 488, "offsetof NRadEngine::NRadGame::SR14MPSettings::punchslowdownpercentage");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, punchslowdownfixedamt) == 492, "offsetof NRadEngine::NRadGame::SR14MPSettings::punchslowdownfixedamt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, punchslowdownpunchvelpercentage) == 496, "offsetof NRadEngine::NRadGame::SR14MPSettings::punchslowdownpunchvelpercentage");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, punchslowdownpunchforcepercentage) == 500, "offsetof NRadEngine::NRadGame::SR14MPSettings::punchslowdownpunchforcepercentage");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, punchslowdownpercentofpunchvelocity) == 504, "offsetof NRadEngine::NRadGame::SR14MPSettings::punchslowdownpercentofpunchvelocity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, punchslowdownclampmaxpunchspeed) == 508, "offsetof NRadEngine::NRadGame::SR14MPSettings::punchslowdownclampmaxpunchspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, punchslowdownclampmaxvelocity) == 512, "offsetof NRadEngine::NRadGame::SR14MPSettings::punchslowdownclampmaxvelocity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, blockingdrainrate) == 516, "offsetof NRadEngine::NRadGame::SR14MPSettings::blockingdrainrate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, blockinstantcost) == 520, "offsetof NRadEngine::NRadGame::SR14MPSettings::blockinstantcost");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, blockingrequiredpower) == 524, "offsetof NRadEngine::NRadGame::SR14MPSettings::blockingrequiredpower");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, maximumblocktime) == 528, "offsetof NRadEngine::NRadGame::SR14MPSettings::maximumblocktime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, blockcooldowntime) == 532, "offsetof NRadEngine::NRadGame::SR14MPSettings::blockcooldowntime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, blockpunchcooldowntime) == 536, "offsetof NRadEngine::NRadGame::SR14MPSettings::blockpunchcooldowntime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, blockedpunchcooldowntime) == 540, "offsetof NRadEngine::NRadGame::SR14MPSettings::blockedpunchcooldowntime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, sphereblockingradius) == 544, "offsetof NRadEngine::NRadGame::SR14MPSettings::sphereblockingradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, maxblockheaddist) == 548, "offsetof NRadEngine::NRadGame::SR14MPSettings::maxblockheaddist");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, maxblockhandheight) == 552, "offsetof NRadEngine::NRadGame::SR14MPSettings::maxblockhandheight");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, minblockhandheight) == 556, "offsetof NRadEngine::NRadGame::SR14MPSettings::minblockhandheight");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, changed) == 560, "offsetof NRadEngine::NRadGame::SR14MPSettings::changed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, loadoutchanged) == 564, "offsetof NRadEngine::NRadGame::SR14MPSettings::loadoutchanged");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MPSettings, punchforces) == 568, "offsetof NRadEngine::NRadGame::SR14MPSettings::punchforces");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/json/cjsoninspectorread.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14MPSpectatorSettings::Inspect(I &inspector) {
    RAD_INSPECT_AS(followcamoffset, "follow_cam_offset");
    RAD_INSPECT_AS(povoffset, "pov_offset");
    RAD_INSPECT_AS(maxfollowcampitchangle, "max_follow_cam_pitch_angle");
    RAD_INSPECT_AS(smoothtimetranslation, "smooth_time_translation");
    RAD_INSPECT_AS(smoothtimerotation, "smooth_time_rotation");
    RAD_INSPECT_AS(smoothtimecameralenout, "smooth_time_camera_len_out");
    RAD_INSPECT_AS(smoothtimecameralenin, "smooth_time_camera_len_in");
    RAD_INSPECT_AS(smoothtimewhileholdingfrisbee, "smooth_time_while_holding_frisbee");
    RAD_INSPECT_AS(timebetweenheldcamandfollowcam, "time_between_held_cam_and_followcam");
    RAD_INSPECT(fov);
    RAD_INSPECT(endfov);
    RAD_INSPECT(goalendfov);
    RAD_INSPECT(fovblenddistance);
    RAD_INSPECT_AS(smoothtimefov, "smooth_time_fov");
    RAD_INSPECT_AS(collisionradius, "collision_radius");
    RAD_INSPECT_AS(predicitioncollisionradius, "predicition_collision_radius");
    RAD_INSPECT_AS(hideatdisttohead, "hide_at_dist_to_head");
    RAD_INSPECT_AS(levelcameramintime, "level_camera_min_time");
    RAD_INSPECT_AS(levelcameramaxtime, "level_camera_max_time");
    RAD_INSPECT_AS(joustlevelcamtime, "joust_level_cam_time");
    RAD_INSPECT_AS(basecamswitchspeed, "base_cam_switch_speed");
    RAD_INSPECT_AS(pointcamswitchspeed, "point_cam_switch_speed");
    if (CJsonReadContext c_{inspector, "team_waiting_logic"}) {
        RAD_INSPECT_AS(teamwaitingcamswitch, "cam_switch_time");
    }
    if (CJsonReadContext c_{inspector, "base_launch_logic"}) {
        RAD_INSPECT_AS(baselaunchlevelcameratime, "level_cam_time");
        RAD_INSPECT_AS(baselaunchpodcameratime, "pod_cam_time");
        RAD_INSPECT_AS(baselaunchfirstcameratime, "first_follow_cam_time");
    }
    RAD_INSPECT_AS(maingamemintimeafterlosesdisc, "min_time_after_disc_thrown");
    if (CJsonReadContext c_{inspector, "follow_cam_rules"}) {
        RAD_INSPECT_FLAG(flags, 0x1u, "enable_exit_follow_after_max_time_elapsed");
        RAD_INSPECT_FLAG(flags, 0x2u, "enable_min_time_req_to_switch");
        RAD_INSPECT_FLAG(flags, 0x4u, "enable_switch_to_other_player_after_x_seconds");
        RAD_INSPECT_FLAG(flags, 0x8u, "enable_exit_follow_player_to_disc_distance");
        RAD_INSPECT_FLAG(flags, 0x10u, "enable_exit_after_following_n_players");
        RAD_INSPECT_FLAG(flags, 0x20u, "enable_exit_if_n_players_are_nearbys");
        RAD_INSPECT_AS(switchfollowplayerafterxseconds, "switch_follow_player_after_x_seconds");
        RAD_INSPECT_AS(maingameminfollowtime, "min_follow_time");
        RAD_INSPECT_AS(maingamemaxfollowtime, "max_follow_time");
        RAD_INSPECT_AS(maingamedisttodisctoswitchtolevel, "dist_to_disc_to_switch_to_level");
        RAD_INSPECT_AS(maxfollowcamplayercount, "max_follow_cam_player_count");
        RAD_INSPECT_AS(maingamedisttoplayer, "dist_to_player_for_scrum_count");
        RAD_INSPECT_AS(scrumcount, "scrum_count");
    }
    if (CJsonReadContext c_{inspector, "level_cam_rules"}) {
        RAD_INSPECT_FLAG(flags, 0x40u, "enable_exit_level_after_max_time_elapsed");
        RAD_INSPECT_FLAG(flags, 0x80u, "enable_min_time_req_to_switch");
        RAD_INSPECT_FLAG(flags, 0x100u, "enable_exit_if_player_close_to_disc");
        RAD_INSPECT_AS(maingameminleveltime, "min_level_time");
        RAD_INSPECT_AS(maingamemaxleveltime, "max_level_time");
    }
    if (CJsonReadContext c_{inspector, "follow_to_level_transition"}) {
        RAD_INSPECT_AS(transsmoothtimetranslation, "smooth_time_translation");
        RAD_INSPECT_AS(transsmoothtimerotation, "smooth_time_rotation");
        RAD_INSPECT_FLAG(flags, 0x200u, "enable_camera_cut");
        RAD_INSPECT_AS(cameracutangle, "camera_cut_min_angle");
    }
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
}}
