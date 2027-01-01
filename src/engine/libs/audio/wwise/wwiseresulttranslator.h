#pragma once

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include <AK/SoundEngine/Common/AkTypes.h>
namespace NRadEngine {
int TranslateWwiseResult(const char *, AKRESULT, const char *, unsigned int);

inline unsigned int OutputWwiseError(AKRESULT result) {
    if (result == AK_Success)
        return 0;
    return OutputError(TranslateWwiseResult("Wwise error", result, RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\audio/wwise/wwiseresulttranslator.h", 38), NWriteLog::eError);
}
}
#define RAD_CHECK_WWISE(expr, file, line) \
    do { \
        AKRESULT result = (expr); \
        if (result != AK_Success) \
            return ::NRadEngine::TranslateWwiseResult(#expr, result, file, line); \
    } while (0)
