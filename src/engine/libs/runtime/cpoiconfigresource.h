#pragma once

#include "engine/libs/resource/cresource.h"
#include "engine/libs/runtime/cattributesresource.h"
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAttributesResourceInit; }
namespace NRadEngine { class CPOIConfigData; }
namespace NRadEngine {
class CPOIConfigResource : public ::NRadEngine::CAttributesResource {
public:
    static const unsigned __int64 kDataVersion;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == CPOIConfigResource::Category_() && identity == CPOIConfigResource::Identity_()) return 1; return CAttributesResource::StaticIsA(category, identity); }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const CAttributesResourceInit &DefaultInit() {
        static CAttributesResourceInit init(Category_(), Identity_());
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
    virtual unsigned __int64 Version() const { return 0xa7417b30; }
    CPOIConfigResource(const ::NRadEngine::CAttributesResourceInit &);
    const ::NRadEngine::CPOIConfigData * ConfigData() const;
};
}
static_assert(sizeof(::NRadEngine::CPOIConfigResource) == 112, "sizeof NRadEngine::CPOIConfigResource");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CPOIConfigResource::Identity_() { return RAD_SYM("CPOIConfigResource"); }
}

namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CPOIConfigResource::Category_() { return ::NRadEngine::CAttributesResource::Category_(); }
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CPOIConfigResource::RegisterResourceType() {
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0xa7417b30, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
inline void CPOIConfigResource::ParentInfo(CSymbol64 &cat, CSymbol64 &id, unsigned __int64 depth) const { StaticParentInfo(cat, id, depth); }
inline unsigned int CPOIConfigResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CPOIConfigResource::StaticParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) {
    if (!depth) {
        category = CAttributesResource::Category_();
        identity = CAttributesResource::Identity_();
        return;
    }
    CAttributesResource::StaticParentInfo(category, identity, depth - 1);
}
}

namespace NRadEngine {
inline CPOIConfigResource::CPOIConfigResource(const CAttributesResourceInit &init) : CAttributesResource(init) {}
}

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
