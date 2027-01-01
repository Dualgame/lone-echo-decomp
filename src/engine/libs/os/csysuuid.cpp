#include "essentials/cmemory.h"
#include "os/csysstring.h"
#include "os/csysuuid.h"

namespace NRadEngine {

const SUuid SUuid::kInvalid(0);

void SUuid::ToString(char *str, unsigned __int64 size, const char *format) const {
    CSysString::SNPrintF(str, size, format, data1, data2, data3,
                         data4[0], data4[1], data4[2], data4[3],
                         data4[4], data4[5], data4[6], data4[7]);
}

void SUuid::FromString(const char *str, const char *format) {
    CSysString::SScanF(str, format, &data1, &data2, &data3,
                       &data4[0], &data4[1], &data4[2], &data4[3],
                       &data4[4], &data4[5], &data4[6], &data4[7]);
}

}

namespace NRadEngine {
const char * const CUuidString::kFormat = "%08X-%04hX-%04hX-%02hhX%02hhX-%02hhX%02hhX%02hhX%02hhX%02hhX%02hhX";
}

namespace NRadEngine {
const char * const CUuidString::kInvalid = "00000000-0000-0000-0000-000000000000";
}
