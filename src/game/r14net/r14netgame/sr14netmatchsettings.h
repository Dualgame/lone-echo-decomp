#pragma once

#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
struct SR14NetTeamMapping {
public:
    unsigned short team;
    template <class T0> int Inspect(T0 &);
    SR14NetTeamMapping(unsigned short = 0xffff);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetTeamMapping) == 2, "sizeof NRadEngine::NRadGame::SR14NetTeamMapping");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTeamMapping, team) == 0, "offsetof NRadEngine::NRadGame::SR14NetTeamMapping::team");
namespace NRadEngine { namespace NRadGame {
struct SR14NetMatchSettings {
public:
    unsigned char lobbytype;
    ::NRadEngine::SPad<7> lobbytypepad;
    ::NRadEngine::CSymbol64 gametype;
    ::NRadEngine::CSymbol64 level;
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::SR14NetTeamMapping,16> teams;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(lobbytype);
        RAD_INSPECT(gametype);
        RAD_INSPECT(level);
        RAD_INSPECT_TABLE(teams, "teams");
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetMatchSettings) == 64, "sizeof NRadEngine::NRadGame::SR14NetMatchSettings");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchSettings, lobbytype) == 0, "offsetof NRadEngine::NRadGame::SR14NetMatchSettings::lobbytype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchSettings, lobbytypepad) == 1, "offsetof NRadEngine::NRadGame::SR14NetMatchSettings::lobbytypepad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchSettings, gametype) == 8, "offsetof NRadEngine::NRadGame::SR14NetMatchSettings::gametype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchSettings, level) == 16, "offsetof NRadEngine::NRadGame::SR14NetMatchSettings::level");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetMatchSettings, teams) == 24, "offsetof NRadEngine::NRadGame::SR14NetMatchSettings::teams");

inline NRadEngine::NRadGame::SR14NetTeamMapping::SR14NetTeamMapping(unsigned short team_) : team(team_) {}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetTeamMapping::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(team);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
}}
