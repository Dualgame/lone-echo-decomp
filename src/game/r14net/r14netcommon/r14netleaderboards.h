#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetLeaderboardData; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14NetLeaderboardEntry; }}
namespace NRadEngine { class CJson; }
namespace NRadEngine { namespace NRadGame {
struct SR14NetLeaderboardData {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned __int64 count;
    unsigned int descending;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CFixedStringT<32> keystat;
    ::NRadEngine::CTableXT<::NRadEngine::CFixedStringT<32> > stats;
    SR14NetLeaderboardData();
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT(name);
        RAD_INSPECT(count);
        RAD_INSPECT(descending);
        RAD_INSPECT(keystat);
        RAD_INSPECT(stats);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetLeaderboardData) == 112, "sizeof NRadEngine::NRadGame::SR14NetLeaderboardData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardData, name) == 0, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardData::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardData, count) == 8, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardData::count");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardData, descending) == 16, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardData::descending");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardData, pad_) == 20, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardData::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardData, keystat) == 24, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardData::keystat");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardData, stats) == 56, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardData::stats");
namespace NRadEngine { namespace NRadGame {
struct SR14NetLeaderboardsData {
public:
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetLeaderboardData> leaderboards;
    float refreshrate;
    ::NRadEngine::SPad<4> pad_;
    SR14NetLeaderboardsData();
    template <class T0> int Inspect(T0 &);
    int Load();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetLeaderboardsData) == 64, "sizeof NRadEngine::NRadGame::SR14NetLeaderboardsData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardsData, leaderboards) == 0, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardsData::leaderboards");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardsData, refreshrate) == 56, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardsData::refreshrate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardsData, pad_) == 60, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardsData::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14NetLeaderboardEntry {
public:
    ::NRadEngine::CPair<::NRadEngine::CSymbol64,::NRadEngine::CFixedStringT<16> > score;
    ::NRadEngine::CTableXT<::NRadEngine::CPair<::NRadEngine::CSymbol64,::NRadEngine::CFixedStringT<16> > > related;
    ::NRadEngine::CFixedStringT<32> displayname;
    SR14NetLeaderboardEntry();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetLeaderboardEntry) == 112, "sizeof NRadEngine::NRadGame::SR14NetLeaderboardEntry");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardEntry, score) == 0, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardEntry::score");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardEntry, related) == 24, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardEntry::related");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardEntry, displayname) == 80, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardEntry::displayname");
namespace NRadEngine { namespace NRadGame {
struct SR14NetLeaderboard {
public:
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetLeaderboardEntry> entries;
    __int64 selfrank;
    SR14NetLeaderboard() : selfrank(-1) {}
    template <class T0> int Inspect(T0 &);
    template <class T0> int InspectGlobal(T0 &);
    template <class T0> int InspectUser(T0 &);
    template <class T0> int InspectService(T0 &);
    void FromService(const ::NRadEngine::CJson &);
    void From(const ::NRadEngine::CJson &);
    void To(::NRadEngine::CJson &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetLeaderboard) == 64, "sizeof NRadEngine::NRadGame::SR14NetLeaderboard");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboard, entries) == 0, "offsetof NRadEngine::NRadGame::SR14NetLeaderboard::entries");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboard, selfrank) == 56, "offsetof NRadEngine::NRadGame::SR14NetLeaderboard::selfrank");

namespace NRadEngine {
inline NRadEngine::NRadGame::SR14NetLeaderboardData::SR14NetLeaderboardData()
    : name(NRadEngine::kEmptySymbol), count(0), descending(0), pad_(0), keystat(), stats() {}
}

namespace NRadEngine {
inline NRadEngine::NRadGame::SR14NetLeaderboardsData::SR14NetLeaderboardsData()
    : leaderboards()
    , refreshrate(0.0f)
    , pad_(0)
{
}
}

namespace NRadEngine { namespace NRadGame {

inline SR14NetLeaderboardEntry::SR14NetLeaderboardEntry()
    : related(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())) {}

}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class T0> int SR14NetLeaderboard::InspectGlobal(T0 &inspector)
{
    RAD_RETURN_ON_ERROR(NRadEngine::Inspect(inspector, entries, SInspectName<const char *>::Get("entries", RAD_SYM("entries"))));
    return 0;
}
template <class T0> int SR14NetLeaderboard::InspectUser(T0 &inspector)
{
    RAD_RETURN_ON_ERROR(NRadEngine::Inspect(inspector, selfrank, SInspectName<const char *>::Get("selfrank", RAD_SYM("selfrank"))));
    return 0;
}
template <class T0> int SR14NetLeaderboard::InspectService(T0 &inspector)
{
    RAD_RETURN_ON_ERROR(NRadEngine::Inspect(inspector, entries, SInspectName<const char *>::Get("", RAD_SYM(""))));
    return 0;
}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
template <class T0> int SR14NetLeaderboardsData::Inspect(T0 &inspector) {
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, leaderboards, "leaderboards"));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, refreshrate, "refreshrate"));
    return 0;
}
template <class T0> int SR14NetLeaderboardEntry::Inspect(T0 &inspector) {
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, score, "score"));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, related, "related"));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, displayname, "displayname"));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
template <class T0> int SR14NetLeaderboard::Inspect(T0 &inspector) {
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, entries, SInspectName<const char *>::Get("entries", RAD_SYM("entries"))));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, selfrank, SInspectName<const char *>::Get("selfrank", RAD_SYM("selfrank"))));
    return 0;
}
}}

#include "engine/libs/essentials/csymbol64.h"
