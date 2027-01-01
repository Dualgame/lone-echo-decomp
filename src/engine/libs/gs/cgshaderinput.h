#pragma once

#include "engine/libs/gs/cgtexture.h"
#include <stddef.h>
namespace NRadEngine { struct SShaderInputData; }
namespace NRadEngine { class CGTexture; }
namespace NRadEngine {
class CGShaderInput {
public:
    ::NRadEngine::CGTexture texture;
    const ::NRadEngine::SShaderInputData * sdata;
    CGShaderInput();
    int Initialize(const ::NRadEngine::SShaderInputData *);
    int Shutdown();
    const ::NRadEngine::SShaderInputData & Data() const;
    ::NRadEngine::CGTexture & Texture();
    const ::NRadEngine::CGTexture & Texture() const;
};
}
static_assert(sizeof(::NRadEngine::CGShaderInput) == 32, "sizeof NRadEngine::CGShaderInput");
static_assert(offsetof(::NRadEngine::CGShaderInput, texture) == 0, "offsetof NRadEngine::CGShaderInput::texture");
static_assert(offsetof(::NRadEngine::CGShaderInput, sdata) == 24, "offsetof NRadEngine::CGShaderInput::sdata");

inline const ::NRadEngine::SShaderInputData & NRadEngine::CGShaderInput::Data() const { return *sdata; }
inline ::NRadEngine::CGTexture & NRadEngine::CGShaderInput::Texture() { return texture; }
inline const ::NRadEngine::CGTexture & NRadEngine::CGShaderInput::Texture() const { return texture; }

namespace NRadEngine {
inline CGShaderInput::CGShaderInput() : sdata(0) {}
}
