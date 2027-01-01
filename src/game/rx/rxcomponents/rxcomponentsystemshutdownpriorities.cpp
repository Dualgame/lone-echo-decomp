#include "engine/libs/properties/cpropertylist.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "engine/libs/components/ccomponentsystempriorities.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
namespace NRadGame {
void RxInstallComponentSystemShutdownPriorities(CComponentSystemPriorities &priorities)
{
    priorities.defaultpriority = 0;
    priorities.SetPriority(RAD_SYM("ncaCharacterAnimation"), 1);
    priorities.SetPriority(RAD_SYM("ncaAnimation"), 2);
    priorities.SetPriority(RAD_SYM("ncaModel"), 3);
    priorities.SetPriority(RAD_SYM("ncaTransform"), 4);
    priorities.SetPriority(RAD_SYM("ncaInput"), 4);
}
}
}
