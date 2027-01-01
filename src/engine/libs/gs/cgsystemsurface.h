#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { enum ETextureFormat : int; }
namespace NRadEngine { enum ETileMode : int; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class CGRenderTarget; }
namespace NRadEngine { struct SGRenderTarget; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
class CGSystemSurface {
public:
    ::NRadEngine::SGReadbackTexture2D texture;
    unsigned int width;
    unsigned int height;
    unsigned int pitch;
    ::NRadEngine::ETextureFormat format;
    ::NRadEngine::ETileMode tileformat;
    ::NRadEngine::SPad<4> padding;
    CGSystemSurface();
    ~CGSystemSurface();
    int Initialize(unsigned __int64, unsigned __int64, ::NRadEngine::ETextureFormat, ::NRadEngine::ETileMode, const char *);
    int Destroy();
    int Resize(unsigned __int64, unsigned __int64);
    void Copy(::NRadEngine::SGThreadContext &, ::NRadEngine::CGRenderTarget *);
    void Copy(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGRenderTarget &);
    unsigned int SaveBitmap(::NRadEngine::CStream &);
    unsigned int SaveBitmap(const ::NRadEngine::CFixedStringT<512> &);
    unsigned int SaveTga(::NRadEngine::CStream &);
    unsigned int SaveTga(const ::NRadEngine::CFixedStringT<512> &);
    unsigned int SaveRaw(::NRadEngine::CStream &);
    unsigned int SaveRaw(const ::NRadEngine::CFixedStringT<512> &);
    unsigned int SaveExr(::NRadEngine::CStream &);
    unsigned int SavePng(::NRadEngine::CStream &);
    void *Lock();
    void Unlock();
    unsigned int Valid() const;
    unsigned __int64 Width() const;
    unsigned __int64 Height() const;
    unsigned __int64 Pitch() const;
    ::NRadEngine::ETextureFormat Format() const;
};
}
static_assert(sizeof(::NRadEngine::CGSystemSurface) == 32, "sizeof NRadEngine::CGSystemSurface");
static_assert(offsetof(::NRadEngine::CGSystemSurface, texture) == 0, "offsetof NRadEngine::CGSystemSurface::texture");
static_assert(offsetof(::NRadEngine::CGSystemSurface, width) == 8, "offsetof NRadEngine::CGSystemSurface::width");
static_assert(offsetof(::NRadEngine::CGSystemSurface, height) == 12, "offsetof NRadEngine::CGSystemSurface::height");
static_assert(offsetof(::NRadEngine::CGSystemSurface, pitch) == 16, "offsetof NRadEngine::CGSystemSurface::pitch");
static_assert(offsetof(::NRadEngine::CGSystemSurface, format) == 20, "offsetof NRadEngine::CGSystemSurface::format");
static_assert(offsetof(::NRadEngine::CGSystemSurface, tileformat) == 24, "offsetof NRadEngine::CGSystemSurface::tileformat");
static_assert(offsetof(::NRadEngine::CGSystemSurface, padding) == 28, "offsetof NRadEngine::CGSystemSurface::padding");
inline unsigned int NRadEngine::CGSystemSurface::Valid() const { return !texture.IsNull(); }

inline ::NRadEngine::ETextureFormat NRadEngine::CGSystemSurface::Format() const { return format; }
inline unsigned __int64 NRadEngine::CGSystemSurface::Height() const { return height; }
inline unsigned __int64 NRadEngine::CGSystemSurface::Pitch() const { return pitch; }
inline unsigned __int64 NRadEngine::CGSystemSurface::Width() const { return width; }
