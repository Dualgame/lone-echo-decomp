#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgdrawdataset.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { struct SReflectionProbeMetaData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGReflectionProbeResource; }
namespace NRadEngine { class CGReflectionProbeToolData; }
namespace NRadEngine { struct SGProbeResources; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { struct SGProbeBoundingBox; }
namespace NRadEngine { struct SGTextureData; }
#ifndef RAD_SGPROBEBOUNDINGBOX_DEFINED
#define RAD_SGPROBEBOUNDINGBOX_DEFINED
namespace NRadEngine {
struct SGProbeBoundingBox {
public:
    ::NRadEngine::C33Matrix rotation;
    ::NRadEngine::C3Vector probepos;
    ::NRadEngine::C3Vector min;
    ::NRadEngine::C3Vector max;
    ::NRadEngine::C4Vector normalizations[5];
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
#endif
static_assert(sizeof(::NRadEngine::SGProbeBoundingBox) == 152, "sizeof NRadEngine::SGProbeBoundingBox");
static_assert(offsetof(::NRadEngine::SGProbeBoundingBox, rotation) == 0, "offsetof NRadEngine::SGProbeBoundingBox::rotation");
static_assert(offsetof(::NRadEngine::SGProbeBoundingBox, probepos) == 36, "offsetof NRadEngine::SGProbeBoundingBox::probepos");
static_assert(offsetof(::NRadEngine::SGProbeBoundingBox, min) == 48, "offsetof NRadEngine::SGProbeBoundingBox::min");
static_assert(offsetof(::NRadEngine::SGProbeBoundingBox, max) == 60, "offsetof NRadEngine::SGProbeBoundingBox::max");
static_assert(offsetof(::NRadEngine::SGProbeBoundingBox, normalizations) == 72, "offsetof NRadEngine::SGProbeBoundingBox::normalizations");
namespace NRadEngine {
class CGReflectionProbes {
public:
    static const ::NRadEngine::CSymbol64 kReflectionProbeCubemapName;
    const ::NRadEngine::SReflectionProbeMetaData * data;
    ::NRadEngine::SGTextureData cubemaps;
    ::NRadEngine::CGBuffer boundingboxes;
    ::NRadEngine::SGProbeResources proberesources;
    unsigned int attached;
    unsigned int padding;
protected:
    void InitCommon(const ::NRadEngine::SReflectionProbeMetaData &, unsigned int);
public:
    CGReflectionProbes();
    ~CGReflectionProbes();
    int Initialize(const ::NRadEngine::CGReflectionProbeResource *);
    int Initialize(const ::NRadEngine::CGReflectionProbeToolData &);
    int Shutdown();
    const ::NRadEngine::SGProbeResources * GetReflectionProbe(const ::NRadEngine::CSphere &, unsigned int, unsigned __int64 &, float &) const;
    const ::NRadEngine::SGProbeResources * GetReflectionProbe(const void *, unsigned __int64, unsigned __int64, const ::NRadEngine::C44Matrix &, const ::NRadEngine::CSphere &, unsigned __int64 &, float &) const;
    void UpdateProbeTransforms(const ::NRadEngine::C44Matrix &);
    const ::NRadEngine::SGProbeBoundingBox & ProbeBox(unsigned __int64) const;
    const ::NRadEngine::CTable<::NRadEngine::SGProbeBoundingBox> & ProbeBoxes() const;
    const ::NRadEngine::SGProbeResources * ProbeResources() const;
    static const ::NRadEngine::SGProbeResources * GetDefaultProbeBinding(unsigned __int64 &);
    static int InitCubemaps(const ::NRadEngine::SReflectionProbeMetaData &, char *, char *, ::NRadEngine::SGTextureData &);
};
}
static_assert(sizeof(::NRadEngine::CGReflectionProbes) == 88, "sizeof NRadEngine::CGReflectionProbes");
static_assert(offsetof(::NRadEngine::CGReflectionProbes, data) == 0, "offsetof NRadEngine::CGReflectionProbes::data");
static_assert(offsetof(::NRadEngine::CGReflectionProbes, cubemaps) == 8, "offsetof NRadEngine::CGReflectionProbes::cubemaps");
static_assert(offsetof(::NRadEngine::CGReflectionProbes, boundingboxes) == 16, "offsetof NRadEngine::CGReflectionProbes::boundingboxes");
static_assert(offsetof(::NRadEngine::CGReflectionProbes, proberesources) == 64, "offsetof NRadEngine::CGReflectionProbes::proberesources");
static_assert(offsetof(::NRadEngine::CGReflectionProbes, attached) == 80, "offsetof NRadEngine::CGReflectionProbes::attached");
static_assert(offsetof(::NRadEngine::CGReflectionProbes, padding) == 84, "offsetof NRadEngine::CGReflectionProbes::padding");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SGProbeBoundingBox::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(rotation);
    RAD_INSPECT(probepos);
    RAD_INSPECT(min);
    RAD_INSPECT(max);
    RAD_INSPECT(normalizations);
    return 0;
}
}

inline const ::NRadEngine::SGProbeResources * NRadEngine::CGReflectionProbes::ProbeResources() const
{
    if (data) {
        return &proberesources;
    } else {
        unsigned __int64 probeidx;
        return GetDefaultProbeBinding(probeidx);
    }
}
