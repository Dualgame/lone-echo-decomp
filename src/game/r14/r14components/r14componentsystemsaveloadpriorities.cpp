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
namespace NRadEngine { namespace NRadGame {
void R14InstallComponentSystemSaveLoadPriorities(CComponentSystemPriorities &priorities) {
    priorities.SetDefaultPriority(0);
    priorities.SetPriority(RAD_SYM("ncaTransform"), 1);
    priorities.SetPriority(RAD_SYM("ncaPhysics"), 2);
    priorities.SetPriority(RAD_SYM("R14SocketPlug"), 3);
    priorities.SetPriority(RAD_SYM("R14TouchInteract"), 4);
    priorities.SetPriority(RAD_SYM("R14PlayerNav"), 10);
    priorities.SetPriority(RAD_SYM("R14Spaceball"), 10);
    priorities.SetPriority(RAD_SYM("R14BioSpore"), 10);
    priorities.SetPriority(RAD_SYM("R14FutureCuttable"), 10);
    priorities.SetPriority(RAD_SYM("ncaScript"), 100);
}
}}
