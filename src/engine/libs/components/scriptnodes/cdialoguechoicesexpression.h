#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CdialoguechoicesExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CFixedStringT<64> reply1;
        ::NRadEngine::CFixedStringT<64> reply2;
        ::NRadEngine::CFixedStringT<64> reply3;
        ::NRadEngine::CFixedStringT<64> reply4;
        ::NRadEngine::CFixedStringT<64> reply5;
        ::NRadEngine::CSymbol64 replyid1;
        ::NRadEngine::CSymbol64 replyid2;
        ::NRadEngine::CSymbol64 replyid3;
        ::NRadEngine::CSymbol64 replyid4;
        ::NRadEngine::CSymbol64 replyid5;
        float replytime1;
        float replytime2;
        float replytime3;
        float replytime4;
        float replytime5;
        float replytotaltime1;
        float replytotaltime2;
        float replytotaltime3;
        float replytotaltime4;
        float replytotaltime5;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::CdialoguechoicesExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CdialoguechoicesExpression) == 1, "sizeof NRadEngine::CdialoguechoicesExpression");
static_assert(sizeof(::NRadEngine::CdialoguechoicesExpression::SOutput) == 400, "sizeof NRadEngine::CdialoguechoicesExpression::SOutput");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, reply1) == 0, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::reply1");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, reply2) == 64, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::reply2");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, reply3) == 128, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::reply3");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, reply4) == 192, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::reply4");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, reply5) == 256, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::reply5");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, replyid1) == 320, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::replyid1");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, replyid2) == 328, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::replyid2");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, replyid3) == 336, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::replyid3");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, replyid4) == 344, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::replyid4");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, replyid5) == 352, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::replyid5");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, replytime1) == 360, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::replytime1");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, replytime2) == 364, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::replytime2");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, replytime3) == 368, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::replytime3");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, replytime4) == 372, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::replytime4");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, replytime5) == 376, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::replytime5");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, replytotaltime1) == 380, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::replytotaltime1");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, replytotaltime2) == 384, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::replytotaltime2");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, replytotaltime3) == 388, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::replytotaltime3");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, replytotaltime4) == 392, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::replytotaltime4");
static_assert(offsetof(::NRadEngine::CdialoguechoicesExpression::SOutput, replytotaltime5) == 396, "offsetof NRadEngine::CdialoguechoicesExpression::SOutput::replytotaltime5");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CdialoguechoicesExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(reply1);
    RAD_INSPECT(reply2);
    RAD_INSPECT(reply3);
    RAD_INSPECT(reply4);
    RAD_INSPECT(reply5);
    RAD_INSPECT(replyid1);
    RAD_INSPECT(replyid2);
    RAD_INSPECT(replyid3);
    RAD_INSPECT(replyid4);
    RAD_INSPECT(replyid5);
    RAD_INSPECT(replytime1);
    RAD_INSPECT(replytime2);
    RAD_INSPECT(replytime3);
    RAD_INSPECT(replytime4);
    RAD_INSPECT(replytime5);
    RAD_INSPECT(replytotaltime1);
    RAD_INSPECT(replytotaltime2);
    RAD_INSPECT(replytotaltime3);
    RAD_INSPECT(replytotaltime4);
    RAD_INSPECT(replytotaltime5);
    return 0;
}
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CdialoguechoicesExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}
