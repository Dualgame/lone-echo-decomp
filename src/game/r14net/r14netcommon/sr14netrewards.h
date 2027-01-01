#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14NetTieredXPReward; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetAward; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUserId; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetPlayerTierReward; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetPlayerTopAward; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetTieredXPReward {
public:
    ::NRadEngine::CSymbol64 name;
    int xp;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> stats;
    SR14NetTieredXPReward();
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT(name);
        RAD_INSPECT(xp);
        RAD_INSPECT(stats);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetTieredXPReward) == 72, "sizeof NRadEngine::NRadGame::SR14NetTieredXPReward");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTieredXPReward, name) == 0, "offsetof NRadEngine::NRadGame::SR14NetTieredXPReward::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTieredXPReward, xp) == 8, "offsetof NRadEngine::NRadGame::SR14NetTieredXPReward::xp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTieredXPReward, pad) == 12, "offsetof NRadEngine::NRadGame::SR14NetTieredXPReward::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetTieredXPReward, stats) == 16, "offsetof NRadEngine::NRadGame::SR14NetTieredXPReward::stats");
namespace NRadEngine { namespace NRadGame {
struct SR14NetXPRewards {
public:
    int matchcomplete;
    int mvp;
    int win;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetTieredXPReward> tiered;
    SR14NetXPRewards();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(matchcomplete);
        RAD_INSPECT(mvp);
        RAD_INSPECT(win);
        RAD_INSPECT_TABLE(tiered, "tiered");
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetXPRewards) == 72, "sizeof NRadEngine::NRadGame::SR14NetXPRewards");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetXPRewards, matchcomplete) == 0, "offsetof NRadEngine::NRadGame::SR14NetXPRewards::matchcomplete");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetXPRewards, mvp) == 4, "offsetof NRadEngine::NRadGame::SR14NetXPRewards::mvp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetXPRewards, win) == 8, "offsetof NRadEngine::NRadGame::SR14NetXPRewards::win");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetXPRewards, pad) == 12, "offsetof NRadEngine::NRadGame::SR14NetXPRewards::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetXPRewards, tiered) == 16, "offsetof NRadEngine::NRadGame::SR14NetXPRewards::tiered");
namespace NRadEngine { namespace NRadGame {
struct SR14NetAward {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 stat;
    int multiplier;
    ::NRadEngine::SPad<4> pad;
    SR14NetAward();
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT(name);
        RAD_INSPECT(stat);
        RAD_INSPECT(multiplier);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetAward) == 24, "sizeof NRadEngine::NRadGame::SR14NetAward");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetAward, name) == 0, "offsetof NRadEngine::NRadGame::SR14NetAward::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetAward, stat) == 8, "offsetof NRadEngine::NRadGame::SR14NetAward::stat");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetAward, multiplier) == 16, "offsetof NRadEngine::NRadGame::SR14NetAward::multiplier");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetAward, pad) == 20, "offsetof NRadEngine::NRadGame::SR14NetAward::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14NetRewards {
public:
    ::NRadEngine::CSymbol64 gamemode;
    __int64 maxawardsdisplayed;
    ::NRadEngine::NRadGame::SR14NetXPRewards xprewards;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetAward> awards;
    SR14NetRewards();
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT(gamemode);
        RAD_INSPECT(maxawardsdisplayed);
        RAD_INSPECT(xprewards);
        RAD_INSPECT(awards);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetRewards) == 144, "sizeof NRadEngine::NRadGame::SR14NetRewards");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetRewards, gamemode) == 0, "offsetof NRadEngine::NRadGame::SR14NetRewards::gamemode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetRewards, maxawardsdisplayed) == 8, "offsetof NRadEngine::NRadGame::SR14NetRewards::maxawardsdisplayed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetRewards, xprewards) == 16, "offsetof NRadEngine::NRadGame::SR14NetRewards::xprewards");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetRewards, awards) == 88, "offsetof NRadEngine::NRadGame::SR14NetRewards::awards");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPlayerTierReward {
public:
    ::NRadEngine::CSymbol64 stat;
    ::NRadEngine::CSymbol64 tier;
    unsigned __int64 plretrslot;
    int xp;
    ::NRadEngine::SPad<4> pad;
    SR14NetPlayerTierReward();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPlayerTierReward) == 32, "sizeof NRadEngine::NRadGame::SR14NetPlayerTierReward");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerTierReward, stat) == 0, "offsetof NRadEngine::NRadGame::SR14NetPlayerTierReward::stat");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerTierReward, tier) == 8, "offsetof NRadEngine::NRadGame::SR14NetPlayerTierReward::tier");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerTierReward, plretrslot) == 16, "offsetof NRadEngine::NRadGame::SR14NetPlayerTierReward::plretrslot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerTierReward, xp) == 24, "offsetof NRadEngine::NRadGame::SR14NetPlayerTierReward::xp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerTierReward, pad) == 28, "offsetof NRadEngine::NRadGame::SR14NetPlayerTierReward::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPlayerTopAward {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 stat;
    __int64 statval;
    unsigned __int64 plretrslot;
    ::NRadEngine::NRadGame::SR14NetUserId userid;
    ::NRadEngine::CFixedStringT<32> displayname;
    ::NRadEngine::SPad<4> padding;
    SR14NetPlayerTopAward();
    SR14NetPlayerTopAward(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, __int64, unsigned __int64, ::NRadEngine::NRadGame::SR14NetUserId, const char *);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPlayerTopAward) == 72, "sizeof NRadEngine::NRadGame::SR14NetPlayerTopAward");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerTopAward, name) == 0, "offsetof NRadEngine::NRadGame::SR14NetPlayerTopAward::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerTopAward, stat) == 8, "offsetof NRadEngine::NRadGame::SR14NetPlayerTopAward::stat");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerTopAward, statval) == 16, "offsetof NRadEngine::NRadGame::SR14NetPlayerTopAward::statval");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerTopAward, plretrslot) == 24, "offsetof NRadEngine::NRadGame::SR14NetPlayerTopAward::plretrslot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerTopAward, userid) == 32, "offsetof NRadEngine::NRadGame::SR14NetPlayerTopAward::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerTopAward, displayname) == 36, "offsetof NRadEngine::NRadGame::SR14NetPlayerTopAward::displayname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPlayerTopAward, padding) == 68, "offsetof NRadEngine::NRadGame::SR14NetPlayerTopAward::padding");
