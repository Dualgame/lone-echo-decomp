#include <time.h>
#include <sstream>
#include <iomanip>
#include "os/csystime.h"
#include "engine/libs/essentials/inspect.h"
#include "essentials/cmemory.h"
#include "essentials/safecast.h"

namespace NRadEngine {
__int64 CSysTime::FileTimeToUnixTime(__int64 filetime)
{
    return (filetime - 116444736000000000) / 10000000;
}
}

namespace NRadEngine {

unsigned __int64 CSysTime::tick_cur;
unsigned __int64 CSysTime::tick_min;

unsigned int CSysTime::SystemTimeFromString(SSystemTime &systime, const char *str, const char *fmt)
{
    tm when;
    CMemory::Zero(&when, sizeof(when));
    std::istringstream ss(str);
    ss >> std::get_time(&when, fmt);
    if (ss.fail())
        return 0;

    systime.year = uint16_(when.tm_year + 1900);
    systime.month = uint16_(when.tm_mon + 1);
    systime.day = uint16_(when.tm_mday);
    systime.hour = uint16_(when.tm_hour);
    systime.minute = uint16_(when.tm_min);
    systime.second = uint16_(when.tm_sec);
    return 1;
}

__int64 CSysTime::UnixTimeFromStringUtc(const char *str, const char *fmt)
{
    SSystemTime systime;
    SystemTimeFromString(systime, str, fmt);
    return UnixTimeFromSystemTimeUtc(systime);
}

}

namespace NRadEngine {
unsigned __int64 CSysTime::frame_cur;
unsigned __int64 CSysTime::frame_acc;
unsigned __int64 CSysTime::frametime_cur;
unsigned __int64 CSysTime::frametime_min;
unsigned __int64 CSysTime::frametime_max;
unsigned __int64 CSysTime::frametime_acc;
float CSysTime::fps;
}
