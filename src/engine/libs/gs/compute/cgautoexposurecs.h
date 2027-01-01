#pragma once

#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
static ::NRadEngine::CSymbol64 kExposureBuffer = RAD_SYM("k_exposure_buffer");
}

#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgrendertexture.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/numerics/halfvectors.h"
#include <stddef.h>
namespace NRadEngine { class CGRenderTexture; }
namespace NRadEngine { class CGDepthBuffer; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
class CGAutoExposureCS {
public:
    struct SGExposureSphere {
    public:
        ::NRadEngine::C3HVector position;
        ::NRadEngine::CHalf radius;
        ::NRadEngine::CHalf falloff;
        ::NRadEngine::CHalf intensity;
    };
public:
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> reduction;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> reductioninitial;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> reductioninitialspheres;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> reductioninitialspheresmsaa;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> reductionfinal;
    ::NRadEngine::CFixedTable<::NRadEngine::CGRenderTexture,4> reductiontargets;
    ::NRadEngine::CGRenderTexture * inputrt;
    ::NRadEngine::CGDepthBuffer * depthbuffer;
    ::NRadEngine::CGBuffer constantbuffer;
    ::NRadEngine::CGBuffer exposuresamplebuffer;
    ::NRadEngine::CGBuffer exposurebuffer;
    ::NRadEngine::CGBuffer adaptedluminancebuffer;
    unsigned __int64 currframe[4];
    ::NRadEngine::CGBuffer exposurespherebuffer;
    ::NRadEngine::CFixedTable<::NRadEngine::CGAutoExposureCS::SGExposureSphere,256> exposurespheres;
protected:
    int CreateReductionTargets();
    int ShutdownReductionTargets();
public:
    CGAutoExposureCS() : inputrt(nullptr), depthbuffer(nullptr), currframe() {}
    ~CGAutoExposureCS()
    {
    }
    int Initialize();
    int Shutdown();
    void Render(unsigned __int64, ::NRadEngine::SGThreadContext &);
    int BeforeResize();
    int OnResize();
    void AddExposureSphere(const ::NRadEngine::C3Vector &, float, float);
};
}
static_assert(sizeof(::NRadEngine::CGAutoExposureCS::SGExposureSphere) == 12, "sizeof ::NRadEngine::CGAutoExposureCS::SGExposureSphere");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS::SGExposureSphere, position) == 0, "offsetof ::NRadEngine::CGAutoExposureCS::SGExposureSphere::position");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS::SGExposureSphere, radius) == 6, "offsetof ::NRadEngine::CGAutoExposureCS::SGExposureSphere::radius");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS::SGExposureSphere, falloff) == 8, "offsetof ::NRadEngine::CGAutoExposureCS::SGExposureSphere::falloff");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS::SGExposureSphere, intensity) == 10, "offsetof ::NRadEngine::CGAutoExposureCS::SGExposureSphere::intensity");
static_assert(sizeof(::NRadEngine::CGAutoExposureCS) == 5136, "sizeof NRadEngine::CGAutoExposureCS");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS, reduction) == 0, "offsetof NRadEngine::CGAutoExposureCS::reduction");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS, reductioninitial) == 32, "offsetof NRadEngine::CGAutoExposureCS::reductioninitial");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS, reductioninitialspheres) == 64, "offsetof NRadEngine::CGAutoExposureCS::reductioninitialspheres");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS, reductioninitialspheresmsaa) == 96, "offsetof NRadEngine::CGAutoExposureCS::reductioninitialspheresmsaa");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS, reductionfinal) == 128, "offsetof NRadEngine::CGAutoExposureCS::reductionfinal");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS, reductiontargets) == 160, "offsetof NRadEngine::CGAutoExposureCS::reductiontargets");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS, inputrt) == 1768, "offsetof NRadEngine::CGAutoExposureCS::inputrt");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS, depthbuffer) == 1776, "offsetof NRadEngine::CGAutoExposureCS::depthbuffer");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS, constantbuffer) == 1784, "offsetof NRadEngine::CGAutoExposureCS::constantbuffer");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS, exposuresamplebuffer) == 1832, "offsetof NRadEngine::CGAutoExposureCS::exposuresamplebuffer");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS, exposurebuffer) == 1880, "offsetof NRadEngine::CGAutoExposureCS::exposurebuffer");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS, adaptedluminancebuffer) == 1928, "offsetof NRadEngine::CGAutoExposureCS::adaptedluminancebuffer");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS, currframe) == 1976, "offsetof NRadEngine::CGAutoExposureCS::currframe");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS, exposurespherebuffer) == 2008, "offsetof NRadEngine::CGAutoExposureCS::exposurespherebuffer");
static_assert(offsetof(::NRadEngine::CGAutoExposureCS, exposurespheres) == 2056, "offsetof NRadEngine::CGAutoExposureCS::exposurespheres");

namespace NRadEngine {
}

namespace NRadEngine {
}
