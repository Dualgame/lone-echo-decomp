#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netgame/cr14netdedicatedlobby.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "broadcast/cbroadcaster.h"
#include "logging/writelog.h"
#include "netservice/nslobbyevents.h"
#include "os/network/csysnet.h"
#include "engine/libs/containers/cdelegate.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/json/json.h"
#include "engine/libs/netservice/cnslobby.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetDedicatedLobby::TerminateProcessCB(const SMsg<SNSLobbyTerminateProcess> &rec) {
    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Dedicated: Terminate process received"); } while (0);
    CGlobal<CEngine>(0)->SetShouldExit(1);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetDedicatedLobby::RegistrationSuccessCB(const SMsg<SNSLobbyRegistrationSuccess> &msg)
{
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Dedicated: registered as 0x%016llX at [%s/%s:%hu]", msg->serverid,
                        CSysNet::GetIpv4String(broadcaster.Address(SPeer::kSelf).Ipv4Addr()).Ascii(), CSysNet::GetIpv4String(msg->extipaddr).Ascii(),
                        (unsigned short)broadcaster.Address(SPeer::kSelf).Port()); } while (0);
    if (status == eRegistering)
        status = eIdle;
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14NetDedicatedLobby::RegistrationFailureCB(const SMsg<SNSLobbyRegistrationFailure> &msg) {
    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Dedicated: registration failed (%s)", msg->ResultString()); } while (0);
    status = eGameFailed;
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetDedicatedLobby::SessionStartingCB(const SMsg<SNSLobbySessionStarting> &) {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Dedicated: beginning session"); } while (0);
    startsessiontimeout = 60.0f;
    status = eStartingSession;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetDedicatedLobby::SessionErrorCB(const SMsg<SNSLobbySessionError> &) {
    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Dedicated: server error creating session"); } while (0);
    status = eGameFailed;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetDedicatedLobby::RegisterEvents()
{
    broadcaster.Listen<SNSLobbyTerminateProcess>(this, &CR14NetDedicatedLobby::TerminateProcessCB);
    broadcaster.Listen<SNSLobbyRegistrationSuccess>(this, &CR14NetDedicatedLobby::RegistrationSuccessCB);
    broadcaster.Listen<SNSLobbyRegistrationFailure>(this, &CR14NetDedicatedLobby::RegistrationFailureCB);
    broadcaster.Listen<SNSLobbySessionStarting>(this, &CR14NetDedicatedLobby::SessionStartingCB);
    broadcaster.Listen<SNSLobbySessionError>(this, &CR14NetDedicatedLobby::SessionErrorCB);
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14NetDedicatedLobby::AcceptEntrantsCB(CTempTable<unsigned __int64, 0> &slots) {
    FindEntrantSlots(slots);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
namespace NR14Net { extern const unsigned __int64 kLobbyVersion; }
CR14NetDedicatedLobby::CR14NetDedicatedLobby(CR14NetGame &netgame) : CR14NetLobby(netgame), startsessiontimeout(0.0f), pad_(0)
{
    RegisterEvents();

    CJson bcastinit;
    if (OutputError(CJson::LoadFromSourceDb(bcastinit, "game/json/r14/config/netconfig_dedicated.json"), NWriteLog::eError)) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Dedicated: broadcaster config decode failed"); } while (0);
        CGlobal<CEngine>::Instance()->SetShouldExit(1);
        return;
    }
    const CJson &localcfg = netgame.Config();

    if (localcfg.IsInt("dedicated_port"))
        bcastinit.SetInt("broadcaster_init|port", localcfg.Int("dedicated_port", 0, 0));

    if (localcfg.IsInt("port_retries"))
        bcastinit.SetInt("broadcaster_init|retries", localcfg.Int("port_retries", 0, 0));

    bcastinit.EnableCache();

    if (!broadcaster.Initialize(bcastinit, RAD_SYM("broadcaster_init"))) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Dedicated: broadcaster initialization failed"); } while (0);
        CGlobal<CEngine>::Instance()->SetShouldExit(1);
        return;
    }

    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Dedicated: broadcaster initialized at %s", broadcaster.PeerDisplayName(SPeer::kSelf)); } while (0);

    if (OutputError(nslobby.LoadServerSupport("pnsradgameserver"), NWriteLog::eError)) {
        CGlobal<CEngine>::Instance()->SetShouldExit(1);
        return;
    }

    CSymbol64 region = localcfg.Symbol("server_region", kEmptySymbol, 0);
    const char *publock = localcfg.TString("publisher_lock", "", 0);
    nslobby.RequestRegistration(region, NR14Net::kLobbyVersion, publock, 15, localcfg,
                                {this, &CR14NetDedicatedLobby::AcceptEntrantsCB}, CNSLobby::eHostIsOwner);
    status = eRegistering;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetDedicatedLobby::Update(float deltatime) {
    CR14NetLobby::Update(deltatime);
    unsigned __int64 occupied = nslobby.OccupiedSlots();
    if (status == eStartingSession) {
        if (occupied == 0) {
            startsessiontimeout -= deltatime;
            if (startsessiontimeout <= 0.0f) {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Dedicated: timeout waiting for first entrant"); } while (0);
                netgame.ScheduleReturnToLobby();
            }
        } else {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Dedicated: session started"); } while (0);
            status = eInGame;
        }
    }
    if (status == eInGame && occupied == 0) netgame.ScheduleReturnToLobby();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14NetDedicatedLobby::EndLobby(unsigned int joinqueued) { CR14NetLobby::EndLobby(joinqueued); }
}
}
