#pragma once

#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cstringtable.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CMainArgs {
public:
    ::NRadEngine::CStringTable argvector;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned __int64> symbolmap;
protected:
    void Append(const char *, unsigned __int64, unsigned int);
public:
    CMainArgs();
    CMainArgs(unsigned __int64, const char * *);
    CMainArgs(const char *);
    ~CMainArgs();
    void Cleanup();
    unsigned __int64 NumArgs() const;
    const char * Arg(unsigned __int64) const;
    const char * operator[](unsigned __int64) const;
    unsigned __int64 FindArg(::NRadEngine::CSymbol64) const;
    unsigned __int64 FindArg(const char *) const;
    unsigned int ArgValid(::NRadEngine::CSymbol64) const;
    unsigned int ArgValid(const char *, const char *) const;
    unsigned int ArgValid(const char *) const;
    unsigned int FlagSet(::NRadEngine::CSymbol64) const;
    unsigned int FlagSet(const char *, const char *) const;
    unsigned int FlagSet(const char *) const;
    int ArgAsReal(unsigned __int64, float &) const;
    int ArgAsInt32(unsigned __int64, int &) const;
    int ArgAsUInt32(unsigned __int64, unsigned int &) const;
    int ArgAsInt64(unsigned __int64, __int64 &) const;
    int ArgAsUInt64(unsigned __int64, unsigned __int64 &) const;
    int ArgAsFlag(unsigned __int64, unsigned int &) const;
    int ArgAsSymbol(unsigned __int64, ::NRadEngine::CSymbol64 &) const;
    unsigned __int64 GetNumParameters(::NRadEngine::CSymbol64) const;
    unsigned __int64 GetNumParameters(const char *) const;
    int GetParameter(::NRadEngine::CSymbol64, const char * &, unsigned __int64) const;
    int GetParameter(const char *, const char * &, unsigned __int64) const;
    int GetParameterAsReal(::NRadEngine::CSymbol64, float &, unsigned __int64) const;
    int GetParameterAsReal(const char *, float &, unsigned __int64) const;
    int GetParameterAsInt32(::NRadEngine::CSymbol64, int &, unsigned __int64) const;
    int GetParameterAsInt32(const char *, int &, unsigned __int64) const;
    int GetParameterAsUInt32(::NRadEngine::CSymbol64, unsigned int &, unsigned __int64) const;
    int GetParameterAsUInt32(const char *, unsigned int &, unsigned __int64) const;
    int GetParameterAsInt64(::NRadEngine::CSymbol64, __int64 &, unsigned __int64) const;
    int GetParameterAsInt64(const char *, __int64 &, unsigned __int64) const;
    int GetParameterAsUInt64(::NRadEngine::CSymbol64, unsigned __int64 &, unsigned __int64) const;
    int GetParameterAsUInt64(const char *, unsigned __int64 &, unsigned __int64) const;
    int GetParameterAsFlag(::NRadEngine::CSymbol64, unsigned int &, unsigned __int64) const;
    int GetParameterAsFlag(const char *, unsigned int &, unsigned __int64) const;
    int GetParameterAsSymbol(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    int GetParameterAsSymbol(const char *, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    void Set(unsigned __int64, const char * *);
    void Set(const char *);
};
}
static_assert(sizeof(::NRadEngine::CMainArgs) == 184, "sizeof NRadEngine::CMainArgs");
static_assert(offsetof(::NRadEngine::CMainArgs, argvector) == 0, "offsetof NRadEngine::CMainArgs::argvector");
static_assert(offsetof(::NRadEngine::CMainArgs, symbolmap) == 120, "offsetof NRadEngine::CMainArgs::symbolmap");

namespace NRadEngine {
inline unsigned int IsArgDelimiter(char c) { return c == '-' || c == '\x96' || c == '+'; }
inline unsigned int CMainArgs::ArgValid(CSymbol64 arg) const { return FindArg(arg) != (unsigned __int64)-1; }
inline unsigned int CMainArgs::ArgValid(const char *arg) const {
    while (IsArgDelimiter(*arg))
        ++arg;
    return ArgValid(CSymbol64(CSymbol64::CalculateSymbolValue(arg, kEmptySymbol, 0, (unsigned __int64)-1, 1)));
}
}

#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/essentials/cmemorycontext.h"
inline NRadEngine::CMainArgs::CMainArgs(const char *argv) : symbolmap(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())) { Set(argv); }

inline unsigned __int64 NRadEngine::CMainArgs::NumArgs() const { return argvector.Used(); }

inline NRadEngine::CMainArgs::~CMainArgs()
{
    Cleanup();
}
