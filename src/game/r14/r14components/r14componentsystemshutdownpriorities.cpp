#include "engine/libs/components/ccomponentsystempriorities.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
void R14InstallComponentSystemShutdownPriorities(CComponentSystemPriorities &priorities) {
    priorities.defaultpriority = 10;
    priorities.SetPriority(RAD_SYM("ncaScript"), 9);
    priorities.SetPriority(RAD_SYM("ncaCharacterAnimation"), 11);
    priorities.SetPriority(RAD_SYM("ncaAnimation"), 12);
    priorities.SetPriority(RAD_SYM("ncaModel"), 13);
    priorities.SetPriority(RAD_SYM("ncaInput"), 14);
    priorities.SetPriority(RAD_SYM("ncaTransform"), 14);
}
}}
