#include "engine/libs/essentials/inspect.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netgame/cr14netlobby.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/broadcast/cbroadcaster.h"
#include "engine/libs/logging/writelog.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/numerics/crandom.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/io/cfilesp.h"
#include "engine/libs/io/cfiletypes.h"
#include "game/r14net/r14netgame/cr14netgame.h"

namespace NRadEngine { namespace NRadGame {
void CR14NetLobby::SessionStartingCB(const SMsg<SNSLobbySessionStarting> &)
{
    CSymbol64 level = Level();
    CSymbol64 gametype = GameType();
    unsigned int gametypeidx = 0xffffffff;
    unsigned int numgametypes = uint32_(matchconfig.Count("gametypes"));
    if (gametype == kEmptySymbol)
    {
        gametypeidx = CThreadData<CRandom, 0>::Instance_().dice_(numgametypes);
        gametype = matchconfig.Symbol(MakeTStrPrintF<512>("gametypes[%u]|name", gametypeidx).Ascii(), kEmptySymbol, 0);
    }
    else
    {
        for (gametypeidx = 0; gametypeidx < numgametypes; ++gametypeidx)
        {
            if (matchconfig.Symbol(MakeTStrPrintF<512>("gametypes[%u]|name", gametypeidx).Ascii(), kEmptySymbol, 0) == gametype)
                break;
        }
        if (gametypeidx >= numgametypes)
            gametypeidx = CThreadData<CRandom, 0>::Instance_().dice_(numgametypes);
    }
    if (level == kEmptySymbol)
    {
        unsigned int numlevels = uint32_(matchconfig.Count(MakeTStrPrintF<512>("gametypes[%u]|levels", gametypeidx).Ascii()));
        unsigned int levelidx = CThreadData<CRandom, 0>::Instance_().dice_(numlevels);
        level = matchconfig.Symbol(MakeTStrPrintF<512>("gametypes[%u]|levels[%u]", gametypeidx, levelidx).Ascii(), kEmptySymbol, 0);
    }
    nslobby.SetOwnerSymbol("level", level);
    nslobby.SetOwnerSymbol("gametype", gametype);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetLobby::FindEntrantSlots(CTempTable<unsigned __int64, 0> &slots)
{
    unsigned __int64 maxslots = slots.Max();
    for (unsigned __int64 i = 0; i < nslobby.EntrantSlots() && slots.Used() < maxslots; ++i)
    {
        if (nslobby.SlotAvailable(i))
            slots.Grow(i);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
CR14NetLobby::CR14NetLobby(CR14NetGame &netgame_)
    : netgame(netgame_), broadcaster(netgame_.Broadcaster()), nslobby(netgame_.Broadcaster()), matchconfig(), status(0)
{
    broadcaster.Listen<SNSLobbySessionStarting>(this, &CR14NetLobby::SessionStartingCB);
    CFixedStringT<512> path;
    path.SPrintF("%s%s", CGlobal<CFileTypes, 0>::Instance()->GetSourceDbDirectory(), "/game/json/r14/config/matchsettings_config.json");
    OutputError(matchconfig.DecodeFrom(CFileSp(path), 1), NWriteLog::eError);
    matchconfig.EnableCache();
}
}}

namespace NRadEngine { namespace NRadGame {
CR14NetLobby::~CR14NetLobby()
{
    EndLobby(0);
    broadcaster.UnlistenAll(this);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetLobby::Update(float dt) { nslobby.Update(dt); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetLobby::ProcessUI() {}
}}
#include "engine/libs/containers/cfixedstring.h"
namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14NetLobby::DefaultLevel(CSymbol64 gametype) const {
    if (gametype == kEmptySymbol)
        gametype = RAD_SYM("echo_arena");

    const unsigned __int64 ngametypes = matchconfig.Count("gametypes");
    for (unsigned __int64 i = 0; i < ngametypes; i++) {
        if (matchconfig.Symbol(MakeTStrPrintF<512>("gametypes[%llu]|name", i).Ascii(), kEmptySymbol, 0) == gametype)
            return matchconfig.Symbol(MakeTStrPrintF<512>("gametypes[%llu]|levels[0]", i).Ascii(), kEmptySymbol, 0);
    }
    return RAD_SYM("mpl_arena_a");
}
unsigned int CR14NetLobby::Private() const { return nslobby.SettingsBoolean(RAD_SYM("closedlobby"), 0); }
}}
namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14NetLobby::GameType() const {
    CSymbol64 result = kEmptySymbol;
    if (Private())
        result = nslobby.OwnerSymbol("gametype", kEmptySymbol);
    if (result == kEmptySymbol)
        result = nslobby.SettingsSymbol(RAD_SYM("gametype"), kEmptySymbol);
    return result;
}
}}
namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14NetLobby::Level() const {
    CSymbol64 result = kEmptySymbol;
    if (Private())
        result = nslobby.OwnerSymbol("level", kEmptySymbol);
    if (result == kEmptySymbol)
        result = nslobby.SettingsSymbol(RAD_SYM("level"), kEmptySymbol);
    return result;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetLobby::EndLobby(unsigned int)
{
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Ending lobby - ending session"); } while (0);
    nslobby.EndSession();
    status = 0;
}
}}
