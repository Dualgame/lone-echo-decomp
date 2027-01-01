#pragma once

#include <stddef.h>
namespace NRadEngine {
struct DDSCaps {
public:
    unsigned int caps;
    unsigned int caps2;
    unsigned int caps3;
    unsigned int unused;
};
}
static_assert(sizeof(::NRadEngine::DDSCaps) == 16, "sizeof NRadEngine::DDSCaps");
static_assert(offsetof(::NRadEngine::DDSCaps, caps) == 0, "offsetof NRadEngine::DDSCaps::caps");
static_assert(offsetof(::NRadEngine::DDSCaps, caps2) == 4, "offsetof NRadEngine::DDSCaps::caps2");
static_assert(offsetof(::NRadEngine::DDSCaps, caps3) == 8, "offsetof NRadEngine::DDSCaps::caps3");
static_assert(offsetof(::NRadEngine::DDSCaps, unused) == 12, "offsetof NRadEngine::DDSCaps::unused");
namespace NRadEngine {
struct DDPixelFormat {
public:
    unsigned int size;
    unsigned int flags;
    unsigned int fourcc;
    unsigned int rgbbitcount;
    unsigned int rbitmask;
    unsigned int gbitmask;
    unsigned int bbitmask;
    unsigned int abitmask;
};
}
static_assert(sizeof(::NRadEngine::DDPixelFormat) == 32, "sizeof NRadEngine::DDPixelFormat");
static_assert(offsetof(::NRadEngine::DDPixelFormat, size) == 0, "offsetof NRadEngine::DDPixelFormat::size");
static_assert(offsetof(::NRadEngine::DDPixelFormat, flags) == 4, "offsetof NRadEngine::DDPixelFormat::flags");
static_assert(offsetof(::NRadEngine::DDPixelFormat, fourcc) == 8, "offsetof NRadEngine::DDPixelFormat::fourcc");
static_assert(offsetof(::NRadEngine::DDPixelFormat, rgbbitcount) == 12, "offsetof NRadEngine::DDPixelFormat::rgbbitcount");
static_assert(offsetof(::NRadEngine::DDPixelFormat, rbitmask) == 16, "offsetof NRadEngine::DDPixelFormat::rbitmask");
static_assert(offsetof(::NRadEngine::DDPixelFormat, gbitmask) == 20, "offsetof NRadEngine::DDPixelFormat::gbitmask");
static_assert(offsetof(::NRadEngine::DDPixelFormat, bbitmask) == 24, "offsetof NRadEngine::DDPixelFormat::bbitmask");
static_assert(offsetof(::NRadEngine::DDPixelFormat, abitmask) == 28, "offsetof NRadEngine::DDPixelFormat::abitmask");
namespace NRadEngine {
struct DDSSurface {
public:
    unsigned int size;
    unsigned int flags;
    unsigned int height;
    unsigned int width;
    unsigned int pitchorsize;
    unsigned int depth;
    unsigned int mipcount;
    unsigned int unused[11];
    ::NRadEngine::DDPixelFormat pixelfmt;
    ::NRadEngine::DDSCaps caps;
    unsigned int unused2;
};
}
static_assert(sizeof(::NRadEngine::DDSSurface) == 124, "sizeof NRadEngine::DDSSurface");
static_assert(offsetof(::NRadEngine::DDSSurface, size) == 0, "offsetof NRadEngine::DDSSurface::size");
static_assert(offsetof(::NRadEngine::DDSSurface, flags) == 4, "offsetof NRadEngine::DDSSurface::flags");
static_assert(offsetof(::NRadEngine::DDSSurface, height) == 8, "offsetof NRadEngine::DDSSurface::height");
static_assert(offsetof(::NRadEngine::DDSSurface, width) == 12, "offsetof NRadEngine::DDSSurface::width");
static_assert(offsetof(::NRadEngine::DDSSurface, pitchorsize) == 16, "offsetof NRadEngine::DDSSurface::pitchorsize");
static_assert(offsetof(::NRadEngine::DDSSurface, depth) == 20, "offsetof NRadEngine::DDSSurface::depth");
static_assert(offsetof(::NRadEngine::DDSSurface, mipcount) == 24, "offsetof NRadEngine::DDSSurface::mipcount");
static_assert(offsetof(::NRadEngine::DDSSurface, unused) == 28, "offsetof NRadEngine::DDSSurface::unused");
static_assert(offsetof(::NRadEngine::DDSSurface, pixelfmt) == 72, "offsetof NRadEngine::DDSSurface::pixelfmt");
static_assert(offsetof(::NRadEngine::DDSSurface, caps) == 104, "offsetof NRadEngine::DDSSurface::caps");
static_assert(offsetof(::NRadEngine::DDSSurface, unused2) == 120, "offsetof NRadEngine::DDSSurface::unused2");
namespace NRadEngine {
struct DDSHeaderDXT10 {
public:
    unsigned int dxgiformat;
    unsigned int resourcedimension;
    unsigned int miscflag;
    unsigned int arraysize;
    unsigned int reserved;
};
}
static_assert(sizeof(::NRadEngine::DDSHeaderDXT10) == 20, "sizeof NRadEngine::DDSHeaderDXT10");
static_assert(offsetof(::NRadEngine::DDSHeaderDXT10, dxgiformat) == 0, "offsetof NRadEngine::DDSHeaderDXT10::dxgiformat");
static_assert(offsetof(::NRadEngine::DDSHeaderDXT10, resourcedimension) == 4, "offsetof NRadEngine::DDSHeaderDXT10::resourcedimension");
static_assert(offsetof(::NRadEngine::DDSHeaderDXT10, miscflag) == 8, "offsetof NRadEngine::DDSHeaderDXT10::miscflag");
static_assert(offsetof(::NRadEngine::DDSHeaderDXT10, arraysize) == 12, "offsetof NRadEngine::DDSHeaderDXT10::arraysize");
static_assert(offsetof(::NRadEngine::DDSHeaderDXT10, reserved) == 16, "offsetof NRadEngine::DDSHeaderDXT10::reserved");
