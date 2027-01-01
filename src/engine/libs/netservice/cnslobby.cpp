#include "engine/libs/netservice/nslobbyevents_internal.h"
#include "engine/libs/netservice/nslobbyevents_service.h"
#include "engine/libs/netservice/cnslobby.h"

#include "engine/libs/broadcast/cbroadcaster.h"
#include "engine/libs/broadcast/ctcpbroadcaster.h"
#include "engine/libs/broadcast/tcpbroadcastertypes.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/netservice/nslobbyevents_service.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/netservice/nslobbytypes.h"
#include "engine/libs/broadcast/cpacketencoder.h"
#include "engine/libs/netservice/nslobbyevents_internal.h"
#include "engine/libs/os/network/csysnet.h"
#include "engine/libs/plugin/cmoduleloader.h"
#include "engine/libs/containers/cstring.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/os/csysmodule.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "engine/libs/io/cmemstream.h"
#include "engine/libs/netservice/cnslobby.h"
#include "engine/libs/netservice/cnsiserverlib.h"
#include "engine/libs/json/cjsontraversal.h"
#include "engine/libs/containers/cstringtable.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/netservice/cnsuser.h"
#include "engine/libs/os/csysuuid.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/netservice/cnsprovider.h"

namespace NRadEngine {
const char *CNSLobby::JoinStateString(EJoinState state) {
    switch (state) {
    case eNotJoined:
        return "not joined";
    case eJoinPending:
        return "join pending";
    case eAddPending:
        return "add pending";
    case eEtrStatePending:
        return "state pending";
    case eAccepted:
        return "accepted";
    }
    return "invalid";
}
}

namespace NRadEngine {
CNSLobby::SEtrData::SEtrData()
    : platformid(kEmptySymbol), uniquename(""), displayname(""), sfwdisplayname("..."), censorhandle(0), owned(0), dirty(0),
      crossplayenabled(0), ping(0), genidx(0), teamidx(0xffff) {}
}

namespace NRadEngine {
CNSLobby::SEtrData &CNSLobby::SEtrData::operator=(SEtrData &&rhs) {
    userid = rhs.userid;
    platformid = rhs.platformid;
    uniquename = rhs.uniquename;
    displayname = rhs.displayname;
    sfwdisplayname = rhs.sfwdisplayname;
    owned = rhs.owned;
    dirty = rhs.dirty;
    crossplayenabled = rhs.crossplayenabled;
    ping = rhs.ping;
    ++genidx;
    if (genidx == 0xffff) {
        ++genidx;
    }
    teamidx = rhs.teamidx;
    censorhandle = rhs.censorhandle;
    json = static_cast<CJson &&>(rhs.json);
    rhs.Reset();
    return *this;
}
}

namespace NRadEngine {
void CNSLobby::SEtrData::Reset()
{
    userid = SNSUserID();
    platformid = kEmptySymbol;
    uniquename = "";
    displayname = "";
    sfwdisplayname = "...";
    owned = 0;
    dirty = 0;
    crossplayenabled = 0;
    ping = 0;
    censorhandle = 0;
    teamidx = 0xffff;
    json.Clear("", 0);
}
}

namespace NRadEngine {
void CNSLobby::RegisterHostCallbacks() {
    hostcb.Grow(broadcaster.Listen(this, &CNSLobby::RegistrationSuccessCBHost, 1));
    hostcb.Grow(broadcaster.Listen(this, &CNSLobby::RegistrationFailureCBHost, 1));
    hostcb.Grow(broadcaster.Listen(this, &CNSLobby::StartSessionCBHost));
    hostcb.Grow(broadcaster.Listen(this, &CNSLobby::JoinRequestCBHost));
    hostcb.Grow(broadcaster.Listen(this, &CNSLobby::AddEntrantRequestCBHost));
    hostcb.Grow(broadcaster.Listen(this, &CNSLobby::ConnectionCBHost));
    hostcb.Grow(broadcaster.Listen(this, &CNSLobby::DisconnectionCBHost));
    hostcb.Grow(broadcaster.Listen(this, &CNSLobby::ExpectPlayerConnectionCBHost, 1));
    hostcb.Grow(broadcaster.Listen(this, &CNSLobby::AcceptPlayersSuccessCBHost));
    hostcb.Grow(broadcaster.Listen(this, &CNSLobby::AcceptPlayersFailureCBHost));
    hostcb.Grow(broadcaster.Listen(this, &CNSLobby::EntrantSlotChangeDoneCBHost, 1));
    hostcb.Grow(broadcaster.Listen(this, &CNSLobby::SmiteEntrantCBHost));
    hostcb.Grow(broadcaster.Listen(this, &CNSLobby::ChatEntryCBHost, 1));
    hostcb.Grow(broadcaster.Listen(this, &CNSLobby::VoiceEntryCBHost, 1));
}
}

namespace NRadEngine {
void CNSLobby::UnregisterHostCallbacks() {
    for (unsigned __int64 i = 0; i < hostcb.Used(); ++i) {
        broadcaster.Unlisten(hostcb[i]);
    }
    hostcb.SetUsed(0, 0);
}
}

namespace NRadEngine {
void CNSLobby::RegisterClientCallbacks() {
    clientcb.Grow(broadcaster.Listen(this, &CNSLobby::ConnectionCBClient));
    clientcb.Grow(broadcaster.Listen(this, &CNSLobby::ConnectFailedCBClient));
    clientcb.Grow(broadcaster.Listen(this, &CNSLobby::DisconnectionCBClient));
    clientcb.Grow(broadcaster.Listen(this, &CNSLobby::JoinSetupCBClient));
    clientcb.Grow(broadcaster.Listen(this, &CNSLobby::JoinAcceptedCBClient, 1));
    clientcb.Grow(broadcaster.Listen(this, &CNSLobby::JoinRejectedCBClient, 1));
    clientcb.Grow(broadcaster.Listen(this, &CNSLobby::AddEntrantAcceptedCBClient, 1));
    clientcb.Grow(broadcaster.Listen(this, &CNSLobby::AddEntrantRejectedCBClient, 1));
    clientcb.Grow(broadcaster.Listen(this, &CNSLobby::EntrantSlotChangedCBClient, 1));
    clientcb.Grow(broadcaster.Listen(this, &CNSLobby::UpdatePingsCBClient));
}
}

namespace NRadEngine {
void CNSLobby::UnregisterClientCallbacks() {
    for (unsigned __int64 i = 0; i < clientcb.Used(); ++i) {
        broadcaster.Unlisten(clientcb[i]);
    }
    clientcb.SetUsed(0, 0);
}
}

namespace NRadEngine {
void CNSLobby::RegisterCommonCallbacks() {
    commoncb.Grow(broadcaster.Listen(this, &CNSLobby::PassOwnershipCB));
    commoncb.Grow(broadcaster.Listen(this, &CNSLobby::LockEntrantsCB));
    commoncb.Grow(broadcaster.Listen(this, &CNSLobby::UnlockEntrantsCB));
    commoncb.Grow(broadcaster.Listen(this, &CNSLobby::OwnerStateCB));
    commoncb.Grow(broadcaster.Listen(this, &CNSLobby::EntrantStateCB));
    commoncb.Grow(broadcaster.Listen(this, &CNSLobby::EntrantRemovedCB));
}
}

namespace NRadEngine {
void CNSLobby::RegisterMatchmakerCallbacks() {
    UnregisterMatchmakerCallbacks();
    CNSProvider::Broadcaster().Listen(this, &CNSLobby::DirectoryCBClient);
    CNSProvider::Broadcaster().Listen(this, &CNSLobby::PingRequestCBClient);
    CNSProvider::Broadcaster().Listen(this, &CNSLobby::SessionSuccessCBClient);
    CNSProvider::Broadcaster().Listen(this, &CNSLobby::SessionFailureCBClient);
    CNSProvider::Broadcaster().Listen(this, &CNSLobby::PlayerSessionsSuccessCBClient);
    CNSProvider::Broadcaster().Listen(this, &CNSLobby::PlayerSessionsFailureCBClient);
}
}

namespace NRadEngine {
inline void CNSLobby::UnregisterMatchmakerCallbacks() {
    CNSProvider::Broadcaster().UnlistenAll(this);
}
}

namespace NRadEngine {
void CNSLobby::SendMatchmakerPingResponse()
{
    if (!CNSProvider::Broadcaster().ConnectionAlive(RAD_SYM("matchmaker")))
        return;
    CTempTable<SNSLobbyPing, 0> results(pingrequests.Used());
    for (unsigned __int64 reqi = 0; reqi < pingrequests.Used(); ++reqi) {
        SPingRequest &reqcur = pingrequests[reqi];
        if (reqcur.resultcount > 0) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: server [%s/%s] final ping %ums", CSysNet::GetIpv4String(reqcur.intipaddr).Ascii(),
                                CSysNet::GetIpv4String(reqcur.extipaddr).Ascii(), reqcur.avgpingms); } while (0);
            results.Grow(SNSLobbyPing{ reqcur.intipaddr, reqcur.extipaddr, reqcur.avgpingms });
        }
    }
    CNSProvider::Broadcaster().Broadcast(SNSLobbyPingResponse{ results.Used() }, results.GetString(), results.UsedSize(), RAD_SYM("matchmaker"), 1);
}
}

namespace NRadEngine {
void CNSLobby::CheckServerPingsComplete()
{
    unsigned int complete = 1;
    for (unsigned __int64 reqi = 0; reqi < pingrequests.Used(); ++reqi) {
        const SPingRequest &reqcur = pingrequests[reqi];
        if (reqcur.pendingintpingid != (unsigned __int64)-1 || reqcur.pendingextpingid != (unsigned __int64)-1) {
            complete = 0;
            break;
        }
    }
    if (complete)
        SendMatchmakerPingResponse();
}
}

namespace NRadEngine {
void CNSLobby::ServerPingResultCB(const SPingResult &result) {
    SPingRequest *request = nullptr;
    for (unsigned __int64 reqi = 0; reqi < pingrequests.Used(); ++reqi) {
        SPingRequest &reqcur = pingrequests[reqi];
        if (result.id == reqcur.pendingintpingid || result.id == reqcur.pendingextpingid) {
            request = &reqcur;
            break;
        }
    }
    if (!request) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "[NSLOBBY]: ping result received with invalid id"); } while (0);
        return;
    }
    if (result.result == SPingResult::eReceived) {
        if (request->resultcount < 0xffff) {
            ++request->resultcount;
        }
        request->avgpingms += static_cast<int>(result.pingms - request->avgpingms) / request->resultcount;
    }
    unsigned __int64 nextrequestid = static_cast<unsigned __int64>(-1);
    if ((result.result == SPingResult::eReceived || result.result == SPingResult::eTimedOut) && request->remaining > 0) {
        nextrequestid = broadcaster.Ping(result.addr, {this, &CNSLobby::ServerPingResultCB}, pingtimeout);
        --request->remaining;
    }
    const char *typestr = nullptr;
    if (result.id == request->pendingextpingid) {
        typestr = "external";
    }
    if (result.id == request->pendingintpingid) {
        typestr = "internal";
    }
    CFixedStringT<128> resultstr;
    switch (result.result) {
    case SPingResult::eReceived:
        resultstr = MakeTStrPrintF<512>("received after %ums, average %ums", result.pingms, request->avgpingms).Ascii();
        break;
    case SPingResult::eTimedOut:
        resultstr = MakeTStrPrintF<512>("timed out after %ums", result.pingms).Ascii();
        break;
    case SPingResult::eReplaced:
        resultstr = "replaced";
        break;
    case SPingResult::eCanceled:
        resultstr = "canceled";
        break;
    }
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: server [%s/%s] %s ip ping %s", CSysNet::GetIpv4String(request->intipaddr).Ascii(),
        CSysNet::GetIpv4String(request->extipaddr).Ascii(), typestr, resultstr.Ascii()); } while (0);
    if (result.id == request->pendingextpingid) {
        if (result.result == SPingResult::eReceived && request->pendingintpingid != static_cast<unsigned __int64>(-1)) {
            broadcaster.CancelPing(request->pendingintpingid);
        }
        request->pendingextpingid = nextrequestid;
    }
    if (result.id == request->pendingintpingid) {
        if (result.result == SPingResult::eReceived && request->pendingextpingid != static_cast<unsigned __int64>(-1)) {
            broadcaster.CancelPing(request->pendingextpingid);
        }
        request->pendingintpingid = nextrequestid;
    }
    if (nextrequestid == static_cast<unsigned __int64>(-1)) {
        CheckServerPingsComplete();
    }
}
}

namespace NRadEngine {
unsigned int CNSLobby::PeerIsEntrant(SPeer peer) const {
    RAD_ASSERT(hosting);
    for (unsigned __int64 slot = 0; slot < etrconn.Used(); ++slot) {
        if (etrconn[slot].peer == peer) {
            return 1;
        }
    }
    return 0;
}
}

namespace NRadEngine {
void CNSLobby::RemovePeer(SPeer peer, ENSPlayerSessionError error) {
    if (pendconn.Destroy(static_cast<unsigned __int64>(peer))) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: removing pending connection due to peer %s %s", broadcaster.PeerDisplayName(peer),
            PlayerSessionErrorString(error)); } while (0);
    }
    for (unsigned __int64 slot = 0; slot < etrconn.Used(); ++slot) {
        if (peer == etrconn[slot].peer) {
            RemoveEntrant(slot, error);
        }
    }
    if (peer == SPeer::kSelf) {
        LeaveSession();
    } else {
        broadcaster.Disconnect(peer);
    }
}
}

