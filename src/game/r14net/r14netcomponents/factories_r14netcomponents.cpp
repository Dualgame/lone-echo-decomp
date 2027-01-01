#include "engine/libs/properties/cpropertylist.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14net/r14netcomponents/factories_r14netcomponents.h"
#include "game/r14/r14components/cr14frisbeecs.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "game/r14net/r14netcomponents/cr14netpunchcs.h"
#include "game/r14net/r14netcomponents/cr14netvoipbroadcastercs.h"
#include "game/r14net/r14netcomponents/cr14netvoipreceivercs.h"
#include "game/r14net/r14netcomponents/cr14playerbroadcastercs.h"
#include "game/r14net/r14netcomponents/cr14netbotcs.h"
#include "game/r14net/r14netcomponents/cr14netleaderboarduics.h"
#include "game/r14net/r14netcomponents/cr14netspectatorcameracs.h"
#include "game/r14net/r14netcomponents/cr14netteleportgroupcs.h"
#include "engine/libs/presence/cfactoryinstaller.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14FrisbeeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NetBotCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NetLeaderboardUICS; }}
namespace NRadEngine { namespace NRadGame { class CR14NetPhysicsCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NetSpectatorCameraCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NetPunchCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NetPunchableCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NetTouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NetVoipBroadcasterCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NetVoipReceiverCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PlayerBroadcasterCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NetTeleportGroupCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RemotePlayerCS; }}
namespace NRadEngine { namespace NRadGame {
class CR14NetComponentSystemInstallers {
public:
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14FrisbeeCS,::NRadEngine::CFactory> CR14FrisbeeCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14NetBotCS,::NRadEngine::CFactory> CR14NetBotCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14NetLeaderboardUICS,::NRadEngine::CFactory> CR14NetLeaderboardUICSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14NetPhysicsCS,::NRadEngine::CFactory> CR14NetPhysicsCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14NetSpectatorCameraCS,::NRadEngine::CFactory> CR14NetSpectatorCameraCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14NetPunchCS,::NRadEngine::CFactory> CR14NetPunchCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14NetPunchableCS,::NRadEngine::CFactory> CR14NetPunchableCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14NetTouchInteractCS,::NRadEngine::CFactory> CR14NetTouchInteractCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14NetVoipBroadcasterCS,::NRadEngine::CFactory> CR14NetVoipBroadcasterCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14NetVoipReceiverCS,::NRadEngine::CFactory> CR14NetVoipReceiverCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14PlayerBroadcasterCS,::NRadEngine::CFactory> CR14PlayerBroadcasterCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14NetTeleportGroupCS,::NRadEngine::CFactory> CR14NetTeleportGroupCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14RemotePlayerCS,::NRadEngine::CFactory> CR14RemotePlayerCSfactoryinst;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetComponentSystemInstallers) == 208, "sizeof NRadEngine::NRadGame::CR14NetComponentSystemInstallers");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentSystemInstallers, CR14FrisbeeCSfactoryinst) == 0, "offsetof NRadEngine::NRadGame::CR14NetComponentSystemInstallers::CR14FrisbeeCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentSystemInstallers, CR14NetBotCSfactoryinst) == 16, "offsetof NRadEngine::NRadGame::CR14NetComponentSystemInstallers::CR14NetBotCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentSystemInstallers, CR14NetLeaderboardUICSfactoryinst) == 32, "offsetof NRadEngine::NRadGame::CR14NetComponentSystemInstallers::CR14NetLeaderboardUICSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentSystemInstallers, CR14NetPhysicsCSfactoryinst) == 48, "offsetof NRadEngine::NRadGame::CR14NetComponentSystemInstallers::CR14NetPhysicsCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentSystemInstallers, CR14NetSpectatorCameraCSfactoryinst) == 64, "offsetof NRadEngine::NRadGame::CR14NetComponentSystemInstallers::CR14NetSpectatorCameraCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentSystemInstallers, CR14NetPunchCSfactoryinst) == 80, "offsetof NRadEngine::NRadGame::CR14NetComponentSystemInstallers::CR14NetPunchCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentSystemInstallers, CR14NetPunchableCSfactoryinst) == 96, "offsetof NRadEngine::NRadGame::CR14NetComponentSystemInstallers::CR14NetPunchableCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentSystemInstallers, CR14NetTouchInteractCSfactoryinst) == 112, "offsetof NRadEngine::NRadGame::CR14NetComponentSystemInstallers::CR14NetTouchInteractCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentSystemInstallers, CR14NetVoipBroadcasterCSfactoryinst) == 128, "offsetof NRadEngine::NRadGame::CR14NetComponentSystemInstallers::CR14NetVoipBroadcasterCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentSystemInstallers, CR14NetVoipReceiverCSfactoryinst) == 144, "offsetof NRadEngine::NRadGame::CR14NetComponentSystemInstallers::CR14NetVoipReceiverCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentSystemInstallers, CR14PlayerBroadcasterCSfactoryinst) == 160, "offsetof NRadEngine::NRadGame::CR14NetComponentSystemInstallers::CR14PlayerBroadcasterCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentSystemInstallers, CR14NetTeleportGroupCSfactoryinst) == 176, "offsetof NRadEngine::NRadGame::CR14NetComponentSystemInstallers::CR14NetTeleportGroupCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentSystemInstallers, CR14RemotePlayerCSfactoryinst) == 192, "offsetof NRadEngine::NRadGame::CR14NetComponentSystemInstallers::CR14RemotePlayerCSfactoryinst");
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "game/r14net/r14netcomponents/cr14netpunchablecs.h"
#include "game/r14net/r14netcomponents/cr14nettouchinteractcs.h"
#include "game/r14net/r14netcomponents/cr14remoteplayercs.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine { namespace NRadGame {
static CR14NetComponentSystemInstallers *installers;

void CR14NetComponentSystems::InstallFactories() {
    installers = RAD_NEW(CR14NetComponentSystemInstallers)();
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetComponentSystems::UninstallFactories() {
    if (installers) {
        RAD_DELETE(installers);
        installers = nullptr;
    }
}
}}
