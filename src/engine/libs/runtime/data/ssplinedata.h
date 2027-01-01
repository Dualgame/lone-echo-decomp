#pragma once
#include "numerics/c3vector.h"

#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CNurbsCurve; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine {
struct SSplineData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTable<float> knots;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> controlpoints;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> samples;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> derivatives;
    unsigned int degree;
    unsigned int form;
    SSplineData()
        : knots(CMemParmsT<unsigned __int64>(0, 0, CMemoryContext::CurrentPtr()))
        , controlpoints(CMemParmsT<unsigned __int64>(0, 0, CMemoryContext::CurrentPtr()))
        , samples(CMemParmsT<unsigned __int64>(0, 0, CMemoryContext::CurrentPtr()))
        , derivatives(CMemParmsT<unsigned __int64>(0, 0, CMemoryContext::CurrentPtr()))
        , degree(0)
        , form(0)
    {
    }
    unsigned int Open() const;
    unsigned int Closed() const;
    unsigned int Periodic() const;
    void SetupNurbsCurve(::NRadEngine::CNurbsCurve &) const;
    int Serialize(::NRadEngine::CSerializer &);
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT_TABLE(knots, "KnotVector");
        RAD_INSPECT_TABLE(controlpoints, "controlpoints");
        RAD_INSPECT_TABLE(samples, "samples");
        RAD_INSPECT_TABLE(derivatives, "derivatives");
        RAD_INSPECT(degree);
        RAD_INSPECT(form);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SSplineData) == 232, "sizeof NRadEngine::SSplineData");
static_assert(offsetof(::NRadEngine::SSplineData, knots) == 0, "offsetof NRadEngine::SSplineData::knots");
static_assert(offsetof(::NRadEngine::SSplineData, controlpoints) == 56, "offsetof NRadEngine::SSplineData::controlpoints");
static_assert(offsetof(::NRadEngine::SSplineData, samples) == 112, "offsetof NRadEngine::SSplineData::samples");
static_assert(offsetof(::NRadEngine::SSplineData, derivatives) == 168, "offsetof NRadEngine::SSplineData::derivatives");
static_assert(offsetof(::NRadEngine::SSplineData, degree) == 224, "offsetof NRadEngine::SSplineData::degree");
static_assert(offsetof(::NRadEngine::SSplineData, form) == 228, "offsetof NRadEngine::SSplineData::form");

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
