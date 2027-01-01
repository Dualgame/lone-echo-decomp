#pragma once

#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/runtime/cquantizerresource.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine {
class CGFog {
public:
    ::NRadEngine::SGTextureData fdata;
    ::NRadEngine::SGTextureData g0data;
    ::NRadEngine::SGTextureData g20data;
    ::NRadEngine::CQuantizerInstance fogramp;
    ::NRadEngine::CQuantizerInstance heightfogramp;
    ::NRadEngine::SGTextureData fogramptexture;
    unsigned __int64 memsize;
    unsigned __int64 rampmemsize;
protected:
    int CreateRampTextures();
public:
    CGFog();
    int Initialize();
    int Shutdown();
    int LoadFogRamps(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void GetFogRampAssetIDs(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &);
    const ::NRadEngine::SGTexture & Texture() const;
};
}
static_assert(sizeof(::NRadEngine::CGFog) == 96, "sizeof NRadEngine::CGFog");
static_assert(offsetof(::NRadEngine::CGFog, fdata) == 0, "offsetof NRadEngine::CGFog::fdata");
static_assert(offsetof(::NRadEngine::CGFog, g0data) == 8, "offsetof NRadEngine::CGFog::g0data");
static_assert(offsetof(::NRadEngine::CGFog, g20data) == 16, "offsetof NRadEngine::CGFog::g20data");
static_assert(offsetof(::NRadEngine::CGFog, fogramp) == 24, "offsetof NRadEngine::CGFog::fogramp");
static_assert(offsetof(::NRadEngine::CGFog, heightfogramp) == 48, "offsetof NRadEngine::CGFog::heightfogramp");
static_assert(offsetof(::NRadEngine::CGFog, fogramptexture) == 72, "offsetof NRadEngine::CGFog::fogramptexture");
static_assert(offsetof(::NRadEngine::CGFog, memsize) == 80, "offsetof NRadEngine::CGFog::memsize");
static_assert(offsetof(::NRadEngine::CGFog, rampmemsize) == 88, "offsetof NRadEngine::CGFog::rampmemsize");

namespace NRadEngine { inline CGFog::CGFog() : memsize(0), rampmemsize(0) {} }

namespace NRadEngine {
inline const SGTexture &CGFog::Texture() const { return fogramptexture.Texture(); }
}
