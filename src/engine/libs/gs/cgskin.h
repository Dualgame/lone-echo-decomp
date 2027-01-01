#pragma once

#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine {
class CGSkin {
public:
    ::NRadEngine::SGTextureData diffusescatterdata;
    ::NRadEngine::SGTextureData shscatterdata;
    unsigned __int64 memsize;
    CGSkin();
    void Initialize();
    void Shutdown();
    const ::NRadEngine::SGTexture & DiffuseScatterMap() const;
    const ::NRadEngine::SGTexture & SHScatterMap() const;
};
}
static_assert(sizeof(::NRadEngine::CGSkin) == 24, "sizeof NRadEngine::CGSkin");
static_assert(offsetof(::NRadEngine::CGSkin, diffusescatterdata) == 0, "offsetof NRadEngine::CGSkin::diffusescatterdata");
static_assert(offsetof(::NRadEngine::CGSkin, shscatterdata) == 8, "offsetof NRadEngine::CGSkin::shscatterdata");
static_assert(offsetof(::NRadEngine::CGSkin, memsize) == 16, "offsetof NRadEngine::CGSkin::memsize");

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CGSkin::CGSkin() : memsize(0) {}

inline const ::NRadEngine::SGTexture & NRadEngine::CGSkin::DiffuseScatterMap() const { return diffusescatterdata.Texture(); }
