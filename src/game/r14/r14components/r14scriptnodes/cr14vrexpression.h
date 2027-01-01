#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine {
class CR14VRExpression {
public:
    struct SOutput {
    public:
        bool applicationvisible;
        bool wearingheadset;
        bool headsetconnected;
        ::NRadEngine::SPad<1> pad_;
        unsigned int trackercount;
        ::NRadEngine::C3Vector lpos;
        ::NRadEngine::CQuaternion lori;
        ::NRadEngine::C3Vector rpos;
        ::NRadEngine::CQuaternion rori;
        template <class T0> int Inspect(T0 &);
    };
    void operator()(::NRadEngine::CR14VRExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CR14VRExpression) == 1, "sizeof NRadEngine::CR14VRExpression");
static_assert(sizeof(::NRadEngine::CR14VRExpression::SOutput) == 64, "sizeof NRadEngine::CR14VRExpression::SOutput");
static_assert(offsetof(::NRadEngine::CR14VRExpression::SOutput, applicationvisible) == 0, "offsetof NRadEngine::CR14VRExpression::SOutput::applicationvisible");
static_assert(offsetof(::NRadEngine::CR14VRExpression::SOutput, wearingheadset) == 1, "offsetof NRadEngine::CR14VRExpression::SOutput::wearingheadset");
static_assert(offsetof(::NRadEngine::CR14VRExpression::SOutput, headsetconnected) == 2, "offsetof NRadEngine::CR14VRExpression::SOutput::headsetconnected");
static_assert(offsetof(::NRadEngine::CR14VRExpression::SOutput, pad_) == 3, "offsetof NRadEngine::CR14VRExpression::SOutput::pad_");
static_assert(offsetof(::NRadEngine::CR14VRExpression::SOutput, trackercount) == 4, "offsetof NRadEngine::CR14VRExpression::SOutput::trackercount");
static_assert(offsetof(::NRadEngine::CR14VRExpression::SOutput, lpos) == 8, "offsetof NRadEngine::CR14VRExpression::SOutput::lpos");
static_assert(offsetof(::NRadEngine::CR14VRExpression::SOutput, lori) == 20, "offsetof NRadEngine::CR14VRExpression::SOutput::lori");
static_assert(offsetof(::NRadEngine::CR14VRExpression::SOutput, rpos) == 36, "offsetof NRadEngine::CR14VRExpression::SOutput::rpos");
static_assert(offsetof(::NRadEngine::CR14VRExpression::SOutput, rori) == 48, "offsetof NRadEngine::CR14VRExpression::SOutput::rori");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CR14VRExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}

namespace NRadEngine {
template <class I> int CR14VRExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(applicationvisible);
    RAD_INSPECT(wearingheadset);
    RAD_INSPECT(headsetconnected);
    RAD_INSPECT(trackercount);
    RAD_INSPECT(lpos);
    RAD_INSPECT(lori);
    RAD_INSPECT(rpos);
    RAD_INSPECT(rori);
    return 0;
}
}
