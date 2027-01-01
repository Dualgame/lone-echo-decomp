#include "essentials/cmemorycontext.h"
#include "essentials/cmemory.h"
#include <new>
#include "essentials/csymbol64.h"
#include "containers/cmemparms.h"
#include "containers/cstack.h"
#include "essentials/padding.h"
#include "essentials/callocator.h"
#include "error/cerrmsg.h"
#include "json/cjsoninspectorread.h"
#include "containers/cstring.h"

#define RAD_SRC RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/json/cjsoninspectorread.cpp"

namespace NRadEngine {

int CJsonInspectorRead::Failure(const char *format, ...) const
{
    va_list args;
    va_start(args, format);
    CString msg((CMemParmsT<unsigned __int64>()));
    msg.VSPrintF(format, args);

    msg += "\n\nPath: ";
    msg += path.Ascii();

    return CErrMsg::CreateAndAddError(RAD_SRC, 29, RAD_SYM("RAD:DATA ERROR"), "%s", msg.Ascii());
}

}
