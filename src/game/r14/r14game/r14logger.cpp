#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/simd/creal4.h"
#include "containers/cfixedstring.h"
#include "containers/cfixedtable.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/io/cfile.h"
#include "engine/libs/io/cfilesp.h"
#include "engine/libs/os/csysfile.h"
#include "engine/libs/os/csysinfo.h"
#include "engine/libs/os/csystime.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "game/r14/r14game/r14logger.h"
#include "engine/libs/logging/cloggingdata.h"
#include "engine/libs/environment/cenvdata.h"
namespace NRadEngine {
extern const unsigned __int64 kEnableNetLogging;
namespace NRadGame { namespace NR14Logger {
static const char *kLoggingPath = "|r14logs|";
static const char *kFileExt = ".log";
static unsigned int kInitialized = 0;
static CFile *kLoggerFile = nullptr;
void Log(NWriteLog::ELogLevel loglevel, unsigned __int64 channel, const char *str);

void Initialize(CEngineConfig &config, const char *appname, const char *path)
{
    if (!kEnableNetLogging)
        return;
    kLoggerFile = RAD_NEW(CFile)(CFixedStringT<512>());
    CFixedStringT<256> filename;
    CSysTime::SSystemTime systime;
    CSysTime::GetSystemTimeLtz(systime);
    const unsigned __int64 tick = CSysTime::GetTick();
    filename.SPrintF("[%s]-[%u-%u-%u]_[%u-%u-%u]_%llu", appname, systime.month, systime.day, systime.year, systime.hour, systime.minute, systime.second, tick);
    CFixedStringT<512> exedir;
    CSysInfo::GetExecutableDirectory(exedir);
    CFixedStringT<512> rootdir;
    CSysInfo::FindProjectDirFromExeDir(exedir, rootdir);
    CFixedStringT<512> localdir = rootdir;
    localdir.Append(CFileSp::PathSeparator());
    localdir.Append("_local");
    CFixedStringT<512> filepath;
    filepath.SPrintF("%s/%s/%s%s", !path ? localdir.Ascii() : rootdir.Ascii(), !path ? kLoggingPath : path, filename.Ascii(), kFileExt);
    CFileSp::ResolvePathSeparator(filepath, 0);
    int e = CSysFile::EnsureParentDirsExist(filepath.Ascii());
    do {
        if (e != 0) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to create directory for file '%s' for the network logger", filepath.Ascii());
            } while (0);
            do {
                if (e != 0)
                    ProxyHandleError(e);
            } while (0);
            return;
        } else {
            do {
                if (e != 0)
                    ProxyHandleError(e);
            } while (0);
        }
    } while (0);
    e = kLoggerFile->Open(filepath, 6);
    do {
        if (e != 0) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to open '%s' for the network logger", filepath.Ascii());
            } while (0);
            do {
                if (e != 0)
                    ProxyHandleError(e);
            } while (0);
            return;
        } else {
            do {
                if (e != 0)
                    ProxyHandleError(e);
            } while (0);
        }
    } while (0);
    SLogCallback callback;
    callback.callback = &Log;
    config.logcallbacks.Grow(callback);
    kInitialized = 1;
}
}}
}

namespace NRadEngine { namespace NRadGame {
namespace NR14Logger {
void Shutdown() {
    if (kInitialized) {
        CEnvData<CLoggingData, 0> logger;
        if (CEnvData<CLoggingData, 0>::Instance())
            logger->RemoveCallback(&Log, 0);
        if (kLoggerFile)
            RAD_CHECK_NOBREAK(kLoggerFile->Close());
    }
    RAD_DELETE(kLoggerFile);
    kLoggerFile = nullptr;
    kInitialized = 0;
}
}
}}

namespace NRadEngine { namespace NRadGame { namespace NR14Logger {
void Log(NWriteLog::ELogLevel loglevel, unsigned __int64 channel, const char *str)
{
    if (!kInitialized || !kEnableNetLogging)
        return;
    CSysTime::SSystemTime systime;
    CSysTime::GetSystemTimeLtz(systime);
    CFixedStringT<4096> tmp;
    tmp.SPrintF("[%u-%u-%u] [%u:%u:%u]: %s", systime.month, systime.day, systime.year, systime.hour, systime.minute, systime.second, str);
    int e = kLoggerFile->Write(tmp.Length(), tmp.Ascii());
    do {
        if (e != 0) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to write to the network logger file - shutting down");
            } while (0);
            if (kLoggerFile) {
                RAD_CHECK_NOBREAK(kLoggerFile->Close());
                RAD_DELETE(kLoggerFile);
                kLoggerFile = nullptr;
                kInitialized = 0;
            }
            do {
                if (e != 0)
                    ProxyHandleError(e);
            } while (0);
            return;
        } else {
            do {
                if (e != 0)
                    ProxyHandleError(e);
            } while (0);
        }
    } while (0);
    e = kLoggerFile->Write(1, "\n");
    do {
        if (e != 0) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to write to the network logger file - shutting down");
            } while (0);
            if (kLoggerFile) {
                RAD_CHECK_NOBREAK(kLoggerFile->Close());
                RAD_DELETE(kLoggerFile);
                kLoggerFile = nullptr;
                kInitialized = 0;
            }
            do {
                if (e != 0)
                    ProxyHandleError(e);
            } while (0);
            return;
        } else {
            do {
                if (e != 0)
                    ProxyHandleError(e);
            } while (0);
        }
    } while (0);
}
}}}

namespace NRadEngine { extern const unsigned __int64 kNetLoggingLevel; }
namespace NRadEngine { namespace NRadGame {
unsigned __int64 NR14Logger::LoggingLevel() { return kNetLoggingLevel; }
}}
