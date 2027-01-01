#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14net/r14netgame/cr14netclientlobby.h"
#include "engine/libs/broadcast/cbroadcaster.h"
#include "engine/libs/broadcast/cbroadcaster_internal.h"
#include "engine/libs/containers/carrayview.h"
#include "engine/libs/containers/cdelegate.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/ctemparray.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/netservice/cnsisocial.h"
#include "engine/libs/netservice/cnsprovider.h"
#include "engine/libs/netservice/cnsuser.h"
#include "engine/libs/netservice/nsevents.h"
#include "engine/libs/netservice/nslobbyevents.h"
#include "engine/libs/netservice/nslobbyevents_internal.h"
#include "engine/libs/netservice/nslobbytypes.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14game/r14logger.h"
#include "game/r14net/r14netcommon/r14netprofile.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/gs/cgdisplay.h"
#include "engine/libs/gui/gui.h"
#include "engine/libs/gui/guiext.h"
#include "engine/libs/netservice/cnsleaderboards.h"
#include "engine/libs/numerics/cimvector.h"
namespace NRadEngine { extern const unsigned __int64 kVoipEnabled; }
namespace NRadEngine { namespace NRadGame { namespace NR14Net { extern const unsigned __int64 kLobbyVersion; }}}
namespace NRadEngine { namespace NRadGame { namespace R14MP { CSymbol64 ActiveSettingCategory(); }}}
namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::HostConnectionFailedCB(const SMsg<SNSLobbyHostConnectFailed> &rec) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: NetClientLobby host connection failed, state %llu", status);
        } while (0);
    if (status == eJoinPending)
        SwitchTo(eConnectionFailed);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::HostDisconnectedCB(const SMsg<SNSLobbyHostDisconnected> &rec) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: NetClientLobby host disconnected, state %llu", status);
        } while (0);
    if (status == eMenu)
        return;
    else if (status < eJoined)
        SwitchTo(eConnectionFailed);
    else if (status == eJoined)
        SwitchTo(eGameFailed);
    else if (status == eInGame) {
        SwitchTo(eGameFailed);
        netgame.PartyLeave();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::JoinAcceptedCB(const SMsg<SNSLobbyJoinAcceptedv2> &rec) {
    const unsigned __int64 slot = rec.etrsessions[0].entrantid.slot;
    RAD_ASSERT(status == eJoinPending);
    RAD_ASSERT(rec.etrsessions.Used() == 1);
    RAD_ASSERT(slot < NR14Net::eMaxUsers);
    netgame.SyncLobbyMemberData(slot);
    nslobby.SetEntrantBoolean(slot, "user|invr", !CGlobal<CR14Game>(nullptr)->NoVR());
    nslobby.SetEntrantSymbol(slot, "user|loadout", R14MP::ActiveSettingCategory());
    nslobby.SetEntrantBoolean(slot, "user|voip|enabled", kVoipEnabled && !CGlobal<CR14Game>(nullptr)->NoVR());
    nslobby.SetEntrantInt(slot, "user|voip|channelmask", kVoipEnabled ? 0xffffffff : 0);
    status = eJoined;
    flags.Clear(eAutoJoin);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::JoinRejectedCB(const SMsg<SNSLobbyJoinRejected> &rec) {
    RAD_ASSERT(status < eJoined);
    switch (rec->error) {
    case ENSPlayerSessionError::eInternal:
    case ENSPlayerSessionError::eDuplicate:
        SwitchTo(eJoinErrorInternal);
        break;
    case ENSPlayerSessionError::eBadRequest:
        SwitchTo(eJoinErrorBadRequest);
        break;
    case ENSPlayerSessionError::eSmite:
        SwitchTo(eKicked);
        break;
    case ENSPlayerSessionError::eDisconnection:
        SwitchTo(eDisconnected);
        break;
    case ENSPlayerSessionError::eTimeout:
        SwitchTo(eJoinErrorTimeout);
        break;
    case ENSPlayerSessionError::eLobbyLocked:
        SwitchTo(eJoinErrorLobbyLocked);
        break;
    case ENSPlayerSessionError::eLobbyFull:
        SwitchTo(eJoinErrorLobbyFull);
        break;
    case ENSPlayerSessionError::eLobbyEnding:
        SwitchTo(eJoinErrorLobbyInvalid);
        break;
    }
    nslobby.EndSession();
    flags.Clear(eAutoJoin);
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14NetClientLobby::AddEntrantAcceptedCB(const SMsg<SNSLobbyAddEntrantAcceptedv2> &msg) { nslobby.SetEntrantBoolean(msg->etrsession.entrantid.slot, "bot", 1); }
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::RemovingEntrantCB(const SMsg<SNSLobbyRemovingEntrant> &rec) {
    if (nslobby.LocalEntrant(rec->slot) && !nslobby.EntrantBoolean(rec->slot, "bot", 0))
        status = eCompleted;
}
}}

void NRadEngine::NRadGame::CR14NetClientLobby::OwnerDataChangedCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyOwnerDataChanged> &) {}
namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::SessionErrorCB(const SMsg<SNSLobbySessionError> &) { SwitchTo(0xd); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::RegisterSuccessCB(const SMsg<SNSLobbyRegistrationSuccess> &msg) {
    if (status != 4)
        return;
    matchsettings.teams.RemoveAll();
    RequestCreateCloudLobby(msg->serverid);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::RegisterFailureCB(const SMsg<SNSLobbyRegistrationFailure> &rec) { SwitchTo(0xd); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::LobbySessionSuccessCB(const SMsg<SNSLobbySessionSuccessv3> &rec) {
    if (netgame.IsServer() && status >= eJoinQueued)
        return;
    if (netgame.DevFlow() || netgame.IsServer() || flags.True(eAutoJoin)) {
        status = eJoinPending;
        RequestJoinLobby(rec.item, rec.buf);
    } else {
        RAD_ASSERT(cachedlobby.msg.gamesessionuuid == SUuid::kInvalid);
        RAD_ASSERT(rec.size <= sizeof(cachedlobby.buffer));
        cachedlobby.msg = rec.item;
        CMemory::Copy(cachedlobby.buffer, rec.buf, rec.size);
        status = eJoinQueued;
    }
    CNSISocial *social = netgame.Social();
    if (social) {
        social->EnterLobby(rec->gamesessionuuid, rec->teamidx, rec->lobbytype);
        social->SetJoinable(1);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::LobbySessionFailureCB(const SMsg<SNSLobbySessionFailurev2> &rec) {
    switch (rec->reason) {
    case ENSLobbySessionFailureReason::eBadRequest:
        SwitchTo(eJoinErrorBadRequest);
        break;
    case ENSLobbySessionFailureReason::eTimeout:
        SwitchTo(eJoinErrorTimeout);
        break;
    case ENSLobbySessionFailureReason::eLobbyInvalid:
        SwitchTo(eJoinErrorLobbyInvalid);
        break;
    case ENSLobbySessionFailureReason::eLobbyIncompatible:
        SwitchTo(eJoinErrorLobbyIncompatible);
        break;
    case ENSLobbySessionFailureReason::eLobbyNoCrossplay:
        SwitchTo(eJoinErrorLobbyNoCrossplay);
        break;
    case ENSLobbySessionFailureReason::eLobbyLocked:
        SwitchTo(eJoinErrorLobbyLocked);
        break;
    case ENSLobbySessionFailureReason::eLobbyFull:
        SwitchTo(eJoinErrorLobbyFull);
        break;
    default:
        SwitchTo(eCreationFailed);
        break;
    }
    CNSISocial *social = netgame.Social();
    if (social)
        social->SetJoinable(1);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::LobbyDirectoryCB(const SMsg<SNSLobbyDirectoryv2> &rec) {
    if (status != eBrowser)
        return;
    lobbiesdt = 0.0f;
    const unsigned __int64 size = rec->entrycount * sizeof(SNSLobbyDirEntryv2);
    lobbies.RemoveAll();
    lobbies.Grow(nullptr, rec->entrycount);
    CMemory::Copy(lobbies.Get(), rec.buf, size);
    OutputError(lobbysettings.DecodeFrom(static_cast<const char *>(rec.buf) + size, rec.size - size - 1), NWriteLog::eError);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::TerminateProcessCB(const SMsg<SNSLobbyTerminateProcess> &rec) {
    SwitchTo(eTerminated);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::RequestLobbyDirectory() {
    lobbiesdt = 0.0f;
    nslobby.RequestSearchSessions(NR14Net::kLobbyVersion, publisherlock.Ascii(), kEmptySymbol, CNSProvider::ProviderID(netgame.NSProvider()), 1);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::RequestCreateLocalLobby() {
    RAD_ASSERT(nslobby.ServerSupportEnabled());
    CSymbol64 region = netgame.Config().Symbol("server_region", kEmptySymbol, 0);
    status = eRegistering;
    nslobby.RequestRegistration(region, NR14Net::kLobbyVersion, publisherlock.Ascii(), 15, netgame.Config(),
                                {this, &CR14NetClientLobby::AcceptEntrantsCB}, 0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::RequestCreateCloudLobby(unsigned __int64 serverid) {
    do {
        NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Requesting creating a %s session of gametype 0x%llX and level 0x%llX",
                            matchsettings.lobbytype == ENSLobbyType::ePrivate ? "private" : "public",
                            static_cast<__int64>(matchsettings.gametype), static_cast<__int64>(matchsettings.level));
    } while (0);
    CJson settings;
    settings.SetSymbol("gametype", matchsettings.gametype);
    settings.SetSymbol("level", matchsettings.level);
    settings.SetBoolean("closedlobby", matchsettings.lobbytype == ENSLobbyType::ePrivate);

    CNSISocial *social = netgame.Social();
    if (social)
        social->SetJoinable(0);

    CTempArray<SNSUserID, 0> userids(netgame.PartyCount());
    netgame.Party(userids.Get(), userids.Count());

    CTempArray<unsigned short, 0> teams(matchsettings.teams.Used());
    for (unsigned __int64 i = 0; i < matchsettings.teams.Used(); i++)
        teams[i] = matchsettings.teams[i].team;

    status = eCreating;
    if (serverid == (unsigned __int64)-1)
        nslobby.RequestCreateSession(NR14Net::kLobbyVersion, publisherlock.Ascii(), matchsettings.gametype, CNSProvider::ProviderID(netgame.NSProvider()),
                                     CArrayView<const SNSUserID, 0>(userids.Get(), userids.Used()), CArrayView<const unsigned short, 0>(teams.Get(), teams.Used()),
                                     (ENSLobbyType)matchsettings.lobbytype, 1, settings);
    else
        nslobby.RequestCreateSession(serverid, NR14Net::kLobbyVersion, publisherlock.Ascii(), matchsettings.gametype, CNSProvider::ProviderID(netgame.NSProvider()),
                                     CArrayView<const SNSUserID, 0>(userids.Get(), userids.Used()), CArrayView<const unsigned short, 0>(teams.Get(), teams.Used()),
                                     (ENSLobbyType)matchsettings.lobbytype, 1, settings);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::RequestCreateCloudLobby(CSysNet::TIpv4Addr serverip, CSysNet::TPort serverport) {
    do {
        NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Requesting creating a %s session of gametype 0x%llX and level 0x%llX",
                            matchsettings.lobbytype == ENSLobbyType::ePrivate ? "private" : "public",
                            static_cast<__int64>(matchsettings.gametype), static_cast<__int64>(matchsettings.level));
    } while (0);
    CJson settings;
    settings.SetSymbol("gametype", matchsettings.gametype);
    settings.SetSymbol("level", matchsettings.level);
    settings.SetBoolean("closedlobby", matchsettings.lobbytype == ENSLobbyType::ePrivate);

    CNSISocial *social = netgame.Social();
    if (social)
        social->SetJoinable(0);

    CTempArray<SNSUserID, 0> userids(netgame.PartyCount());
    netgame.Party(userids.Get(), userids.Count());

    CTempArray<unsigned short, 0> teams(matchsettings.teams.Used());
    for (unsigned __int64 i = 0; i < matchsettings.teams.Used(); i++)
        teams[i] = matchsettings.teams[i].team;

    status = eCreating;
    nslobby.RequestCreateSession(serverip, serverport, NR14Net::kLobbyVersion, publisherlock.Ascii(), matchsettings.gametype, CNSProvider::ProviderID(netgame.NSProvider()),
                                 CArrayView<const SNSUserID, 0>(userids.Get(), userids.Used()), CArrayView<const unsigned short, 0>(teams.Get(), teams.Used()),
                                 (ENSLobbyType)matchsettings.lobbytype, 1, settings);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::RequestFindLobby() {
    do {
        NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Requesting finding a session of gametype 0x%llX and level 0x%llX",
                            static_cast<__int64>(matchsettings.gametype), static_cast<__int64>(matchsettings.level));
    } while (0);
    CJson settings;
    settings.SetSymbol("gametype", matchsettings.gametype);
    settings.SetSymbol("level", matchsettings.level);
    settings.SetBoolean("closedlobby", 0);

    CNSISocial *social = netgame.Social();
    if (social)
        social->SetJoinable(0);

    CTempArray<SNSUserID, 0> userids(netgame.PartyCount());
    netgame.Party(userids.Get(), userids.Count());

    CTempArray<unsigned short, 0> teams(matchsettings.teams.Used());
    for (unsigned __int64 i = 0; i < matchsettings.teams.Used(); i++)
        teams[i] = matchsettings.teams[i].team;

    status = eFinding;
    nslobby.RequestFindSession(NR14Net::kLobbyVersion, publisherlock.Ascii(), matchsettings.gametype, CNSProvider::ProviderID(netgame.NSProvider()),
                               CArrayView<const SNSUserID, 0>(userids.Get(), userids.Used()), CArrayView<const unsigned short, 0>(teams.Get(), teams.Used()), 1, settings);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::RequestJoinLobby(const SNSLobbySessionSuccessv3 &rec, const void *recbuf) {
    RAD_ASSERT(rec.gamesessionuuid != SUuid::kInvalid);
    status = eJoinPending;
    const SUuid &loginid = netgame.NSUser().LoginId();
    SNSUserID userid = netgame.NSUser().UserID();
    nslobby.RequestJoin(rec, recbuf, CNSProvider::ProviderID(netgame.NSProvider()), &loginid, &userid, 1, 1);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetClientLobby::AcceptEntrantsCB(CTempTable<unsigned __int64, 0> &slots) {
    FindEntrantSlots(slots);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::RegisterEvents() {
    broadcaster.Listen<SNSLobbyHostConnectFailed>(this, &CR14NetClientLobby::HostConnectionFailedCB);
    broadcaster.Listen<SNSLobbyHostDisconnected>(this, &CR14NetClientLobby::HostDisconnectedCB);
    broadcaster.Listen<SNSLobbyJoinAcceptedv2>(this, &CR14NetClientLobby::JoinAcceptedCB);
    broadcaster.Listen<SNSLobbyJoinRejected>(this, &CR14NetClientLobby::JoinRejectedCB);
    broadcaster.Listen<SNSLobbyAddEntrantAcceptedv2>(this, &CR14NetClientLobby::AddEntrantAcceptedCB);
    broadcaster.Listen<SNSLobbyRemovingEntrant>(this, &CR14NetClientLobby::RemovingEntrantCB);
    broadcaster.Listen<SNSLobbyOwnerDataChanged>(this, &CR14NetClientLobby::OwnerDataChangedCB);
    broadcaster.Listen<SNSLobbySessionError>(this, &CR14NetClientLobby::SessionErrorCB);
    broadcaster.Listen<SNSLobbyRegistrationSuccess>(this, &CR14NetClientLobby::RegisterSuccessCB);
    broadcaster.Listen<SNSLobbyRegistrationFailure>(this, &CR14NetClientLobby::RegisterFailureCB);
    broadcaster.Listen<SNSLobbySessionSuccessv3>(this, &CR14NetClientLobby::LobbySessionSuccessCB);
    broadcaster.Listen<SNSLobbySessionFailurev2>(this, &CR14NetClientLobby::LobbySessionFailureCB);
    broadcaster.Listen<SNSLobbyDirectoryv2>(this, &CR14NetClientLobby::LobbyDirectoryCB);
    broadcaster.Listen<SNSLobbyTerminateProcess>(this, &CR14NetClientLobby::TerminateProcessCB);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::SwitchTo(unsigned __int64 switchto) {
    if (status == switchto)
        return;
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: NetClientLobby switching state (from %llu, to %llu)", status, switchto);
        } while (0);

    switch (status) {
    case eFinding:
        nslobby.CancelFindingSession();
        break;
    case eJoinErrorInternal:
    case eJoinErrorBadRequest:
    case eJoinErrorTimeout:
    case eJoinErrorLobbyInvalid:
    case eJoinErrorLobbyIncompatible:
    case eJoinErrorLobbyNoCrossplay:
    case eJoinErrorLobbyLocked:
    case eJoinErrorLobbyFull:
    case eKicked:
    case eDisconnected:
        EndLobby(0);
        break;
    }

    status = switchto;

    switch (status) {
    case eCreationFailed:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to find or create a server"); } while (0);
        netgame.SetErrorMessage("Failed to find or create a server");
        break;
    case eConnectionFailed:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Could not connect to a server"); } while (0);
        netgame.SetErrorMessage("Could not connect to a server");
        break;
    case eJoinErrorInternal:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Server join failed: Internal error"); } while (0);
        netgame.SetErrorMessage("Server join failed: Internal error");
        break;
    case eJoinErrorBadRequest:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Server join failed: Bad request"); } while (0);
        netgame.SetErrorMessage("Server join failed: Bad request");
        break;
    case eJoinErrorTimeout:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Timeout attempting to join the server"); } while (0);
        netgame.SetErrorMessage("Timeout attempting to join the server");
        break;
    case eJoinErrorLobbyInvalid:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Server join failed: Lobby does not exist"); } while (0);
        netgame.SetErrorMessage("Server join failed: Lobby does not exist");
        break;
    case eJoinErrorLobbyIncompatible:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Server join failed: Lobby is incompatible"); } while (0);
        netgame.SetErrorMessage("Server join failed: Lobby is incompatible");
        break;
    case eJoinErrorLobbyNoCrossplay:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Server join failed: Lobby requires crossplay"); } while (0);
        netgame.SetErrorMessage("Server join failed: Lobby requires crossplay");
        break;
    case eJoinErrorLobbyLocked:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Server join failed: Lobby is locked"); } while (0);
        netgame.SetErrorMessage("Server join failed: Lobby is locked");
        break;
    case eJoinErrorLobbyFull:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Server join failed: Lobby is full"); } while (0);
        netgame.SetErrorMessage("Server join failed: Lobby is full");
        break;
    case eKicked:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Kicked from lobby"); } while (0);
        netgame.SetErrorMessage("Kicked from lobby");
        break;
    case eDisconnected:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Disconnected from lobby"); } while (0);
        netgame.SetErrorMessage("Disconnected from lobby");
        break;
    case eGameFailed:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Game server failed"); } while (0);
        netgame.SetErrorMessage("Game server failed");
        break;
    }

    switch (status) {
    case eCreationFailed:
    case eConnectionFailed:
    case eJoinErrorInternal:
    case eJoinErrorBadRequest:
    case eJoinErrorTimeout:
    case eJoinErrorLobbyInvalid:
    case eJoinErrorLobbyIncompatible:
    case eJoinErrorLobbyNoCrossplay:
    case eJoinErrorLobbyLocked:
    case eJoinErrorLobbyFull:
        if (!netgame.InGame())
            netgame.ScheduleQuitOnError();
        break;
    case eKicked:
    case eDisconnected:
    case eGameFailed:
        netgame.ScheduleQuitOnError();
        break;
    case eMenu:
        OutputError(profile.FromJson(netgame.NSUser().Data()), NWriteLog::eError);
        break;
    case eBrowser:
        RequestLobbyDirectory();
        break;
    case eFinding:
        RequestFindLobby();
        break;
    case eCreating:
        if (netgame.IsServer())
            RequestCreateLocalLobby();
        else
            RequestCreateCloudLobby((unsigned __int64)-1);
        break;
    case eTerminated:
        EndLobby(0);
        break;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
CR14NetClientLobby::CR14NetClientLobby(CR14NetGame &netgame_, NR14Net::SProfile &profile_)
    : CR14NetLobby(netgame_), profile(profile_), lobbies(CMemParmsT<unsigned __int64>(64, 0, CMemoryContext::CurrentPtr())),
      flags(0), uigamemode(0), uilevel(0), lobbiesdt(0.0f) {
    RegisterEvents();
    cachedlobby.msg.gamesessionuuid = SUuid::kInvalid;
    publisherlock = netgame.Config().TString("publisher_lock", "", 0);
}
}}

namespace NRadEngine { namespace NRadGame {
CR14NetClientLobby::~CR14NetClientLobby() {}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::Update(float dt) {
    CR14NetLobby::Update(dt);
    lobbiesdt += dt;
    if (status == eJoined && netgame.InGame())
        status = eInGame;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::BeginMenu() {
    SwitchTo(eMenu);
    const CSymbol64 startlevel = R14_NETGAME_GAME(netgame)->StartLevel();
    if (startlevel != kEmptySymbol) {
        matchsettings.level = startlevel;
        matchsettings.gametype = kEmptySymbol;
        const unsigned int nmodes = uint32_(matchconfig.Count("gametypes"));
        for (unsigned int mode = 0; mode < nmodes; mode++) {
            const unsigned int nlevels = uint32_(matchconfig.Count(MakeTStrPrintF<512>("gametypes[%u]|levels", mode).Ascii()));
            for (unsigned int level = 0; level < nlevels; level++) {
                CSymbol64 levelname = matchconfig.Symbol(MakeTStrPrintF<512>("gametypes[%u]|levels[%u]", mode, level).Ascii(), kEmptySymbol, 0);
                if (levelname == startlevel) {
                    matchsettings.gametype = matchconfig.Symbol(MakeTStrPrintF<512>("gametypes[%u]|name", mode).Ascii(), kEmptySymbol, 0);
                    matchsettings.lobbytype = matchconfig.Boolean(MakeTStrPrintF<512>("gametypes[%u]|private", mode).Ascii(), 0, 0) ? ENSLobbyType::ePrivate : ENSLobbyType::ePublic;
                    break;
                }
            }
        }
        if (matchsettings.gametype == kEmptySymbol)
            matchsettings.gametype = RAD_SYM("echo_arena");
        if (netgame.IsServer())
            RequestCreateLocalLobby();
        else if (matchsettings.lobbytype == ENSLobbyType::ePrivate)
            RequestCreateCloudLobby((unsigned __int64)-1);
        else
            RequestFindLobby();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::CreateLobby(const SR14NetMatchSettings &settings) {
    RAD_ASSERT(status <= eBrowser || status >= eInGame);
    matchsettings = settings;
    RequestCreateCloudLobby((unsigned __int64)-1);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::CreateLobby(const SR14NetMatchSettings &settings, CSysNet::TIpv4Addr lobbyip, CSysNet::TPort lobbyport) {
    RAD_ASSERT(status <= eBrowser || status >= eInGame);
    matchsettings = settings;
    RequestCreateCloudLobby(lobbyip, lobbyport);
    flags.Set(eAutoJoin);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::FindLobby(const SR14NetMatchSettings &settings) {
    RAD_ASSERT(status <= eBrowser || status >= eInGame);
    matchsettings = settings;
    RequestFindLobby();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::CancelFindLobby() {
    RAD_ASSERT(status == eCreating || status == eFinding || status == eJoinPending || status == eCreationFailed);
    SwitchTo(eInGame);
    CNSISocial *social = netgame.Social();
    if (social)
        social->SetJoinable(1);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::JoinFoundLobby() {
    status = 7;
    RequestJoinLobby(cachedlobby.msg, cachedlobby.buffer);
    cachedlobby.msg.gamesessionuuid = SUuid::kInvalid;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::JoinLobby(const SUuid &lobbyid, unsigned int autojoin) {
    RAD_ASSERT(lobbyid != SUuid::kInvalid);
    status = eJoinPending;
    flags.SetTo(eAutoJoin, autojoin);
    SNSUserID userid = netgame.NSUser().UserID();
    unsigned short team = netgame.PartyLobbyType() == ENSLobbyType::ePublic ? netgame.PartyTeam() : 0xffff;
    nslobby.RequestJoinSession(lobbyid, NR14Net::kLobbyVersion, publisherlock.Ascii(), CNSProvider::ProviderID(netgame.NSProvider()),
                               CArrayView<const SNSUserID, 0>(&userid, 1),
                               CArrayView<const unsigned short, 0>(&team, 1), 1);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::JoinLobby(CSysNet::TIpv4Addr lobbyip, CSysNet::TPort lobbyport, unsigned short team) {
    status = eJoinPending;
    flags.Set(eAutoJoin);
    SNSUserID userid = netgame.NSUser().UserID();
    nslobby.RequestJoinSession(lobbyip, lobbyport, NR14Net::kLobbyVersion, publisherlock.Ascii(), CNSProvider::ProviderID(netgame.NSProvider()),
                               CArrayView<const SNSUserID, 0>(&userid, 1), CArrayView<const unsigned short, 0>(&team, 1), 1);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::RequestFindSocialLobby() {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Request Find Social Lobby"); } while (0);
    flags.Set(eAutoJoin);
    if (netgame.PartyIsHost()) {
        matchsettings.gametype = RAD_SYM("social");
        matchsettings.level = DefaultLevel(matchsettings.gametype);
        RequestFindLobby();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::EndLobby(unsigned int joinqueued) {
    CR14NetLobby::EndLobby(0);
    nslobby.Unregister();
    if (!joinqueued) {
        CNSISocial *social = netgame.Social();
        if (social) {
            social->ExitLobby();
            social->SetJoinable(1);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
static const CImVector kForestGreenCol(34, 139, 34, 255);

static bool GameMode(void *data, int idx, const char **name) {
    RAD_ASSERT(data != nullptr);
    const CJson *json = (const CJson *)data;
    *name = json->TString(MakeTStrPrintF<512>("gametypes[%d]|name", idx).Ascii(), "", 0);
    return true;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetClientLobby::ProcessUI() {
    CR14NetLobby::ProcessUI();
    CGlobal<CGDisplay> display(nullptr);
    const C2Vector canvas(display->Size());
    const unsigned int forcemenu = status == eInGame && GameType() == RAD_SYM("social") && CGlobal<CR14Game>(nullptr)->NoVR() &&
                                   R14_NETGAME_GAME(netgame)->StartLevel() == kEmptySymbol;
    if (status == eMenu || forcemenu) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("Custom Game");
        if (NRadGui::BeginPopupModal("Custom Game", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Separator();
            NRadGui::Combo("GAME MODE", &uigamemode, &GameMode, &matchconfig, uint32_(matchconfig.Count("gametypes")), -1);
            matchsettings.gametype = matchconfig.Symbol(MakeTStrPrintF<512>("gametypes[%u]|name", uigamemode).Ascii(), kEmptySymbol, 0);
            matchsettings.level = DefaultLevel(matchsettings.gametype);
            if (matchconfig.Boolean(MakeTStrPrintF<512>("gametypes[%u]|private", uigamemode).Ascii(), 0, 0))
                matchsettings.lobbytype = ENSLobbyType::ePrivate;
            else
                matchsettings.lobbytype = ENSLobbyType::ePublic;
            matchsettings.teams.RemoveAll();

            NRadGui::Spacing(1);
            NRadGui::PushStyleColor(NRadGui::eGuiColorButton, kForestGreenCol);

            const unsigned int canfind = !netgame.IsServer() && matchsettings.lobbytype == ENSLobbyType::ePublic;
            const unsigned int cancreate = netgame.IsServer() || matchsettings.lobbytype == ENSLobbyType::ePrivate;
            if (canfind && NRadGui::Button(" FIND ", C2Vector(0.0f))) {
                OutputError(profile.ToJson(netgame.NSUser().Data()), NWriteLog::eError);
                netgame.NSUser().SetDirty();
                SwitchTo(eFinding);
            }
            if (cancreate && NRadGui::Button(" CREATE ", C2Vector(0.0f)))
                SwitchTo(eCreating);
            NRadGui::PopStyleColor();
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eBrowser) {
        const C2Vector browsersize(1100.0f, 700.0f);
        C2Vector browserpos = (canvas - browsersize) * 0.5f;
        browserpos.y = 38.0f;
        NRadGui::BeginPanel("server_browser", browserpos, browsersize, CImVector::kGray.AsC4Vector(), kEmptySymbol, 0, 0, 0, 0);
        NRadGui::Text("Pick a Server");
        NRadGui::Separator();
        if (NRadGui::Button("REFRESH", C2Vector(0.0f))) {
            RequestLobbyDirectory();
        } else {
            NRadGui::SameLine(0.0f, -1.0f);
            if (NRadGui::Button("CANCEL", C2Vector(0.0f)))
                SwitchTo(eMenu);
        }
        NRadGui::CheckboxFlags<unsigned int>("Hide Empty", &flags, eHideEmptyServers);
        NRadGui::SameLine(0.0f, -1.0f);
        NRadGui::CheckboxFlags<unsigned int>("Hide Busy", &flags, eHideBusyServers);
        NRadGui::Separator();
        NRadGui::Columns(2, nullptr, true);
        NRadGui::Text("SERVERS");
        NRadGui::NextColumn(1);
        NRadGui::Text("PLAYERS");
        NRadGui::NextColumn(1);
        if (lobbiesdt >= 1.0f) {
            RequestLobbyDirectory();
            CNSLeaderboards::Refresh();
        }
        for (unsigned __int64 i = 0; i < lobbies.Used(); ++i) {
            const SNSLobbyDirEntryv2 &lobby = lobbies[i];
            const unsigned int empty = lobby.membercnt == 0;
            if (empty && flags.True(eHideEmptyServers))
                continue;
            unsigned int busy = 0;
            const bool selected = uiselectedlobby == lobby.lobbyid && !busy;
            NRadGui::Spacing(1);
            if (NRadGui::Selectable(MakeTStrPrintF<512>("{%s}", lobby.lobbyid.ToString().Ascii()).Ascii(), selected, CFlagsT<unsigned int, 1>(), C2Vector(0.0f)) && !busy) {
                uiselectedlobby = lobby.lobbyid;
                JoinLobby(lobby.lobbyid, 0);
            }
            NRadGui::NextColumn(1);
            NRadGui::TextF("%llu/%llu", lobby.membercnt, lobby.memberlimit);
            NRadGui::NextColumn(1);
            NRadGui::Spacing(1);
        }
        NRadGui::Columns(1, nullptr, true);
        NRadGui::EndPanel();
    } else if (status == eRegistering) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("WAIT FOR IT . . .");
        if (NRadGui::BeginPopupModal("WAIT FOR IT . . .", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Registering lobby");
            NRadGui::Spacing(1);
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eCreating) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("WAIT FOR IT . . .");
        if (NRadGui::BeginPopupModal("WAIT FOR IT . . .", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Creating lobby");
            NRadGui::Spacing(1);
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eFinding) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("WAIT FOR IT . . .");
        if (NRadGui::BeginPopupModal("WAIT FOR IT . . .", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Finding lobby");
            NRadGui::Spacing(1);
            if (NRadGui::Button("CANCEL", C2Vector(0.0f)))
                SwitchTo(eMenu);
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eJoinPending) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("WAIT FOR IT . . .");
        if (NRadGui::BeginPopupModal("WAIT FOR IT . . .", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Joining lobby");
            NRadGui::Spacing(1);
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eCreationFailed) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("ERROR");
        if (NRadGui::BeginPopupModal("ERROR", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Failed to find or create lobby");
            NRadGui::Spacing(1);
            if (NRadGui::Button("BACK", C2Vector(0.0f)))
                SwitchTo(eMenu);
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eConnectionFailed) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("ERROR");
        if (NRadGui::BeginPopupModal("ERROR", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Could not connect to lobby");
            NRadGui::Spacing(1);
            if (NRadGui::Button("BACK", C2Vector(0.0f)))
                SwitchTo(eMenu);
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eJoinErrorInternal) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("ERROR");
        if (NRadGui::BeginPopupModal("ERROR", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Lobby join failed, internal error");
            NRadGui::Spacing(1);
            if (NRadGui::Button("BACK", C2Vector(0.0f)))
                netgame.ScheduleReturnToLobby();
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eJoinErrorBadRequest) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("ERROR");
        if (NRadGui::BeginPopupModal("ERROR", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Lobby join failed, request was invalid");
            NRadGui::Spacing(1);
            if (NRadGui::Button("BACK", C2Vector(0.0f)))
                netgame.ScheduleReturnToLobby();
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eJoinErrorTimeout) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("ERROR");
        if (NRadGui::BeginPopupModal("ERROR", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Timeout attempting to join lobby");
            NRadGui::Spacing(1);
            if (NRadGui::Button("BACK", C2Vector(0.0f)))
                netgame.ScheduleReturnToLobby();
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eJoinErrorLobbyInvalid) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("ERROR");
        if (NRadGui::BeginPopupModal("ERROR", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Lobby join failed, does not exist");
            NRadGui::Spacing(1);
            if (NRadGui::Button("BACK", C2Vector(0.0f)))
                netgame.ScheduleReturnToLobby();
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eJoinErrorLobbyIncompatible) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("ERROR");
        if (NRadGui::BeginPopupModal("ERROR", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Lobby join failed, is incompatible");
            NRadGui::Spacing(1);
            if (NRadGui::Button("BACK", C2Vector(0.0f)))
                netgame.ScheduleReturnToLobby();
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eJoinErrorLobbyNoCrossplay) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("ERROR");
        if (NRadGui::BeginPopupModal("ERROR", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Lobby join failed, crossplay required");
            NRadGui::Spacing(1);
            if (NRadGui::Button("BACK", C2Vector(0.0f)))
                netgame.ScheduleReturnToLobby();
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eJoinErrorLobbyLocked) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("ERROR");
        if (NRadGui::BeginPopupModal("ERROR", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Lobby join failed, is locked");
            NRadGui::Spacing(1);
            if (NRadGui::Button("BACK", C2Vector(0.0f)))
                netgame.ScheduleReturnToLobby();
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eJoinErrorLobbyFull) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("ERROR");
        if (NRadGui::BeginPopupModal("ERROR", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Lobby join failed, is full");
            NRadGui::Spacing(1);
            if (NRadGui::Button("BACK", C2Vector(0.0f)))
                netgame.ScheduleReturnToLobby();
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eKicked) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("ERROR");
        if (NRadGui::BeginPopupModal("ERROR", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Kicked from lobby");
            NRadGui::Spacing(1);
            if (NRadGui::Button("BACK", C2Vector(0.0f)))
                netgame.ScheduleReturnToLobby();
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eDisconnected) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("ERROR");
        if (NRadGui::BeginPopupModal("ERROR", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Disconnected from lobby");
            NRadGui::Spacing(1);
            if (NRadGui::Button("BACK", C2Vector(0.0f)))
                netgame.ScheduleReturnToLobby();
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    } else if (status == eGameFailed) {
        NRadGui::PushStyleColor(NRadGui::eGuiColorWindowBg, CImVector::kGray.AsC4Vector());
        NRadGui::OpenPopup("ERROR");
        if (NRadGui::BeginPopupModal("ERROR", nullptr, NRadGui::eGuiWindowNoResize | NRadGui::eGuiWindowNoMove | NRadGui::eGuiWindowAlwaysAutoResize)) {
            NRadGui::Spacing(1);
            NRadGui::TextColoredF(CImVector::kWhite.AsC4Vector(), "Game server disconnected");
            NRadGui::Spacing(1);
            if (NRadGui::Button("BACK", C2Vector(0.0f)))
                netgame.ScheduleReturnToLobby();
            NRadGui::OffsetCursorPos(C2Vector(300.0f, 0.0f));
            NRadGui::EndPopup();
        }
        NRadGui::PopStyleColor();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14NetClientLobby::GameType() const {
    CSymbol64 gametype = CR14NetLobby::GameType();
    return gametype != kEmptySymbol ? gametype : matchsettings.gametype;
}
}}

namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14NetClientLobby::Level() const {
    CSymbol64 level = CR14NetLobby::Level();
    return level != kEmptySymbol ? level : matchsettings.level;
}
}}
