#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "containers/cstring.h"
#include "error/errormacros.h"
#include "essentials/csymbol.h"
#include "essentials/csymbol64.h"
#include "containers/ctable.h"
#include "containers/cfixedstring.h"
#include "essentials/padding.h"
#include "essentials/cmemorycontext.h"
#include "essentials/cmemory.h"
#include "os/csysstring.h"
#include "numerics/cmath.h"
#include "containers/cflags.h"
#include "containers/csimplekeytable.h"
#include "containers/cmap.h"
#include "containers/cstringtable.h"
#include "error/cerrordb.h"
#include "containers/cmainargs.h"

#if RAD_MAINARGS_ARGINFO
#define RAD_SRC "d:/projects_rad15/rad/dev/src/engine/libs/containers/cmainargs.cpp"
#define MAINARGS_LINE(n) ((n) + 20)
#else
#define RAD_SRC "d:/projects_root/rad/dev/src/engine/libs/containers/cmainargs.cpp"
#define MAINARGS_LINE(n) (n)
#endif

namespace NRadEngine {

#if RAD_MAINARGS_ARGINFO
CSymbol64 CMainArgs::Append(const char *str, unsigned __int64 len, unsigned int isarg, CSymbol64 lastarg) {
    CFixedStringT<2048> fs(str, str + len);
    if (isarg) {
        while (IsArgDelimiter(*str) && *str) {
            ++str;
            --len;
        }
        CFixedStringT<2048> argname(str, str + len);
        CSymbol64 argsym = TmpSym(argname.data);
        unsigned __int64 index;
        if (!arglookup.FindKey(argsym, index)) {
            SArgInfo info;
            info.stringidx = (unsigned int)argvector.Grow(fs.data);
            info.numparams = 0;
            arglookup.AddKeyAtIndex(argsym, info, index);
        }
        return argsym;
    }
    unsigned __int64 index;
    if (arglookup.FindKey(lastarg, index)) {
        SArgInfo &info = arglookup.GetKey(index)->value;
        ++info.numparams;
        unsigned int pos = info.numparams + info.stringidx;
        argvector.Insert(pos, fs.data);
        unsigned __int64 count = arglookup.Used();
        for (unsigned __int64 i = 0; i < count; ++i) {
            if (arglookup.GetKey(i)->value.stringidx >= pos)
                ++arglookup.GetKey(i)->value.stringidx;
        }
    } else
        argvector.Grow(fs.data);
    return lastarg;
}
#else
}
namespace NRadEngine {
void CMainArgs::Append(const char *str, unsigned __int64 len, unsigned int isarg) {
    CFixedStringT<2048> arg(str, str + len);
    const unsigned __int64 index = argvector.Grow(arg.Ascii());
    if (isarg) {
        while (IsArgDelimiter(*str) && *str) {
            ++str;
            --len;
        }
        const CSymbol64 symbol(CSymbol64::CalculateSymbolValue(CString(str, str + len, 0, CMemParmsT<unsigned __int64>()).Ascii(), kEmptySymbol, 0, -1, 1));
        symbolmap.AddKey(symbol, index);
    }
}
}
namespace NRadEngine {
#endif

void CMainArgs::Cleanup() {
#if RAD_MAINARGS_ARGINFO
    arglookup.Reset();
#else
    symbolmap.Reset();
#endif
    argvector.Reset();
}

const char *CMainArgs::Arg(unsigned __int64 index) const { RAD_ASSERT(argvector.Used() > index);
    return argvector.GetEntry(index);
}

unsigned __int64 CMainArgs::FindArg(CSymbol64 symbl) const {
#if RAD_MAINARGS_ARGINFO
    unsigned __int64 argindex = arglookup.FindKey(symbl);
    if (argindex == (unsigned __int64)-1)
        return (unsigned __int64)-1;
    return arglookup.GetKey(argindex)->value.stringidx;
#else
    unsigned __int64 argindex = symbolmap.FindKey(symbl);
    if (argindex == (unsigned __int64)-1)
        return (unsigned __int64)-1;
    return symbolmap.GetEntry(argindex)->value;
#endif
}

#if RAD_MAINARGS_ARGINFO
unsigned __int64 CMainArgs::GetNumParameters(CSymbol64 symbl) const {
    unsigned __int64 argindex = arglookup.FindKey(symbl);
    if (argindex == (unsigned __int64)-1)
        return (unsigned __int64)-1;
    return arglookup.GetKey(argindex)->value.numparams;
}
#else
unsigned __int64 CMainArgs::GetNumParameters(CSymbol64 symbl) const {
    unsigned __int64 argindex = FindArg(symbl);
    if (argindex == (unsigned __int64)-1)
        return (unsigned __int64)-1;
    ++argindex;
    unsigned __int64 paramcount = 0;
    for (; argvector.Used() > argindex; ++paramcount) {
        const char *ptr = Arg(argindex++);
        if (IsArgDelimiter(ptr[0]) && !(ptr[1] >= '0' && ptr[1] <= '9'))
            break;
    }
    return paramcount;
}
#endif

unsigned __int64 CMainArgs::GetNumParameters(const char *str) const {
    while (IsArgDelimiter(*str))
        ++str;
    return GetNumParameters(CSymbol64(CSymbol64::CalculateSymbolValue(str, kEmptySymbol, 0, (unsigned __int64)-1, 1)));
}

__forceinline int CMainArgs::GetParameter(CSymbol64 symbl, const char *&param, unsigned __int64 index) const {
    unsigned __int64 argindex = FindArg(symbl);
    if (argindex == (unsigned __int64)-1)
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/containers/cmainargs.cpp", 246, RAD_SYM("MainArgs: Argument not found.")));
    if (argvector.Used() <= argindex + 1 + index || index + 1 > GetNumParameters(symbl))
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/containers/cmainargs.cpp", 252, RAD_SYM("MainArgs: parameter index greater than parameter count")));
    param = argvector.GetEntry(argindex + 1 + index);
    return 0;
}

int CMainArgs::GetParameter(const char *str, const char *&param, unsigned __int64 index) const {
    while (IsArgDelimiter(*str))
        ++str;
    int (CMainArgs::*fn)(CSymbol64, const char *&, unsigned __int64) const = &CMainArgs::GetParameter;
    return (this->*fn)(CSymbol64(CSymbol64::CalculateSymbolValue(str, kEmptySymbol, 0, (unsigned __int64)-1, 1)), param, index);
}

int CMainArgs::GetParameterAsReal(CSymbol64 symbl, float &value, unsigned __int64 index) const {
    const char *param = nullptr;
    RAD_CHECK(GetParameter(symbl, param, index));
    value = CSysString::ToReal(param);
    return 0;
}

int CMainArgs::GetParameterAsReal(const char *str, float &value, unsigned __int64 index) const {
    if (!str)
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/containers/cmainargs.cpp", 280, RAD_SYM("MainArgs: Argument passed is null")));
    while (IsArgDelimiter(*str))
        ++str;
    return GetParameterAsReal(CSymbol64(CSymbol64::CalculateSymbolValue(str, kEmptySymbol, 0, (unsigned __int64)-1, 1)), value, index);
}

int CMainArgs::GetParameterAsUInt32(CSymbol64 symbl, unsigned int &value, unsigned __int64 index) const {
    const char *param = nullptr;
    RAD_CHECK(GetParameter(symbl, param, index));
    value = CSysString::ToUInt32(param, 10);
    return 0;
}

int CMainArgs::GetParameterAsUInt32(const char *str, unsigned int &value, unsigned __int64 index) const {
    if (!str)
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/containers/cmainargs.cpp", 326, RAD_SYM("MainArgs: Argument passed is null")));
    while (IsArgDelimiter(*str))
        ++str;
    return GetParameterAsUInt32(CSymbol64(CSymbol64::CalculateSymbolValue(str, kEmptySymbol, 0, (unsigned __int64)-1, 1)), value, index);
}

int CMainArgs::GetParameterAsUInt64(CSymbol64 symbl, unsigned __int64 &value, unsigned __int64 index) const {
    const char *param = nullptr;
    RAD_CHECK(GetParameter(symbl, param, index));
    value = CSysString::ToUInt64(param, 10);
    return 0;
}

int CMainArgs::GetParameterAsUInt64(const char *str, unsigned __int64 &value, unsigned __int64 index) const {
    if (!str)
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/containers/cmainargs.cpp", 372, RAD_SYM("MainArgs: Argument passed is null")));
    while (IsArgDelimiter(*str))
        ++str;
    return GetParameterAsUInt64(CSymbol64(CSymbol64::CalculateSymbolValue(str, kEmptySymbol, 0, (unsigned __int64)-1, 1)), value, index);
}

}
namespace NRadEngine {
void CMainArgs::Set(const char *cmdline) {
    if (cmdline) {
#if RAD_MAINARGS_ARGINFO
        CSymbol64 lastarg(-1);
#endif
        const char *endptr = cmdline;
        while (*endptr) {
            while (*endptr > 0 && *endptr <= ' ')
                ++endptr;
            if (!*endptr)
                break;
            const char *startptr = endptr;
            unsigned int isarg = 0;
            if (IsArgDelimiter(*endptr) && !(endptr[1] >= '0' && endptr[1] <= '9'))
                isarg = 1;
            char endchar = 0;
            if (*endptr == '"' || *endptr == '[') {
                endchar = (*endptr == '"') ? '"' : ']';
                startptr = ++endptr;
                while (*endptr != endchar && *endptr)
                    ++endptr;
            } else {
                while (*endptr != ' ' && *endptr)
                    ++endptr;
            }
#if RAD_MAINARGS_ARGINFO
            lastarg = Append(startptr, endptr - startptr, isarg, lastarg);
#else
            Append(startptr, endptr - startptr, isarg);
#endif
            if (endchar && *endptr == endchar)
                ++endptr;
        }
#if RAD_MAINARGS_ARGINFO
        arglookup.Sort();
#else
        symbolmap.Prepare();
#endif
    }
}
}
namespace NRadEngine {

#if RAD_MAINARGS_ARGINFO
#endif

}
