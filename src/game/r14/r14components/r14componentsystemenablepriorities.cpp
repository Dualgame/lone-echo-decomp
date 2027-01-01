#include "engine/libs/properties/cpropertylist.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/components/ccomponentsystempriorities.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "game/r14/r14components/cr14biosporecs.h"
#include "game/r14/r14components/cr14biosporespawnercs.h"
#include "game/r14/r14components/cr14futurecuttablecs.h"
namespace NRadEngine { namespace NRadGame {
void R14InstallComponentSystemEnablePriorities(CComponentSystemPriorities &priorities) {
    priorities.SetDefaultPriority(0);
    priorities.SetPriority(CR14PlayerNavCS::Identity_(), 10);
    priorities.SetPriority(CR14BioSporeCS::Identity_(), 10);
    priorities.SetPriority(CR14FutureCuttableCS::Identity_(), 10);
}
}}
