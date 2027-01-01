#pragma once

#include "engine/libs/containers/cfixedstring.h"
namespace NRadEngine { class CString; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CSysOS {
public:
protected:
    static void SysExit(int);
public:
    static void Init();
    static void Shutdown();
    static void InitDbgSymbolLookups();
    static void RefreshDbgSymbolModules();
    static void SoftReset(const char *, const char *);
    static void HardExit(int);
    static void Exit(int);
    static void OnExit(void (*)());
    static void RemoveOnExitFunc(void (*)());
    static unsigned int Execute(const char *, const char *, unsigned int);
    static unsigned int ExecuteAndWait(const char *, const char *, unsigned int);
    static int ExecuteAndRedirect(const char *, const char *, const char *, ::NRadEngine::CString &, unsigned int &, unsigned int (*)(const ::NRadEngine::CString &, float));
    static unsigned int OpenFile(const char *);
    static unsigned int OpenFolder(const char *);
    static int ResolveFilePath(const char *, ::NRadEngine::CString &);
    static int ResolveFilePath(const char *, ::NRadEngine::CFixedStringT<512> &);
    static int System(const char *);
    static void GetOSErrorMessage(::NRadEngine::CFixedStringT<128> &, int);
    static ::NRadEngine::CSymbol64 GetOSErrorMessage(int);
    static void GetLastOSErrorMessage(::NRadEngine::CFixedStringT<128> &);
    static int GetLastOSError();
    static void CurrentCallstack(::NRadEngine::CFixedStringT<2048> &, unsigned __int64, unsigned __int64, const char *);
    static void CurrentCallstack(::NRadEngine::CFixedStringT<1024> &, unsigned __int64, unsigned __int64, const char *);
    static void CurrentCallstack(::NRadEngine::CFixedStringT<512> &, unsigned __int64, unsigned __int64, const char *);
    static void CurrentCallstack(::NRadEngine::CFixedStringT<128> &, unsigned __int64, unsigned __int64, const char *);
    static void CurrentCallstack(::NRadEngine::CString &, unsigned __int64, unsigned __int64, const char *);
    static void PrintCallstack(unsigned __int64);
    static void TempFileDirectory(::NRadEngine::CFixedStringT<512> &);
};
}
static_assert(sizeof(::NRadEngine::CSysOS) == 1, "sizeof NRadEngine::CSysOS");
