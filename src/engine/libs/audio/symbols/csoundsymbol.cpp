#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/audio/symbols/csoundsymbolenvdata.h"
#include "engine/libs/environment/cenvdata.h"
namespace NRadEngine {
unsigned int CSoundSymbol::CalculateSymbolValue(const char *str) {
    CEnvData<CSoundSymbolEnvirnoment, 0> env;
    return *str ? env->Compute(str) : 0;
}
const char *CSoundSymbol::String() const {
    if (!CEnvData<CSoundSymbolEnvirnoment, 0>::Instance()) return nullptr;
    return CEnvData<CSoundSymbolEnvirnoment, 0>::Instance()->Resolve(value);
}
}
#include "engine/libs/essentials/inspect.h"