namespace NRadEngine {
void CNSLobby::RemoveEntrant(unsigned __int64 slot, ENSPlayerSessionError error) {
    RAD_ASSERT(hosting);
    RAD_ASSERT(slot < etrconn.Used());
    const SPeer peer = etrconn[slot].peer;
    if (hostconfig.False(eOfflineMode) && svrlib) {
        svrlib->RemovePlayerSession(etrconn[slot].plrsessionid);
    }
    switch (etrconn[slot].joinstate) {
    case eNotJoined:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "[NSLOBBY]: entrant in slot %llu not joined but removing due to %s", slot, PlayerSessionErrorString(error)); } while (0);
        break;
    case eJoinPending:
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: entrant in slot %llu accept join rejected due to %s", slot, PlayerSessionErrorString(error)); } while (0);
        if (broadcaster.Connected(peer)) {
            broadcaster.Broadcast(SNSLobbyJoinRejectedInternal(gamesessionid, error), peer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
            broadcaster.Disconnect(peer);
        }
        break;
    case eAddPending:
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: entrant in slot %llu accept add entrant rejected due to %s", slot, PlayerSessionErrorString(error)); } while (0);
        broadcaster.Broadcast(SNSLobbyAddEntrantRejectedv2(error, etrdata[slot].userid), peer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
        break;
    case eEtrStatePending:
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: entrant in slot %llu remove before initial state due to %s", slot, PlayerSessionErrorString(error)); } while (0);
        if (peer == SPeer::kSelf) {
            broadcaster.SendLocalEvent(SNSLobbyEntrantRemoved{slot});
        } else if (broadcaster.Connected(peer)) {
            broadcaster.Broadcast(SNSLobbyEntrantRemoved{slot}, peer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
        }
        break;
    case eAccepted: {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: entrant in slot %llu removed due to %s", slot, PlayerSessionErrorString(error)); } while (0);
        broadcaster.SendLocalEvent(SNSLobbyEntrantRemoved{slot});
        for (SPeer dstpeer = broadcaster.NextPeer(SPeer::kSelf); dstpeer != SPeer::kInvalidPeer; dstpeer = broadcaster.NextPeer(dstpeer)) {
            if (broadcaster.PeerType(dstpeer).True(kNSPeerClient)) {
                broadcaster.Broadcast(SNSLobbyEntrantRemoved{slot}, dstpeer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
            }
        }
        break;
    }
    }
    if (!PeerIsEntrant(peer)) {
        RemovePeer(peer, error);
    }
    etrdata[slot].Reset();
    etrconn[slot].Reset();
    if (slot < etrdata.Used()) {
        ++etrdata[slot].genidx;
        if (etrdata[slot].genidx == 0xffff) {
            ++etrdata[slot].genidx;
        }
    }
    if (ownerslot == slot) {
        unsigned __int64 newowner = static_cast<unsigned __int64>(-1);
        if (hostconfig.False(eHostIsOwner)) {
            for (unsigned __int64 i = 0; i < etrconn.Used(); ++i) {
                if (etrconn[i].peer != SPeer::kInvalidPeer) {
                    newowner = i;
                    break;
                }
            }
        }
        ownerslot = newowner;
        onrdata.owned = newowner == static_cast<unsigned __int64>(-1) ? hosting : etrdata[newowner].owned;
        ownerchanged = 1;
    }
}
}

namespace NRadEngine {
void CNSLobby::SendOwnerState(SPeer peer, unsigned int batch) {
    CString lbbuf(CMemParmsT<unsigned __int64>(0));
    onrdata.json.EncodeTo(lbbuf, 0, 0, 1);
    if (lbbuf.Length() == 0) {
        return;
    }
    if (batch) {
        SNSLobbyOwnerState().Batch(broadcaster, lbbuf.Ascii(), lbbuf.Used());
    } else {
        SNSLobbyOwnerState().Send(broadcaster, peer, lbbuf.Ascii(), lbbuf.Used());
    }
}
}

namespace NRadEngine {
void CNSLobby::SendEntrantState(unsigned __int64 slot, SPeer peer, unsigned int batch) {
    const SNSLobbyEntrantStatev2 msg(slot, etrdata[slot].userid, etrdata[slot].platformid, etrdata[slot].uniquename, etrdata[slot].displayname,
        etrdata[slot].crossplayenabled, etrdata[slot].genidx, etrdata[slot].teamidx);
    CString jsonbuf(CMemParmsT<unsigned __int64>(0));
    etrdata[slot].json.EncodeTo(jsonbuf, 0, 0, 1);
    if (batch) {
        broadcaster.AddToBatch(msg, jsonbuf.Ascii(), jsonbuf.Used());
    } else {
        broadcaster.Broadcast(msg, jsonbuf.Ascii(), jsonbuf.Used(), peer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
    }
}
}

namespace NRadEngine {
void CNSLobby::BatchOwnerState() {
    SendOwnerState(SPeer::kInvalidPeer, 1);
}
}

namespace NRadEngine {
void CNSLobby::RegistrationSuccessCBHost(const SMsg<SNSLobbyRegistrationSuccess> &rec) {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: registration successful"); } while (0);
    broadcaster.PeerType(SPeer::kSelf).Set(2);
    registerpending = 0;
}
}

namespace NRadEngine {
void CNSLobby::RegistrationFailureCBHost(const SMsg<SNSLobbyRegistrationFailure> &rec) {
    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: registration failed (%s)", rec->ResultString()); } while (0);
    Unregister();
}
}

namespace NRadEngine {
void CNSLobby::BatchEntrantState(unsigned __int64 slot) {
    const SNSLobbyEntrantStatev2 msg(slot, etrdata[slot].userid, etrdata[slot].platformid, etrdata[slot].uniquename, etrdata[slot].displayname,
        etrdata[slot].crossplayenabled, etrdata[slot].genidx, etrdata[slot].teamidx);
    CString jsondata(CMemParmsT<unsigned __int64>(0));
    etrdata[slot].json.EncodeTo(jsondata, 0, 0, 1);
    broadcaster.AddToBatch(msg, jsondata.Ascii(), jsondata.Used());
}
}

namespace NRadEngine {
void CNSLobby::StartSessionCBHost(const SMsg<SNSLobbyStartSessionv2> &rec) {
    class CSettingsTraversal : public CJsonTraversal {
    public:
        CHashTable<SSettingsEntry, unsigned __int64, &CastHashKey<unsigned __int64>> &settings;
        CStringTable &settingsstrings;
        virtual void ProcessBoolean(const char *outpath, const char *inpath) {
            SSettingsEntry &entry = settings.FindOrCreate(static_cast<__int64>(CSymbol64(CSymbol64::CalculateSymbolValue(outpath, -1, 1, static_cast<unsigned __int64>(-1), 1))));
            entry.type = eBoolean;
            entry.booleanvalue = input->Boolean(inpath, 0, 0);
        }
        virtual void ProcessInt(const char *outpath, const char *inpath) {
            SSettingsEntry &entry = settings.FindOrCreate(static_cast<__int64>(CSymbol64(CSymbol64::CalculateSymbolValue(outpath, -1, 1, static_cast<unsigned __int64>(-1), 1))));
            entry.type = eInt;
            entry.intvalue = input->Int(inpath, 0, 0);
        }
        virtual void ProcessReal(const char *outpath, const char *inpath) {
            SSettingsEntry &entry = settings.FindOrCreate(static_cast<__int64>(CSymbol64(CSymbol64::CalculateSymbolValue(outpath, -1, 1, static_cast<unsigned __int64>(-1), 1))));
            entry.type = eReal;
            entry.realvalue = input->Real(inpath, 0.0f, 0);
        }
        virtual void ProcessString(const char *outpath, const char *inpath) {
            SSettingsEntry &entry = settings.FindOrCreate(static_cast<__int64>(CSymbol64(CSymbol64::CalculateSymbolValue(outpath, -1, 1, static_cast<unsigned __int64>(-1), 1))));
            entry.type = eString;
            entry.stringidx = settingsstrings.Used();
            settingsstrings.Grow(input->TString(inpath, "", 0));
        }
        CSettingsTraversal(CHashTable<SSettingsEntry, unsigned __int64, &CastHashKey<unsigned __int64>> &s, CStringTable &strings)
            : settings(s), settingsstrings(strings) {}
    };
    etrconn.Reset(rec.playerlimit, CMemoryContext::CurrentPtr());
    gamesessionid = rec.gamesessionid;
    entrantslocked = 0;
    ownerslot = static_cast<unsigned __int64>(-1);
    ownerchanged = 0;
    unreliabledata.Reset();
    settings.DestroyAll();
    settingsstrings.RemoveAll();
    onrdata.json.Clear("", 0);
    onrdata.owned = 1;
    onrdata.dirty = 0;
    etrdata.Reset(rec.playerlimit, CMemoryContext::CurrentPtr());
    CJson settingsjson;
    if (OutputError(rec.DecodeSettings(settingsjson), "decoding settings for start session", NWriteLog::eError)) {
        EndSession();
        return;
    }
    CSettingsTraversal(settings, settingsstrings).Traverse(settingsjson, "");
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: start session %s", gamesessionid.ToString().Ascii()); } while (0);
    broadcaster.SendLocalEvent(SNSLobbySessionStarting());
}
}

namespace NRadEngine {
void CNSLobby::ConnectionCBHost(const SMsg<SBroadcasterConnectEvent> &rec) {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: pending connection from %s", broadcaster.PeerDisplayName(rec.sender)); } while (0);
    pendconn.FindOrCreate(static_cast<unsigned __int64>(rec.sender));
}
}

namespace NRadEngine {
void CNSLobby::DisconnectionCBHost(const SMsg<SBroadcasterDisconnectEvent> &rec) {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: lost connection to %s", broadcaster.PeerDisplayName(rec.sender)); } while (0);
    RemovePeer(rec.sender, ENSPlayerSessionError::eDisconnection);
}
}

namespace NRadEngine {
void CNSLobby::JoinRequestCBHost(const SMsg<SNSLobbyJoinRequestv3> &rec) {
    if (rec.sender != SPeer::kSelf && !pendconn.Destroy(static_cast<unsigned __int64>(rec.sender))) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: received join request from non-candidate %s, rejecting", broadcaster.PeerDisplayName(rec.sender)); } while (0);
        if (hostconfig.False(eOfflineMode) && svrlib) {
            for (unsigned __int64 i = 0; i < rec.entrants.Used(); ++i) {
                svrlib->RemovePlayerSession(rec.entrants[i].plrsessionid);
            }
        }
        broadcaster.Broadcast(SNSLobbyJoinRejectedInternal(gamesessionid, ENSPlayerSessionError::eTimeout), rec.sender, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    if (rec.entrants.Used() == 0) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: join request from %s with no entrants, rejecting", broadcaster.PeerDisplayName(rec.sender)); } while (0);
        broadcaster.Broadcast(SNSLobbyJoinRejectedInternal(gamesessionid, ENSPlayerSessionError::eBadRequest), rec.sender, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    for (unsigned __int64 i = 0; i < rec.entrants.Used(); ++i) {
        for (unsigned __int64 slotidx = 0; slotidx < etrconn.Used(); ++slotidx) {
            if (etrconn[slotidx].loginid == rec.entrants[i].loginid) {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "NSLOBBY]: removing duplicate entrant in slot %llu due to new join request from %s", slotidx,
                    broadcaster.PeerDisplayName(etrconn[slotidx].peer)); } while (0);
                RemoveEntrant(slotidx, ENSPlayerSessionError::eDuplicate);
            }
        }
    }
    RAD_ASSERT(acceptslotsfn != nullptr);
    CTempTable<unsigned __int64, 0> acceptslots(rec.entrants.Used());
    if (OutputError(acceptslotsfn(acceptslots), NWriteLog::eError) || acceptslots.Used() != rec.entrants.Used()) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: game rejected join request from %s", broadcaster.PeerDisplayName(rec.sender)); } while (0);
        if (hostconfig.False(eOfflineMode) && svrlib) {
            for (unsigned __int64 i = 0; i < rec.entrants.Used(); ++i) {
                svrlib->RemovePlayerSession(rec.entrants[i].plrsessionid);
            }
        }
        broadcaster.Broadcast(SNSLobbyJoinRejectedInternal(gamesessionid, ENSPlayerSessionError::eLobbyFull), rec.sender, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    for (unsigned __int64 i = 0; i < acceptslots.Used(); ++i) {
        const unsigned __int64 slot = acceptslots[i];
        RAD_ASSERT(slot < etrconn.Used());
        RAD_ASSERT(etrconn[slot].peer == SPeer::kInvalidPeer);
        RAD_ASSERT(etrconn[slot].joinstate == EJoinState::eNotJoined);
        etrconn[slot].peer = rec.sender;
        etrconn[slot].loginid = rec.entrants[i].loginid;
        etrconn[slot].plrsessionid = rec.entrants[i].plrsessionid;
        etrconn[slot].joinstate = eJoinPending;
        etrdata[slot].userid = rec.entrants[i].userid;
        etrdata[slot].teamidx = rec.entrants[i].teamidx;
    }
    acceptslots.Reset();
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: attempting to accept %llu player sessions for join request from %s", rec.entrants.Used(),
        broadcaster.PeerDisplayName(rec.sender)); } while (0);
    CTempArray<SUuid, 0> plrsessionids(rec.entrants.Used());
    for (unsigned __int64 i = 0; i < rec.entrants.Used(); ++i) {
        plrsessionids[i] = rec.entrants[i].plrsessionid;
    }
    if (hostconfig.False(eOfflineMode)) {
        if (svrlib) {
            svrlib->AcceptPlayerSessions(plrsessionids);
        }
    } else {
        SNSLobbyAcceptPlayersSuccessv2 msg;
        msg.SendLocal(broadcaster, plrsessionids);
    }
}
}

namespace NRadEngine {
void CNSLobby::AddEntrantRequestCBHost(const SMsg<SNSLobbyAddEntrantRequestv3> &rec) {
    for (unsigned __int64 slotidx = 0; slotidx < etrconn.Used(); ++slotidx) {
        if (etrconn[slotidx].loginid == rec->entrant.loginid) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0,
                "[NSLOBBY]: removing duplicate entrant in slot %llu due to new join request from %s", slotidx,
                broadcaster.PeerDisplayName(etrconn[slotidx].peer)); } while (0);
            RemoveEntrant(slotidx, ENSPlayerSessionError::eDuplicate);
        }
    }
    CTempTable<unsigned __int64, 0> acceptslots(1);
    if (OutputError(acceptslotsfn(acceptslots), NWriteLog::eError) || acceptslots.Used() != 1) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: game rejecting add entrant request from %s",
            broadcaster.PeerDisplayName(rec.sender)); } while (0);
        if (hostconfig.False(eOfflineMode) && svrlib) {
            svrlib->RemovePlayerSession(rec->entrant.plrsessionid);
        }
        broadcaster.Broadcast(SNSLobbyAddEntrantRejectedv2{ENSPlayerSessionError::eLobbyFull, rec->entrant.userid}, rec.sender,
            CBroadcaster::kReliable, 1.0f, kEmptySymbol);
        return;
    }
    const unsigned __int64 slot = acceptslots[0];
    etrconn[slot].peer = rec.sender;
    etrconn[slot].loginid = rec->entrant.loginid;
    etrconn[slot].plrsessionid = rec->entrant.plrsessionid;
    etrconn[slot].joinstate = eAddPending;
    etrdata[slot].userid = rec->entrant.userid;
    etrdata[slot].teamidx = rec->entrant.teamidx;
    acceptslots.Reset();
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: attempting to accept player for add entrant from %s on team %d",
        broadcaster.PeerDisplayName(rec.sender), etrdata[slot].teamidx); } while (0);
    const CArrayView<const SUuid, 0> plrsessionids{&rec->entrant.plrsessionid, 1};
    if (hostconfig.False(eOfflineMode)) {
        if (svrlib) {
            svrlib->AcceptPlayerSessions(plrsessionids);
        }
    } else {
        SNSLobbyAcceptPlayersSuccessv2().SendLocal(broadcaster, plrsessionids);
    }
}
}

