#include "game/r14net/r14netcomponents/cr14netleaderboarduics.h"
#include "components/ccanvasuics.h"
#include "containers/ccompactpool.h"
#include "nodes/ccameranode.h"
#include "game/r14net/r14netcommon/r14netleaderboards.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
static const CPair<CSymbol64, const char *> kStrLookups[] = {
    {RAD_SYM("wins"), "TOP COMPETITOR"},
    {RAD_SYM("ArenaWinPercentage"), "WIN %"},
    {RAD_SYM("Level"), "LEVEL"},
    {RAD_SYM("ArenaGamesPlayed"), "GAMES PLAYED"},
    {RAD_SYM("HighestArenaWinStreak"), "TOP WIN STREAK"},
    {RAD_SYM("mvps"), "TOP MVP"},
    {RAD_SYM("ArenaMVPPercentage"), "MVP %"},
    {RAD_SYM("HighestArenaMVPStreak"), "TOP MVP STREAK"},
    {RAD_SYM("shotsongoal"), "TOP SHOOTER"},
    {RAD_SYM("GoalScorePercentage"), "SCORE %"},
    {RAD_SYM("Goals"), "GOALS"},
    {RAD_SYM("points"), "TOP STRIKER"},
    {RAD_SYM("AveragePointsPerGame"), "AVERAGE POINTS"},
    {RAD_SYM("HighestPoints"), "HIGHEST POINTS"},
    {RAD_SYM("goalie"), "TOP GOALIE"},
    {RAD_SYM("SavesPerGame"), "AVERAGE SAVES"},
    {RAD_SYM("HighestSaves"), "HIGHEST SAVES"},
    {RAD_SYM("enforcer"), "TOP ENFORCER"},
    {RAD_SYM("StunsPerGame"), "AVERAGE STUNS"},
    {RAD_SYM("HighestStuns"), "HIGHEST STUNS"},
    {RAD_SYM("topplayers"), "TOP PLAYERS"},
};
static const CSymbol64 kLevel = RAD_SYM("Level");
}}

#include "game/r14net/r14netcomponents/cr14netleaderboarduics.h"
#include "engine/libs/components/ccanvasuics.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine { namespace NRadGame {
int CR14NetLeaderboardUICS::InitNetLeaderboardUICI(SR14NetLeaderboardUICI &ci, const SR14NetLeaderboardUICD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = dataidx;
    ci.lbidx = 0;
    ci.entrycount = (unsigned __int64)-1;
    ci.curtime = cd.boardtime;
    ci.fadetime = 0.0f;
    ci.fadedir = 0;
    ci.showawards = 0;
    ci.canvas.Find(gamespace, compid.actor, cd.canvas);
    if (!ci.canvas.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14net/r14netcomponents/cr14netleaderboarduics.cpp", 0x6c, RAD_SYM("RAD:DATA ERROR"), "Invalid canvas component %s for actor %s", gamespace->ActorName(cd.lookup.actorid).String(), cd.canvas.String());
    FadeAwards(ci, 1);
    FadeLeaderboard(ci, 1);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetLeaderboardUICS::FadeAwards(SR14NetLeaderboardUICI &ci, unsigned int force)
{
    CCanvasUICS *cuics = ci.canvas.compsys;
    SCompactPoolHandle cuih = ci.canvas.Component();
    const SR14NetLeaderboardUICD::SProperties &data = (*datatable)[ci.dataidx];
    const CR14NetGame *netgame = gamespace->GameMT<CR14Game>()->NetGameMT();
    unsigned __int64 count = netgame->NumLeaderboards();
    count = CMath::Min(count, data.awardcards.Used());
    for (unsigned __int64 i = 0; i < count; i++) {
        const SR14NetLeaderboard *leaderboard = netgame->Leaderboard(i);
        if (leaderboard->entries.Used() == 0 && force == 0)
            continue;
        cuics->SetAlpha(cuih, data.awardcards[i].cardname, ci.fadetime);
    }
}
}}

namespace NRadEngine {
void NRadEngine::NRadGame::CR14NetLeaderboardUICS::FadeLeaderboard(NRadEngine::NRadGame::SR14NetLeaderboardUICI &ci, unsigned int force)
{
    CCanvasUICS *cuics = ci.canvas.compsys;
    SCompactPoolHandle cuih = ci.canvas.Component();
    if (ci.entrycount == 0 && force == 0)
        return;
    const SR14NetLeaderboardUICD::SProperties &data = (*datatable)[ci.dataidx];
    for (unsigned __int64 i = 0; i < data.statheaderelements.Used(); i++)
        cuics->SetAlpha(cuih, data.statheaderelements[i], ci.fadetime);
    for (unsigned __int64 i = 0; i < data.fixedheaderelements.Used(); i++)
        cuics->SetAlpha(cuih, data.fixedheaderelements[i], ci.fadetime);
    for (unsigned __int64 i = 0; i < data.playercards.Used() && i < ci.entrycount; i++)
        cuics->SetAlpha(cuih, data.playercards[i].cardname, ci.fadetime);
}
}

#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
namespace NRadGame {
int CR14NetLeaderboardUICS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    return InitializeComponentsFromData(datatable, components, &CR14NetLeaderboardUICS::InitNetLeaderboardUICI, 0);
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14NetLeaderboardUICS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

void NRadEngine::NRadGame::CR14NetLeaderboardUICS::Update() {}
namespace NRadEngine {
const char *StandIn_cr14netleaderboarduics() { return "%llu"; }
}
