#include "engine/libs/essentials/inspect.h"
#include "engine/libs/dyndata/cdynfixed.h"
namespace NRadEngine {
CSymbol64 StandIn_cdyndataroot() { return CDynFixed::ClassName(); }
}
