#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "game/r14net/r14netcomponents/cr14netspectatorcameracs.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
struct SGameStateMapping {
public:
    ::NRadEngine::CSymbol64 gamestate;
    ::NRadEngine::NRadGame::SR14NetSpectatorCameraCI::EAutoCameraState camstate;
    ::NRadEngine::SPad<4> pad;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SGameStateMapping) == 16, "sizeof NRadEngine::NRadGame::SGameStateMapping");
static_assert(offsetof(::NRadEngine::NRadGame::SGameStateMapping, gamestate) == 0, "offsetof NRadEngine::NRadGame::SGameStateMapping::gamestate");
static_assert(offsetof(::NRadEngine::NRadGame::SGameStateMapping, camstate) == 8, "offsetof NRadEngine::NRadGame::SGameStateMapping::camstate");
static_assert(offsetof(::NRadEngine::NRadGame::SGameStateMapping, pad) == 12, "offsetof NRadEngine::NRadGame::SGameStateMapping::pad");
#include "engine/libs/crypt/crypt.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"

#include "engine/libs/components/ccanvasuics.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/simulation/cbvhtree.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/gs/cgrenderer.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/numerics/sphericalharmonics.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/vr/cvr.h"
#include "engine/libs/animation/cspringblend.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/nodes/ccameranode.h"
#include "engine/libs/viewer/cviewercamera.h"
#include "game/r14/r14utils/sr14gamesettings.h"
#include <float.h>
#include "game/r14/r14components/cr14bodycs.h"
#include "game/r14/r14components/cr14frisbeecs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14net/r14netcomponents/cr14nettouchinteractcs.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14net/r14netgame/r14mpsettings.h"
#include <limits.h>
#include <math.h>

namespace NRadEngine { namespace NRadGame {
namespace R14MP { SR14MPSpectatorSettings &SpectatorSettings(); }

static CSymbol64 kOrangePodCamera = RAD_SYM("orange_base_pods");
static CSymbol64 kBluePodCamera = RAD_SYM("blue_base_pods");
static CSymbol64 kMenuGamespace = RAD_SYM("mnu_master_mp_ingame");
static CSymbol64 kBaseCameras[] = { RAD_SYM("orange_base"), RAD_SYM("blue_base") };
static unsigned __int64 kBaseCameraCount = 2;
static unsigned __int64 kBaseCameraIdx = 0;
static CSymbol64 kOrangeScoreCameras[] = { RAD_SYM("orange_goal"), RAD_SYM("orange_goal_corner_low"), RAD_SYM("orange_goal_pov"), RAD_SYM("orange_birdseye") };
static CSymbol64 kBlueScoreCameras[] = { RAD_SYM("blue_goal"), RAD_SYM("blue_goal_corner_low"), RAD_SYM("blue_goal_pov"), RAD_SYM("blue_birdseye") };
static SGameStateMapping kStateMapping[] = {
    { RAD_SYM("team_room_wait_enter"), SR14NetSpectatorCameraCI::eBaseWaiting },
    { RAD_SYM("team_room_wait_update"), SR14NetSpectatorCameraCI::eBaseWaiting },
    { RAD_SYM("pre_match_enter"), SR14NetSpectatorCameraCI::eBaseWaiting },
    { RAD_SYM("pre_match_wait_for_ready_enter"), SR14NetSpectatorCameraCI::eBaseWaiting },
    { RAD_SYM("pre_match_wait_for_ready_update"), SR14NetSpectatorCameraCI::eBaseWaiting },
    { RAD_SYM("round_start"), SR14NetSpectatorCameraCI::eBaseLaunch },
    { RAD_SYM("pre_launch_enter"), SR14NetSpectatorCameraCI::eBaseLaunch },
    { RAD_SYM("pre_launch_update"), SR14NetSpectatorCameraCI::eBaseLaunch },
    { RAD_SYM("main_loop_enter"), SR14NetSpectatorCameraCI::eMainGame },
    { RAD_SYM("main_loop_update"), SR14NetSpectatorCameraCI::eMainGame },
    { RAD_SYM("point_score_enter"), SR14NetSpectatorCameraCI::ePointScore },
    { RAD_SYM("point_score_update"), SR14NetSpectatorCameraCI::ePointScore },
    { RAD_SYM("point_score_replay_enter"), SR14NetSpectatorCameraCI::ePointScore },
    { RAD_SYM("point_score_replay_update"), SR14NetSpectatorCameraCI::ePointScore },
    { RAD_SYM("round_over_enter"), SR14NetSpectatorCameraCI::eRoundEnd },
    { RAD_SYM("round_over_update"), SR14NetSpectatorCameraCI::eRoundEnd },
};
static unsigned int kSystemEnable = 0;
static unsigned int kSpectatorInVRMode = 0;
}}
namespace NRadEngine { namespace NRadGame {
static SR14NetSpectatorCameraCI::STeamId RemapPlayerNumber(unsigned short number)
{
    SR14NetSpectatorCameraCI::STeamId teamid;
    if (number == 0) {
        teamid.teamslot = 4;
        teamid.teamidx = 0;
    } else if (number <= 5) {
        teamid.teamslot = number - 1;
        teamid.teamidx = 1;
    } else {
        teamid.teamslot = number - 6;
        teamid.teamidx = 0;
    }
    return teamid;
}
}}
namespace NRadEngine { namespace NRadGame {

static SR14NetUserId GetActiveUserId(CncaGameSpace::MT *gamespace, const SR14NetSpectatorCameraCI::STeamId &teamid)
{
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    return net.UserId(teamid.teamidx, teamid.teamslot);
}
}}

namespace NRadEngine { namespace NRadGame {
static SActor GetActiveActor(CncaGameSpace::MT *gamespace, const SR14NetSpectatorCameraCI::STeamId &teamid)
{
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    SR14NetUserId userid = net.UserId(teamid.teamidx, teamid.teamslot);
    if (userid == net.UserId() || net.IsGhost(userid))
        return SActor();
    return net.UserActor(userid).actor;
}
}}