namespace NRadEngine {
void CNSLobby::ExpectPlayerConnectionCBHost(const SMsg<SNSLobbySessionSuccessv3> &rec) {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: expecting peer connection"); } while (0);
    SPacketEncoderConfig sendconfig;
    SPacketEncoderConfig recvconfig;
    rec->FillEncoding(sendconfig, recvconfig, rec.buf);
    broadcaster.Connect(CSysNet::SAddress::kUnknown, &sendconfig, &recvconfig);
}
}

namespace NRadEngine {
void CNSLobby::AcceptPlayersSuccessCBHost(const SMsg<SNSLobbyAcceptPlayersSuccessv2> &rec) {
    if (!InSession()) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: player session accepted with no session running"); } while (0);
        return;
    }
    SPeer joinpeer;
    CTempTable<SNSEntrantID, 0> joineids(rec.plrsessionids.Used());
    for (unsigned __int64 plri = 0; plri < rec.plrsessionids.Used(); ++plri) {
        unsigned __int64 slot;
        for (slot = 0; slot < etrconn.Used(); ++slot) {
            if (rec.plrsessionids[plri] == etrconn[slot].plrsessionid) {
                break;
            }
        }
        if (slot >= etrconn.Used()) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: unknown player session accepted"); } while (0);
            if (hostconfig.False(eOfflineMode) && svrlib) {
                svrlib->RemovePlayerSession(rec.plrsessionids[plri]);
            }
            continue;
        }
        if (etrconn[slot].joinstate == eJoinPending) {
            RAD_ASSERT(joinpeer == SPeer::kInvalidPeer || joinpeer == etrconn[slot].peer);
            joinpeer = etrconn[slot].peer;
            joineids.Grow(SNSEntrantID(slot, etrdata[slot].genidx));
        } else if (etrconn[slot].joinstate == eAddPending) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: accepting entrant from peer %s into slot %llu", broadcaster.PeerDisplayName(etrconn[slot].peer), slot); } while (0);
            SNSLobbyEntrantSession etrsession = {SNSEntrantID(slot, etrdata[slot].genidx), etrconn[slot].plrsessionid};
            broadcaster.Broadcast(SNSLobbyAddEntrantAcceptedv2{etrsession}, etrconn[slot].peer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
            if (hostconfig.False(eHostIsOwner) && ownerslot == static_cast<unsigned __int64>(-1)) {
                broadcaster.Broadcast(SNSLobbyPassOwnership{slot}, SPeer::kSelf, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
            }
        } else {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "[NSLOBBY]: invalid entrant join state %s for accepting peer %s into slot %llu",
                JoinStateString(etrconn[slot].joinstate), broadcaster.PeerDisplayName(etrconn[slot].peer), slot); } while (0);
            if (etrconn[slot].joinstate != eAccepted) {
                RemoveEntrant(slot, ENSPlayerSessionError::eInternal);
            }
            return;
        }
        etrconn[slot].timeout = kLobbySlotTimeoutUs * 1e-6f;
        etrconn[slot].joinstate = joinpeer == SPeer::kSelf ? eAccepted : eEtrStatePending;
    }
    if (joinpeer != SPeer::kInvalidPeer && joineids.Used() > 0) {
        broadcaster.PeerType(joinpeer).Set(kNSPeerClient);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: accepting peer %s into %llu slot(s)", broadcaster.PeerDisplayName(joinpeer), joineids.Used()); } while (0);
        if (joinpeer != SPeer::kSelf) {
            SNSLobbyJoinSetup setup;
            setup.maxplayercount = etrconn.Used();
            setup.settingscount = settings.LiveCount();
            unsigned __int64 settingsbufsz = sizeof(unsigned __int64) + sizeof(SSettingsEntry);
            settingsbufsz *= settings.LiveCount();
            CComputeSizeStream css;
            OutputError(SerializeToStream(settingsstrings, css, 0), NWriteLog::eError);
            settingsbufsz += css.Size();
            CTempArray<char, 0> settingsbuf(settingsbufsz);
            CMemStream ms;
            ms.SetReadWriteMemory(settingsbuf.Get(), settingsbuf.Size());
            for (unsigned __int64 iter = settings.Next(static_cast<unsigned __int64>(-1)); iter != static_cast<unsigned __int64>(-1); iter = settings.Next(iter)) {
                OutputError(ms.CStream::Write(settings.KeyAtIndex(iter)), NWriteLog::eError);
                OutputError(ms.CStream::Write(settings.ItemAtIndex(iter)), NWriteLog::eError);
            }
            OutputError(SerializeToStream(settingsstrings, ms, 0), NWriteLog::eError);
            broadcaster.AddToBatch(setup, settingsbuf.Get(), settingsbuf.Size());
        }
        BatchOwnerState();
        CTempArray<SNSLobbyEntrantSession, 0> joinetrsessions(joineids.Used());
        for (unsigned __int64 i = 0; i < joineids.Used(); ++i) {
            joinetrsessions[i] = SNSLobbyEntrantSession{joineids[i], etrconn[joineids[i].slot].plrsessionid};
        }
        SNSLobbyJoinAcceptedv2().Batch(broadcaster, joinetrsessions);
        broadcaster.BroadcastBatch(joinpeer, 1.0f, kEmptySymbol);
        if (hostconfig.False(eHostIsOwner)) {
            if (ownerslot == static_cast<unsigned __int64>(-1)) {
                broadcaster.Broadcast(SNSLobbyPassOwnership{joineids[0].slot}, SPeer::kSelf, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
            } else {
                broadcaster.Broadcast(SNSLobbyPassOwnership{ownerslot}, joinpeer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
            }
        }
        for (unsigned __int64 etr = 0; etr < etrdata.Used(); ++etr) {
            if (ValidEntrant(etr) && etrconn[etr].peer != joinpeer) {
                SendEntrantState(etr, joinpeer, 0);
            }
        }
    }
}
}

namespace NRadEngine {
void CNSLobby::AcceptPlayersFailureCBHost(const SMsg<SNSLobbyAcceptPlayersFailurev2> &rec) {
    if (!InSession()) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: player session rejected with no session running"); } while (0);
        return;
    }
    for (unsigned __int64 i = 0; i < rec.plrsessionids.Used(); ++i) {
        unsigned __int64 slot;
        for (slot = 0; slot < etrconn.Used(); ++slot) {
            if (rec.plrsessionids[i] == etrconn[slot].plrsessionid) {
                break;
            }
        }
        if (slot >= etrconn.Used()) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: unknown player session {%s} rejected", rec.plrsessionids[i].ToString().Ascii()); } while (0);
            continue;
        }
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: player session {%s} for entrant %llu rejected", rec.plrsessionids[i].ToString().Ascii(), slot); } while (0);
        RemoveEntrant(slot, rec.error);
    }
}
}

namespace NRadEngine {
void CNSLobby::EntrantSlotChangeDoneCBHost(const SMsg<SNSLobbyEntrantSlotChangeDone> &rec) {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: entrant slot change from %llu to %llu done", rec->oldslot, rec->newslot); } while (0);
    etrconn[rec->newslot] = static_cast<SEtrConn &&>(etrconn[rec->oldslot]);
    if (rec.sender != SPeer::kSelf) {
        etrdata[rec->newslot] = static_cast<SEtrData &&>(etrdata[rec->oldslot]);
        if (ownerslot == rec->oldslot) {
            ownerslot = rec->newslot;
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: owner moved to slot %llu", ownerslot); } while (0);
        }
    }
    SNSLobbyEntrantSlotChanged msg;
    msg.oldslot = rec->oldslot;
    msg.newslot = rec->newslot;
    if (rec.sender != SPeer::kSelf) {
        broadcaster.SendLocalEvent(msg);
    }
    for (SPeer peer = broadcaster.NextPeer(SPeer::kSelf); peer != SPeer::kInvalidPeer; peer = broadcaster.NextPeer(peer)) {
        if (peer != rec.sender && broadcaster.PeerType(peer).True(kNSPeerClient)) {
            broadcaster.Broadcast(msg, peer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
        }
    }
}
}

namespace NRadEngine {
void CNSLobby::SmiteEntrantCBHost(const SMsg<SNSLobbySmiteEntrant> &rec) {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: smiting entrant in slot %llu", rec->slot); } while (0);
    RemoveEntrant(rec->slot, ENSPlayerSessionError::eSmite);
}
}

namespace NRadEngine {
void CNSLobby::ChatEntryCBHost(const SMsg<SNSLobbyChatEntry> &rec) {
    SPeer peer = broadcaster.NextPeer(SPeer::kSelf);
    while (peer != SPeer::kInvalidPeer) {
        if (broadcaster.PeerType(peer).True(kNSPeerClient)) {
            SNSLobbyChatEntry().Send(broadcaster, peer, rec->slot, static_cast<const char *>(rec.buf), rec.size);
        }
        peer = broadcaster.NextPeer(peer);
    }
}
}

namespace NRadEngine {
void CNSLobby::VoiceEntryCBHost(const SMsg<SNSLobbyVoiceEntry> &rec) {
    for (SPeer peer = broadcaster.NextPeer(SPeer::kSelf); peer != SPeer::kInvalidPeer; peer = broadcaster.NextPeer(peer)) {
        if (broadcaster.PeerType(peer).False(kNSPeerClient)) {
            continue;
        }
        unsigned int targetmask = 0;
        for (SEtrConn &conn : etrconn) {
            if (conn.peer == peer) {
                targetmask |= 1 << (&conn - etrconn.Get());
            }
        }
        SNSLobbyVoiceEntry().Send(broadcaster, peer, rec->slot, static_cast<const char *>(rec.buf), rec.size, rec->mask & targetmask);
    }
}
}

namespace NRadEngine {
void CNSLobby::ConnectionCBClient(const SMsg<SBroadcasterConnectEvent> &rec) {
    if (rec.sender == inthstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: connected to internal host peer %s",
            broadcaster.PeerDisplayName(inthstpeer)); } while (0);
        if (hstpeer != SPeer::kInvalidPeer) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: destroying candidate host peer %s",
                broadcaster.PeerDisplayName(hstpeer)); } while (0);
            broadcaster.DestroyPeer(hstpeer);
        }
        hstpeer = inthstpeer;
        inthstpeer = SPeer::kInvalidPeer;
    } else if (rec.sender == hstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: connected to host peer %s",
            broadcaster.PeerDisplayName(hstpeer)); } while (0);
        if (inthstpeer != SPeer::kInvalidPeer) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: destroying candidate internal host peer %s",
                broadcaster.PeerDisplayName(inthstpeer)); } while (0);
            broadcaster.DestroyPeer(inthstpeer);
            inthstpeer = SPeer::kInvalidPeer;
        }
    }
    if (rec.sender == hstpeer) {
        broadcaster.PeerType(rec.sender).Set(kNSPeerServer);
        broadcaster.SendLocalEvent(SNSLobbyHostConnected());
    }
}
}

