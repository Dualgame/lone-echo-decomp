#include "os/csysuuid.h"
#include "error/cerrmsg.h"
#include "essentials/cmemory.h"
#include <windows.h>
#include "essentials/csymbol64.h"

namespace NRadEngine {
int CSysUuid::Generate(SUuid &uuid)
{
    HRESULT hr = CoCreateGuid((_GUID *)&uuid);
    if (hr != 0)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/os/csysuuid_win_xb1.cpp", 36, RAD_SYM("RAD:CODE ERROR"), "CoCreateGuid failed: %d", hr);
    return 0;
}
}
