#include "engine/libs/components/ccomponentsystempriorities.h"
namespace NRadEngine {
void InstallComponentSystemShutdownPriorities(CComponentSystemPriorities &priorities) {
    priorities.defaultpriority = 0;
    priorities.SetPriority(RAD_SYM("ncaCharacterAnimation"), 1);
    priorities.SetPriority(RAD_SYM("ncaAnimation"), 2);
    priorities.SetPriority(RAD_SYM("ncaModel"), 3);
    priorities.SetPriority(RAD_SYM("ncaTransform"), 4);
    priorities.SetPriority(RAD_SYM("ncaInput"), 4);
}
}
