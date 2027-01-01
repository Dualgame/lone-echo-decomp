#include "engine/libs/properties/cpropertylist.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "engine/libs/components/ccomponentsystempriorities.h"
namespace NRadEngine { namespace NRadGame {
void RxInstallComponentSystemDisablePriorities(CComponentSystemPriorities &priorities) { priorities.SetDefaultPriority(0); }
}}
