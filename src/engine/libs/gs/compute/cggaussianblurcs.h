#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cggpulabel.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include <stddef.h>
namespace NRadEngine { class CGRenderTexture; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine {
class CGGaussianBlurCS {
public:
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> horizontal;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> vertical;
    ::NRadEngine::CGRenderTexture *inputrt = nullptr;
    ::NRadEngine::CGRenderTexture *temprt = nullptr;
    ::NRadEngine::CGRenderTexture *outputrt = nullptr;
    ::NRadEngine::CGBuffer constantbuffer;
    ::NRadEngine::CFixedStringT<256> name;
    ::NRadEngine::CGGPULabel label;
    int Initialize(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const char *);
    int Shutdown();
    static void CalcGaussianWeights(float, float *, unsigned __int64);
    void Render(::NRadEngine::CGSComputeContext &, ::NRadEngine::SGThreadContext &, unsigned __int64, unsigned __int64);
    void Sync(::NRadEngine::SGThreadContext &);
};
}
static_assert(sizeof(::NRadEngine::CGGaussianBlurCS) == 408, "sizeof NRadEngine::CGGaussianBlurCS");
static_assert(offsetof(::NRadEngine::CGGaussianBlurCS, horizontal) == 0, "offsetof NRadEngine::CGGaussianBlurCS::horizontal");
static_assert(offsetof(::NRadEngine::CGGaussianBlurCS, vertical) == 32, "offsetof NRadEngine::CGGaussianBlurCS::vertical");
static_assert(offsetof(::NRadEngine::CGGaussianBlurCS, inputrt) == 64, "offsetof NRadEngine::CGGaussianBlurCS::inputrt");
static_assert(offsetof(::NRadEngine::CGGaussianBlurCS, temprt) == 72, "offsetof NRadEngine::CGGaussianBlurCS::temprt");
static_assert(offsetof(::NRadEngine::CGGaussianBlurCS, outputrt) == 80, "offsetof NRadEngine::CGGaussianBlurCS::outputrt");
static_assert(offsetof(::NRadEngine::CGGaussianBlurCS, constantbuffer) == 88, "offsetof NRadEngine::CGGaussianBlurCS::constantbuffer");
static_assert(offsetof(::NRadEngine::CGGaussianBlurCS, name) == 136, "offsetof NRadEngine::CGGaussianBlurCS::name");
static_assert(offsetof(::NRadEngine::CGGaussianBlurCS, label) == 392, "offsetof NRadEngine::CGGaussianBlurCS::label");