namespace NRadEngine {
void CNSLobby::ConnectFailedCBClient(const SMsg<SBroadcasterConnectFailedEvent> &rec) {
    if (rec.sender == inthstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: failed connect to internal host peer %s",
            broadcaster.PeerDisplayName(inthstpeer)); } while (0);
        inthstpeer = SPeer::kInvalidPeer;
    } else if (rec.sender == hstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: failed connect to host peer %s",
            broadcaster.PeerDisplayName(hstpeer)); } while (0);
        hstpeer = inthstpeer;
        inthstpeer = SPeer::kInvalidPeer;
        if (hstpeer == SPeer::kInvalidPeer) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: host connection failed"); } while (0);
            broadcaster.SendLocalEvent(SNSLobbyHostConnectFailed());
            LeaveSession();
        } else {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: falling back to internal host peer %s",
                broadcaster.PeerDisplayName(hstpeer)); } while (0);
        }
    }
}
}

namespace NRadEngine {
void CNSLobby::DisconnectionCBClient(const SMsg<SBroadcasterDisconnectEvent> &rec) {
    if (rec.sender == inthstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: disconnected from internal host peer %s", broadcaster.PeerDisplayName(inthstpeer)); } while (0);
        inthstpeer = SPeer::kInvalidPeer;
    } else if (rec.sender == hstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: disconnected from host peer %s", broadcaster.PeerDisplayName(hstpeer)); } while (0);
        hstpeer = inthstpeer;
        inthstpeer = SPeer::kInvalidPeer;
        if (hstpeer == SPeer::kInvalidPeer) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: host peer disconnected"); } while (0);
            broadcaster.SendLocalEvent(SNSLobbyHostDisconnected());
            LeaveSession();
        } else {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: falling back to internal host peer %s", broadcaster.PeerDisplayName(hstpeer)); } while (0);
        }
    }
}
}
namespace NRadEngine {
void CNSLobby::JoinSetupCBClient(const SMsg<SNSLobbyJoinSetup> &rec) {
    RAD_ASSERT(hstpeer != SPeer::kInvalidPeer);
    if (rec.sender != hstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: join setup received from non-host peer, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    if (!joinpending) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: join setup received with incorrect state, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    broadcaster.PeerType(SPeer::kSelf).Set(kNSPeerClient);
    RAD_ASSERT(hosting == false && etrdata.Used() == 0);
    etrdata.Reset(rec->maxplayercount, CMemoryContext::CurrentPtr());
    RAD_ASSERT(settings.LiveCount() == 0);
    CMemStream stream;
    stream.SetReadOnlyMemory(static_cast<const char *>(rec.buf), rec.size);
    for (unsigned __int64 i = 0; i < rec->settingscount; ++i) {
        CSymbol64 key(static_cast<unsigned __int64>(-1));
        OutputError(stream.CStream::Read(1, &key), NWriteLog::eError);
        OutputError(stream.CStream::Read(1, &settings.FindOrCreate(static_cast<unsigned __int64>(key))), NWriteLog::eError);
    }
    OutputError(SerializeFromStream(settingsstrings, stream, 0), NWriteLog::eError);
}
}

namespace NRadEngine {
void CNSLobby::JoinAcceptedCBClient(const SMsg<SNSLobbyJoinAcceptedv2> &rec) {
    if (rec.sender != hstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: join accepted received from non-host peer, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    if (!joinpending) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: join accepted received with incorrect state, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    if (rec.etrsessions.Used() == 0 || rec.etrsessions.Used() > etrdata.Used()) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: join accepted received with invalid player sessions, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    if (localentrants.Used() != rec.etrsessions.Used()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "[NSLOBBY]: join accepted for %llu entrants with %u local entrants, disconnecting",
            rec.etrsessions.Used(), localentrants.Used()); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "received join accepted for %llu entrants", rec.etrsessions.Used()); } while (0);
    for (unsigned __int64 sessi = 0; sessi < rec.etrsessions.Used(); ++sessi) {
        unsigned int localid;
        for (localid = localentrants.Iterate(static_cast<unsigned int>(-1)); localid != static_cast<unsigned int>(-1); localid = localentrants.Iterate(localid)) {
            if (localentrants.Get(localid).plrsessionid == rec.etrsessions[sessi].plrsessionid) {
                break;
            }
        }
        if (localid == static_cast<unsigned int>(-1)) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "NSLobby: join accepted with unknown player session, disconnecting"); } while (0);
            broadcaster.Disconnect(rec.sender);
            return;
        }
        SNSLobbyLocalEntrantv2 &localentrant = localentrants.Get(localid);
        const SNSEntrantID eid = rec.etrsessions[sessi].entrantid;
        if (eid.slot >= etrdata.Used()) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "NSLobby: join accepted with invalid slot, disconnecting"); } while (0);
            broadcaster.Disconnect(rec.sender);
            return;
        }
        CNSUser *user = CNSProvider::UserByUniqueID(localentrant.userid);
        if (!user) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "NSLobby: join accepted with invalid user, disconnecting"); } while (0);
            broadcaster.Disconnect(rec.sender);
            return;
        }
        etrdata[eid.slot].userid = localentrant.userid;
        etrdata[eid.slot].platformid = localplatformid;
        etrdata[eid.slot].uniquename = user->UniqueName();
        etrdata[eid.slot].displayname = user->DisplayName();
        etrdata[eid.slot].sfwdisplayname = user->DisplayName();
        etrdata[eid.slot].censorhandle = 0;
        etrdata[eid.slot].owned = 1;
        etrdata[eid.slot].dirty = 1;
        etrdata[eid.slot].crossplayenabled = localcrossplayenabled != 0;
        etrdata[eid.slot].ping = 0;
        etrdata[eid.slot].genidx = eid.genidx;
        etrdata[eid.slot].teamidx = localentrant.teamidx;
        etrdata[eid.slot].json.Clear("", 0);
    }
    joinpending = 0;
}
}

namespace NRadEngine {
void CNSLobby::JoinRejectedCBClient(const SMsg<SNSLobbyJoinRejectedInternal> &rec) {
    if (rec.sender != hstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: join rejected received from non-host peer, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    if (!joinpending) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: join rejected received with incorrect state, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: join rejected"); } while (0);
    LeaveSession();
    broadcaster.SendLocalEvent(SNSLobbyJoinRejected(rec->gamesessionid, rec->error));
}
}

namespace NRadEngine {
void CNSLobby::AddEntrantAcceptedCBClient(const SMsg<SNSLobbyAddEntrantAcceptedv2> &rec) {
    if (rec.sender != hstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: add entrant accepted received from non-host peer, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    unsigned int localid;
    for (localid = localentrants.Iterate(static_cast<unsigned int>(-1)); localid != static_cast<unsigned int>(-1); localid = localentrants.Iterate(localid)) {
        if (localentrants.Get(localid).plrsessionid == rec->etrsession.plrsessionid) {
            break;
        }
    }
    if (localid == static_cast<unsigned int>(-1)) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "NSLobby: add entrant accepted with unknown player session, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    SNSLobbyLocalEntrantv2 &localentrant = localentrants.Get(localid);
    const SNSEntrantID eid = rec->etrsession.entrantid;
    if (eid.slot >= etrdata.Used()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "NSLobby: add entrant accepted with invalid slot, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    const unsigned int bot = localentrant.userid.providerid.usertype == 2;
    CNSUser *user = bot ? CNSProvider::UserByIndex(0) : CNSProvider::UserByUniqueID(localentrant.userid);
    if (!user) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "NSLobby: add entrant accepted with invalid user, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    etrdata[eid.slot].userid = localentrant.userid;
    etrdata[eid.slot].platformid = localplatformid;
    if (bot) {
        etrdata[eid.slot].uniquename.SPrintF("Bot|%016llx", static_cast<unsigned __int64>(localentrant.userid.accountid));
        etrdata[eid.slot].displayname.SPrintF("%.*s [%u]", etrdata[eid.slot].displayname.Size() - 5, user->DisplayName(), localid + 1);
    } else {
        etrdata[eid.slot].uniquename = user->UniqueName();
        etrdata[eid.slot].displayname = user->DisplayName();
    }
    etrdata[eid.slot].sfwdisplayname = etrdata[eid.slot].displayname;
    etrdata[eid.slot].censorhandle = 0;
    etrdata[eid.slot].owned = 1;
    etrdata[eid.slot].dirty = 1;
    etrdata[eid.slot].crossplayenabled = localcrossplayenabled ? true : false;
    etrdata[eid.slot].ping = 0;
    etrdata[eid.slot].genidx = rec->etrsession.entrantid.genidx;
    etrdata[eid.slot].teamidx = localentrant.teamidx;
    etrdata[eid.slot].json.Clear("", 0);
}
}

namespace NRadEngine {
void CNSLobby::AddEntrantRejectedCBClient(const SMsg<SNSLobbyAddEntrantRejectedv2> &rec) {
    if (rec.sender != hstpeer && rec.sender != SPeer::kSelf) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: add entrant accepted received from non-host peer, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: add entrant rejected"); } while (0);
    for (unsigned int localid = localentrants.Iterate(static_cast<unsigned int>(-1)); localid != static_cast<unsigned int>(-1); localid = localentrants.Iterate(localid)) {
        if (localentrants.Get(localid).userid == rec->userid) {
            localentrants.Remove(localid);
            break;
        }
    }
}
}

namespace NRadEngine {
void CNSLobby::EntrantSlotChangedCBClient(const SMsg<SNSLobbyEntrantSlotChanged> &rec) {
    if (rec.sender != hstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0,
            "[NSLOBBY]: entrant slot changed received from non-host peer, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    etrdata[rec->newslot] = static_cast<SEtrData &&>(etrdata[rec->oldslot]);
    if (ownerslot == rec->oldslot) {
        ownerslot = rec->newslot;
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: Owner moved to slot %llu", ownerslot); } while (0);
    }
    if (etrdata[rec->newslot].owned) {
        SNSLobbyEntrantSlotChangeDone done;
        done.oldslot = rec->oldslot;
        done.newslot = rec->newslot;
        if (hstpeer == SPeer::kSelf) {
            broadcaster.SendLocalEvent(done);
        } else {
            broadcaster.Broadcast(done, nullptr, 0, hstpeer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
        }
    }
}
}

namespace NRadEngine {
void CNSLobby::UpdatePingsCBClient(const SMsg<SNSLobbyUpdatePings> &rec) {
    if (rec.sender != hstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0,
            "[NSLOBBY]: update ping received from non-host peer, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    const unsigned __int64 pingsize = etrdata.Used() * sizeof(unsigned short);
    for (unsigned __int64 i = 0; i < etrdata.Used(); ++i) {
        etrdata[i].ping = static_cast<const unsigned short *>(rec.buf)[i];
    }
    unreliabledata.RemoveAll();
    const unsigned __int64 size = rec.size - pingsize;
    if (rec.size >= pingsize && size > 0) {
        unreliabledata.Reserve(size);
        unreliabledata.SetUsed(size, 0);
        CMemory::Copy(unreliabledata.Get(), static_cast<const char *>(rec.buf) + pingsize, size);
    }
}
}

namespace NRadEngine {
void CNSLobby::DirectoryCBClient(const STcpMsg<SNSLobbyDirectoryv2> &rec) {
    if (rec.sender != CNSProvider::Broadcaster().ConnectionPeer(RAD_SYM("matchmaker"))) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0,
            "[NSLOBBY]: lobby directory received from non-matchmaker peer, disconnecting"); } while (0);
        CNSProvider::Broadcaster().Disconnect(rec.sender);
        return;
    }
    broadcaster.SendLocalEvent(SNSLobbyDirectoryv2::TypeId(), 1, &rec.item, sizeof(SNSLobbyDirectoryv2) + rec.size);
}
}

namespace NRadEngine {
void CNSLobby::PingRequestCBClient(const STcpMsg<SNSLobbyPingRequestv3> &rec) {
    if (rec.sender != CNSProvider::Broadcaster().ConnectionPeer(RAD_SYM("matchmaker"))) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0,
            "[NSLOBBY]: ping request received from non-matchmaker peer, disconnecting"); } while (0);
        CNSProvider::Broadcaster().Disconnect(rec.sender);
        return;
    }
    const CArrayView<const SNSLobbyAddress, 0> pingaddrs(rec.buf, rec.size / sizeof(SNSLobbyAddress));
    if (pingaddrs.Size() != rec.size) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: lobby ping request size did not match count, disconnecting"); } while (0);
        CNSProvider::Broadcaster().Disconnect(rec.sender);
        return;
    }
    pingtimeout = rec->timeout;
    for (unsigned __int64 requesti = 0; requesti < pingaddrs.Used(); ++requesti) {
        const SNSLobbyAddress &pingaddr = pingaddrs[requesti];
        if (pingaddr.port == CSysNet::TPort() || (pingaddr.intipaddr == CSysNet::TIpv4Addr() && pingaddr.extipaddr == CSysNet::TIpv4Addr())) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: received invalid ping request ip address"); } while (0);
            continue;
        }
        SPingRequest *request = nullptr;
        for (unsigned __int64 reqi = 0; reqi < pingrequests.Used(); ++reqi) {
            if (pingrequests[reqi].intipaddr == pingaddr.intipaddr && pingrequests[reqi].extipaddr == pingaddr.extipaddr) {
                request = &pingrequests[reqi];
                break;
            }
        }
        if (!request) {
            pingrequests.Grow(SPingRequest());
            request = &pingrequests.GetLast();
            request->pendingintpingid = static_cast<unsigned __int64>(-1);
            request->pendingextpingid = static_cast<unsigned __int64>(-1);
            request->intipaddr = pingaddr.intipaddr;
            request->extipaddr = pingaddr.extipaddr;
            request->remaining = 0;
            request->resultcount = 0;
            request->avgpingms = 0;
        }
        request->remaining = rec->attempts > 0 ? rec->attempts - 1 : 0;
        if (request->pendingextpingid == static_cast<unsigned __int64>(-1) && pingaddr.extipaddr != CSysNet::TIpv4Addr()) {
            request->pendingextpingid = broadcaster.Ping(CSysNet::SAddress(pingaddr.extipaddr, pingaddr.port),
                {this, &CNSLobby::ServerPingResultCB}, pingtimeout);
        }
        if (request->pendingintpingid == static_cast<unsigned __int64>(-1) && pingaddr.intipaddr != CSysNet::TIpv4Addr() &&
            pingaddr.intipaddr != pingaddr.extipaddr) {
            request->pendingintpingid = broadcaster.Ping(CSysNet::SAddress(pingaddr.intipaddr, pingaddr.port),
                {this, &CNSLobby::ServerPingResultCB}, pingtimeout);
        }
    }
    CheckServerPingsComplete();
}
}