namespace NRadEngine { namespace NRadGame {
struct SR14NetPostMatchAwards {
public:
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetPlayerTierReward> tierrewards;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetPlayerTopAward> topawards;
    SR14NetPostMatchAwards() : tierrewards(), topawards() {}
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetPostMatchAwards) == 112, "sizeof NRadEngine::NRadGame::SR14NetPostMatchAwards");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPostMatchAwards, tierrewards) == 0, "offsetof NRadEngine::NRadGame::SR14NetPostMatchAwards::tierrewards");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetPostMatchAwards, topawards) == 56, "offsetof NRadEngine::NRadGame::SR14NetPostMatchAwards::topawards");
namespace NRadEngine { namespace NRadGame {
inline SR14NetAward::SR14NetAward() : name(kEmptySymbol), stat(kEmptySymbol), multiplier(0) {}
}}

namespace NRadEngine { namespace NRadGame {
inline SR14NetTieredXPReward::SR14NetTieredXPReward()
    : name(kEmptySymbol)
    , pad(0)
    , stats(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())) {}
}}

namespace NRadEngine { namespace NRadGame {
inline SR14NetXPRewards::SR14NetXPRewards()
    : matchcomplete(0), mvp(0), pad(0) {}
}}

namespace NRadEngine { namespace NRadGame {
inline SR14NetRewards::SR14NetRewards()
    : gamemode(kEmptySymbol)
    , xprewards()
    , awards(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())) {}
}}

namespace NRadEngine { namespace NRadGame {

}}

inline NRadEngine::NRadGame::SR14NetPlayerTopAward::SR14NetPlayerTopAward(CSymbol64 awardname, CSymbol64 awardstat, __int64 val, unsigned __int64 slot, SR14NetUserId user, const char *plrname)
    : name(awardname), stat(awardstat), statval(val), plretrslot(slot), userid(user), displayname(plrname), padding(0) {}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14NetPlayerTierReward::SR14NetPlayerTierReward() : stat(::NRadEngine::kEmptySymbol), tier(::NRadEngine::kEmptySymbol), plretrslot(0xffffffffffffffff), xp(0) {}
inline NRadEngine::NRadGame::SR14NetPlayerTopAward::SR14NetPlayerTopAward() : name(::NRadEngine::kEmptySymbol), stat(::NRadEngine::kEmptySymbol), statval(0), plretrslot(0xffffffffffffffff) {}
