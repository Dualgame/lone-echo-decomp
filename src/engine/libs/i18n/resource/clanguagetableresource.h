#pragma once

#include "engine/libs/i18n/data/slanguagetabledata.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CLanguageTableResourceInit; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { struct SLanguageTableData; }
namespace NRadEngine {
class CLanguageTableResourceInit : public ::NRadEngine::CPresenceInit {
public:
    void *mem;
    unsigned __int64 memsize;
    CLanguageTableResourceInit(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CLanguageTableResourceInit) == 40, "sizeof NRadEngine::CLanguageTableResourceInit");
static_assert(offsetof(::NRadEngine::CLanguageTableResourceInit, mem) == 24, "offsetof NRadEngine::CLanguageTableResourceInit::mem");
static_assert(offsetof(::NRadEngine::CLanguageTableResourceInit, memsize) == 32, "offsetof NRadEngine::CLanguageTableResourceInit::memsize");
namespace NRadEngine {
class CLanguageTableResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::SLanguageTableData data;
    static const unsigned __int64 kDataVersion;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    typedef ::NRadEngine::CLanguageTableResourceInit TInit;
    static const CLanguageTableResourceInit &DefaultInit()
    {
        static CLanguageTableResourceInit init(CResource::Category_(), Identity_());
        return init;
    }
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
    virtual unsigned __int64 Version() const { return 0xae1f5fc4; }
    CLanguageTableResource(const ::NRadEngine::CPresenceInit &);
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    unsigned int GetLocalizedText(::NRadEngine::CSymbol64, const char * &);
    const ::NRadEngine::SLanguageTableData & Data() const;
};
}
static_assert(sizeof(::NRadEngine::CLanguageTableResource) == 272, "sizeof NRadEngine::CLanguageTableResource");
static_assert(offsetof(::NRadEngine::CLanguageTableResource, data) == 88, "offsetof NRadEngine::CLanguageTableResource::data");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CLanguageTableResource::Identity_() { return RAD_SYM("CLanguageTableResource"); }
}

namespace NRadEngine {
inline CLanguageTableResourceInit::CLanguageTableResourceInit(CSymbol64 c, CSymbol64 i)
    : CPresenceInit(c, i), mem(0), memsize(0) {}

}

namespace NRadEngine {
inline CSymbol64 CLanguageTableResource::Category_() { return CResource::Category_(); }
}

namespace NRadEngine {
inline unsigned int CLanguageTableResource::StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == CLanguageTableResource::Category_() && identity == CLanguageTableResource::Identity_()) return 1; return CResource::StaticIsA(category, identity); }
}

namespace NRadEngine {
inline unsigned int CLanguageTableResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CLanguageTableResource::RegisterResourceType() {
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0xae1f5fc4, (EAssetSubType)i);
    }
}
inline void CLanguageTableResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CLanguageTableResource::StaticParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) {
    if (depth == 0) {
        category = CResource::Category_();
        identity = CResource::Identity_();
    } else {
        CResource::StaticParentInfo(category, identity, depth - 1);
    }
}
}

namespace NRadEngine {
inline CLanguageTableResource::CLanguageTableResource(const CPresenceInit &init) : CResource(init) {}
}

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
