#pragma once

#include "engine/libs/gs/data/cgtexturestreamingdata.h"
#include <stddef.h>
namespace NRadEngine {
class CGTextureResourceData {
public:
    ::NRadEngine::STextureStreamData packfilelayout;
    unsigned int streamingdisabled;
    unsigned int maxwidth;
    unsigned int maxheight;
    unsigned int maxmipcount;
    unsigned int arraysize;
    unsigned int cubemap;
    unsigned int format;
    unsigned int srgb_or_tilemode;
    unsigned int createasarray;
    unsigned int volume;
};
}
static_assert(sizeof(::NRadEngine::CGTextureResourceData) == 232, "sizeof NRadEngine::CGTextureResourceData");
static_assert(offsetof(::NRadEngine::CGTextureResourceData, packfilelayout) == 0, "offsetof NRadEngine::CGTextureResourceData::packfilelayout");
static_assert(offsetof(::NRadEngine::CGTextureResourceData, streamingdisabled) == 192, "offsetof NRadEngine::CGTextureResourceData::streamingdisabled");
static_assert(offsetof(::NRadEngine::CGTextureResourceData, maxwidth) == 196, "offsetof NRadEngine::CGTextureResourceData::maxwidth");
static_assert(offsetof(::NRadEngine::CGTextureResourceData, maxheight) == 200, "offsetof NRadEngine::CGTextureResourceData::maxheight");
static_assert(offsetof(::NRadEngine::CGTextureResourceData, maxmipcount) == 204, "offsetof NRadEngine::CGTextureResourceData::maxmipcount");
static_assert(offsetof(::NRadEngine::CGTextureResourceData, arraysize) == 208, "offsetof NRadEngine::CGTextureResourceData::arraysize");
static_assert(offsetof(::NRadEngine::CGTextureResourceData, cubemap) == 212, "offsetof NRadEngine::CGTextureResourceData::cubemap");
static_assert(offsetof(::NRadEngine::CGTextureResourceData, format) == 216, "offsetof NRadEngine::CGTextureResourceData::format");
static_assert(offsetof(::NRadEngine::CGTextureResourceData, srgb_or_tilemode) == 220, "offsetof NRadEngine::CGTextureResourceData::srgb_or_tilemode");
static_assert(offsetof(::NRadEngine::CGTextureResourceData, createasarray) == 224, "offsetof NRadEngine::CGTextureResourceData::createasarray");
static_assert(offsetof(::NRadEngine::CGTextureResourceData, volume) == 228, "offsetof NRadEngine::CGTextureResourceData::volume");
