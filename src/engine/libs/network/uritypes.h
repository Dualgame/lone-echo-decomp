#pragma once

namespace NRadEngine {
struct SUriScheme {
public:
    enum EValues : unsigned short { eUndefined = 0, eTcp = 1, eTls = 2, eWs = 3, eWss = 4, eHttp = 5, eHttps = 6, N = 7 };
    static const unsigned short kPortDefaults[];
    static const char * const kNames[];
};
}
static_assert(sizeof(::NRadEngine::SUriScheme) == 1, "sizeof NRadEngine::SUriScheme");
