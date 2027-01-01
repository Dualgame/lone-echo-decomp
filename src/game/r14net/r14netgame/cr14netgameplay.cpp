#include "engine/libs/essentials/inspect.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14net/r14netgame/cr14netgameplay.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/simulation/cclock.h"
#include "game/r14/r14components/cr14bouncecs.h"
#include "game/r14/r14components/cr14flagbasecs.h"
#include "game/r14/r14components/cr14frisbeecs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netcommon/sr14netmatchstats.h"
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "game/r14net/r14netcomponents/cr14nettouchinteractcs.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14components/cr14spawnpointcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14net/r14netcomponents/cr14netteleportgroupcs.h"
#include "game/r14net/r14netcomponents/cr14remoteplayercs.h"
#include "engine/libs/components/scomponenteventutils.h"
#include "game/r14net/r14netgame/r14mpsettings.h"
#include "game/r14net/r14netgame/r14netgameevents.h"
#include "engine/libs/essentials/cglobal.h"
#include "game/r14net/r14netgame/r14netprofileevents.h"
#include "game/r14net/r14netgame/cr14netgameplay.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14net/r14netcommon/sr14netmatchstats.h"
#include "engine/libs/events/ceventdb.h"
#include "engine/libs/events/ceventdb_impl.h"

namespace NRadEngine { namespace NRadGame {
void CR14NetGameplay::SetSpawnPoint(unsigned short teamidx, unsigned short teamplayeridx)
{
    unsigned __int64 gamespacecount = R14_NETGAME_GAME(net)->NumGameSpaces();
    unsigned short teamid = net.TeamId();
    unsigned int iscaptain = net.IsCaptain();
    if (teamid >= 3)
        return;

    unsigned short spawnidx = teamidx * 100 + (iscaptain ? 10000 : teamplayeridx);
    for (unsigned __int64 gsidx = 0; gsidx < gamespacecount; ++gsidx) {
        CncaGameSpace *gs = R14_NETGAME_GAME(net)->GameSpace(gsidx);
        if (gs == nullptr)
            continue;
        CR14SpawnPointCS::MT *spawncs = gs->FindComponentSystemMT<CR14SpawnPointCS>();
        if (spawncs && spawncs->SetCurrent(spawnidx)) {
            ResetGame();
            initialspawnpointset = 1;
            return;
        }
    }

    const unsigned short maxteamplayers = 6;
    for (unsigned __int64 gsidx = 0; gsidx < gamespacecount; ++gsidx) {
        CncaGameSpace *gs = R14_NETGAME_GAME(net)->GameSpace(gsidx);
        if (gs == nullptr)
            continue;
        CR14SpawnPointCS::MT *spawncs = gs->FindComponentSystemMT<CR14SpawnPointCS>();
        if (spawncs && gs->Initialized()) {
            SCompactPoolHandle hcomp;
            unsigned short idx;
            if (teamid != 2) {
                if (iscaptain)
                    idx = (teamidx + 1) * maxteamplayers - 1;
                else
                    idx = teamidx * maxteamplayers + teamplayeridx;
            } else {
                idx = teamplayeridx + maxteamplayers * 2;
            }
            ++idx;
            if (spawncs->ComponentFromIdx(idx, hcomp)) {
                spawncs->SetCurrent(hcomp);
                ResetGame();
                initialspawnpointset = 1;
                return;
            }
        }
    }
}
}}
namespace NRadEngine { namespace NRadGame {

unsigned int CR14NetGameplay::OnScoreCB(const SComponentEvent &evt)
{
    RAD_ASSERT(net.IsServer());
    if (trackingstate != eInGame)
        return 0;
    lastgoaltype = e2Point;
    CComponentHandle<CR14FlagBaseCS> hbase;
    if (ResolveComponent(evt, &net.Game(), hbase)) {
        CR14FlagBaseCS::MT *base = hbase.ComponentSystem<CR14FlagBaseCS>();
        RAD_ASSERT(base != nullptr);
        lastscoreteam = base->LastScoreTeam(hbase.Component());
        lastscorepoints = base->LastScorePointAmount(hbase.Component());
        RAD_ASSERT(lastvalidownerid != SR14NetUserId::kInvalid);
        SR14NetMatchStats *stats = net.MatchStatsForUser(lastvalidownerid);
        lastpersontoscore = lastvalidownerid;
        unsigned short lastownerteam = net.TeamId(lastvalidownerid);
        if (lastownerteam == lastscoreteam) {
            if (stats) {
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Server: Stats - Accumulating points/goals for player"); } while (0);
                stats->AccumulatePoints(lastscorepoints);
                stats->AccumulateGoals(1);
                if (stats->Goals() % 3 == 0)
                    stats->AccumulateHatTricks(1);
                if (lastscorepoints == 1)
                    stats->AccumulateOnePointGoals(1);
                if (lastscorepoints == 2) {
                    lastgoaltype = e2Point;
                    stats->AccumulateTwoPointGoals(1);
                }
                if (lastscorepoints == 3) {
                    stats->AccumulateThreePointGoals(1);
                    lastgoaltype = e3Point;
                }
                if (trackingflags.True(8)) {
                    stats->AccumulateShotsOnGoal(1);
                    lastgoaltype = eDunk;
                }
            }
            if (assistuserid != SR14NetUserId::kInvalid) {
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Server: Stats - Accumulating assist for player"); } while (0);
                SR14NetMatchStats *assiststats = net.MatchStatsForUser(assistuserid);
                if (assiststats)
                    assiststats->AccumulateAssists(1);
            }
            if (trackingflags.True(0x20)) {
                if (stats)
                    stats->AccumulateBounceGoals(1);
                if (lastscorepoints == 2)
                    lastgoaltype = e2PointBounce;
                else
                    lastgoaltype = e3PointBounce;
            }
        }
        trackingflags.Clear(4);
        trackingflags.Clear(0x20);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Server: OnScoreCB - team(%hu) , point value(%hu)", lastscoreteam, lastscorepoints); } while (0);
        DeferredIncrementScore(lastscoreteam, lastscorepoints);
    }
    goaltime = CGlobal<CClock>(nullptr)->TotalTimeSeconds() - goaltimestart;

    SR14NetReliablePostScoreStats scoremsg;
    scoremsg.lastscoreteam = lastscoreteam;
    scoremsg.lastscorepoints = lastscorepoints;
    scoremsg.lastgoaltype = (unsigned short)lastgoaltype;
    scoremsg.lastpersontoscoreuserid = lastpersontoscore;
    scoremsg.assistplayernameuserid = assistuserid;
    scoremsg.discspeed = discspeed;
    scoremsg.distancethrown = distancethrown;
    scoremsg.goaltime = goaltime;
    scoremsg.Send(net);

    trackingstate = eScored;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGameplay::RoundStartCB(const SComponentEvent &evt)
{
    RAD_ASSERT(net.IsServer());
    trackingstate = eRoundStarted;
    trackingflags.SetTo(2, 0);
    CSymbol64 level = net.MatchLevel();
    if (level == kEmptySymbol)
        return 0;
    CncaGameSpace::MT *gs = R14_NETGAME_GAME(net)->GameSpaceMT(level);
    if (gs == nullptr)
        return 0;

    CSymbol64 gamefrisbeename = RAD_SYM("game_frisbee");
    gamefrisbee.Find(gs, gamefrisbeename, kEmptySymbol);
    if (!gamefrisbee.Valid())
        return 0;
    gameflag.Find(gs, gamefrisbeename, kEmptySymbol);
    if (!gameflag.Valid())
        return 0;
    frisbeenettouch.Find(gs, gamefrisbeename, kEmptySymbol);
    if (!frisbeenettouch.Valid())
        return 0;
    frisbeenetph.Find(gs, gamefrisbeename, kEmptySymbol);
    if (!frisbeenetph.Valid())
        return 0;
    frisbeexfh.Find(gs, gamefrisbeename, kEmptySymbol);
    if (!frisbeexfh.Valid())
        return 0;
    bounceh.Find(gs, gamefrisbeename, kEmptySymbol);
    if (!bounceh.Valid())
        return 0;
    team0base.Find(gs, RAD_SYM("blue_goal"), kEmptySymbol);
    if (!team0base.Valid())
        return 0;
    team1base.Find(gs, RAD_SYM("orange_goal"), kEmptySymbol);
    if (!team1base.Valid())
        return 0;

    CR14FlagBaseCS::MT *basecs = team0base.ComponentSystem<CR14FlagBaseCS>();
    RAD_ASSERT(basecs != nullptr && team1base.ComponentSystem<CR14FlagBaseCS>() == basecs);
    unsigned short team0idx = basecs->ComponentIndex(team0base.Component());
    unsigned short team1idx = basecs->ComponentIndex(team1base.Component());
    base0pos = basecs->Position(team0idx);
    base1pos = basecs->Position(team1idx);
    airtime = 0.0f;
    trackingflags.Clear(4);
    trackingflags.Clear(0x20);
    CMemory::Fill(teampoints, 0, sizeof(teampoints));
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGameplay::RoundOverCB(const SComponentEvent &evt)
{
    RAD_ASSERT(net.IsServer());
    if (ownerid != SR14NetUserId::kInvalid) {
        SR14NetMatchStats *stats = net.MatchStatsForUser(ownerid);
        if (stats)
            stats->AccumulateLongestPossession(possesiontime);
    }
    Invalidate();
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGameplay::PreLaunchEnterCB(const SComponentEvent &) {
    RAD_ASSERT(net.IsServer());
    trackingstate = eWaitingToLaunch;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGameplay::MainLoopEnterCB(const SComponentEvent &) {
    RAD_ASSERT(net.Game().GlobalClock() != nullptr);
    RAD_ASSERT(net.IsServer());
    trackingstate = eInGame;
    goaltimestart = CGlobal<CClock>(nullptr)->TotalTimeSeconds();
    trackingflags.SetTo(1, 1);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGameplay::Invalidate()
{
    trackingstate = eRoundEnded;
    gamefrisbee.Invalidate();
    gameflag.Invalidate();
    frisbeenettouch.Invalidate();
    frisbeenetph.Invalidate();
    frisbeexfh.Invalidate();
    bounceh.Invalidate();
    team0base.Invalidate();
    team1base.Invalidate();
}
}}

namespace NRadEngine { namespace NRadGame {
namespace R14MP { SR14MPSettings &Settings(); }

void CR14NetGameplay::UpdateTrackingStats()
{
    if (trackingstate != eInGame)
        return;

    RAD_ASSERT(net.IsServer());
    if (!net.IsServer())
        return;
    if (!frisbeenetph.Valid() || !frisbeenettouch.Valid())
        return;

    CR14NetPhysicsCS::MT *netph = frisbeenetph.ComponentSystem<CR14NetPhysicsCS>();
    RAD_ASSERT(netph != nullptr);
    CR14NetTouchInteractCS::MT *nettouchcs = frisbeenettouch.ComponentSystem<CR14NetTouchInteractCS>();
    RAD_ASSERT(nettouchcs != nullptr);
    CTransformCS::MT *xfcs = frisbeexfh.ComponentSystem<CTransformCS>();
    RAD_ASSERT(xfcs != nullptr);
    CR14FrisbeeCS::MT *frisbeecs = gamefrisbee.ComponentSystem<CR14FrisbeeCS>();
    RAD_ASSERT(frisbeecs != nullptr);
    CR14BounceCS::MT *bcs = bounceh.ComponentSystem<CR14BounceCS>();
    RAD_ASSERT(bcs != nullptr);
    CR14FlagBaseCS::MT *flagbasecs = team0base.ComponentSystem<CR14FlagBaseCS>();
    RAD_ASSERT(flagbasecs != nullptr);
    CncaGameSpace::MT *globalgs = R14_NETGAME_GAME(net)->GlobalGameSpaceMT();
    RAD_ASSERT(globalgs != nullptr);
    const SR14MPSettings &settings = R14MP::Settings();
    RAD_ASSERT(R14_NETGAME_GAME(net)->GlobalClock() != nullptr);
    float dt = R14_NETGAME_GAME(net)->GlobalClock()->RealTimeDelta();

    ownerid = netph->Owner(frisbeenetph.Component());
    SR14NetMatchStats *stats = net.MatchStatsForUser(ownerid);
    unsigned short ownerteamid = net.TeamId(ownerid);
    unsigned short lastownerteamid = net.TeamId(lastownerid);
    C3Vector frisbeepos = xfcs->ComputeLocalToWorldTransfQ(frisbeexfh.Component()).T();
    C3Vector frisbeevel = frisbeecs->Velocity(gamefrisbee.Component());
    discspeed = frisbeevel.Mag();

    C3Vector homebasepos = lastownerteamid == 0 ? base0pos : base1pos;
    C3Vector enemybasepos = lastownerteamid == 0 ? base1pos : base0pos;
    trackingflags.SetTo(8, nettouchcs->Held(frisbeenettouch.Component()));

    float distfromhomebase = C3Vector::Dot(lastheldworldpos - homebasepos, (enemybasepos - homebasepos).Normalized());
    float distthrowntoenemybase = C3Vector::Dot(frisbeepos - lastheldworldpos, (enemybasepos - homebasepos).Normalized());
    distancethrown = (frisbeepos - lastheldworldpos).Mag();

    unsigned int bounced = bcs->GameSpaceMT()->FrameNumber() - 1 == bcs->BouncedOnFrame(bounceh.Component());
    if (bounced && !trackingflags.True(8))
        trackingflags.Set(0x20);
    if (trackingflags.True(8))
        trackingflags.Clear(0x20);

    CSphere team0shotsphere = flagbasecs->ShotOnGoalSphere(team0base.Component());
    CSphere team1shotsphere = flagbasecs->ShotOnGoalSphere(team1base.Component());
    CSphere enemyteamshotsphere = ownerteamid == 0 ? team1shotsphere : team0shotsphere;

    unsigned short team0idx = flagbasecs->ComponentIndex(team0base.Component());
    unsigned short team1idx = flagbasecs->ComponentIndex(team1base.Component());
    COBB team0goal = flagbasecs->BaseOBB(team0idx);
    COBB team1goal = flagbasecs->BaseOBB(team1idx);
    COBB enemyteamgoal = ownerteamid == 0 ? team0goal : team1goal;

    if (distfromhomebase <= settings.frisbeeclearthrowdistance && distthrowntoenemybase >= settings.frisbeecleardistancefromhomegoal && trackingflags.False(2) &&
        airtime <= settings.frisbeepossessiontime) {
        SR14NetUserId lasttouchedid = nettouchcs->OwnerID(frisbeenettouch.Component());
        if (lasttouchedid != SR14NetUserId::kInvalid) {
            SR14NetMatchStats *lasttouchedstats = net.MatchStatsForUser(lasttouchedid);
            if (lasttouchedstats)
                lasttouchedstats->AccumulateClears(1);
            if (ownerteamid == 0)
                globalgs->SendComponentEventGlobal(RAD_SYM("nevt_blue_cleared_disc"), SActor(), kEmptySymbol);
            if (ownerteamid == 1)
                globalgs->SendComponentEventGlobal(RAD_SYM("nevt_orange_cleared_disc"), SActor(), kEmptySymbol);
        }
        trackingflags.SetTo(2, 1);
    }
    if (ownerid != lastownerid)
        trackingflags.SetTo(2, 0);

    unsigned int possessionexpired = settings.frisbeepossessiontime < airtime;
    if (ownerid != SR14NetUserId::kInvalid && ownerid != lastownerid && ownerteamid == lastownerteamid)
        assistuserid = lastownerid;
    if (possessionexpired || ownerteamid != net.TeamId(assistuserid) || ownerid == SR14NetUserId::kInvalid)
        assistuserid = SR14NetUserId::kInvalid;

    if (ownerid == SR14NetUserId::kInvalid || possessionexpired || ownerid != lastownerid) {
        SR14NetMatchStats *lastownerstats = net.MatchStatsForUser(lastownerid);
        if (lastownerstats)
            lastownerstats->AccumulateLongestPossession(possesiontime);
        possesiontime = 0.0f;
    } else {
        possesiontime += dt;
    }
    if (!possessionexpired && stats)
        stats->AccumulatePossessionTime(dt);

    unsigned int validownerchanged = ownerid != SR14NetUserId::kInvalid && lastownerid != SR14NetUserId::kInvalid && lastownerid != ownerid;
    if (validownerchanged) {
        if (lastownerteamid != ownerteamid) {
            if (0.0f == airtime) {
                if (stats)
                    stats->AccumulateSteals(1);
                globalgs->SendComponentEventGlobal(RAD_SYM("nevt_disc_stolen"), SActor(), kEmptySymbol);
            }
            if (0.0f < airtime && !possessionexpired && distancethrown >= settings.frisbeeinterceptionmindist) {
                if (stats)
                    stats->AccumulateInterceptions(1);
                if (ownerteamid == 0)
                    globalgs->SendComponentEventGlobal(RAD_SYM("nevt_blue_intercepted"), SActor(), kEmptySymbol);
                else
                    globalgs->SendComponentEventGlobal(RAD_SYM("nevt_orange_intercepted"), SActor(), kEmptySymbol);
            }
            if (possessionexpired) {
                if (ownerteamid == 0)
                    globalgs->SendComponentEventGlobal(RAD_SYM("nevt_blue_gains_possession"), SActor(), kEmptySymbol);
                else
                    globalgs->SendComponentEventGlobal(RAD_SYM("nevt_orange_gains_possesion"), SActor(), kEmptySymbol);
            }
        }
        if (lastownerteamid == ownerteamid && 0.0f < airtime && !possessionexpired) {
            if (stats)
                stats->AccumulateCatches(1);
            SR14NetMatchStats *passerstats = net.MatchStatsForUser(lastownerid);
            if (passerstats)
                passerstats->AccumulatePasses(1);
        }
    }

    if (trackingflags.True(1) && ownerid != SR14NetUserId::kInvalid) {
        if (stats)
            stats->AccumulateJoustsWon(1);
        trackingflags.Clear(1);
    }

    unsigned int shottaken = 0;
    unsigned int userjustletgo = trackingflags.True(0x10) && trackingflags.False(8);
    float speed = frisbeevel.Mag();
    if ((bounced || userjustletgo) && trackingflags.False(4) && speed > 0.0f) {
        unsigned int outside = !enemyteamshotsphere.Contains(frisbeepos);
        CRay discray(frisbeepos, frisbeevel.Normalized() * 1000.0f);
        if (outside) {
            unsigned int willhitshotbubble = enemyteamshotsphere.IntersectsRay(discray);
            if (willhitshotbubble) {
                if (stats)
                    stats->AccumulateShotsOnGoal(1);
                trackingflags.Set(4);
                shottaken = 1;
            } else {
                trackingflags.Clear(4);
            }
        } else {
            unsigned int willhitgoal = enemyteamgoal.IntersectsRay(discray);
            if (willhitgoal) {
                if (stats)
                    stats->AccumulateShotsOnGoal(1);
                trackingflags.Set(4);
                shottaken = 1;
            } else {
                trackingflags.Clear(4);
            }
        }
    }
    if (trackingflags.True(4) && validownerchanged) {
        trackingflags.Clear(4);
        if (ownerteamid != lastownerteamid && stats) {
            globalgs->SendComponentEventGlobal(RAD_SYM("nevt_player_save"), SActor(), kEmptySymbol);
            stats->AccumulateSaves(1);
        }
    }

    for (unsigned short useridx = 0, numusers = net.NumUsers(); useridx < numusers; ++useridx) {
        SR14NetUserId userid = net.UserId(useridx);
        if (userid == SR14NetUserId::kInvalid)
            continue;
        SR14NetMatchStats *playerstats = net.MatchStatsForUser(userid);
        if (playerstats == nullptr)
            continue;
        if (shottaken && !net.IsGhost(useridx) && net.TeamId(useridx) != ownerteamid)
            playerstats->AccumulateShotsOnGoalAgainst(1);

        SActor useractor = net.UserActor(userid).actor;
        if (!useractor.Valid())
            continue;
        CLocalComponentHandle<CR14NetPhysicsCS> playernetph;
        playernetph.Find(globalgs, useractor, kEmptySymbol);
        if (!playernetph.Valid())
            continue;
        CR14NetPhysicsCS::MT *netphcs = playernetph.ComponentSystem<CR14NetPhysicsCS>();
        RAD_ASSERT(netphcs != nullptr);
        playerstats->AccumulateHighestSpeed(netphcs->Speed(playernetph.Component()));
    }

    lastownerid = ownerid;
    if (ownerid != SR14NetUserId::kInvalid)
        lastvalidownerid = ownerid;
    if (trackingflags.True(8))
        airtime = 0.0f;
    else
        airtime += dt;
    lastheldworldpos = nettouchcs->LastHeldWorldPosition(frisbeenettouch.Component());
    trackingflags.SetTo(0x10, trackingflags.True(8));
}

}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGameplay::TeleportPlayerRequestCB(const SMsg<SR14NetGameplayTeleportPlayerRequest> &rec) {
    SR14NetGameplayTeleportPlayer msg;
    msg.netuserid = rec->netuserid;
    msg.xf = rec->xf;
    net.Broadcast(msg, SPeer::kSelfAndAllPeers, CBroadcaster::kReliable);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGameplay::TeleportPlayerCB(const SMsg<SR14NetGameplayTeleportPlayer> &rec)
{
    if (rec->netuserid == net.UserId()) {
        CncaGameSpace::MT *gs = R14_NETGAME_GAME(net)->GlobalGameSpaceMT();
        RAD_ASSERT(gs != nullptr);
        CComponentHandle<CR14PlayerNavCS> navcomphandle(gs, CR14Utils::kActorIDPlayer, kEmptySymbol);
        RAD_ASSERT(navcomphandle.Valid());
        gs->DeferredWorldTeleport(navcomphandle.Actor(), rec->xf);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
CDeferredMethodQueue &CR14NetGameplay::MethodQueue() { return net.MethodQueue(); }
}}
namespace NRadEngine { namespace NRadGame {
CR14NetGameplay::CR14NetGameplay(CR14NetGame &net)
    : teampoints{0},
      trackingflags(0),
      goaltimestart(0.0f),
      goaltime(0.0f),
      base0pos(0.0f),
      base1pos(0.0f),
      lastheldworldpos(0.0f),
      flags(0),
      net(net) {
    initialspawnpointset = 0;
    lastscoreteam = 0;
    lastscorepoints = 0;
    possesiontime = 0.0f;
    airtime = 0.0f;
    lastownerid = SR14NetUserId::kInvalid;
    assistuserid = SR14NetUserId::kInvalid;
    onscorecb = (unsigned __int64)-1;
    roundstartcb = (unsigned __int64)-1;
    roundovercb = (unsigned __int64)-1;
    prelaunchentercb = (unsigned __int64)-1;
    mainloopentercb = (unsigned __int64)-1;
    trackingstate = eRoundEnded;
    lastgoaltype = eNone;
    discspeed = 0.0f;
    distancethrown = 0.0f;
    if (net.IsServer()) {
        net.Listen<SR14NetGameplayTeleportPlayerRequest>(this, &CR14NetGameplay::TeleportPlayerRequestCB);
        net.Listen<SR14NetGameplayTeleportPlayer>(this, &CR14NetGameplay::TeleportPlayerCB);
    } else {
        net.Listen<SR14NetGameplayTeleportPlayer>(this, &CR14NetGameplay::TeleportPlayerCB);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGameplay::RegisterEvents()
{
    CncaGameSpace *globalgs = R14_NETGAME_GAME(net)->GlobalGameSpaceMT()->GetST();
    if (net.IsServer()) {
        RAD_ASSERT(onscorecb == (unsigned __int64)-1);
        onscorecb = globalgs->RegisterEventListener<SComponentEvent, CR14NetGameplay, &CR14NetGameplay::OnScoreCB>(this, RAD_SYM("delegate_onscore"));
        RAD_ASSERT(prelaunchentercb == (unsigned __int64)-1);
        prelaunchentercb = globalgs->RegisterEventListener<SComponentEvent, CR14NetGameplay, &CR14NetGameplay::PreLaunchEnterCB>(this, RAD_SYM("pre_launch_enter"));
        RAD_ASSERT(mainloopentercb == (unsigned __int64)-1);
        mainloopentercb = globalgs->RegisterEventListener<SComponentEvent, CR14NetGameplay, &CR14NetGameplay::MainLoopEnterCB>(this, RAD_SYM("main_loop_enter"));
        RAD_ASSERT(roundstartcb == (unsigned __int64)-1);
        roundstartcb = globalgs->RegisterEventListener<SComponentEvent, CR14NetGameplay, &CR14NetGameplay::RoundStartCB>(this, RAD_SYM("evt_round_start"));
        RAD_ASSERT(roundovercb == (unsigned __int64)-1);
        roundovercb = globalgs->RegisterEventListener<SComponentEvent, CR14NetGameplay, &CR14NetGameplay::RoundOverCB>(this, RAD_SYM("round_over_enter"));
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGameplay::Shutdown() {
    CncaGameSpace *gs = R14_NETGAME_GAME(net)->GlobalGameSpaceMT()->GetST();
    if (onscorecb != (unsigned __int64)-1) {
        gs->EventDB().UnregisterListener<SComponentEvent>(onscorecb);
        onscorecb = (unsigned __int64)-1;
    }
    if (prelaunchentercb != (unsigned __int64)-1) {
        gs->EventDB().UnregisterListener<SComponentEvent>(prelaunchentercb);
        prelaunchentercb = (unsigned __int64)-1;
    }
    if (mainloopentercb != (unsigned __int64)-1) {
        gs->EventDB().UnregisterListener<SComponentEvent>(mainloopentercb);
        mainloopentercb = (unsigned __int64)-1;
    }
    if (roundovercb != (unsigned __int64)-1) {
        gs->EventDB().UnregisterListener<SComponentEvent>(roundovercb);
        roundovercb = (unsigned __int64)-1;
    }
    if (roundstartcb != (unsigned __int64)-1) {
        gs->EventDB().UnregisterListener<SComponentEvent>(roundstartcb);
        roundstartcb = (unsigned __int64)-1;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGameplay::Update()
{
    if (net.NumUsers() == 0)
        return;
    if (flags.True(1) && !R14_NETGAME_GAME(net)->LoadingLevels()) {
        SetSpawnPoint(net.TeamId(), net.TeamSlot());
        ResetGame();
        flags.Clear(1);
    }
    if (!initialspawnpointset)
        SetSpawnPoint(net.TeamId(), net.TeamSlot());
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGameplay::UpdateAfter() {
    if (net.IsServer())
        UpdateTrackingStats();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGameplay::ResetGame()
{
    if (!net.IsDedicated())
        R14_NETGAME_GAME(net)->RequestReset(1);
    if (net.IsServer()) {
        SR14NetComponentEvent evt;
        evt.data.name = RAD_SYM("nevt_game_really_restart");
        net.Broadcast(evt, SPeer::kSelfAndAllPeers, CBroadcaster::kReliable);
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGameplay::RestartSession() {
    Invalidate();
    CMemory::Fill(teampoints, 0, sizeof(teampoints));
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGameplay::IncrementScore(unsigned short team, unsigned short points) {
    if (trackingstate == eScored) {
        lastscoreteam = team;
        lastscorepoints = points;
        teampoints[team] += points;
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Server: IncrementScore team(%hu) , point value(%hu)", lastscoreteam, lastscorepoints); } while (0);
        CncaGameSpace::MT *globalgs = R14_NETGAME_GAME(net)->GlobalGameSpaceMT();
        if (team == 0)
            globalgs->SendComponentEventGlobal(RAD_SYM("nevt_increment_score_blue"), SActor(), kEmptySymbol);
        else if (team == 1)
            globalgs->SendComponentEventGlobal(RAD_SYM("nevt_increment_score_red"), SActor(), kEmptySymbol);
    }
}
}}
void NRadEngine::NRadGame::CR14NetGameplay::RequestTeleport(::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14NetPhysicsCS>, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14NetTeleportGroupCS>, unsigned int) {}

namespace NRadEngine { namespace NRadGame {
void CR14NetGameplay::RequestTeleportLocalPlayer(CComponentHandle<CR14NetTeleportGroupCS> htg, unsigned int teleportopts)
{
    CncaGameSpace::MT *gs = R14_NETGAME_GAME(net)->GlobalGameSpaceMT();
    RAD_ASSERT(gs != nullptr);
    CR14RemotePlayerCS::MT *rpcs = gs->FindComponentSystemMT<CR14RemotePlayerCS>();
    CR14NetTeleportGroupCS::MT *tgcs = htg.ComponentSystem<CR14NetTeleportGroupCS>();
    RAD_ASSERT(tgcs != nullptr);
    CTransfQ levelxf = tgcs->FindTeleportLocation(htg.Component());

    CComponentHandle<CR14PlayerNavCS> navcomphandle(gs, CR14Utils::kActorIDPlayer, kEmptySymbol);
    CR14PlayerNavCS::MT *navcs = navcomphandle.ComponentSystem<CR14PlayerNavCS>();
    gs->DeferredWorldTeleport(navcomphandle.Actor(), levelxf);
    CTransfQS playertransf = navcs->Transform(navcomphandle.Component());
    C3Vector playerpos = playertransf.T();

    for (unsigned __int64 armidx = 0; armidx < 2; ++armidx) {
        EArm arm = (EArm)armidx;
        SCompactPoolHandle rpchndl = rpcs->HeldRemotePlayer(arm);
        if (rpcs->IsComponentValid(rpchndl)) {
            SR14NetGameplayTeleportPlayerRequest msg;
            msg.netuserid = rpcs->UserId(rpchndl);
            msg.xf = levelxf;
            msg.xf.T() += (rpcs->Position(rpchndl) - playerpos) * levelxf.R();
            net.Broadcast(msg, net.Server(), CBroadcaster::kReliable);
        } else {
            SCompactPoolHandle hnav = navcomphandle.Component();
            CComponentHandle<CR14TouchInteractCS> hobj = navcs->HoldableObject(hnav, arm);
            if (hobj.Valid()) {
                CComponentHandle<CR14NetPhysicsCS> netphh(hobj.GamespaceMT(), hobj.Actor(), kEmptySymbol);
                CComponentHandle<CTransformCS> xfh(hobj.GamespaceMT(), hobj.Actor(), kEmptySymbol);
                if (netphh.Valid() && xfh.Valid()) {
                    CR14NetPhysicsCS::MT *netphcs = netphh.ComponentSystem<CR14NetPhysicsCS>();
                    RAD_ASSERT(netphcs != nullptr);
                    if (netphcs->Owner(netphh.Component()) == net.UserId()) {
                        CTransformCS::MT *xfcs = xfh.ComponentSystem<CTransformCS>();
                        RAD_ASSERT(xfcs != nullptr);
                        C3Vector offset = (xfcs->LocalPosition(xfh.Component()) - playerpos) * playertransf.R().Inverse();
                        CTransfQ propxf = levelxf;
                        propxf.T() += offset * levelxf.R();
                        netphcs->GameSpaceMT()->DeferredWorldTeleport(netphh.Actor(), propxf);
                    }
                }
            }
        }
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGameplay::Stun(SR14NetUserId userid, SR14NetUserId victimid) {
    if (trackingstate == eInGame && net.IsServer()) {
        SR14NetMatchStats *stats = net.MatchStatsForUser(userid);
        SR14NetMatchStats *victimstats = net.MatchStatsForUser(victimid);
        if (stats) stats->AccumulateStuns(1);
        if (victimstats) victimstats->AccumulatePunchesReceived(1);
        CncaGameSpace::MT *globalgs = R14_NETGAME_GAME(net)->GlobalGameSpaceMT();
        if (ownerid == victimid && possesiontime <= 0.1f)
            globalgs->SendComponentEventGlobal(RAD_SYM("nevt_player_punched"), SActor(), kEmptySymbol);
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGameplay::Block(SR14NetUserId userid) {
    if (trackingstate == eInGame && net.IsServer()) {
        SR14NetMatchStats *stats = net.MatchStatsForUser(userid);
        if (stats) {
            stats->AccumulateBlocks(1);
            stats->AccumulateStuns(1);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned __int64 CR14NetGameplay::LastScorePointAmount() const { return lastscorepoints; }
unsigned short CR14NetGameplay::LastScoreTeam() const { return lastscoreteam; }
unsigned int CR14NetGameplay::InitialSpawnPointSet() const { return initialspawnpointset; }
float CR14NetGameplay::DiscSpeed() const { return discspeed; }
float CR14NetGameplay::DistanceThrown() const { return distancethrown; }
}}

namespace NRadEngine { namespace NRadGame {
float CR14NetGameplay::GoalTime() const { return goaltime; }
SR14NetUserId CR14NetGameplay::OwnerId() const { return ownerid; }
}}
namespace NRadEngine { namespace NRadGame {
SR14NetUserId CR14NetGameplay::LastPersonToScore() const { return lastpersontoscore; }
}}
namespace NRadEngine { namespace NRadGame {
SR14NetUserId CR14NetGameplay::AssistUserId() const { return assistuserid; }
}}
namespace NRadEngine { namespace NRadGame {
CR14NetGameplay::EGoalType CR14NetGameplay::GoalType() const { return lastgoaltype; }
}}
