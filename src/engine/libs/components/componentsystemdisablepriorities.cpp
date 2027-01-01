#include "engine/libs/components/ccomponentsystempriorities.h"
namespace NRadEngine {
void InstallComponentSystemDisablePriorities(CComponentSystemPriorities &priorities)
{
    priorities.defaultpriority = 0;
}
}
