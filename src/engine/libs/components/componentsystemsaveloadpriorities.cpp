#include "engine/libs/components/ccomponentsystempriorities.h"
namespace NRadEngine {
void InstallComponentSystemSaveLoadPriorities(CComponentSystemPriorities &priorities)
{
    priorities.defaultpriority = 0;
    priorities.SetPriority(RAD_SYM("ncaTransform"), 1);
    priorities.SetPriority(RAD_SYM("ncaPhysics"), 2);
    priorities.SetPriority(RAD_SYM("ncaScript"), 100);
}
}
