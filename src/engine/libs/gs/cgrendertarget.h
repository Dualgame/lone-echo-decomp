#pragma once
#include "engine/libs/numerics/srbftypes.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { class C2iVector; }
namespace NRadEngine { enum ETextureFormat : int; }
namespace NRadEngine { enum EMSAAMode : unsigned int; }
namespace NRadEngine { enum EEQAASamples : int; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SGRenderTarget; }
namespace NRadEngine {
class CGRenderTarget {
public:
    ::NRadEngine::SGRenderTarget rt;
    ::NRadEngine::SGRenderTarget rtslices[16];
    ::NRadEngine::SGRenderTarget resolvetarget;
    ::NRadEngine::SGRenderTarget srgbtarget;
    ::NRadEngine::CSymbol64 name;
    unsigned __int64 width;
    unsigned __int64 height;
    unsigned __int64 depth;
    unsigned __int64 arraysize;
    unsigned __int64 memsize;
    ::NRadEngine::ETextureFormat format;
    ::NRadEngine::EMSAAMode msaamode;
    ::NRadEngine::EEQAASamples eqaamode;
    unsigned int resolvable;
    CGRenderTarget();
    virtual ~CGRenderTarget() { RAD_ASSERT(rt.IsNull()); RAD_ASSERT(rtslices[i].IsNull());}
    unsigned __int64 Width() const;
    unsigned __int64 Height() const;
    unsigned __int64 Depth() const;
    ::NRadEngine::C2iVector Size() const;
    ::NRadEngine::ETextureFormat Format() const;
    ::NRadEngine::EMSAAMode MSAAMode() const;
    ::NRadEngine::EEQAASamples EQAASamples() const;
    ::NRadEngine::CSymbol64 Name() const;
    unsigned __int64 ArraySize() const;
    unsigned int Resolvable() const;
    ::NRadEngine::SGRenderTarget & RenderTarget();
    const ::NRadEngine::SGRenderTarget & RenderTarget() const;
    const ::NRadEngine::SGRenderTarget & RTArraySlices(unsigned __int64) const;
    const ::NRadEngine::SGRenderTarget & ResolveTarget() const;
    const ::NRadEngine::SGRenderTarget & SRGBTarget() const;
};
}
static_assert(sizeof(::NRadEngine::CGRenderTarget) == 224, "sizeof NRadEngine::CGRenderTarget");
static_assert(offsetof(::NRadEngine::CGRenderTarget, rt) == 8, "offsetof NRadEngine::CGRenderTarget::rt");
static_assert(offsetof(::NRadEngine::CGRenderTarget, rtslices) == 16, "offsetof NRadEngine::CGRenderTarget::rtslices");
static_assert(offsetof(::NRadEngine::CGRenderTarget, resolvetarget) == 144, "offsetof NRadEngine::CGRenderTarget::resolvetarget");
static_assert(offsetof(::NRadEngine::CGRenderTarget, srgbtarget) == 152, "offsetof NRadEngine::CGRenderTarget::srgbtarget");
static_assert(offsetof(::NRadEngine::CGRenderTarget, name) == 160, "offsetof NRadEngine::CGRenderTarget::name");
static_assert(offsetof(::NRadEngine::CGRenderTarget, width) == 168, "offsetof NRadEngine::CGRenderTarget::width");
static_assert(offsetof(::NRadEngine::CGRenderTarget, height) == 176, "offsetof NRadEngine::CGRenderTarget::height");
static_assert(offsetof(::NRadEngine::CGRenderTarget, depth) == 184, "offsetof NRadEngine::CGRenderTarget::depth");
static_assert(offsetof(::NRadEngine::CGRenderTarget, arraysize) == 192, "offsetof NRadEngine::CGRenderTarget::arraysize");
static_assert(offsetof(::NRadEngine::CGRenderTarget, memsize) == 200, "offsetof NRadEngine::CGRenderTarget::memsize");
static_assert(offsetof(::NRadEngine::CGRenderTarget, format) == 208, "offsetof NRadEngine::CGRenderTarget::format");
static_assert(offsetof(::NRadEngine::CGRenderTarget, msaamode) == 212, "offsetof NRadEngine::CGRenderTarget::msaamode");
static_assert(offsetof(::NRadEngine::CGRenderTarget, eqaamode) == 216, "offsetof NRadEngine::CGRenderTarget::eqaamode");
static_assert(offsetof(::NRadEngine::CGRenderTarget, resolvable) == 220, "offsetof NRadEngine::CGRenderTarget::resolvable");
namespace NRadEngine {
inline C2iVector CGRenderTarget::Size() const { RAD_ASSERT(depth <= 1);
    return C2iVector((int)width, (int)height);
}
}
namespace NRadEngine {
}

inline unsigned __int64 NRadEngine::CGRenderTarget::Width() const { return width; }
inline unsigned __int64 NRadEngine::CGRenderTarget::Height() const { return height; }
inline const ::NRadEngine::SGRenderTarget & NRadEngine::CGRenderTarget::RTArraySlices(unsigned __int64 idx) const { RAD_ASSERT(idx < arraysize); RAD_ASSERT(arraysize > 1); return rtslices[idx]; }

inline ::NRadEngine::ETextureFormat NRadEngine::CGRenderTarget::Format() const { return format; }
inline ::NRadEngine::EMSAAMode NRadEngine::CGRenderTarget::MSAAMode() const { return msaamode; }

inline unsigned int NRadEngine::CGRenderTarget::Resolvable() const { return resolvable; }

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline CGRenderTarget::CGRenderTarget()
    : name(kEmptySymbol), width(1), height(1), depth(0), arraysize(0), memsize(0), format(static_cast<ETextureFormat>(0x43)), msaamode(eMSAANone),
      eqaamode(eEQAASamplesDefault), resolvable(0) {}
}

inline ::NRadEngine::SGRenderTarget & NRadEngine::CGRenderTarget::RenderTarget() { return rt; }
inline const ::NRadEngine::SGRenderTarget & NRadEngine::CGRenderTarget::RenderTarget() const { return rt; }
inline const ::NRadEngine::SGRenderTarget & NRadEngine::CGRenderTarget::ResolveTarget() const { return resolvetarget; }
namespace NRadEngine {
inline const SGRenderTarget &CGRenderTarget::SRGBTarget() const { return srgbtarget; }
}