namespace NRadEngine {
void CNSLobby::SessionSuccessCBClient(const STcpMsg<SNSLobbySessionSuccessv3> &rec) {
    if (rec.sender != CNSProvider::Broadcaster().ConnectionPeer(RAD_SYM("matchmaker"))) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0,
            "[NSLOBBY]: lobby session success received from non-matchmaker peer, disconnecting"); } while (0);
        CNSProvider::Broadcaster().Disconnect(rec.sender);
        return;
    }
    broadcaster.SendLocalEvent(*rec, rec.buf, rec.size);
}
}

namespace NRadEngine {
void CNSLobby::SessionFailureCBClient(const STcpMsg<SNSLobbySessionFailurev2> &rec) {
    if (rec.sender != CNSProvider::Broadcaster().ConnectionPeer(RAD_SYM("matchmaker"))) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0,
            "[NSLOBBY]: lobby session failure received from non-matchmaker peer, disconnecting"); } while (0);
        CNSProvider::Broadcaster().Disconnect(rec.sender);
        return;
    }
    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: received lobby session failure"); } while (0);
    broadcaster.SendLocalEvent(*rec);
}
}

namespace NRadEngine {
void CNSLobby::PlayerSessionsSuccessCBClient(const STcpMsg<SNSLobbyPlayerSessionsSuccessv3> &rec) {
    if (hstpeer == SPeer::kInvalidPeer) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: player sessions success received without a host peer set"); } while (0);
        return;
    }
    if (rec.sender != CNSProvider::Broadcaster().ConnectionPeer(RAD_SYM("matchmaker"))) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: player sessions success received from non-matchmaker peer, disconnecting"); } while (0);
        CNSProvider::Broadcaster().Disconnect(rec.sender);
        return;
    }
    CNSProvider::Broadcaster().UnrequireConnection(RAD_SYM("matchmaker"));
    CTempTable<SNSLobbyLocalEntrantv2, 0> successentrants(rec.usersessions.Used());
    CTempTable<SUuid, 0> cancelsessions(rec.usersessions.Used());
    for (unsigned __int64 sessi = 0; sessi < rec.usersessions.Used(); ++sessi) {
        SNSLobbyLocalEntrantv2 *localentrant = nullptr;
        for (unsigned int localid = localentrants.Iterate(static_cast<unsigned int>(-1)); localid != static_cast<unsigned int>(-1); localid = localentrants.Iterate(localid)) {
            if (localentrants.Get(localid).userid == rec.usersessions[sessi].userid) {
                localentrant = &localentrants.Get(localid);
            }
        }
        if (localentrant == nullptr) {
            cancelsessions.Grow(rec.usersessions[sessi].plrsessionid);
        } else {
            localentrant->plrsessionid = rec.usersessions[sessi].plrsessionid;
            localentrant->teamidx = rec.usersessions[sessi].teamidx;
            successentrants.Grow(*localentrant);
        }
    }
    if (cancelsessions.Used() > 0) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY] canceling %llu extra player sessions", cancelsessions.Used()); } while (0);
        SNSLobbyPlayerSessionsCancel().Send(CNSProvider::Broadcaster(), gamesessionid, cancelsessions);
    }
    if (successentrants.Used() == 0) {
        return;
    }
    if (joinpending) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: requesting to join server with %llu players", successentrants.Used()); } while (0);
        SNSLobbyJoinRequestv3().Send(broadcaster, hstpeer, successentrants);
        if (inthstpeer != SPeer::kInvalidPeer) {
            SNSLobbyJoinRequestv3().Send(broadcaster, inthstpeer, successentrants);
        }
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: requesting to add %llu players to server", successentrants.Used()); } while (0);
        for (unsigned __int64 i = 0; i < successentrants.Used(); ++i) {
            broadcaster.Broadcast(SNSLobbyAddEntrantRequestv3{successentrants[i]}, hstpeer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
            if (inthstpeer != SPeer::kInvalidPeer) {
                broadcaster.Broadcast(SNSLobbyAddEntrantRequestv3{successentrants[i]}, inthstpeer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
            }
        }
    }
}
}

namespace NRadEngine {
void CNSLobby::PlayerSessionsFailureCBClient(const STcpMsg<SNSLobbyPlayerSessionsFailurev3> &rec) {
    if (hstpeer == SPeer::kInvalidPeer) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: player sessions failure received without a host peer set"); } while (0);
        return;
    }
    if (rec.sender != CNSProvider::Broadcaster().ConnectionPeer(RAD_SYM("matchmaker"))) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0,
            "[NSLOBBY]: player sessions failure received from non-matchmaker peer, disconnecting"); } while (0);
        CNSProvider::Broadcaster().Disconnect(rec.sender);
        return;
    }
    CNSProvider::Broadcaster().UnrequireConnection(RAD_SYM("matchmaker"));
    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: player sessions failure for %llu players", rec.players.Used()); } while (0);
    if (joinpending) {
        LeaveSession();
        broadcaster.Broadcast(SNSLobbyJoinRejected(rec.gamesessionuuid, rec.error), SPeer::kSelf, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
    } else {
        for (unsigned __int64 plri = 0; plri < rec.players.Used(); ++plri) {
            broadcaster.SendLocalEvent(SNSLobbyAddEntrantRejectedv2(rec.error, rec.players[plri]));
        }
    }
}
}

namespace NRadEngine {
void CNSLobby::PassOwnershipCB(const SMsg<SNSLobbyPassOwnership> &rec) {
    if (!hosting && rec.sender != hstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: pass ownership received from non-host peer"); } while (0);
        return;
    }
    if (hosting && rec.sender != SPeer::kSelf && ownerslot != static_cast<unsigned __int64>(-1) && rec.sender != etrconn[ownerslot].peer) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: pass ownership received from non-host non-owner peer"); } while (0);
        return;
    }
    ownerslot = rec->slot;
    onrdata.owned = rec->slot == static_cast<unsigned __int64>(-1) ? hosting : etrdata[rec->slot].owned;
    if (ownerslot == static_cast<unsigned __int64>(-1)) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: owner set to host"); } while (0);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: owner set to slot %llu", ownerslot); } while (0);
    }
    if (hosting) {
        for (SPeer peer = broadcaster.NextPeer(SPeer::kSelf); peer != SPeer::kInvalidPeer; peer = broadcaster.NextPeer(peer)) {
            if (peer != rec.sender && broadcaster.PeerType(peer).True(kNSPeerClient)) {
                SNSLobbyPassOwnership msg;
                msg.slot = ownerslot;
                broadcaster.Broadcast(msg, peer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
            }
        }
    }
}
}

namespace NRadEngine {
void CNSLobby::LockEntrantsCB(const SMsg<SNSLobbyLockEntrants> &rec) {
    if (!hosting && rec.sender != hstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: lock entrants received from non-host peer"); } while (0);
        return;
    }
    if (hosting && rec.sender != SPeer::kSelf && ownerslot != static_cast<unsigned __int64>(-1) && rec.sender != etrconn[ownerslot].peer) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: lock entrants received from non-host non-owner peer"); } while (0);
        return;
    }
    if (!entrantslocked) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: locking entrants"); } while (0);
        entrantslocked = 1;
        if (hosting && hostconfig.False(eOfflineMode) && svrlib) {
            svrlib->LockPlayerSessions();
        }
    }
    if (hosting) {
        for (SPeer peer = broadcaster.NextPeer(SPeer::kSelf); peer != SPeer::kInvalidPeer; peer = broadcaster.NextPeer(peer)) {
            if (peer != rec.sender && broadcaster.PeerType(peer).True(kNSPeerClient)) {
                broadcaster.Broadcast(*rec, peer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
            }
        }
    }
}
}

namespace NRadEngine {
void CNSLobby::UnlockEntrantsCB(const SMsg<SNSLobbyUnlockEntrants> &rec) {
    if (!hosting && rec.sender != hstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: unlock entrants received from non-host peer"); } while (0);
        return;
    }
    if (hosting && rec.sender != SPeer::kSelf && ownerslot != static_cast<unsigned __int64>(-1) && rec.sender != etrconn[ownerslot].peer) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: unlock entrants received from non-host non-owner peer"); } while (0);
        return;
    }
    if (entrantslocked) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: unlocking entrants"); } while (0);
        entrantslocked = 0;
        if (hosting && hostconfig.False(eOfflineMode) && svrlib) {
            svrlib->UnlockPlayerSessions();
        }
    }
    if (hosting) {
        for (SPeer peer = broadcaster.NextPeer(SPeer::kSelf); peer != SPeer::kInvalidPeer; peer = broadcaster.NextPeer(peer)) {
            if (peer != rec.sender && broadcaster.PeerType(peer).True(kNSPeerClient)) {
                broadcaster.Broadcast(*rec, peer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
            }
        }
    }
}
}

namespace NRadEngine {
void CNSLobby::OwnerStateCB(const SMsg<SNSLobbyOwnerState> &rec) {
    if (!hosting && rec.sender != hstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: owner state received from non-host peer, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    if (hosting && rec.sender != (ownerslot == static_cast<unsigned __int64>(-1) ? SPeer::kSelf : etrconn[ownerslot].peer)) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: owner state received from non-owner peer, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    if (rec.sender != SPeer::kSelf) {
        OutputError(onrdata.json.DecodeFrom(static_cast<const char *>(rec.buf), rec.size - 1), NWriteLog::eError);
        if (!joinpending) {
            broadcaster.SendLocalEvent(SNSLobbyOwnerDataChanged());
        }
    }
    if (hosting) {
        for (SPeer peer = broadcaster.NextPeer(SPeer::kSelf); peer != SPeer::kInvalidPeer; peer = broadcaster.NextPeer(peer)) {
            if (peer != rec.sender && broadcaster.PeerType(peer).True(kNSPeerClient)) {
                SNSLobbyOwnerState().Send(broadcaster, peer, static_cast<const char *>(rec.buf), rec.size);
            }
        }
    }
}
}

namespace NRadEngine {
void CNSLobby::EntrantStateCB(const SMsg<SNSLobbyEntrantStatev2> &rec) {
    if (!hosting && rec.sender != hstpeer) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: entrant state received from non-host peer, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    if (hosting && (rec->slot >= etrconn.Used() || rec.sender != etrconn[rec->slot].peer)) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: entrant state received from non-owner peer"); } while (0);
        return;
    }
    RAD_ASSERT(!hosting || rec->genidx == etrdata[rec->slot].genidx);
    if (hosting && rec->genidx != etrdata[rec->slot].genidx) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: entrant state received has mismatched genidx.  Expected %u, got %u", etrdata[rec->slot].genidx, rec->genidx); } while (0);
        broadcaster.Disconnect(rec.sender);
        return;
    }
    const unsigned int newentrant = !ValidEntrant(rec->slot);
    if (newentrant && hosting) {
        etrconn[rec->slot].joinstate = eAccepted;
        broadcaster.SendLocalEvent(SNSLobbyEntrantAccepted{rec->slot});
        broadcaster.Broadcast(SNSLobbyJoinComplete{}, rec.sender, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
    }
    if (rec.sender != SPeer::kSelf) {
        RAD_ASSERT(etrdata[rec->slot].owned == false);
        if (newentrant) {
            etrdata[rec->slot].userid = rec->userid;
            etrdata[rec->slot].platformid = rec->platformid;
            etrdata[rec->slot].uniquename = rec->uniquename;
            etrdata[rec->slot].crossplayenabled = rec->crossplayenabled != 0;
            etrdata[rec->slot].genidx = rec->genidx;
            etrdata[rec->slot].teamidx = rec->teamidx;
        }
        if (etrdata[rec->slot].displayname != rec->displayname) {
            etrdata[rec->slot].displayname = rec->displayname;
            if (rec->userid.providerid.platform == 1) {
                CNSProvider::CensorAbort(etrdata[rec->slot].censorhandle);
                char *censored = etrdata[rec->slot].sfwdisplayname.Ascii();
                const char *uncensored = etrdata[rec->slot].displayname.Ascii();
                etrdata[rec->slot].censorhandle = CNSProvider::Censor(censored, uncensored);
            } else {
                etrdata[rec->slot].sfwdisplayname = etrdata[rec->slot].displayname;
            }
        }
        if (rec.buf && rec.size > 0) {
            OutputError(etrdata[rec->slot].json.DecodeFrom(static_cast<const char *>(rec.buf), rec.size - 1), NWriteLog::eError);
            etrdata[rec->slot].json.Clear("unlocks", 0);
            etrdata[rec->slot].json.Clear("match_stats", 0);
        } else {
            etrdata[rec->slot].json.Clear("", 0);
        }
        if (!joinpending) {
            if (newentrant) {
                broadcaster.SendLocalEvent(SNSLobbyEntrantAdded{rec->slot});
            } else {
                broadcaster.SendLocalEvent(SNSLobbyEntrantDataChanged{rec->slot});
            }
        }
    }
    if (hosting) {
        for (SPeer peer = broadcaster.NextPeer(SPeer::kSelf); peer != SPeer::kInvalidPeer; peer = broadcaster.NextPeer(peer)) {
            if (peer != rec.sender && broadcaster.PeerType(peer).True(kNSPeerClient)) {
                broadcaster.Broadcast(*rec, rec.buf, rec.size, peer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
            }
        }
    }
}
}

namespace NRadEngine {
void CNSLobby::EntrantRemovedCB(const SMsg<SNSLobbyEntrantRemoved> &rec) {
    if (rec.sender != (hosting ? SPeer::kSelf : hstpeer)) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: entrant removed received from non-host peer, disconnecting"); } while (0);
        broadcaster.Disconnect(rec.sender);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NSLOBBY]: removing entrant in slot %llu", rec->slot); } while (0);
        SNSLobbyRemovingEntrant removing;
        removing.slot = rec->slot;
        broadcaster.SendLocalEvent(removing);
        if (rec->slot <= etrdata.Used()) {
            if (etrdata[rec->slot].owned) {
                for (unsigned int localid = localentrants.Iterate(static_cast<unsigned int>(-1)); localid != static_cast<unsigned int>(-1); localid = localentrants.Iterate(localid)) {
                    if (localentrants.Get(localid).userid == etrdata[rec->slot].userid) {
                        localentrants.Remove(localid);
                        break;
                    }
                }
            }
            etrdata[rec->slot].Reset();
        }
    }
}
}

