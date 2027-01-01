#pragma once

#include "engine/libs/gs/data/cgvisibilitydata.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CGVisibilityData; }
namespace NRadEngine {
class CGVisibilityResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::CGVisibilityData visdata;
    static const unsigned __int64 kDataVersion;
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
    CGVisibilityResource(const ::NRadEngine::CPresenceInit &);
    virtual ~CGVisibilityResource();
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::CGVisibilityData & VisibilityData() const;
};
}
static_assert(sizeof(::NRadEngine::CGVisibilityResource) == 560, "sizeof NRadEngine::CGVisibilityResource");
static_assert(offsetof(::NRadEngine::CGVisibilityResource, visdata) == 88, "offsetof NRadEngine::CGVisibilityResource::visdata");

namespace NRadEngine {
inline CGVisibilityResource::~CGVisibilityResource() {}
}
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CGVisibilityResource::Identity_() { return RAD_SYM("CGVisibilityResource"); }
}

inline const ::NRadEngine::CGVisibilityData & NRadEngine::CGVisibilityResource::VisibilityData() const { return visdata; }

namespace NRadEngine {
inline void CGVisibilityResource::RegisterResourceType()
{
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, kDataVersion, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
inline unsigned int CGVisibilityResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

inline unsigned __int64 NRadEngine::CGVisibilityResource::Version_() { return kDataVersion; }

namespace NRadEngine {
}

namespace NRadEngine {
inline void CGVisibilityResource::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
inline CGVisibilityResource::CGVisibilityResource(const CPresenceInit &init) : CResource(init) {}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CGVisibilityResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CGVisibilityResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGVisibilityResource::Category_() && a1 == ::NRadEngine::CGVisibilityResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CGVisibilityResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
