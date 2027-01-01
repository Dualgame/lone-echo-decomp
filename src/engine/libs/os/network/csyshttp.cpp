#include "os/csysstring.h"
#include "resource/cresource.h"
#include "resource/cresourceinstance.h"
#include "runtime/cpassthroughresource.h"
#include "animation/cskeletonresource.h"
#include "gs/cgtexturestreamingresource.h"
#include "gs/cgstandaloneshader.h"
#include "gs/cgfseffectsresource.h"
#include "gs/cgmeshlistresource.h"
#include "gs/cgvisibilityresource.h"
#include "engine/libs/simd/intrin_x86.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "engine/libs/io/serializers.h"
#include "animation/canimsetresource.h"
#include "runtime/cquantizerresource.h"
#include "archive/carchiveresource.h"
#include "containers/cmemparms.h"
#include "containers/cstring.h"
#include "essentials/csymbol64.h"
#include "os/network/csyshttp.h"
#include "essentials/cmemorycontext.h"
#include "containers/cflags.h"
#include "containers/ctable.h"

namespace NRadEngine {

}
namespace NRadEngine {
unsigned int CSysHttp::ParseFieldLine(const char *line, unsigned __int64 linelen, CSymbol64 &key, CString &value) {
    const unsigned __int64 sepidx = CSysString::IndexOf(line, linelen, ':', 1, 0);
    const unsigned __int64 valueidx = sepidx + 1;
    if (sepidx < 1 || sepidx >= linelen || valueidx >= linelen) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Http Error: unable to parse field line \"%.*s\"", (int)linelen, line); } while (0);
        return 0;
    }
    key = CString(line, line + sepidx, 0, CMemParmsT<unsigned __int64>()).StripWhitespace().ToSymbol(1, 0);
    value = CString(line + valueidx, line + linelen, 0, CMemParmsT<unsigned __int64>()).StripWhitespace();
    return 1;
}
}
namespace NRadEngine {

}

namespace NRadEngine {
const unsigned short CSysHttp::kAutoPort = 0;
const unsigned __int64 CSysHttp::kInvalidConnHandle = 0;
void * const CSysHttp::kInvalidReqHandle = nullptr;
}

#include "engine/libs/os/network/csyshttp.h"
namespace NRadEngine {
const char *CSysHttp::kRequestMethodStrings[] = { "GET", "POST", "PUT" };
}
