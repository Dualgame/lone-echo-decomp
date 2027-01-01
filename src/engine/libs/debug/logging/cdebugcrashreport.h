#pragma once

namespace NRadEngine {
class CDebugCrashReport {
public:
    static void RegisterGlobalCrashHandler(const char *, const char *);
    static void SetCrashDirectory(const char *);
    static unsigned int ExceptionHandler(const char *, const char *, void *);
    static void DeferredExceptionHandler(const char *, const char *);
    static void *exceptioninfo;
    static void SetReportCrashes(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CDebugCrashReport) == 1, "sizeof NRadEngine::CDebugCrashReport");
