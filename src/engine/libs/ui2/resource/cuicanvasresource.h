#pragma once

#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { struct SUICanvasData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine {
class CUICanvasResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::SUICanvasData * data;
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
    CUICanvasResource(const ::NRadEngine::CPresenceInit &);
    virtual ~CUICanvasResource();
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::SUICanvasData & Data() const;
};
}
static_assert(sizeof(::NRadEngine::CUICanvasResource) == 96, "sizeof NRadEngine::CUICanvasResource");
static_assert(offsetof(::NRadEngine::CUICanvasResource, data) == 88, "offsetof NRadEngine::CUICanvasResource::data");

namespace NRadEngine {
inline CUICanvasResource::~CUICanvasResource() {}
}
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CUICanvasResource::Identity_() { return RAD_SYM("CUICanvasResource"); }
}

inline const NRadEngine::SUICanvasData &NRadEngine::CUICanvasResource::Data() const { return *data; }

namespace NRadEngine {
inline void CUICanvasResource::RegisterResourceType()
{
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, kDataVersion, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
inline unsigned int CUICanvasResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

inline unsigned __int64 NRadEngine::CUICanvasResource::Version_() { return kDataVersion; }

namespace NRadEngine {
}

namespace NRadEngine {
inline CUICanvasResource::CUICanvasResource(const CPresenceInit &init) : CResource(init) {}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CUICanvasResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CUICanvasResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CUICanvasResource::Category_() && a1 == ::NRadEngine::CUICanvasResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CUICanvasResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
