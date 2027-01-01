#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CGRenderTexture; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { struct SGPixelShader; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { struct SGRenderTarget; }
namespace NRadEngine { struct SGLensFlareConstants; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class C2iVector; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CGLensFlares {
public:
    ::NRadEngine::CGRenderTexture *inputtexture = nullptr;
    ::NRadEngine::CGRenderTexture *tmptarget = nullptr;
    ::NRadEngine::CGRenderTexture *splattarget = nullptr;
    ::NRadEngine::CGRenderTexture *outputtarget = nullptr;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> fullscreentrivs;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> downsampleps;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> pentagongatherps;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> floodfillps;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> flaresplatps[16];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> hblur65;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> vblur65;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> hblur129;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> vblur5;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> hblur33;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> vblur17;
    ::NRadEngine::CGBuffer blurconstants;
    ::NRadEngine::CGBuffer splatconstants;
    ::NRadEngine::CGBuffer flareconstants;
    unsigned int initialized = 0;
    ::NRadEngine::SPad<4> padding;
    float largestreakintensity = 0.0f;
    float smallstreakintensity = 0.0f;
    float circleintensity = 0.0f;
    ::NRadEngine::C3Vector largestreakcolor;
    ::NRadEngine::C3Vector smallstreakcolor;
    ::NRadEngine::C3Vector circlecolor;
    ::NRadEngine::C2Vector largestreakspread;
    ::NRadEngine::C2Vector smallstreakspread;
    ::NRadEngine::C2Vector circlespread;
protected:
    void RenderGaussianBlur(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGPixelShader &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGRenderTarget &, float, unsigned __int64, const ::NRadEngine::SGLensFlareConstants *);
    void SplatShapes(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGRenderTarget &, const ::NRadEngine::C3Vector *, unsigned __int64, const float *, const ::NRadEngine::SGLensFlareConstants *);
    const ::NRadEngine::SGLensFlareConstants * SetLensFlareCB(::NRadEngine::SGThreadContext &, const ::NRadEngine::CGRenderTexture *, const ::NRadEngine::CGRenderTexture *, ::NRadEngine::C2Vector, ::NRadEngine::C2iVector, ::NRadEngine::C2iVector);
public:
    ~CGLensFlares() {}
    int Initialize(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    int Shutdown();
    void Render(::NRadEngine::SGThreadContext &, unsigned __int64);
    void Clear(::NRadEngine::SGThreadContext &);
};
}
static_assert(sizeof(::NRadEngine::CGLensFlares) == 1104, "sizeof NRadEngine::CGLensFlares");
static_assert(offsetof(::NRadEngine::CGLensFlares, inputtexture) == 0, "offsetof NRadEngine::CGLensFlares::inputtexture");
static_assert(offsetof(::NRadEngine::CGLensFlares, tmptarget) == 8, "offsetof NRadEngine::CGLensFlares::tmptarget");
static_assert(offsetof(::NRadEngine::CGLensFlares, splattarget) == 16, "offsetof NRadEngine::CGLensFlares::splattarget");
static_assert(offsetof(::NRadEngine::CGLensFlares, outputtarget) == 24, "offsetof NRadEngine::CGLensFlares::outputtarget");
static_assert(offsetof(::NRadEngine::CGLensFlares, fullscreentrivs) == 32, "offsetof NRadEngine::CGLensFlares::fullscreentrivs");
static_assert(offsetof(::NRadEngine::CGLensFlares, downsampleps) == 80, "offsetof NRadEngine::CGLensFlares::downsampleps");
static_assert(offsetof(::NRadEngine::CGLensFlares, pentagongatherps) == 112, "offsetof NRadEngine::CGLensFlares::pentagongatherps");
static_assert(offsetof(::NRadEngine::CGLensFlares, floodfillps) == 144, "offsetof NRadEngine::CGLensFlares::floodfillps");
static_assert(offsetof(::NRadEngine::CGLensFlares, flaresplatps) == 176, "offsetof NRadEngine::CGLensFlares::flaresplatps");
static_assert(offsetof(::NRadEngine::CGLensFlares, hblur65) == 688, "offsetof NRadEngine::CGLensFlares::hblur65");
static_assert(offsetof(::NRadEngine::CGLensFlares, vblur65) == 720, "offsetof NRadEngine::CGLensFlares::vblur65");
static_assert(offsetof(::NRadEngine::CGLensFlares, hblur129) == 752, "offsetof NRadEngine::CGLensFlares::hblur129");
static_assert(offsetof(::NRadEngine::CGLensFlares, vblur5) == 784, "offsetof NRadEngine::CGLensFlares::vblur5");
static_assert(offsetof(::NRadEngine::CGLensFlares, hblur33) == 816, "offsetof NRadEngine::CGLensFlares::hblur33");
static_assert(offsetof(::NRadEngine::CGLensFlares, vblur17) == 848, "offsetof NRadEngine::CGLensFlares::vblur17");
static_assert(offsetof(::NRadEngine::CGLensFlares, blurconstants) == 880, "offsetof NRadEngine::CGLensFlares::blurconstants");
static_assert(offsetof(::NRadEngine::CGLensFlares, splatconstants) == 928, "offsetof NRadEngine::CGLensFlares::splatconstants");
static_assert(offsetof(::NRadEngine::CGLensFlares, flareconstants) == 976, "offsetof NRadEngine::CGLensFlares::flareconstants");
static_assert(offsetof(::NRadEngine::CGLensFlares, initialized) == 1024, "offsetof NRadEngine::CGLensFlares::initialized");
static_assert(offsetof(::NRadEngine::CGLensFlares, padding) == 1028, "offsetof NRadEngine::CGLensFlares::padding");
static_assert(offsetof(::NRadEngine::CGLensFlares, largestreakintensity) == 1032, "offsetof NRadEngine::CGLensFlares::largestreakintensity");
static_assert(offsetof(::NRadEngine::CGLensFlares, smallstreakintensity) == 1036, "offsetof NRadEngine::CGLensFlares::smallstreakintensity");
static_assert(offsetof(::NRadEngine::CGLensFlares, circleintensity) == 1040, "offsetof NRadEngine::CGLensFlares::circleintensity");
static_assert(offsetof(::NRadEngine::CGLensFlares, largestreakcolor) == 1044, "offsetof NRadEngine::CGLensFlares::largestreakcolor");
static_assert(offsetof(::NRadEngine::CGLensFlares, smallstreakcolor) == 1056, "offsetof NRadEngine::CGLensFlares::smallstreakcolor");
static_assert(offsetof(::NRadEngine::CGLensFlares, circlecolor) == 1068, "offsetof NRadEngine::CGLensFlares::circlecolor");
static_assert(offsetof(::NRadEngine::CGLensFlares, largestreakspread) == 1080, "offsetof NRadEngine::CGLensFlares::largestreakspread");
static_assert(offsetof(::NRadEngine::CGLensFlares, smallstreakspread) == 1088, "offsetof NRadEngine::CGLensFlares::smallstreakspread");
static_assert(offsetof(::NRadEngine::CGLensFlares, circlespread) == 1096, "offsetof NRadEngine::CGLensFlares::circlespread");

namespace NRadEngine {
}