namespace NRadEngine { namespace NRadGame {
static SActorGUID GetActiveActorGUID(CncaGameSpace::MT *gamespace, const SR14NetSpectatorCameraCI::STeamId &teamid)
{
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    SR14NetUserId userid = net.UserId(teamid.teamidx, teamid.teamslot);
    if (userid == net.UserId() || net.IsGhost(userid))
        return SActorGUID();
    return net.UserActor(userid);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetSpectatorCameraCS::InitSpectatorCameraCI(SR14NetSpectatorCameraCI &ci, const SR14NetSpectatorCameraCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = uint16_(dataidx);
    ci.input.Find(gamespace, compid.actor, kEmptySymbol);
    if (!ci.input.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netspectatorcameracs.cpp", 0xbb, RAD_SYM("RAD:DATA ERROR"), "Couldn't find input component on actor %s!", gamespace->ActorName(compid.actor).String());
    const CTableXT<SInputActionData> &inputs = cd.inputs;
    ci.input.compsys->BindInputs(ci.input.Component(), (unsigned __int64)this, inputs, 0);
    for (unsigned __int64 i = 0; i < inputs.Used(); ++i) {
        if (inputs[i].action == RAD_SYM("0"))
            ci.inumbers[0] = i;
        else if (inputs[i].action == RAD_SYM("1"))
            ci.inumbers[1] = i;
        else if (inputs[i].action == RAD_SYM("2"))
            ci.inumbers[2] = i;
        else if (inputs[i].action == RAD_SYM("3"))
            ci.inumbers[3] = i;
        else if (inputs[i].action == RAD_SYM("4"))
            ci.inumbers[4] = i;
        else if (inputs[i].action == RAD_SYM("5"))
            ci.inumbers[5] = i;
        else if (inputs[i].action == RAD_SYM("6"))
            ci.inumbers[6] = i;
        else if (inputs[i].action == RAD_SYM("7"))
            ci.inumbers[7] = i;
        else if (inputs[i].action == RAD_SYM("8"))
            ci.inumbers[8] = i;
        else if (inputs[i].action == RAD_SYM("9"))
            ci.inumbers[9] = i;
        else if (inputs[i].action == RAD_SYM("AutoCamera"))
            ci.iautocamera = i;
        else if (inputs[i].action == RAD_SYM("SwitchToPoV"))
            ci.iswitchtopov = i;
        else if (inputs[i].action == RAD_SYM("SwitchToFollow"))
            ci.iswitchtofollow = i;
        else if (inputs[i].action == RAD_SYM("SwitchToLevel"))
            ci.iswitchtolvl = i;
        else if (inputs[i].action == RAD_SYM("SwitchToDisc"))
            ci.iswitchtodisc = i;
        else if (inputs[i].action == RAD_SYM("ToggleDbgCam"))
            ci.idbgcam = i;
        else if (inputs[i].action == RAD_SYM("SwitchToSideFieldCamera"))
            ci.iswitchtosidefieldcamera = i;
        else if (inputs[i].action == RAD_SYM("ToggleUIState"))
            ci.itoggleuistate = i;
        else if (inputs[i].action == RAD_SYM("TeleportToNextLevelCamera"))
            ci.iteleporttonextlevelcamera = i;
        else if (inputs[i].action == RAD_SYM("TeleportToPreviousLevelCamera"))
            ci.iteleporttopreviouslevelcamera = i;
    }
    ci.curplayer = SR14NetSpectatorCameraCI::STeamId();
    ci.curmode = SR14NetSpectatorCameraCI::eLevel;
    ci.curlvlcamera = 0xffff;
    ci.cameratimer = INFINITY;
    ci.autocamtimer = 0.0f;
    ci.autocamstate = SR14NetSpectatorCameraCI::eNone;
    ci.mainupdate.substate = SR14NetSpectatorCameraCI::eNone;
    ci.autocameramode = 1;
    ci.cameracut = 0;
    ci.uistate = SR14NetSpectatorCameraCI::eUIFull;
    const SR14MPSpectatorSettings &settings = R14MP::SpectatorSettings();
    ci.cameralen.Reset(settings.followcamoffset.Mag());
    ci.rotsmoothtime.Reset(settings.smoothtimerotation);
    ci.rotsmoothtime.SetSmoothTime(1.0f);
    ci.timesinceholdingfrisbee = 0.0f;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetSpectatorCameraCS::EnableRemoteHead(SActor actor, unsigned int enable)
{
    CLocalComponentHandle<CModelCS> headh;
    headh.Find((CncaGameSpace::MT *)globalgs, actor, RAD_SYM("head"));
    if (!headh.Valid())
        return 0;
    headh.ComponentSystem<CModelCS>()->DeferredSetVisible(headh.Component(), enable);
    return 1;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetSpectatorCameraCS::EnableRemoteUI(SActor actor, unsigned int enable)
{
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    SR14NetUserId userid = net.UserId(SActorGUID(gamespace->LevelName(), actor));
    CLocalComponentHandle<CCanvasUICS> uih;
    uih.Find((CncaGameSpace::MT *)globalgs, actor, RAD_SYM("ui_name_text"));
    if (!uih.Valid())
        return;
    if (CCanvasUICS::MT *uics = uih.ComponentSystem<CCanvasUICS>()) {
        if (enable) {
            if (!net.IsGhost(userid))
                uics->DeferredEnableComponent(uih.Component(), eEnableComponent);
        } else {
            uics->DeferredDisableComponent(uih.Component(), eEnableComponent);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetSpectatorCameraCS::EnableRemoteHeads()
{
    for (unsigned short teamidx = 0; teamidx < 2; ++teamidx) {
        for (unsigned short remoteidx = 0; remoteidx < 5; ++remoteidx) {
            SActor actor = GetActiveActor((CncaGameSpace::MT *)globalgs, SR14NetSpectatorCameraCI::STeamId(teamidx, remoteidx));
            EnableRemoteHead(actor, 1);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetSpectatorCameraCS::EnableRemoteBodies()
{
    for (unsigned short teamidx = 0; teamidx < 2; ++teamidx) {
        for (unsigned short remoteidx = 0; remoteidx < 5; ++remoteidx) {
            CLocalComponentHandle<CR14BodyCS> bodyh((CncaGameSpace::MT *)globalgs, GetActiveActor((CncaGameSpace::MT *)globalgs, SR14NetSpectatorCameraCI::STeamId(teamidx, remoteidx)), kEmptySymbol);
            if (bodyh.Valid())
                bodyh.ComponentSystem<CR14BodyCS>()->DeferredSetBodyVisible(bodyh.Component(), 1);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetSpectatorCameraCS::EnableRemoteUI()
{
    for (unsigned short teamidx = 0; teamidx < 2; ++teamidx) {
        for (unsigned short remoteidx = 0; remoteidx < 5; ++remoteidx) {
            EnableRemoteUI(GetActiveActor((CncaGameSpace::MT *)globalgs, SR14NetSpectatorCameraCI::STeamId(teamidx, remoteidx)), 1);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetSpectatorCameraCS::HideShowPlayers(const C3Vector &camerapos)
{
    const SR14MPSpectatorSettings &settings = R14MP::SpectatorSettings();
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    for (unsigned short teamidx = 0; teamidx < 2; ++teamidx) {
        for (unsigned short remoteidx = 0; remoteidx < 5; ++remoteidx) {
            SR14NetSpectatorCameraCI::STeamId teamid(teamidx, remoteidx);
            SR14NetUserId userid = net.UserId(teamid.teamidx, teamid.teamslot);
            if (userid == net.UserId() || net.IsGhost(userid))
                continue;
            SActor actor = GetActiveActor((CncaGameSpace::MT *)globalgs, teamid);
            CLocalComponentHandle<CR14BodyCS> bodyh((CncaGameSpace::MT *)globalgs, actor, kEmptySymbol);
            if (!bodyh.Valid())
                continue;
            CR14BodyCS::MT *bodycs = bodyh.ComponentSystem<CR14BodyCS>();
            if (!bodycs)
                continue;
            float dist = (camerapos - bodycs->HelmetTransform(bodyh.Component()).T()).Mag();
            if (dist < settings.hideatdisttohead) {
                EnableRemoteHead(actor, 0);
                bodycs->DeferredSetBodyVisible(bodyh.Component(), 0);
            } else {
                EnableRemoteHead(actor, 1);
                bodycs->DeferredSetBodyVisible(bodyh.Component(), 1);
            }
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned short CR14NetSpectatorCameraCS::FindLevelCamera(SR14NetSpectatorCameraCI &ci, const SR14NetSpectatorCameraCD::SProperties &cd, const C3Vector &discpos, unsigned short curcamera, unsigned int force) const
{
    const SR14MPSpectatorSettings &settings = R14MP::SpectatorSettings();
    if (ci.cameratimer < settings.levelcameramintime && !force)
        return curcamera;
    int highestpriority = INT_MIN;
    unsigned short bestcamidx = 0xffff;
    for (unsigned short cameraidx = 0, used = uint16_(cd.cameras.Used()); cameraidx < used; ++cameraidx) {
        for (const COBB obb : cd.cameras[cameraidx].volumes) {
            if (obb.Encloses(discpos)) {
                int p = cd.cameras[cameraidx].priority;
                if (p > highestpriority) {
                    bestcamidx = cameraidx;
                    highestpriority = p;
                    break;
                }
            }
        }
    }
    if (bestcamidx != curcamera || force) {
        ci.cameratimer = 0.0f;
        ci.autocamtimer = 0.0f;
    }
    return bestcamidx;
}
}}

namespace NRadEngine { namespace NRadGame {
static unsigned short FindCamera(const SR14NetSpectatorCameraCD::SProperties &cd, CSymbol64 name)
{
    for (unsigned short cameraidx = 0, used = uint16_(cd.cameras.Used()); cameraidx < used; ++cameraidx) {
        if (cd.cameras[cameraidx].name == name)
            return cameraidx;
    }
    return 0xffff;
}

static unsigned short NextCameraIdx(const SR14NetSpectatorCameraCD::SProperties &cd, const CSymbol64 *names, unsigned __int64 count, unsigned __int64 &idx)
{
    if (idx == count - 1)
        idx = 0;
    else
        ++idx;
    return FindCamera(cd, names[idx]);
}
}}

namespace NRadEngine { namespace NRadGame {
SR14NetSpectatorCameraCI::STeamId CR14NetSpectatorCameraCS::FindClosestPlayerToDisc(const SR14NetSpectatorCameraCI::STeamId &curclosest, const C3Vector &discpos, unsigned short preferedteam) const
{
    SR14NetSpectatorCameraCI::STeamId closestid;
    float mindist = INFINITY;
    for (unsigned short teamidx = 0; teamidx < 2; ++teamidx) {
        if (preferedteam != 0xffff && preferedteam != teamidx)
            continue;
        for (unsigned short remoteidx = 0; remoteidx < 5; ++remoteidx) {
            SR14NetSpectatorCameraCI::STeamId id(teamidx, remoteidx);
            CLocalComponentHandle<CTransformCS> transfh((CncaGameSpace::MT *)globalgs, GetActiveActor((CncaGameSpace::MT *)globalgs, id), kEmptySymbol);
            if (!transfh.Valid())
                continue;
            CTransformCS::MT *xfcs = transfh.ComponentSystem<CTransformCS>();
            const C3Vector pos = xfcs->LocalTransform(transfh.Component()).T();
            float d = (pos - discpos).SquaredMag();
            if (d < mindist && id != curclosest) {
                mindist = d;
                closestid = id;
            }
        }
    }
    if (closestid == SR14NetSpectatorCameraCI::STeamId())
        return curclosest;
    return closestid;
}
}}

namespace NRadEngine { namespace NRadGame {
float CR14NetSpectatorCameraCS::DistancePlayerToDisc(SR14NetSpectatorCameraCI::STeamId curplayer, const C3Vector &discpos)
{
    CLocalComponentHandle<CTransformCS> playerh((CncaGameSpace::MT *)globalgs, GetActiveActor((CncaGameSpace::MT *)globalgs, curplayer), kEmptySymbol);
    if (!playerh.Valid())
        return 0.0f;
    CTransformCS::MT *xfcs = playerh.ComponentSystem<CTransformCS>();
    const C3Vector playerpos = xfcs->LocalTransform(playerh.Component()).T();
    return (playerpos - discpos).Mag();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetSpectatorCameraCS::ProximityCountToPlayer(const SR14NetSpectatorCameraCD::SProperties &cd, SR14NetSpectatorCameraCI &ci, SR14NetSpectatorCameraCI::STeamId curplayer, float dist)
{
    int count = 0;
    CLocalComponentHandle<CTransformCS> playerh((CncaGameSpace::MT *)globalgs, GetActiveActor((CncaGameSpace::MT *)globalgs, curplayer), kEmptySymbol);
    if (!playerh.Valid())
        return 0;
    CTransformCS::MT *xfcs = playerh.ComponentSystem<CTransformCS>();
    const C3Vector playerpos = xfcs->LocalTransform(playerh.Component()).T();
    for (unsigned short teamidx = 0; teamidx < 2; ++teamidx) {
        for (unsigned short remoteidx = 0; remoteidx < 5; ++remoteidx) {
            SR14NetSpectatorCameraCI::STeamId id(teamidx, remoteidx);
            if (id == curplayer)
                continue;
            CLocalComponentHandle<CTransformCS> transfh((CncaGameSpace::MT *)globalgs, GetActiveActor((CncaGameSpace::MT *)globalgs, id), kEmptySymbol);
            if (transfh.Valid()) {
                const C3Vector pos = xfcs->LocalTransform(transfh.Component()).T();
                float d = (pos - playerpos).SquaredMag();
                if (d < dist)
                    ++count;
            }
        }
    }
    return count;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetSpectatorCameraCS::EnterStateLogic(const SR14NetSpectatorCameraCD::SProperties &data, SR14NetSpectatorCameraCI &ci)
{
    switch (ci.autocamstate) {
    case SR14NetSpectatorCameraCI::eBaseWaiting:
        kBaseCameraIdx = 0;
        ci.curlvlcamera = FindCamera(data, kBaseCameras[kBaseCameraIdx]);
        ci.autocamtimer = 0.0f;
        ci.curmode = SR14NetSpectatorCameraCI::eLevel;
        break;
    case SR14NetSpectatorCameraCI::eBaseLaunch:
        ci.autocamtimer = 0.0f;
        ci.baselaunch.substate = SR14NetSpectatorCameraCI::eBaseLaunchLevelCam;
        ci.curmode = SR14NetSpectatorCameraCI::eLevel;
        break;
    case SR14NetSpectatorCameraCI::eMainGame:
        ci.autocamtimer = 0.0f;
        ci.curmode = SR14NetSpectatorCameraCI::eFollow;
        ci.mainupdate.followplayercount = 1;
        ci.mainupdate.followcam = 1;
        ci.mainupdate.substate = SR14NetSpectatorCameraCI::eMainGameLaunch;
        break;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetSpectatorCameraCS::SwitchAutoCameraState(const SR14NetSpectatorCameraCD::SProperties &cd, SR14NetSpectatorCameraCI &ci)
{
    const CSymbol64 gamestate = gamespace->GameMT<CR14Game>()->NetGameMT()->Symbol(RAD_SYM("game_state"));
    const SR14NetSpectatorCameraCI::EAutoCameraState curstate = ci.autocamstate;
    SR14NetSpectatorCameraCI::EAutoCameraState nextstate = curstate;
    for (unsigned __int64 i = 0; i < sizeof(kStateMapping) / sizeof(kStateMapping[0]); ++i) {
        if (kStateMapping[i].gamestate == gamestate) {
            nextstate = kStateMapping[i].camstate;
            break;
        }
    }
    if (curstate != nextstate) {
        ci.autocamtimer = 0.0f;
        ci.autocamstate = nextstate;
        EnterStateLogic(cd, ci);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetSpectatorCameraCS::UpdateAutoCamera(const SR14NetSpectatorCameraCD::SProperties &cd, SR14NetSpectatorCameraCI &ci, const C3Vector &discpos)
{
    const SR14MPSpectatorSettings &settings = R14MP::SpectatorSettings();
    float dt = GameSpaceClock()->RealTimeDelta();
    ci.cameratimer += dt;
    ci.autocamtimer += dt;
    SwitchAutoCameraState(cd, ci);
    switch (ci.autocamstate) {
    case SR14NetSpectatorCameraCI::eBaseWaiting:
        if (ci.autocamtimer >= settings.teamwaitingcamswitch) {
            ci.curlvlcamera = NextCameraIdx(cd, kBaseCameras, kBaseCameraCount, kBaseCameraIdx);
            ci.autocamtimer = 0.0f;
            ci.curmode = SR14NetSpectatorCameraCI::eLevel;
        }
        break;
    case SR14NetSpectatorCameraCI::eBaseLaunch:
        switch (ci.baselaunch.substate) {
        case SR14NetSpectatorCameraCI::eBaseLaunchLevelCam:
            ci.curlvlcamera = FindLevelCamera(ci, cd, discpos, ci.curlvlcamera, 0);
            if (ci.autocamtimer >= settings.baselaunchlevelcameratime) {
                if (GameSpaceClock()->RealTimeDeltaUs() % 2 * 2 == 0) {
                    ci.curlvlcamera = FindCamera(cd, kBluePodCamera);
                    ci.baselaunch.randomteampicked = 0;
                } else {
                    ci.curlvlcamera = FindCamera(cd, kOrangePodCamera);
                    ci.baselaunch.randomteampicked = 1;
                }
                ci.autocamtimer = 0.0f;
                ci.cameratimer = 0.0f;
                ci.baselaunch.substate = SR14NetSpectatorCameraCI::eBaseLaunchPod;
                ci.curmode = SR14NetSpectatorCameraCI::eLevel;
            }
            break;
        case SR14NetSpectatorCameraCI::eBaseLaunchPod:
            if (ci.autocamtimer >= settings.baselaunchpodcameratime) {
                ci.autocamtimer = 0.0f;
                ci.baselaunch.substate = SR14NetSpectatorCameraCI::eBaseLaunchFollowFirstPerson;
                ci.curmode = SR14NetSpectatorCameraCI::eFollow;
                ci.curplayer = FindClosestPlayerToDisc(ci.curplayer, discpos, ci.baselaunch.randomteampicked);
            }
            break;
        case SR14NetSpectatorCameraCI::eBaseLaunchFollowFirstPerson:
            if (ci.autocamtimer >= settings.baselaunchfirstcameratime) {
                ci.autocamtimer = 0.0f;
                ci.baselaunch.substate = SR14NetSpectatorCameraCI::eBaseLaunchFollowSecondPerson;
                ci.curmode = SR14NetSpectatorCameraCI::eFollow;
                ci.curplayer = FindClosestPlayerToDisc(ci.curplayer, discpos, (ci.baselaunch.randomteampicked + 1) % 2);
            }
            break;
        case SR14NetSpectatorCameraCI::eBaseLaunchFollowSecondPerson:
            ci.curmode = SR14NetSpectatorCameraCI::eFollow;
            break;
        }
        break;
    case SR14NetSpectatorCameraCI::eMainGame:
        if (ci.mainupdate.substate == SR14NetSpectatorCameraCI::eMainGameLaunch) {
            ci.autocamtimer = 0.0f;
            ci.cameratimer = 0.0f;
            SR14NetSpectatorCameraCI::STeamId closestplayer = FindClosestPlayerToDisc(ci.curplayer, discpos, 0xffff);
            float d = DistancePlayerToDisc(closestplayer, discpos);
            static float kDist = 10.0f;
            if (d <= kDist) {
                ci.curmode = SR14NetSpectatorCameraCI::eLevel;
                ci.curlvlcamera = FindLevelCamera(ci, cd, discpos, ci.curlvlcamera, 1);
                ci.mainupdate.substate = SR14NetSpectatorCameraCI::eMainGameUpdate;
            }
        } else if (ci.curmode == SR14NetSpectatorCameraCI::eFollow) {
            if (settings.flags.True(2)) {
                if (ci.autocamtimer < settings.maingameminfollowtime)
                    break;
            }
            if (settings.flags.True(1)) {
                if (ci.autocamtimer >= settings.maingamemaxfollowtime) {
                    ci.autocamtimer = 0.0f;
                    ci.cameratimer = 0.0f;
                    ci.curlvlcamera = FindLevelCamera(ci, cd, discpos, ci.curlvlcamera, 1);
                    ci.curmode = SR14NetSpectatorCameraCI::eSideFieldCamera;
                    break;
                }
            }
            if (settings.flags.True(4)) {
                if (ci.autocamtimer >= settings.switchfollowplayerafterxseconds) {
                    SR14NetSpectatorCameraCI::STeamId lastplayer = ci.curplayer;
                    ci.curplayer = FindClosestPlayerToDisc(ci.curplayer, discpos, 0xffff);
                    if (ci.curplayer != lastplayer) {
                        ci.autocamtimer = 0.0f;
                        ++ci.mainupdate.followplayercount;
                        ci.curmode = SR14NetSpectatorCameraCI::eFollow;
                        break;
                    }
                }
            }
            if (settings.flags.True(8)) {
                if (DistancePlayerToDisc(ci.curplayer, discpos) >= settings.maingamedisttodisctoswitchtolevel) {
                    ci.autocamtimer = 0.0f;
                    ci.cameratimer = 0.0f;
                    ci.curlvlcamera = FindLevelCamera(ci, cd, discpos, ci.curlvlcamera, 1);
                    ci.curmode = SR14NetSpectatorCameraCI::eSideFieldCamera;
                    break;
                }
            }
            if (settings.flags.True(16)) {
                if (ci.mainupdate.followplayercount == settings.maxfollowcamplayercount) {
                    ci.autocamtimer = 0.0f;
                    ci.cameratimer = 0.0f;
                    ci.mainupdate.followplayercount = 0;
                    ci.curmode = SR14NetSpectatorCameraCI::eSideFieldCamera;
                    ci.curlvlcamera = FindLevelCamera(ci, cd, discpos, ci.curlvlcamera, 1);
                    break;
                }
            }
            if (settings.flags.True(32)) {
                int p = ProximityCountToPlayer(cd, ci, ci.curplayer, settings.maingamedisttoplayer);
                if (p > settings.scrumcount) {
                    ci.autocamtimer = 0.0f;
                    ci.cameratimer = 0.0f;
                    ci.mainupdate.followplayercount = 0;
                    ci.curmode = SR14NetSpectatorCameraCI::eSideFieldCamera;
                    ci.curlvlcamera = FindLevelCamera(ci, cd, discpos, ci.curlvlcamera, 1);
                    break;
                }
            }
        } else if (ci.curmode == SR14NetSpectatorCameraCI::eLevel) {
            if (ci.autocamtimer >= settings.joustlevelcamtime) {
                ci.autocamtimer = 0.0f;
                ci.cameratimer = 0.0f;
                ci.curmode = SR14NetSpectatorCameraCI::eSideFieldCamera;
            }
        } else if (ci.curmode == SR14NetSpectatorCameraCI::eSideFieldCamera) {
            if (settings.flags.True(128)) {
                if (ci.autocamtimer < settings.maingameminleveltime)
                    break;
            }
            if (settings.flags.True(64)) {
                if (ci.autocamtimer >= settings.maingamemaxleveltime) {
                    ci.curplayer = FindClosestPlayerToDisc(ci.curplayer, discpos, 0xffff);
                    ci.autocamtimer = 0.0f;
                    ++ci.mainupdate.followplayercount;
                    ci.curmode = SR14NetSpectatorCameraCI::eFollow;
                    break;
                }
            }
            if (settings.flags.True(256)) {
                SR14NetSpectatorCameraCI::STeamId closetplayer;
                closetplayer = FindClosestPlayerToDisc(closetplayer, discpos, 0xffff);
                if (closetplayer != SR14NetSpectatorCameraCI::STeamId()) {
                    float mind = settings.maingamedisttodisctoswitchtolevel;
                    if (DistancePlayerToDisc(closetplayer, discpos) <= mind) {
                        ci.autocamtimer = 0.0f;
                        ci.cameratimer = 0.0f;
                        ci.curplayer = closetplayer;
                        ci.curmode = SR14NetSpectatorCameraCI::eFollow;
                    }
                }
            }
        }
        break;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetSpectatorCameraCS::ExitCameraMode(const SR14NetSpectatorCameraCD::SProperties &cd, SR14NetSpectatorCameraCI &ci)
{
    CR14Game::MT &game = *gamespace->GameMT<CR14Game>();
    ci.dbgcamenabled = 0;
    ci.autocameramode = 0;
    ci.cameracut = 1;
    if (game.DebugCameraEnabled()) {
        game.DeferredToggleDebugCamera();
        gamespace->GameMT()->DeferredSetIgnoreViewerCamera(1);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetSpectatorCameraCS::QueryCollision(SR14NetSpectatorCameraCI &ci, const CRay &r, float &t, C3Vector &colpt, float radius)
{
    t = 1.0f;
    if (r.dir.Mag() == 0.0f) {
        t = 0.0f;
        return 1;
    }
    C3Vector zaxis = r.dir.Normalized();
    C3Vector xaxis = zaxis.Perp();
    C3Vector yaxis = C3Vector::Cross(zaxis, xaxis);
    C3Vector pts[16];
    GenerateJitteredCosHemisphere(pts, 4);
    for (C3Vector &p : pts)
        p = r.origin + radius * (p.x * xaxis + p.y * yaxis + p.z * zaxis) + r.dir;
    unsigned int hit = 0;
    for (C3Vector p : pts) {
        SBVHHit hitdata;
        CncaGameSpace::MT *gs = 0;
        CRay intersectray(r.origin, p - r.origin);
        unsigned int phit = gamespace->StaticRaycast(intersectray, hitdata, gs);
        if (phit && hitdata.t < t) {
            t = hitdata.t;
            colpt = intersectray.origin + intersectray.dir * t;
            hit = 1;
        }
    }
    hit = hit && t < 1.0f;
    return hit;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetSpectatorCameraCS::PlayerHoldingFrisbee(const SR14NetSpectatorCameraCI::STeamId &curplayer)
{
    CR14NetGameMT &netgame = *gamespace->GameMT<CR14Game>()->NetGameMT();
    if (frisbeeneth.Valid()) {
        CR14NetTouchInteractCS::MT *netcs = frisbeeneth.ComponentSystem<CR14NetTouchInteractCS>();
        SR14NetUserId ownerid = netcs->OwnerID(frisbeeneth.Component());
        if (ownerid == netgame.UserId(curplayer.teamidx, curplayer.teamslot) && netcs->Held(frisbeeneth.Component()))
            return 1;
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetSpectatorCameraCS::Initialize()
{
    inputcs = gamespace->GetST()->FindComponentSystem<CInputCS>()->GetMT();
    if (inputcs == nullptr)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netspectatorcameracs.cpp", 0x3c8, RAD_SYM("RAD:CODE ERROR"), "CInputCS not found in game space during Initialize");
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14NetSpectatorCameraCS::InitSpectatorCameraCI, 0));
    activecamera = 0;
    frisbeeh.Find(gamespace, RAD_SYM("game_frisbee"), kEmptySymbol);
    frisbeeneth.Find(gamespace, RAD_SYM("game_frisbee"), kEmptySymbol);
    globalgs = (NRadEngine_CncaGameSpace_MT *)gamespace->GameMT<CR14Game>()->GlobalGameSpace()->GetMT();
    return 0;
}
}}

#include "game/r14net/r14netcomponents/cr14netspectatorcameracs.h"
namespace NRadEngine { namespace NRadGame {
int CR14NetSpectatorCameraCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetSpectatorCameraCS::EnableSystem(CncaGameSpace::MT *gamespace)
{
    kSystemEnable = 1;
    CLocalComponentHandle<CR14BodyCS> bodyh(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (bodyh.Valid())
        bodyh.ComponentSystem<CR14BodyCS>()->DeferredSetBodyVisible(bodyh.Component(), 0);
    gamespace->GameMT()->DeferredSetIgnoreViewerCamera(1);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetSpectatorCameraCS::DisableSystem(CncaGameSpace::MT *gamespace)
{
    kSystemEnable = 0;
    CLocalComponentHandle<CR14BodyCS> bodyh(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (bodyh.Valid())
        bodyh.ComponentSystem<CR14BodyCS>()->DeferredSetBodyVisible(bodyh.Component(), 1);
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    for (unsigned short i = 1; i < net.NumRemoteUsers(); ++i) {
        CLocalComponentHandle<CModelCS> headh(gamespace, net.UserActor(i).actor, RAD_SYM("head"));
        if (headh.Valid())
            headh.ComponentSystem<CModelCS>()->DeferredSetVisible(headh.Component(), 1);
    }
    gamespace->GameMT()->DeferredSetIgnoreViewerCamera(0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetSpectatorCameraCS::SetSpectatorInVR(CncaGameSpace::MT *gamespace, unsigned int invr)
{
    kSpectatorInVRMode = invr;
    CComponentHandle<CModelCS> modelhandle(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    CComponentHandle<CModelCS> ghosthandle(gamespace, CR14Utils::kActorIDPlayer, RAD_SYM("ghost"));
    CModelCS::MT *mccs = modelhandle.ComponentSystem<CModelCS>();
    if (mccs) {
        if (invr && !CVR::RightTouchConnected() && !CVR::LeftTouchConnected()) {
            mccs->DeferredDisableComponent(modelhandle.Component(), eEnableComponent);
            mccs->DeferredDisableComponent(ghosthandle.Component(), eEnableComponent);
        }
        if (!invr) {
            mccs->DeferredEnableComponent(modelhandle.Component(), eEnableComponent);
            mccs->DeferredEnableComponent(ghosthandle.Component(), eEnableComponent);
        }
    }
}
}}
namespace NRadEngine { namespace NRadGame {

unsigned int CR14NetSpectatorCameraCS::SystemEnabled()
{
    return kSystemEnable;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetSpectatorCameraCS::UpdateSpectatorInVR()
{
    for (unsigned short compidx = 0; compidx < components.numenabled; ++compidx) {
        if (compidx != activecamera)
            continue;
        SR14NetSpectatorCameraCI &ci = components.entries[compidx];
        const SR14NetSpectatorCameraCD::SProperties &cd = (*datatable)[ci.dataidx];
        if (ci.curlvlcamera == 0xffff)
            ci.curlvlcamera = 0;
        unsigned int teleportplayer = 0;
        if (inputcs->Pressed(ci.input.Component(), (unsigned __int64)this, ci.iteleporttonextlevelcamera, 0)) {
            ++ci.curlvlcamera;
            if (ci.curlvlcamera >= cd.cameras.Used())
                ci.curlvlcamera = 0;
            teleportplayer = 1;
        }
        if (inputcs->Pressed(ci.input.Component(), (unsigned __int64)this, ci.iteleporttopreviouslevelcamera, 0)) {
            if (ci.curlvlcamera == 0)
                ci.curlvlcamera = uint16_(cd.cameras.Used() - 1);
            else
                --ci.curlvlcamera;
            teleportplayer = 1;
        }
        if (teleportplayer) {
            CComponentHandle<CR14PlayerNavCS> hplayer(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
            if (hplayer.Valid()) {
                CTransfQ xform = cd.cameras[ci.curlvlcamera].transform;
                C3Vector z = xform.R().LeftMultUnitZ();
                C3Vector y = C3Vector::unity;
                C3Vector x = C3Vector::Cross(y, z).Normalized();
                z = C3Vector::Cross(x, y).Normalized();
                CQuaternion r = CQuaternion::QFromRotationMatrix(C33Matrix(x, y, z));
                r.Normalize();
                xform.R() = r;
                hplayer.GamespaceMT()->DeferredWorldTeleport(hplayer.Actor(), xform);
                CGlobal<CGRenderer> renderer(0);
                if (CGlobal<CGRenderer>::Instance())
                    renderer->SetCameraCut(0, 4);
            }
        }
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14NetSpectatorCameraCS::Update()
{
    const CncaGame *game_ = gamespace->game;
    if (game_->IsGameSpaceEnabled(kMenuGamespace))
        return;
    if (kSpectatorInVRMode)
        UpdateSpectatorInVR();
    CGlobal<CEngine> engine(0);
    CCameraNode *cameranode = engine->CameraNode(0);
    RAD_ASSERT(cameranode != nullptr);
    cameranode->SetVRCamera(CVR::WearingHeadset());
    if (!kSystemEnable)
        return;
    const float dt = GameSpaceClock()->TimeDelta();
    const SR14MPSpectatorSettings &settings = R14MP::SpectatorSettings();
    CR14Game::MT &game = *gamespace->GameMT<CR14Game>();
    CR14NetGameMT &net = *game.NetGameMT();
    if (game.DebugCameraEnabled())
        return;
    CR14FrisbeeCS::MT *frisbeecs = nullptr;
    C3Vector frisbeepos(0.0f);
    CTransfQ frisbeexform;
    if (frisbeeh.Valid()) {
        frisbeecs = frisbeeh.ComponentSystem<CR14FrisbeeCS>();
        frisbeexform = frisbeecs->Transform(frisbeeh.Component());
    }
    CGlobal<CGRenderer> renderer(0);
    for (unsigned short compidx = 0; compidx < components.numenabled; ++compidx) {
        if (compidx != activecamera)
            continue;
        SR14NetSpectatorCameraCI &ci = components.entries[compidx];
        const SR14NetSpectatorCameraCD::SProperties &cd = (*datatable)[ci.dataidx];
        ci.cameracut = 0;
        ci.lastplayer = ci.curplayer;
        ci.lastmode = ci.curmode;
        ci.cameratimer += dt;
        unsigned short lastlevelcam = ci.curlvlcamera;
        if (inputcs->Pressed(ci.input.Component(), (unsigned __int64)this, ci.itoggleuistate, 0))
            ci.uistate = ci.uistate == SR14NetSpectatorCameraCI::eUINone ? SR14NetSpectatorCameraCI::eUIFull : SR14NetSpectatorCameraCI::eUINone;
        if (!ci.autocameramode && inputcs->Pressed(ci.input.Component(), (unsigned __int64)this, ci.iautocamera, 0)) {
            ExitCameraMode(cd, ci);
            ci.cameratimer = INFINITY;
            ci.autocamtimer = INFINITY;
            SwitchAutoCameraState(cd, ci);
            ci.autocameramode = 1;
        }
        if (ci.autocameramode)
            UpdateAutoCamera(cd, ci, frisbeexform.T());
        if (!ci.dbgcamenabled && inputcs->Pressed(ci.input.Component(), (unsigned __int64)this, ci.idbgcam, 0)) {
            ExitCameraMode(cd, ci);
            gamespace->GameMT()->DeferredSetIgnoreViewerCamera(0);
            CViewerCameraMgr *cammgr = CGlobal<CR14Game>(0)->GetCameraMgr();
            CViewerCamera &camera = cammgr->Camera(0);
            camera.SetPos(ci.xform.T());
            camera.SetRot(ci.xform.R());
            ci.dbgcamenabled = 1;
        }
        for (unsigned short idx = 0; idx < 10; ++idx) {
            if (inputcs->Pressed(ci.input.Component(), (unsigned __int64)this, ci.inumbers[idx], 0)) {
                ExitCameraMode(cd, ci);
                if (GetActiveActor(gamespace, RemapPlayerNumber(idx)) != SActor()) {
                    ci.curplayer = RemapPlayerNumber(idx);
                    if (ci.curmode == SR14NetSpectatorCameraCI::eFollow || ci.curmode == SR14NetSpectatorCameraCI::ePoV) {
                        if (ci.curplayer == ci.lastplayer)
                            ci.curmode = SR14NetSpectatorCameraCI::eLevel;
                    } else if (ci.curmode == SR14NetSpectatorCameraCI::eLevel) {
                        ci.curmode = SR14NetSpectatorCameraCI::eFollow;
                    }
                }
            }
        }
        if (inputcs->Pressed(ci.input.Component(), (unsigned __int64)this, ci.iswitchtopov, 0)) {
            ci.curmode = SR14NetSpectatorCameraCI::ePoV;
            ci.curplayer = FindClosestPlayerToDisc(ci.curplayer, frisbeexform.T(), 0xffff);
            ExitCameraMode(cd, ci);
        }
        if (inputcs->Pressed(ci.input.Component(), (unsigned __int64)this, ci.iswitchtofollow, 0)) {
            ci.curmode = SR14NetSpectatorCameraCI::eFollow;
            ci.curplayer = FindClosestPlayerToDisc(ci.curplayer, frisbeexform.T(), 0xffff);
            ExitCameraMode(cd, ci);
        }
        if (inputcs->Pressed(ci.input.Component(), (unsigned __int64)this, ci.iswitchtolvl, 0)) {
            ci.curmode = SR14NetSpectatorCameraCI::eLevel;
            ExitCameraMode(cd, ci);
        }
        if (inputcs->Pressed(ci.input.Component(), (unsigned __int64)this, ci.iswitchtodisc, 0)) {
            ci.curmode = SR14NetSpectatorCameraCI::eDisc;
            ExitCameraMode(cd, ci);
        }
        if (inputcs->Pressed(ci.input.Component(), (unsigned __int64)this, ci.iswitchtosidefieldcamera, 0) && cd.pancameratransforms.Used() > 0) {
            ci.curmode = SR14NetSpectatorCameraCI::eSideFieldCamera;
            ExitCameraMode(cd, ci);
        }
        if (!ci.autocameramode && ci.curmode == SR14NetSpectatorCameraCI::eLevel)
            ci.curlvlcamera = FindLevelCamera(ci, cd, frisbeexform.T(), ci.curlvlcamera, 0);
        if (ci.curlvlcamera != lastlevelcam) {
            ci.cameracut = 1;
            if (ci.curlvlcamera < cd.cameras.Used())
                do { } while (0);
        }
        if (ci.lastplayer != ci.curplayer) {
            EnableRemoteHeads();
            EnableRemoteBodies();
            EnableRemoteUI();
        }
        if (ci.curmode != ci.lastmode) {
            if (ci.lastmode == SR14NetSpectatorCameraCI::ePoV || ci.lastmode == SR14NetSpectatorCameraCI::eFollow) {
                EnableRemoteHeads();
                EnableRemoteBodies();
                EnableRemoteUI();
            }
            ci.cameratimer = INFINITY;
        }
        ci.fovy = settings.fov * 0.0174532924f;
        switch (ci.curmode) {
        case SR14NetSpectatorCameraCI::eSideFieldCamera: {
            const float z = frisbeexform.T().z;
            if (cd.pancameratransforms.Used() == 0)
                break;
            unsigned __int64 lastcamidx = cd.pancameratransforms.Used() - 1;
            if (cd.pancameratransforms.Used() == 1) {
                ci.xform = cd.pancameratransforms[0];
            } else {
                CTransfQ t0;
                CTransfQ t1;
                float p = 0.0f;
                unsigned int atend = 0;
                unsigned int nearend = 0;
                unsigned __int64 camidx = 1;
                if (z >= cd.pancameratransforms[0].T().z) {
                    t1 = cd.pancameratransforms[0];
                    t0 = t1;
                    atend = 1;
                } else if (z <= cd.pancameratransforms[lastcamidx].T().z) {
                    t1 = cd.pancameratransforms[lastcamidx];
                    t0 = t1;
                    atend = 1;
                } else {
                    for (; camidx <= lastcamidx; ++camidx) {
                        if (z >= cd.pancameratransforms[camidx].T().z) {
                            t0 = cd.pancameratransforms[camidx - 1];
                            t1 = cd.pancameratransforms[camidx];
                            float l = t0.T().z - t1.T().z;
                            if (l == 0.0f)
                                l = 0.001f;
                            p = CMath::Saturate((t0.T().z - z) / l);
                            if (camidx == 1 || camidx == lastcamidx)
                                nearend = 1;
                            break;
                        }
                    }
                }
                C3Vector lt = CMath::Lerp(p, t0.T(), t1.T());
                CQuaternion lq = CQuaternion::Slerp(p, t0.R(), t1.R());
                const float dist = (frisbeexform.T() - lt).Mag();
                C3Vector lookat = frisbeexform.T() - lt;
                lookat.z = 0.0f;
                C3Vector cameraz = lq.LeftMultUnitZ();
                if (lookat.Mag() > FLT_EPSILON) {
                    C3Vector projcamz = cameraz;
                    projcamz.z = 0.0f;
                    projcamz.Normalize();
                    lookat.Normalize();
                    float s = -CMath::Sign(lookat.y);
                    float cangle = C3Vector::Dot(lookat, projcamz);
                    float angle = CMath::ArcCos(cangle) * s;
                    C3Vector camerax = lq.LeftMultUnitX();
                    CQuaternion rot = CQuaternion::QFromAngleAxis(angle, camerax);
                    lq = rot * lq;
                }
                ci.spring.SetGoal(lt);
                ci.spring.SetSmoothTime(settings.transsmoothtimetranslation);
                ci.rotspring.SetGoal(lq);
                ci.rotspring.SetSmoothTime(settings.transsmoothtimerotation);
                if (settings.flags.True(512)) {
                    C3Vector cameraforward = ci.rotspring.Current().LeftMultUnitZ();
                    C3Vector goalcameraforward = ci.rotspring.Goal().LeftMultUnitZ();
                    float cangle = CMath::Clamp(C3Vector::Dot(cameraforward, goalcameraforward), -1.0f, 1.0f);
                    float angle = CMath::ArcCos(cangle);
                    if (cangle < 0.0f)
                        angle = 180.0f - angle;
                    if (angle >= settings.cameracutangle)
                        ci.cameracut = 1;
                    else
                        ci.cameracut = 0;
                }
                if (ci.cameracut) {
                    ci.spring.ResetCurrent();
                    ci.rotspring.ResetCurrent();
                }
                ci.xform.T() = ci.spring.Current();
                ci.xform.R() = ci.rotspring.Current();
                ci.spring.TimeStep(dt);
                ci.rotspring.TimeStep(dt);
                ci.rotsmoothtime.TimeStep(dt);
                float fblend = CMath::Saturate(dist / settings.fovblenddistance);
                float endfov = settings.endfov;
                if (atend) {
                    endfov = settings.goalendfov;
                } else if (nearend) {
                    if (camidx > 1)
                        p = 1.0f - p;
                    endfov = CMath::Lerp(p, settings.goalendfov, settings.endfov);
                }
                float goalfov = CMath::Lerp(fblend, settings.fov, endfov);
                ci.fovspring.SetGoal(goalfov);
                ci.fovspring.SetSmoothTime(settings.smoothtimefov);
                if (ci.fovspring.Current() == 0.0f || ci.cameracut)
                    ci.fovspring.ResetCurrent();
                ci.fovy = ci.fovspring.Current();
                ci.fovy *= 0.0174532924f;
                ci.fovspring.TimeStep(dt);
            }
            break;
        }
        case SR14NetSpectatorCameraCI::ePoV:
        case SR14NetSpectatorCameraCI::eFollow: {
            SActor useractor = GetActiveActor(gamespace, ci.curplayer);
            if (useractor == SActor()) {
                for (unsigned short teamidx = 0; teamidx < 2; ++teamidx) {
                    for (unsigned short remoteidx = 0; remoteidx < 5; ++remoteidx) {
                        useractor = GetActiveActor(gamespace, SR14NetSpectatorCameraCI::STeamId(teamidx, remoteidx));
                        if (useractor != SActor())
                            break;
                    }
                    if (useractor != SActor())
                        break;
                }
                if (useractor == SActor()) {
                    ci.curmode = SR14NetSpectatorCameraCI::eLevel;
                    break;
                }
            }
            CLocalComponentHandle<CR14BodyCS> bodyh((CncaGameSpace::MT *)globalgs, useractor, kEmptySymbol);
            if (!bodyh.Valid()) {
                ci.curmode = SR14NetSpectatorCameraCI::eLevel;
                break;
            }
            CR14BodyCS::MT *bodycs = bodyh.ComponentSystem<CR14BodyCS>();
            RAD_ASSERT(bodycs != nullptr);
            EnableRemoteUI(useractor, 0);
            const CTransfQ &headxf = bodycs->HelmetTransform(bodyh.Component());
            const CTransfQS &tolocal = bodycs->ToLocal(bodyh.Component());
            if (ci.curmode == SR14NetSpectatorCameraCI::ePoV) {
                EnableRemoteHead(useractor, 0);
                ci.xform = headxf;
                ci.xform.T() += settings.povoffset;
            } else {
                C3Vector tofrisbee(0.0f);
                unsigned int holdingfrisbee = PlayerHoldingFrisbee(ci.curplayer);
                if (holdingfrisbee) {
                    ci.timesinceholdingfrisbee = 0.0f;
                } else {
                    ci.timesinceholdingfrisbee += dt;
                    ci.timesinceholdingfrisbee = CMath::Min(ci.timesinceholdingfrisbee, settings.timebetweenheldcamandfollowcam);
                }
                if (ci.timesinceholdingfrisbee >= settings.timebetweenheldcamandfollowcam)
                    tofrisbee = frisbeexform.T() - headxf.T();
                else
                    tofrisbee = tolocal.R().LeftMultUnitZ();
                if (tofrisbee.Mag() != 0.0f)
                    tofrisbee.Normalize();
                else
                    tofrisbee = C3Vector::unitz;
                C3Vector right = C3Vector::Cross(C3Vector::unity, tofrisbee);
                if (right.Mag() != 0.0f)
                    right.Normalize();
                else
                    right = C3Vector::unitx;
                C3Vector up = C3Vector::Cross(tofrisbee, right);
                C3Vector offset = settings.followcamoffset.Normalized() * ci.cameralen.Current();
                C3Vector camerapos = headxf.T() + offset.x * right + offset.y * up + offset.z * tofrisbee;
                C33Matrix mat;
                mat.Row0() = right;
                mat.Row1() = up;
                mat.Row2() = tofrisbee;
                ci.spring.SetGoal(camerapos);
                ci.spring.SetSmoothTime(settings.smoothtimetranslation);
                ci.rotspring.SetGoal(CQuaternion::QFromRotationMatrix(mat));
                if (holdingfrisbee)
                    ci.rotsmoothtime.SetGoal(settings.smoothtimewhileholdingfrisbee);
                else
                    ci.rotsmoothtime.SetGoal(settings.smoothtimerotation);
                ci.rotspring.SetSmoothTime(ci.rotsmoothtime.Current());
                float t = INFINITY;
                unsigned int hit = 0;
                C3Vector colpt(0.0f);
                CRay r(headxf.T(), camerapos - headxf.T());
                hit = QueryCollision(ci, r, t, colpt, settings.predicitioncollisionradius);
                if (hit) {
                    ci.cameralen.SetSmoothTime(settings.smoothtimecameralenin);
                    ci.cameralen.SetGoal(CMath::Saturate(t) * r.dir.Mag());
                } else {
                    ci.cameralen.SetSmoothTime(settings.smoothtimecameralenout);
                    ci.cameralen.SetGoal(settings.followcamoffset.Mag());
                }
                hit = QueryCollision(ci, r, t, colpt, settings.collisionradius);
                if (hit) {
                    C3Vector p = r.origin + r.dir * t;
                    ci.spring.SetGoal(p);
                    ci.spring.ResetCurrent();
                    ci.rotspring.ResetCurrent();
                    ci.cameralen.Reset(t * r.dir.Mag());
                    ci.cameralen.SetGoal(settings.followcamoffset.Mag());
                }
                HideShowPlayers(ci.xform.T());
                if (settings.flags.True(512)) {
                    C3Vector cameraforward = ci.rotspring.Current().LeftMultUnitZ();
                    C3Vector goalcameraforward = ci.rotspring.Goal().LeftMultUnitZ();
                    float cangle = CMath::Clamp(C3Vector::Dot(cameraforward, goalcameraforward), -1.0f, 1.0f);
                    float angle = CMath::ArcCos(cangle);
                    if (cangle < 0.0f)
                        angle = 180.0f - angle;
                    if (angle >= settings.cameracutangle)
                        ci.cameracut = 1;
                    else
                        ci.cameracut = 0;
                }
                if (ci.cameracut) {
                    ci.spring.ResetCurrent();
                    ci.rotspring.ResetCurrent();
                    ci.cameralen.ResetCurrent();
                }
                ci.xform.T() = ci.spring.Current();
                ci.xform.R() = ci.rotspring.Current();
                ci.fovspring.SetGoal(ci.fovy * 57.2957802f);
                ci.fovspring.ResetCurrent();
                ci.spring.TimeStep(dt);
                ci.rotspring.TimeStep(dt);
                ci.cameralen.TimeStep(dt);
                ci.rotsmoothtime.TimeStep(dt);
            }
            break;
        }
        case SR14NetSpectatorCameraCI::eLevel: {
            ci.xform = CTransfQ();
            if (cd.cameras.Used() == 0)
                break;
            unsigned __int64 cameraidx = CMath::Min(cd.cameras.Used() - 1, (unsigned __int64)ci.curlvlcamera);
            ci.xform = cd.cameras[cameraidx].transform;
            ci.fovy = cd.cameras[cameraidx].fovy * 0.0174532924f;
            ci.spring.SetGoal(ci.xform.T());
            ci.spring.ResetCurrent();
            ci.rotspring.SetGoal(ci.xform.R());
            ci.rotspring.ResetCurrent();
            ci.cameralen.ResetCurrent();
            ci.fovspring.SetGoal(ci.fovy * 57.2957802f);
            ci.fovspring.ResetCurrent();
            break;
        }
        }
        if (ci.cameracut && CGlobal<CGRenderer>::Instance())
            renderer->SetCameraCut(0, 4);
        if (cameranode) {
            if (ci.dbgcamenabled) {
                CViewerCameraMgr *cammgr = CGlobal<CR14Game>(0)->GetCameraMgr();
                CViewerCamera &camera = cammgr->Camera(0);
                cameranode->SetT(camera.Pos());
                cameranode->SetQ(camera.Rot());
            } else {
                cameranode->SetFieldOfView(ci.fovy);
                cameranode->SetT(ci.xform.T());
                cameranode->SetQ(ci.xform.R());
            }
        }
        if (ci.curmode == SR14NetSpectatorCameraCI::ePoV || ci.curmode == SR14NetSpectatorCameraCI::eFollow) {
            SR14NetUserId userid = GetActiveUserId(gamespace, ci.curplayer);
            net.DeferredSetVoipChannelMask(net.VoipChannelMask(userid));
        } else {
            net.DeferredSetVoipChannelMask(0xffffffff);
        }
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
unsigned short CR14NetSpectatorCameraCS::SelectedPlayerTeamSlot(SCompactPoolHandle handle) const
{
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    const SR14NetSpectatorCameraCI &ci = components.Get(handle);
    SActorGUID useractor = GetActiveActorGUID(gamespace, ci.curplayer);
    if (useractor != SActorGUID())
        return net.TeamSlot(net.UserId(useractor));
    return 0xffff;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned short CR14NetSpectatorCameraCS::SelectedPlayerTeamId(SCompactPoolHandle handle) const
{
    const CR14NetGameMT &net = *gamespace->GameMT<CR14Game>()->NetGameMT();
    const SR14NetSpectatorCameraCI &ci = components.Get(handle);
    SActorGUID useractor = GetActiveActorGUID(gamespace, ci.curplayer);
    if (useractor != SActorGUID())
        return net.TeamId(net.UserId(useractor));
    return 0xffff;
}
}}
namespace NRadEngine { namespace NRadGame {
SR14NetSpectatorCameraCI::EMode CR14NetSpectatorCameraCS::CameraMode(SCompactPoolHandle hpool) const { return components.Get(hpool).curmode; }
unsigned short CR14NetSpectatorCameraCS::UIState(SCompactPoolHandle hpool) const { return components.Get(hpool).uistate; }
}}
