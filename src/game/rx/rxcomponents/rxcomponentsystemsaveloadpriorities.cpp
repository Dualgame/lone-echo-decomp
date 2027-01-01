#include "engine/libs/properties/cpropertylist.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "engine/libs/components/ccomponentsystempriorities.h"
namespace NRadEngine { namespace NRadGame {
void RxInstallComponentSystemSaveLoadPriorities(CComponentSystemPriorities &priorities) {
    priorities.SetDefaultPriority(0);
    priorities.SetPriority(RAD_SYM("ncaTransform"), 1);
    priorities.SetPriority(RAD_SYM("ncaPhysics"), 2);
    priorities.SetPriority(RAD_SYM("ncaScript"), 100);
}
}}