namespace NRadEngine {
CNSLobby::CNSLobby(CBroadcaster &b)
    : broadcaster(b), pingrequests(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())), pingtimeout(0), pingpad(0), svrlibmod(0),
      svrlib(nullptr), acceptslotsfn(nullptr), hostconfig(0), pendconn(CMemParmsT<unsigned __int64>(0, 256, CMemoryContext::CurrentPtr())),
      updpingt(0.0f), registerpending(0), maxentrants(0), hstpeer(SPeer::kInvalidPeer), inthstpeer(SPeer::kInvalidPeer), localentrants(1, 0),
      localplatformid(kEmptySymbol), localcrossplayenabled(0), joinpending(0), hosting(0), gamesessionid(SUuid::kInvalid), entrantslocked(0),
      ownerslot(static_cast<unsigned __int64>(-1)), ownerchanged(0), pad2(0),
      unreliabledata(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
      settings(CMemParmsT<unsigned __int64>(0, 256, CMemoryContext::CurrentPtr())),
      hostcb(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
      clientcb(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
      commoncb(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())) {
    RegisterCommonCallbacks();
}
}

namespace NRadEngine {
CNSLobby::~CNSLobby() {
    DisconnectMatchmaker();
    for (unsigned __int64 i = 0; i < pingrequests.Used(); ++i) {
        if (pingrequests[i].pendingintpingid != static_cast<unsigned __int64>(-1)) {
            broadcaster.CancelPing(pingrequests[i].pendingintpingid);
        }
        if (pingrequests[i].pendingextpingid != static_cast<unsigned __int64>(-1)) {
            broadcaster.CancelPing(pingrequests[i].pendingextpingid);
        }
    }
    LeaveSession();
    EndSession();
    Unregister();
    if (svrlib) {
        svrlib->Terminate();
    }
    CModuleLoader::Unload(svrlibmod);
    broadcaster.UnlistenAll(this);
}
}

namespace NRadEngine {
void CNSLobby::Update(float dt) {
    if (svrlib) {
        svrlib->Update(dt);
    }
    for (unsigned __int64 idx = pendconn.Next(static_cast<unsigned __int64>(-1)); idx != static_cast<unsigned __int64>(-1);) {
        const unsigned __int64 next = pendconn.Next(idx);
        SPendConn &conn = pendconn.ItemAtIndex(idx);
        conn.timeout -= dt;
        if (conn.timeout <= 0.0f) {
            const SPeer peer(pendconn.KeyAtIndex(idx));
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[NSLOBBY]: timeout waiting for join request from %s", broadcaster.PeerDisplayName(peer)); } while (0);
            RemovePeer(peer, ENSPlayerSessionError::eTimeout);
        }
        idx = next;
    }
    for (unsigned __int64 slot = 0; slot < etrconn.Used(); ++slot) {
        SEtrConn &conn = etrconn[slot];
        if (conn.joinstate == eJoinPending || conn.joinstate == eAddPending || conn.joinstate == eEtrStatePending) {
            conn.timeout -= dt;
            if (conn.timeout <= 0.0f) {
                if (conn.joinstate == eJoinPending) {
                    RemovePeer(conn.peer, ENSPlayerSessionError::eTimeout);
                } else {
                    RemoveEntrant(slot, ENSPlayerSessionError::eTimeout);
                }
            }
        }
    }
    if (hosting && EntrantCount() > 0) {
        updpingt += dt;
        if (updpingt >= 1.0f) {
            updpingt -= 1.0f;
            unsigned int haspeer = 0;
            const unsigned __int64 unreliablesize = unreliabledata.Used();
            CTempArray<unsigned char, 0> data(unreliablesize + etrdata.Used() * sizeof(unsigned short));
            unsigned short *pings = (unsigned short *)data.Get();
            for (unsigned __int64 i = 0; i < etrconn.Used(); ++i) {
                unsigned short ping = 0;
                if (etrconn[i].peer != SPeer::kInvalidPeer) {
                    haspeer = 1;
                    ping = static_cast<unsigned short>(CMath::Min(static_cast<__int64>(broadcaster.Ping(etrconn[i].peer)), 999ll));
                }
                etrdata[i].ping = ping;
                *pings++ = ping;
            }
            if (unreliablesize > 0) {
                CMemory::Copy(pings, unreliabledata.GetString(), unreliablesize);
            }
            if (haspeer) {
                SNSLobbyUpdatePings().Send(broadcaster, SPeer::Mask(kNSPeerClient), data.Get(), data.Used());
            }
        }
    }
    if (ownerchanged) {
        RAD_ASSERT(hosting);
        for (SPeer peer = broadcaster.NextPeer(SPeer::kSelf); peer != SPeer::kInvalidPeer; peer = broadcaster.NextPeer(peer)) {
            if (broadcaster.PeerType(peer).True(kNSPeerClient)) {
                broadcaster.Broadcast(SNSLobbyPassOwnership{ownerslot}, peer, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
            }
        }
        ownerchanged = 0;
    }
    if (onrdata.dirty) {
        RAD_ASSERT(onrdata.owned);
        if (!joinpending) {
            broadcaster.Broadcast(SNSLobbyOwnerDataChanged(), SPeer::kSelf, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
        }
        const SPeer &dstpeer = hosting ? SPeer::kSelf : hstpeer;
        SendOwnerState(dstpeer, 0);
        onrdata.dirty = 0;
    }
    for (unsigned __int64 etr = 0; etr < etrdata.Used(); ++etr) {
        if (etrdata[etr].dirty) {
            RAD_ASSERT(etrdata[etr].owned);
            if (!joinpending) {
                broadcaster.Broadcast(SNSLobbyEntrantDataChanged{etr}, SPeer::kSelf, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
            }
            const SPeer &dstpeer = hosting ? SPeer::kSelf : hstpeer;
            SendEntrantState(etr, dstpeer, 0);
            etrdata[etr].dirty = 0;
        }
        if (etrdata[etr].censorhandle > 0) {
            RAD_ASSERT(etrdata[etr].owned == false);
            if (CNSProvider::CensorFinished(etrdata[etr].censorhandle)) {
                etrdata[etr].censorhandle = 0;
            }
        }
    }
}
}

namespace NRadEngine {
int CNSLobby::LoadServerSupport(const char *libname) {
    svrlibmod = CModuleLoader::Load(CFixedStringT<512>(libname), 0);
    if (svrlibmod == 0) {
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/netservice/cnslobby.cpp", RAD_BUILD_LINE(2274, 2276), RAD_SYM("RAD:CODE ERROR"), "Unable to load server library %s", libname);
    }
    CNSIServerLib *(*serverlib)() = reinterpret_cast<CNSIServerLib *(*)()>(CSysModule::FindMethod(svrlibmod, "ServerLib"));
    if (serverlib != 0) {
        svrlib = serverlib();
    }
    if (svrlib == 0) {
        CModuleLoader::Unload(svrlibmod);
        svrlibmod = 0;
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/netservice/cnslobby.cpp", RAD_BUILD_LINE(2286, 2288), RAD_SYM("RAD:CODE ERROR"), "Unable to retrieve server interface from library %s", libname);
    }
    if (!svrlib->Initialize(*this, broadcaster)) {
        svrlib = 0;
        CModuleLoader::Unload(svrlibmod);
        svrlibmod = 0;
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/netservice/cnslobby.cpp", RAD_BUILD_LINE(2294, 2296), RAD_SYM("RAD:CODE ERROR"), "server initialization failed");
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CNSLobby::ServerSupportEnabled() const
{
    return svrlib != nullptr;
}
}

namespace NRadEngine {
void CNSLobby::RequestRegistration(CSymbol64 regionid, unsigned __int64 versionlock, const char *publisherlock, unsigned __int64 maxentrants_, const CJson &localconfig,
    const CDelegate<int, CTempTable<unsigned __int64, 0> &> &acceptslotscb, CFlagsT<unsigned __int64, 1> hostconfigflags) {
    if (regionid == kEmptySymbol) {
        regionid = kNSDevelopmentRegionId;
    }
    if (publisherlock == nullptr || *publisherlock == 0) {
        publisherlock = kNSDefaultPublisherLock;
    }
    const CSymbol64 lockedversion(CSymbol64::CalculateSymbolValue(MakeTStrPrintF<512>("%llX%s", versionlock, publisherlock).Ascii(), -1, 1, static_cast<unsigned __int64>(-1), 1));
    maxentrants = maxentrants_;
    hosting = 1;
    hostconfig = hostconfigflags;
    ownerslot = static_cast<unsigned __int64>(-1);
    acceptslotsfn = acceptslotscb;
    RegisterHostCallbacks();
    registerpending = 1;
    if (hostconfig.False(eOfflineMode)) {
        if (svrlib) {
            svrlib->RequestRegistration(regionid, lockedversion, localconfig);
        }
    } else {
        const SNSLobbyRegistrationSuccess msg(static_cast<unsigned __int64>(-1), CSysNet::TIpv4Addr());
        broadcaster.Broadcast(msg, SPeer::kSelf, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
    }
}
}

namespace NRadEngine {
void CNSLobby::Unregister() {
    RAD_ASSERT(hstpeer == SPeer::kInvalidPeer);
    RAD_ASSERT(inthstpeer == SPeer::kInvalidPeer);
    RAD_ASSERT(localentrants.Used() == 0);
    RAD_ASSERT(localplatformid == kEmptySymbol);
    RAD_ASSERT(localcrossplayenabled == false);
    RAD_ASSERT(joinpending == false);
    RAD_ASSERT(pendconn.LiveCount() == 0);
    RAD_ASSERT(etrconn.Used() == 0);
    RAD_ASSERT(gamesessionid == SUuid::kInvalid);
    RAD_ASSERT(entrantslocked == false);
    RAD_ASSERT(ownerslot == (unsigned __int64)-1);
    RAD_ASSERT(ownerchanged == false);
    RAD_ASSERT(unreliabledata.Used() == 0);
    RAD_ASSERT(settings.LiveCount() == 0);
    RAD_ASSERT(settingsstrings.Used() == 0);
    RAD_ASSERT(onrdata.json.Valid("") == false);
    RAD_ASSERT(onrdata.owned == false);
    RAD_ASSERT(onrdata.dirty == false);
    RAD_ASSERT(etrdata.Used() == 0);
    RAD_ASSERT(registerpending || broadcaster.PeerType(SPeer::kSelf).True(kNSPeerServer));
    RAD_ASSERT(broadcaster.PeerType(SPeer::kSelf).False(kNSPeerServer));
    RAD_ASSERT(acceptslotsfn == nullptr);
    RAD_ASSERT(hostconfig == 0);
    RAD_ASSERT(updpingt == .0f);
    RAD_ASSERT(registerpending == false);
    RAD_ASSERT(maxentrants == 0);
    if (hosting) {
        broadcaster.PeerType(SPeer::kSelf).Clear(kNSPeerServer);
        if (hostconfig.False(eOfflineMode) && svrlib) {
            svrlib->Unregister();
        }
        UnregisterHostCallbacks();
        acceptslotsfn = nullptr;
        hostconfig = 0;
        updpingt = 0.0f;
        registerpending = 0;
        maxentrants = 0;
        hosting = 0;
    }
}
}
namespace NRadEngine {
extern const unsigned short kNSMatchmakerTcpPort;
}
namespace NRadEngine {
extern const unsigned short kNSMatchmakerWsPort;
}
namespace NRadEngine {
int CNSLobby::ConnectMatchmaker(CUriContainer &mmuri)
{
    STcpConnectionSettings mmconnconfig;
    mmconnconfig.portdefaults[SUriScheme::eTcp] = kNSMatchmakerTcpPort;
    mmconnconfig.portdefaults[SUriScheme::eWs] = kNSMatchmakerWsPort;
    RegisterMatchmakerCallbacks();
    CNSProvider::Broadcaster().BeginConnection(RAD_SYM("matchmaker"), (ETcpBroadcastConnectionMode)1, mmuri, mmconnconfig);
    return 0;
}
}
namespace NRadEngine {
unsigned int CNSLobby::MatchmakerHasConnection() const
{
    return CNSProvider::Broadcaster().HasConnection(RAD_SYM("matchmaker"));
}
}
namespace NRadEngine {
void CNSLobby::DisconnectMatchmaker()
{
    if (CNSProvider::HasBroadcaster()) {
        if (CNSProvider::Broadcaster().HasConnection(RAD_SYM("matchmaker"))) {
            CNSProvider::Broadcaster().EndConnection(RAD_SYM("matchmaker"));
            UnregisterMatchmakerCallbacks();
        }
    }
}
}

namespace NRadEngine {
void CNSLobby::RequestSearchSessions(unsigned __int64 version, const char *publisherlock, CSymbol64 matchtypename,
    CSymbol64 platformid, unsigned int crossplayenabled) {
    if (publisherlock == nullptr || *publisherlock == 0) {
        publisherlock = kNSDefaultPublisherLock;
    }
    const CSymbol64 lockedversion(CSymbol64::CalculateSymbolValue(MakeTStrPrintF<512>("%llX%s", version, publisherlock).Ascii(), -1, 1, static_cast<unsigned __int64>(-1), 1));
    CNSProvider::Broadcaster().Broadcast(SNSLobbyDirectoryRequestv3(lockedversion, matchtypename, platformid, crossplayenabled), 0, 0,
        RAD_SYM("matchmaker"), 1);
}
}

namespace NRadEngine {
void CNSLobby::RequestCreateSession(unsigned __int64 serverid, unsigned __int64 version, const char *publisherlock,
    CSymbol64 matchtypename, CSymbol64 platformid, const CArrayView<const SNSUserID, 0> &players,
    const CArrayView<const unsigned short, 0> &playerteams, ENSLobbyType lobbytype, unsigned int crossplayenabled, const CJson &settings) {
    if (publisherlock == nullptr || *publisherlock == 0) {
        publisherlock = kNSDefaultPublisherLock;
    }
    const CSymbol64 lockedversion(CSymbol64::CalculateSymbolValue(STempString<512>(MakeTStrPrintF<512>("%llX%s", version, publisherlock)), -1, 1, static_cast<unsigned __int64>(-1), 1));
    SNSLobbyCreateSessionRequestv6().Broadcast(CNSProvider::Broadcaster(), serverid, lockedversion, matchtypename, platformid, players, playerteams, lobbytype,
        crossplayenabled, settings);
}
void CNSLobby::RequestCreateSession(CSysNet::TIpv4Addr serverip, CSysNet::TPort serverport, unsigned __int64 version, const char *publisherlock,
    CSymbol64 matchtypename, CSymbol64 platformid, const CArrayView<const SNSUserID, 0> &players,
    const CArrayView<const unsigned short, 0> &playerteams, ENSLobbyType lobbytype, unsigned int crossplayenabled, const CJson &settings) {
    if (publisherlock == nullptr || *publisherlock == 0) {
        publisherlock = kNSDefaultPublisherLock;
    }
    const CSymbol64 lockedversion(CSymbol64::CalculateSymbolValue(STempString<512>(MakeTStrPrintF<512>("%llX%s", version, publisherlock)), -1, 1, static_cast<unsigned __int64>(-1), 1));
    SNSLobbyCreateSessionRequestv6().Broadcast(CNSProvider::Broadcaster(), serverip, serverport, lockedversion, matchtypename, platformid, players, playerteams, lobbytype,
        crossplayenabled, settings);
}
}

namespace NRadEngine {
void CNSLobby::RequestCreateSession(unsigned __int64 version, const char *publisherlock,
    CSymbol64 matchtypename, CSymbol64 platformid, const CArrayView<const SNSUserID, 0> &players,
    const CArrayView<const unsigned short, 0> &playerteams, ENSLobbyType lobbytype, unsigned int crossplayenabled, const CJson &settings) {
    if (publisherlock == nullptr || *publisherlock == 0) {
        publisherlock = kNSDefaultPublisherLock;
    }
    const CSymbol64 lockedversion(CSymbol64::CalculateSymbolValue(STempString<512>(MakeTStrPrintF<512>("%llX%s", version, publisherlock)), -1, 1, static_cast<unsigned __int64>(-1), 1));
    SNSLobbyCreateSessionRequestv6().Broadcast(CNSProvider::Broadcaster(), static_cast<unsigned __int64>(-1), lockedversion, matchtypename, platformid, players, playerteams, lobbytype,
        crossplayenabled, settings);
}
}

namespace NRadEngine {
void CNSLobby::RequestFindSession(unsigned __int64 version, const char *publisherlock, CSymbol64 matchtypename,
    CSymbol64 platformid, const CArrayView<const SNSUserID, 0> &players,
    const CArrayView<const unsigned short, 0> &playerteams, unsigned int crossplayenabled, const CJson &settings) {
    if (publisherlock == nullptr || *publisherlock == 0) {
        publisherlock = kNSDefaultPublisherLock;
    }
    const CSymbol64 lockedversion(CSymbol64::CalculateSymbolValue(STempString<512>(MakeTStrPrintF<512>("%llX%s", version, publisherlock)), -1, 1, static_cast<unsigned __int64>(-1), 1));
    SNSLobbyFindSessionRequestv5().Broadcast(CNSProvider::Broadcaster(), lockedversion, matchtypename, platformid, players, playerteams, crossplayenabled, settings);
}
}

namespace NRadEngine {
void CNSLobby::RequestJoinSession(const SUuid &lobbyid, unsigned __int64 version, const char *publisherlock,
    CSymbol64 platformid, const CArrayView<const SNSUserID, 0> &players,
    const CArrayView<const unsigned short, 0> &playerteams, unsigned int crossplayenabled) {
    if (publisherlock == nullptr || *publisherlock == 0) {
        publisherlock = kNSDefaultPublisherLock;
    }
    const CSymbol64 lockedversion(CSymbol64::CalculateSymbolValue(STempString<512>(MakeTStrPrintF<512>("%llX%s", version, publisherlock)), -1, 1, static_cast<unsigned __int64>(-1), 1));
    SNSLobbyJoinSessionRequestv5().Send(CNSProvider::Broadcaster(), lobbyid, lockedversion, platformid, players, playerteams, crossplayenabled);
}
void CNSLobby::RequestJoinSession(CSysNet::TIpv4Addr lobbyip, CSysNet::TPort lobbyport, unsigned __int64 version, const char *publisherlock,
    CSymbol64 platformid, const CArrayView<const SNSUserID, 0> &players,
    const CArrayView<const unsigned short, 0> &playerteams, unsigned int crossplayenabled) {
    if (publisherlock == nullptr || *publisherlock == 0) {
        publisherlock = kNSDefaultPublisherLock;
    }
    const CSymbol64 lockedversion(CSymbol64::CalculateSymbolValue(STempString<512>(MakeTStrPrintF<512>("%llX%s", version, publisherlock)), -1, 1, static_cast<unsigned __int64>(-1), 1));
    SNSLobbyJoinSessionRequestv5().Send(CNSProvider::Broadcaster(), lobbyip, lobbyport, lockedversion, platformid, players, playerteams, crossplayenabled);
}
}

namespace NRadEngine {
unsigned int CNSLobby::SettingsBoolean(CSymbol64 key) const {
    const SSettingsEntry *entry = settings.Resolve(static_cast<__int64>(key));
    if (entry == nullptr || entry->type != eBoolean) {
        return 0;
    }
    return entry->booleanvalue;
}
}

namespace NRadEngine {
template <>
void CTcpBroadcaster::ListenProxy<CNSLobby, SNSLobbyPlayerSessionsSuccessv3>(void *inst, const void *fn, STcpPeer peer, const void *msg, unsigned __int64 msgsize) {
    typedef SNSLobbyPlayerSessionsSuccessv3 Msg;
    if (msgsize >= sizeof(Msg)) {
        const char *extra = msgsize > sizeof(Msg) ? static_cast<const char *>(msg) + sizeof(Msg) : 0;
        STcpMsg<Msg> m = {peer, CArrayView<const SNSLobbyUserSessionv2, 0>(static_cast<const void *>(extra), (msgsize - sizeof(Msg)) / sizeof(SNSLobbyUserSessionv2))};
        (static_cast<CNSLobby *>(inst)->**static_cast<void (CNSLobby::*const *)(const STcpMsg<Msg> &)>(fn))(m);
    }
}

template <>
void CTcpBroadcaster::ListenProxy<CNSLobby, SNSLobbyPlayerSessionsFailurev3>(void *inst, const void *fn, STcpPeer peer, const void *msg, unsigned __int64 msgsize) {
    typedef SNSLobbyPlayerSessionsFailurev3 Msg;
    if (msgsize >= sizeof(Msg)) {
        const char *extra = msgsize > sizeof(Msg) ? static_cast<const char *>(msg) + sizeof(Msg) : 0;
        const Msg &item = *static_cast<const Msg *>(msg);
        STcpMsg<Msg> m = {peer, item.gamesessionuuid, item.error, SPad<7>(), CArrayView<const SNSUserID, 0>(static_cast<const void *>(extra), (msgsize - sizeof(Msg)) / sizeof(SNSUserID))};
        (static_cast<CNSLobby *>(inst)->**static_cast<void (CNSLobby::*const *)(const STcpMsg<Msg> &)>(fn))(m);
    }
}
}

namespace NRadEngine {
void CNSLobby::CancelFindingSession() {
    CNSProvider::Broadcaster().Broadcast(SNSLobbyPendingSessionCancel(), 0, 0, RAD_SYM("matchmaker"), 1);
}
}

namespace NRadEngine {
void CNSLobby::RequestJoin(const SNSLobbySessionSuccessv3 &rec, const void *recbuf, CSymbol64 platformid, const SUuid *loginids,
    const SNSUserID *userids, unsigned __int64 playercount, unsigned int crossplayenabled) {
    gamesessionid = rec.gamesessionuuid;
    localentrants.Reserve(static_cast<unsigned int>(playercount));
    for (unsigned __int64 plri = 0; plri < playercount; ++plri) {
        const unsigned int localid = localentrants.Add(SNSLobbyLocalEntrantv2{loginids[plri], userids[plri]});
        if (localid == static_cast<unsigned int>(-1)) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "NSLobby: failed to add local player data"); } while (0);
            LeaveSession();
            broadcaster.Broadcast(SNSLobbyJoinRejected(gamesessionid, ENSPlayerSessionError::eInternal), SPeer::kSelf, CBroadcaster::kReliable,
                1.0f, kEmptySymbol);
            return;
        }
    }
    localplatformid = platformid;
    localcrossplayenabled = crossplayenabled;
    RegisterClientCallbacks();
    joinpending = 1;
    const CSysNet::SAddress intsockaddr(rec.intipaddr, rec.port);
    const CSysNet::SAddress extsockaddr(rec.extipaddr, rec.port);
    SPacketEncoderConfig cfgserver;
    SPacketEncoderConfig cfgclient;
    rec.FillEncoding(cfgserver, cfgclient, recbuf);
    if (hosting) {
        hstpeer = SPeer::kSelf;
        inthstpeer = SPeer::kInvalidPeer;
        SNSLobbyHostConnected msg;
        msg.hostpeer = hstpeer;
        broadcaster.Broadcast(msg, SPeer::kSelf, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
    } else {
        hstpeer = broadcaster.Connect(extsockaddr, &cfgclient, &cfgserver);
        if (intsockaddr != extsockaddr) {
            inthstpeer = broadcaster.Connect(intsockaddr, &cfgclient, &cfgserver);
        } else {
            inthstpeer = SPeer::kInvalidPeer;
        }
    }
    SNSLobbyPlayerSessionsRequestv3().Send(CNSProvider::Broadcaster(), gamesessionid, localplatformid,
        CArrayView<const SNSUserID, 0>(userids, playercount), localcrossplayenabled);
}
}

namespace NRadEngine {
void CNSLobby::EndSession() {
    LeaveSession();
    for (SPendConn &conn : pendconn) {
        RemovePeer(SPeer(pendconn.KeyAtItem(conn)), ENSPlayerSessionError::eLobbyEnding);
    }
    pendconn.DestroyAll();
    for (SPeer peer = broadcaster.NextPeer(SPeer::kSelf); peer != SPeer::kInvalidPeer; peer = broadcaster.NextPeer(peer)) {
        if (broadcaster.PeerType(peer).True(kNSPeerClient)) {
            RemovePeer(peer, ENSPlayerSessionError::eLobbyEnding);
        }
    }
    if (hostconfig.False(eOfflineMode) && svrlib) {
        svrlib->EndSession();
    }
    pendconn.DiscardAll();
    etrconn.Reset();
    gamesessionid = SUuid::kInvalid;
    entrantslocked = 0;
    ownerslot = static_cast<unsigned __int64>(-1);
    ownerchanged = 0;
    unreliabledata.RemoveAll();
    settings.DestroyAll();
    settingsstrings.RemoveAll();
    onrdata.Reset();
    etrdata.Reset();
}
}
unsigned __int64 NRadEngine::CNSLobby::EntrantMax() const { return maxentrants; }

namespace NRadEngine {
SPeer CNSLobby::EntrantPeer(unsigned __int64 idx) const
{
    return etrconn[idx].peer;
}
}

namespace NRadEngine {
const SUuid &CNSLobby::EntrantLoginId(unsigned __int64 idx) const
{
    return etrconn[idx].loginid;
}
}

namespace NRadEngine {

unsigned __int64 CNSLobby::OccupiedSlots() const {
    unsigned __int64 occupied = 0;
    for (unsigned __int64 slot = 0; slot < etrconn.Used(); ++slot) {
        if (!SlotAvailable(slot))
            ++occupied;
    }
    return occupied;
}
}

namespace NRadEngine {
unsigned int CNSLobby::SlotAvailable(unsigned __int64 slot) const { RAD_ASSERT(hosting); return slot < etrconn.Used() ? etrconn[slot].peer == SPeer::kInvalidPeer : 0; }
}

namespace NRadEngine {
void CNSLobby::LockEntrants()
{
    if (!entrantslocked)
        broadcaster.SendLocalEvent(SNSLobbyLockEntrants());
}
}

namespace NRadEngine {
void CNSLobby::UnlockEntrants()
{
    if (entrantslocked)
        broadcaster.SendLocalEvent(SNSLobbyUnlockEntrants());
}
}

namespace NRadEngine {
void CNSLobby::RequestAddBot() {
    SUuid uuaccountid;
    SUuid botloginid;
    if (OutputError(CSysUuid::Generate(uuaccountid), "generating bot account id", NWriteLog::eError) ||
        OutputError(CSysUuid::Generate(botloginid), "generating bot login id", NWriteLog::eError)) {
        broadcaster.Broadcast(SNSLobbyAddEntrantRejectedv2(ENSPlayerSessionError::eInternal, SNSUserID()), SPeer::kSelf,
            CBroadcaster::kReliable, 1.0f, kEmptySymbol);
        return;
    }
    const SNSUserID botuserid(SNSProviderID(RAD_SYM("bot")), UserAccountID(static_cast<unsigned __int64>(uuaccountid)));
    const unsigned int localid = localentrants.Add(SNSLobbyLocalEntrantv2{botloginid, botuserid});
    if (localid == static_cast<unsigned int>(-1)) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "NSLobby: failed to add local player data"); } while (0);
        broadcaster.Broadcast(SNSLobbyAddEntrantRejectedv2(ENSPlayerSessionError::eInternal, SNSUserID()), SPeer::kSelf,
            CBroadcaster::kReliable, 1.0f, kEmptySymbol);
        return;
    }
    if (hostconfig.False(eOfflineMode)) {
        SNSLobbyPlayerSessionsRequestv3().Send(CNSProvider::Broadcaster(), gamesessionid, localplatformid,
            {&localentrants.Get(localid).userid, 1}, localcrossplayenabled);
    } else {
        if (OutputError(CSysUuid::Generate(localentrants.Get(localid).plrsessionid), "generating offline bot session id", NWriteLog::eError)) {
            broadcaster.Broadcast(SNSLobbyAddEntrantRejectedv2(ENSPlayerSessionError::eInternal, SNSUserID()), SPeer::kSelf,
                CBroadcaster::kReliable, 1.0f, kEmptySymbol);
            return;
        }
        broadcaster.SendLocalEvent(SNSLobbyAddEntrantRequestv3{localentrants.Get(localid)});
    }
}
}

namespace NRadEngine {
void CNSLobby::LeaveSession() {
    if (broadcaster.PeerType(SPeer::kSelf).True(kNSPeerClient) || joinpending) {
        broadcaster.PeerType(SPeer::kSelf).Clear(kNSPeerClient);
        UnregisterClientCallbacks();
    }
    if (hstpeer != SPeer::kInvalidPeer) {
        SNSLobbyLeft left;
        left.hostpeer = hstpeer;
        broadcaster.Broadcast(left, SPeer::kSelf, CBroadcaster::kReliable, 1.0f, kEmptySymbol);
        if (hstpeer != SPeer::kSelf) {
            broadcaster.Disconnect(hstpeer);
        }
        broadcaster.DestroyPeer(inthstpeer);
        hstpeer = SPeer::kInvalidPeer;
        inthstpeer = SPeer::kInvalidPeer;
    }
    localentrants.RemoveAll();
    localplatformid = kEmptySymbol;
    localcrossplayenabled = 0;
    joinpending = 0;
    if (!hosting) {
        gamesessionid = SUuid::kInvalid;
        entrantslocked = 0;
        ownerslot = static_cast<unsigned __int64>(-1);
        ownerchanged = 0;
        unreliabledata.RemoveAll();
        settings.DestroyAll();
        settingsstrings.RemoveAll();
        onrdata.Reset();
        etrdata.Reset();
    }
}
}

namespace NRadEngine {
unsigned int CNSLobby::InSession() const { return etrdata.Used() > 0 ? 1 : 0; }
}

const ::NRadEngine::SUuid & NRadEngine::CNSLobby::LobbyId() const { return gamesessionid; }

::NRadEngine::SPeer NRadEngine::CNSLobby::HostPeer() const { return hstpeer; }
unsigned __int64 NRadEngine::CNSLobby::EntrantSlots() const { return etrdata.Used(); }

namespace NRadEngine {
unsigned __int64 CNSLobby::EntrantCount() const
{
    unsigned __int64 count = 0;
    for (unsigned __int64 i = 0; i < etrdata.Used(); i++) {
        if (ValidEntrant(i))
            count++;
    }
    return count;
}
}

namespace NRadEngine {
unsigned int CNSLobby::ValidEntrant(unsigned __int64 slot) const {
    if (slot >= etrdata.Used()) {
        return 0;
    }
    return hosting ? etrconn[slot].joinstate == eAccepted : EntrantAccountID(slot) != UserAccountID(0);
}
}

namespace NRadEngine {
unsigned int CNSLobby::InvalidEntrant(unsigned __int64 slot) const
{
    return !ValidEntrant(slot);
}
}

namespace NRadEngine {
unsigned int CNSLobby::LocalEntrant(unsigned __int64 idx) const
{
    return idx < etrdata.Used() && etrdata[idx].owned;
}
}

namespace NRadEngine {
SNSUserID CNSLobby::EntrantUserID(unsigned __int64 slot) const
{
    return slot < etrdata.Used() ? etrdata[slot].userid : SNSUserID();
}
}

namespace NRadEngine {
UserAccountID CNSLobby::EntrantAccountID(unsigned __int64 slot) const {
    return slot < etrdata.Used() ? etrdata[slot].userid.accountid : UserAccountID(0);
}
}

namespace NRadEngine {
const char *CNSLobby::EntrantDisplayName(unsigned __int64 slot, unsigned int censored) const
{
    if (slot < etrdata.Used()) {
        if (censored)
            return etrdata[slot].sfwdisplayname.Ascii();
        return etrdata[slot].displayname.Ascii();
    }
    return "";
}
}

namespace NRadEngine {
unsigned short CNSLobby::EntrantPing(unsigned __int64 idx) const
{
    return idx < etrdata.Used() ? etrdata[idx].ping : 0;
}
}

namespace NRadEngine {
unsigned __int64 CNSLobby::EntrantSlot(SNSUserID id) const
{
    for (unsigned __int64 i = 0; i < etrdata.Used(); ++i) {
        if (etrdata[i].userid == id)
            return i;
    }
    return (unsigned __int64)-1;
}
}

namespace NRadEngine {
unsigned short CNSLobby::EntrantGenIdx(unsigned __int64 idx) const
{
    return etrdata[idx].genidx;
}
}

namespace NRadEngine {
unsigned short CNSLobby::EntrantTeamIdx(unsigned __int64 idx) const
{
    return etrdata[idx].teamidx;
}
}

namespace NRadEngine {
CSymbol64 CNSLobby::SettingsSymbol(CSymbol64 key, CSymbol64 def) const {
    const SSettingsEntry *entry = settings.Resolve(static_cast<__int64>(key));
    if (entry == nullptr || entry->type != eInt) {
        return def;
    }
    return CSymbol64(entry->intvalue);
}
}

namespace NRadEngine {
unsigned int CNSLobby::SettingsBoolean(CSymbol64 name, unsigned int defaultvalue) const {
    const SSettingsEntry *entry = settings.Resolve(name);
    if (entry && entry->type == 3)
        return entry->intvalue;
    return defaultvalue;
}
}

namespace NRadEngine {
CSymbol64 CNSLobby::OwnerSymbol(const char *path, CSymbol64 def) const
{
    return onrdata.json.Symbol(path, def, 0);
}
}

namespace NRadEngine {
int CNSLobby::OwnerInt(const char *path, int def) const
{
    return onrdata.json.Int(path, def, 0);
}
}

namespace NRadEngine {
unsigned int CNSLobby::OwnerBoolean(const char *key, unsigned int deflt) const {
    return onrdata.json.Boolean(key, deflt, 0);
}

void CNSLobby::SetOwnerBoolean(const char *key, unsigned int value) {
    if (!onrdata.json.IsBoolean(key) || onrdata.json.Boolean(key, 0, 0) != value) {
        onrdata.json.Clear(key, 0);
        onrdata.json.SetBoolean(key, value);
        onrdata.dirty = 1;
    }
}
}

namespace NRadEngine {
const CJson &CNSLobby::EntrantData(unsigned __int64 idx) const
{
    return etrdata[idx].json;
}
}

namespace NRadEngine {
CSymbol64 CNSLobby::EntrantSymbol(unsigned __int64 slot, const char *key, CSymbol64 deflt) const
{
    return slot < etrdata.Used() ? etrdata[slot].json.Symbol(key, deflt, 0) : deflt;
}
}

namespace NRadEngine {
int CNSLobby::EntrantInt(unsigned __int64 slot, const char *key, int deflt) const
{
    return slot < etrdata.Used() ? (int)etrdata[slot].json.Int(key, deflt, 0) : deflt;
}
}

namespace NRadEngine {
unsigned int CNSLobby::EntrantBoolean(unsigned __int64 slot, const char *key, unsigned int deflt) const
{
    if (slot >= etrdata.Used())
        return deflt;
    return etrdata[slot].json.Boolean(key, deflt, 0);
}
}

namespace NRadEngine {
void CNSLobby::SetOwnerSymbol(const char *key, CSymbol64 value)
{
    if (!onrdata.json.IsSymbol(key) || onrdata.json.Symbol(key, kEmptySymbol, 0) != value) {
        onrdata.json.Clear(key);
        onrdata.json.SetSymbol(key, value);
        onrdata.dirty = 1;
    }
}
}

namespace NRadEngine {
void CNSLobby::SetOwnerInt(const char *key, int value) {
    if (!onrdata.json.IsInt(key) || onrdata.json.Int(key) != value) {
        onrdata.json.Clear(key);
        onrdata.json.SetInt(key, value);
        onrdata.dirty = 1;
    }
}
}

namespace NRadEngine {
void CNSLobby::SetEntrantSymbol(unsigned __int64 slot, const char *key, CSymbol64 value) {
    SEtrData &d = etrdata[slot];
    if (!d.json.IsSymbol(key) || d.json.Symbol(key, kEmptySymbol, 0) != value) {
        d.json.Clear(key);
        d.json.SetSymbol(key, value);
        d.dirty = 1;
    }
}
}

namespace NRadEngine {
void CNSLobby::SetEntrantInt(unsigned __int64 slot, const char *key, int value) {
    SEtrData &d = etrdata[slot];
    if (!d.json.IsInt(key) || d.json.Int(key) != value) {
        d.json.Clear(key);
        d.json.SetInt(key, value);
        d.dirty = 1;
    }
}
}

namespace NRadEngine {
void CNSLobby::SetEntrantBoolean(unsigned __int64 slot, const char *key, unsigned int value) {
    SEtrData &d = etrdata[slot];
    if (!d.json.IsBoolean(key) || d.json.Boolean(key) != value) {
        d.json.Clear(key);
        d.json.SetBoolean(key, value);
        d.dirty = 1;
    }
}
}

namespace NRadEngine {
void CNSLobby::SetEntrantData(unsigned __int64 slot, const CJson &json, const char *outpath, const char *inpath) {
    SEtrData &d = etrdata[slot];
    if (json.Valid(inpath)) {
        CJsonTraversal().Traverse(d.json, json, outpath, inpath);
        d.dirty = 1;
    }
}
}

namespace NRadEngine {
void CNSLobby::SetEntrantData(unsigned __int64 slot, const CJson &json, const char *inoutpath)
{
    SetEntrantData(slot, json, inoutpath, inoutpath);
}
}
