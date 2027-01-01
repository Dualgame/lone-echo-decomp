#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { struct SFontCharInfo; }
namespace NRadEngine { struct SFontKerningPairInfo; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { struct SFontDisplayInfo; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine {
struct SFontDisplayInfo {
public:
    unsigned short lineheight;
    unsigned short base;
    unsigned short scalew;
    unsigned short scaleh;
    unsigned short pages;
    unsigned char bitfield;
    unsigned char alpha;
    unsigned char red;
    unsigned char green;
    unsigned char blue;
    ::NRadEngine::SPad<1> padding;
};
}
static_assert(sizeof(::NRadEngine::SFontDisplayInfo) == 16, "sizeof NRadEngine::SFontDisplayInfo");
static_assert(offsetof(::NRadEngine::SFontDisplayInfo, lineheight) == 0, "offsetof NRadEngine::SFontDisplayInfo::lineheight");
static_assert(offsetof(::NRadEngine::SFontDisplayInfo, base) == 2, "offsetof NRadEngine::SFontDisplayInfo::base");
static_assert(offsetof(::NRadEngine::SFontDisplayInfo, scalew) == 4, "offsetof NRadEngine::SFontDisplayInfo::scalew");
static_assert(offsetof(::NRadEngine::SFontDisplayInfo, scaleh) == 6, "offsetof NRadEngine::SFontDisplayInfo::scaleh");
static_assert(offsetof(::NRadEngine::SFontDisplayInfo, pages) == 8, "offsetof NRadEngine::SFontDisplayInfo::pages");
static_assert(offsetof(::NRadEngine::SFontDisplayInfo, bitfield) == 10, "offsetof NRadEngine::SFontDisplayInfo::bitfield");
static_assert(offsetof(::NRadEngine::SFontDisplayInfo, alpha) == 11, "offsetof NRadEngine::SFontDisplayInfo::alpha");
static_assert(offsetof(::NRadEngine::SFontDisplayInfo, red) == 12, "offsetof NRadEngine::SFontDisplayInfo::red");
static_assert(offsetof(::NRadEngine::SFontDisplayInfo, green) == 13, "offsetof NRadEngine::SFontDisplayInfo::green");
static_assert(offsetof(::NRadEngine::SFontDisplayInfo, blue) == 14, "offsetof NRadEngine::SFontDisplayInfo::blue");
static_assert(offsetof(::NRadEngine::SFontDisplayInfo, padding) == 15, "offsetof NRadEngine::SFontDisplayInfo::padding");
namespace NRadEngine {
struct SFontDescription {
public:
    unsigned short fontsize;
    unsigned char bitfield;
    unsigned char charset;
    unsigned short stretchh;
    unsigned char aa;
    unsigned char paddingup;
    unsigned char paddingright;
    unsigned char paddingdown;
    unsigned char paddingleft;
    unsigned char spacingh;
    unsigned char spacingv;
    unsigned char outline;
};
}
static_assert(sizeof(::NRadEngine::SFontDescription) == 14, "sizeof NRadEngine::SFontDescription");
static_assert(offsetof(::NRadEngine::SFontDescription, fontsize) == 0, "offsetof NRadEngine::SFontDescription::fontsize");
static_assert(offsetof(::NRadEngine::SFontDescription, bitfield) == 2, "offsetof NRadEngine::SFontDescription::bitfield");
static_assert(offsetof(::NRadEngine::SFontDescription, charset) == 3, "offsetof NRadEngine::SFontDescription::charset");
static_assert(offsetof(::NRadEngine::SFontDescription, stretchh) == 4, "offsetof NRadEngine::SFontDescription::stretchh");
static_assert(offsetof(::NRadEngine::SFontDescription, aa) == 6, "offsetof NRadEngine::SFontDescription::aa");
static_assert(offsetof(::NRadEngine::SFontDescription, paddingup) == 7, "offsetof NRadEngine::SFontDescription::paddingup");
static_assert(offsetof(::NRadEngine::SFontDescription, paddingright) == 8, "offsetof NRadEngine::SFontDescription::paddingright");
static_assert(offsetof(::NRadEngine::SFontDescription, paddingdown) == 9, "offsetof NRadEngine::SFontDescription::paddingdown");
static_assert(offsetof(::NRadEngine::SFontDescription, paddingleft) == 10, "offsetof NRadEngine::SFontDescription::paddingleft");
static_assert(offsetof(::NRadEngine::SFontDescription, spacingh) == 11, "offsetof NRadEngine::SFontDescription::spacingh");
static_assert(offsetof(::NRadEngine::SFontDescription, spacingv) == 12, "offsetof NRadEngine::SFontDescription::spacingv");
static_assert(offsetof(::NRadEngine::SFontDescription, outline) == 13, "offsetof NRadEngine::SFontDescription::outline");
namespace NRadEngine {
struct SFontCharInfo {
public:
    unsigned int id;
    unsigned short x;
    unsigned short y;
    unsigned short width;
    unsigned short height;
    short offsetx;
    short offsety;
    short advancex;
    unsigned char page;
    unsigned char channel;
    static __int64 Compare(const ::NRadEngine::SFontCharInfo &, unsigned int);
    static __int64 Compare(const ::NRadEngine::SFontCharInfo &, const ::NRadEngine::SFontCharInfo &);
    unsigned int operator==(const ::NRadEngine::SFontCharInfo &) const;
    unsigned int operator!=(const ::NRadEngine::SFontCharInfo &) const;
    unsigned int operator>(const ::NRadEngine::SFontCharInfo &) const;
    unsigned int operator>=(const ::NRadEngine::SFontCharInfo &) const;
    unsigned int operator<(const ::NRadEngine::SFontCharInfo &) const;
    unsigned int operator<=(const ::NRadEngine::SFontCharInfo &) const;
};
}
static_assert(sizeof(::NRadEngine::SFontCharInfo) == 20, "sizeof NRadEngine::SFontCharInfo");
static_assert(offsetof(::NRadEngine::SFontCharInfo, id) == 0, "offsetof NRadEngine::SFontCharInfo::id");
static_assert(offsetof(::NRadEngine::SFontCharInfo, x) == 4, "offsetof NRadEngine::SFontCharInfo::x");
static_assert(offsetof(::NRadEngine::SFontCharInfo, y) == 6, "offsetof NRadEngine::SFontCharInfo::y");
static_assert(offsetof(::NRadEngine::SFontCharInfo, width) == 8, "offsetof NRadEngine::SFontCharInfo::width");
static_assert(offsetof(::NRadEngine::SFontCharInfo, height) == 10, "offsetof NRadEngine::SFontCharInfo::height");
static_assert(offsetof(::NRadEngine::SFontCharInfo, offsetx) == 12, "offsetof NRadEngine::SFontCharInfo::offsetx");
static_assert(offsetof(::NRadEngine::SFontCharInfo, offsety) == 14, "offsetof NRadEngine::SFontCharInfo::offsety");
static_assert(offsetof(::NRadEngine::SFontCharInfo, advancex) == 16, "offsetof NRadEngine::SFontCharInfo::advancex");
static_assert(offsetof(::NRadEngine::SFontCharInfo, page) == 18, "offsetof NRadEngine::SFontCharInfo::page");
static_assert(offsetof(::NRadEngine::SFontCharInfo, channel) == 19, "offsetof NRadEngine::SFontCharInfo::channel");
namespace NRadEngine {
struct SFontKerningPairInfo {
public:
    unsigned __int64 first;
    unsigned __int64 second;
    short amount;
    ::NRadEngine::SPad<6> padding;
};
}
static_assert(sizeof(::NRadEngine::SFontKerningPairInfo) == 24, "sizeof NRadEngine::SFontKerningPairInfo");
static_assert(offsetof(::NRadEngine::SFontKerningPairInfo, first) == 0, "offsetof NRadEngine::SFontKerningPairInfo::first");
static_assert(offsetof(::NRadEngine::SFontKerningPairInfo, second) == 8, "offsetof NRadEngine::SFontKerningPairInfo::second");
static_assert(offsetof(::NRadEngine::SFontKerningPairInfo, amount) == 16, "offsetof NRadEngine::SFontKerningPairInfo::amount");
static_assert(offsetof(::NRadEngine::SFontKerningPairInfo, padding) == 18, "offsetof NRadEngine::SFontKerningPairInfo::padding");
namespace NRadEngine {
class CFont2Resource : public ::NRadEngine::CResource {
public:
    struct STextInfo;
    static const ::NRadEngine::CSymbol64 kHeader;
    static const ::NRadEngine::CSymbol64 kFooter;
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SFontDisplayInfo displayinfo;
    ::NRadEngine::CTable<::NRadEngine::SFontCharInfo> chars;
    ::NRadEngine::CTable<::NRadEngine::SFontKerningPairInfo> kerningpairs;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
        static unsigned int subtypes = 1 << ePrimarySubType;
        static unsigned int computed = 0;
        static CSymbol64 assettypes[kNumAssetSubTypes];
        if (!computed) {
            for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
                if (subtypes & (1 << i))
                    assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
            }
            computed = 1;
        }
        RAD_ASSERT(subtype < kNumAssetSubTypes);
        return assettypes[subtype];
    }
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual CSymbol64 AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
    virtual unsigned __int64 Version() const { return kDataVersion; }
    CFont2Resource(const CPresenceInit &init)
        : CResource(init)
        , chars(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
        , kerningpairs(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    {
    }
    virtual ~CFont2Resource() {}
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    unsigned short CharDecimal(const unsigned char *, unsigned int, unsigned short &) const;
    const ::NRadEngine::SFontCharInfo * CharInfo(unsigned int) const;
    const ::NRadEngine::SFontDisplayInfo & DisplayInfo() const;
    ::NRadEngine::CFont2Resource::STextInfo TextInfo(const unsigned char *, const unsigned char *, unsigned int) const;
};
}
static_assert(sizeof(::NRadEngine::CFont2Resource) == 216, "sizeof NRadEngine::CFont2Resource");
static_assert(offsetof(::NRadEngine::CFont2Resource, displayinfo) == 88, "offsetof NRadEngine::CFont2Resource::displayinfo");
static_assert(offsetof(::NRadEngine::CFont2Resource, chars) == 104, "offsetof NRadEngine::CFont2Resource::chars");
static_assert(offsetof(::NRadEngine::CFont2Resource, kerningpairs) == 160, "offsetof NRadEngine::CFont2Resource::kerningpairs");
struct NRadEngine::CFont2Resource::STextInfo {
public:
    ::NRadEngine::C2Vector dimensions;
    unsigned int glyphs;
};
static_assert(sizeof(::NRadEngine::CFont2Resource::STextInfo) == 12, "sizeof NRadEngine::CFont2Resource::STextInfo");
static_assert(offsetof(::NRadEngine::CFont2Resource::STextInfo, dimensions) == 0, "offsetof NRadEngine::CFont2Resource::STextInfo::dimensions");
static_assert(offsetof(::NRadEngine::CFont2Resource::STextInfo, glyphs) == 8, "offsetof NRadEngine::CFont2Resource::STextInfo::glyphs");
namespace NRadEngine {
inline __int64 SFontCharInfo::Compare(const SFontCharInfo &a, unsigned int id) {
    if (a.id > id)
        return 1;
    else if (a.id != id)
        return -1;
    return 0;
}
inline __int64 SFontCharInfo::Compare(const SFontCharInfo &a, const SFontCharInfo &b) { return Compare(a, b.id); }
}

namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CFont2Resource::Identity_() { return RAD_SYM("CFont2Resource"); }
}

namespace NRadEngine {
}

inline const NRadEngine::SFontDisplayInfo &NRadEngine::CFont2Resource::DisplayInfo() const { return displayinfo; }

namespace NRadEngine {
}

namespace NRadEngine {
inline void CFont2Resource::RegisterResourceType()
{
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, kDataVersion, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
inline unsigned int SFontCharInfo::operator>(const SFontCharInfo &o) const { return Compare(*this, o) > 0; }
}

namespace NRadEngine {
inline unsigned int CFont2Resource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

inline unsigned __int64 NRadEngine::CFont2Resource::Version_() { return kDataVersion; }

namespace NRadEngine {
}

namespace NRadEngine {
inline void CFont2Resource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CFont2Resource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CFont2Resource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CFont2Resource::Category_() && a1 == ::NRadEngine::CFont2Resource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CFont2Resource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
