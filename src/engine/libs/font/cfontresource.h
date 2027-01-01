#pragma once

#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/cquad.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { struct SFontGlyph; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { struct SFontData; }
namespace NRadEngine {
struct SFontGlyph {
public:
    ::NRadEngine::CQuad uv;
    float width;
    ::NRadEngine::C2Vector offset;
};
}
static_assert(sizeof(::NRadEngine::SFontGlyph) == 28, "sizeof NRadEngine::SFontGlyph");
static_assert(offsetof(::NRadEngine::SFontGlyph, uv) == 0, "offsetof NRadEngine::SFontGlyph::uv");
static_assert(offsetof(::NRadEngine::SFontGlyph, width) == 16, "offsetof NRadEngine::SFontGlyph::width");
static_assert(offsetof(::NRadEngine::SFontGlyph, offset) == 20, "offsetof NRadEngine::SFontGlyph::offset");
namespace NRadEngine {
struct SFontData {
public:
    ::NRadEngine::CSymbol64 material;
    ::NRadEngine::CMap<unsigned int,::NRadEngine::SFontGlyph> glyphs;
    ::NRadEngine::CMap<::NRadEngine::CPair<unsigned int,unsigned int>,float> kernings;
    float lineheight;
    unsigned int defglyph;
};
}
static_assert(sizeof(::NRadEngine::SFontData) == 144, "sizeof NRadEngine::SFontData");
static_assert(offsetof(::NRadEngine::SFontData, material) == 0, "offsetof NRadEngine::SFontData::material");
static_assert(offsetof(::NRadEngine::SFontData, glyphs) == 8, "offsetof NRadEngine::SFontData::glyphs");
static_assert(offsetof(::NRadEngine::SFontData, kernings) == 72, "offsetof NRadEngine::SFontData::kernings");
static_assert(offsetof(::NRadEngine::SFontData, lineheight) == 136, "offsetof NRadEngine::SFontData::lineheight");
static_assert(offsetof(::NRadEngine::SFontData, defglyph) == 140, "offsetof NRadEngine::SFontData::defglyph");
namespace NRadEngine {
class CFontResource : public ::NRadEngine::CResource {
public:
    static const ::NRadEngine::CSymbol64 kHeader;
    static const ::NRadEngine::CSymbol64 kFooter;
    ::NRadEngine::SFontData data;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CFontResource(const ::NRadEngine::CPresenceInit &);
    virtual ~CFontResource() {}
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::SFontData & Data() const;
};
}
static_assert(sizeof(::NRadEngine::CFontResource) == 232, "sizeof NRadEngine::CFontResource");
static_assert(offsetof(::NRadEngine::CFontResource, data) == 88, "offsetof NRadEngine::CFontResource::data");

namespace NRadEngine {
}

namespace NRadEngine {
inline CFontResource::CFontResource(const CPresenceInit &init) : CResource(init) {}
inline const SFontData &CFontResource::Data() const { return data; }
}

namespace NRadEngine {
inline void CFontResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CFontResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CFontResource::Identity_() { return RAD_SYM("CFontResource"); }
inline unsigned int NRadEngine::CFontResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CFontResource::Category_() && a1 == ::NRadEngine::CFontResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CFontResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
