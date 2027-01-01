#pragma once

#include "engine/libs/resource/cresource.h"
#include "engine/libs/runtime/cattributesresource.h"
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAttributesResourceInit; }
namespace NRadEngine {
class CHitFXResource : public ::NRadEngine::CAttributesResource {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 type) {
        if (category == ::NRadEngine::CHitFXResource::Category_() && type == ::NRadEngine::CHitFXResource::Identity_())
            return 1;
        return ::NRadEngine::CAttributesResource::StaticIsA(category, type);
    }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) { if (!depth) { category = CAttributesResource::Category_(); identity = CAttributesResource::Identity_(); } else CAttributesResource::StaticParentInfo(category, identity, depth - 1); }
    virtual void ParentInfo(CSymbol64 &cat, CSymbol64 &id, unsigned __int64 depth) const { StaticParentInfo(cat, id, depth); }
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
    virtual unsigned __int64 Version() const;
    CHitFXResource(const ::NRadEngine::CAttributesResourceInit &);
};
}
static_assert(sizeof(::NRadEngine::CHitFXResource) == 112, "sizeof NRadEngine::CHitFXResource");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CHitFXResource::Identity_() { return RAD_SYM("CHitFXResource"); }
}

namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CHitFXResource::Category_() { return ::NRadEngine::CAttributesResource::Category_(); }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CHitFXResource::RegisterResourceType() {
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0x546d5257, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
inline unsigned __int64 CHitFXResource::Version() const { return 0x546d5257; }
}

namespace NRadEngine {
inline unsigned int CHitFXResource::IsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 identity) const { return StaticIsA(category, identity); }
}

namespace NRadEngine {
inline CHitFXResource::CHitFXResource(const CAttributesResourceInit &init) : CAttributesResource(init) {}
}

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
