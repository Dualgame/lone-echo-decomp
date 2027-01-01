#include "engine/libs/essentials/inspect.h"
#include "essentials/cmemorycontext.h"
#include "threading/cspinlock.h"
#include "threading/cspinlocker.h"
#include <windows.h>
#include <stdio.h>

namespace NRadEngine { namespace NWriteLog {
void DefaultLogTarget(ELogLevel loglevel, unsigned __int64 channel, const char *str)
{
    static __declspec(align(64)) CSpinLock spinlock;
    static unsigned short defaultcolor = 0;
    static unsigned short debugcolor = 0;
    static unsigned short warningcolor = 0;
    static unsigned short errorcolor = 0;
    CSpinLocker l_(spinlock, 0, 1);
    switch (loglevel) {
    case eError:
        OutputDebugStringA("[ERROR] ");
        break;
    case eWarning:
        OutputDebugStringA("[WARNING] ");
        break;
    case eDebug:
        OutputDebugStringA("[DEBUG] ");
        break;
    }
    OutputDebugStringA(str);
    if (channel != 1000)
        OutputDebugStringA("\n");
    if (!CMemoryContext::ContextUnsafe())
        return;
    if (errorcolor == 0) {
        HANDLE outhandle = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_SCREEN_BUFFER_INFO info;
        unsigned int errcode = GetConsoleScreenBufferInfo(outhandle, &info);
        if (outhandle && errcode) {
            const unsigned short bc = info.wAttributes & 0xf0;
            errorcolor = bc | 0xc;
            warningcolor = bc | 0xe;
            debugcolor = bc | 2;
            defaultcolor = info.wAttributes & 0xff;
        }
    }
    unsigned short color = 0;
    switch (loglevel) {
    case eError:
        color = errorcolor;
        break;
    case eWarning:
        color = warningcolor;
        break;
    case eDebug:
        color = debugcolor;
        break;
    }
    if (color)
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    if (channel != 1000) {
        const char *format = "%s\n";
        switch (loglevel) {
        case eError:
            format = "[ERROR] %s\n";
            break;
        case eWarning:
            format = "[WARNING] %s\n";
            break;
        case eDebug:
            format = "[DEBUG] %s\n";
            break;
        }
        printf(format, str);
    } else {
        printf("%s", str);
    }
    if (color)
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), defaultcolor);
    fflush(stdout);
}
}}
