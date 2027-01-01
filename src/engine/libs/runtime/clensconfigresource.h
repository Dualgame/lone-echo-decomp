#pragma once

#include "engine/libs/resource/cresource.h"
#include "engine/libs/runtime/cattributesresource.h"
#include "runtime/cattributesresource.h"
#include "presence/cpresence.h"
#include "essentials/csymbol64.h"
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAttributesResourceInit; }
namespace NRadEngine { class CLensConfigData; }
namespace NRadEngine { class CLensMapDataList; }
namespace NRadEngine {
class CLensConfigResource : public ::NRadEngine::CAttributesResource {
public:
    static const unsigned __int64 kDataVersion;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == CLensConfigResource::Category_() && identity == CLensConfigResource::Identity_()) return 1; return CAttributesResource::StaticIsA(category, identity); }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CAttributesResourceInit &DefaultInit()
    {
        static ::NRadEngine::CAttributesResourceInit init(Category_(), Identity_());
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
    virtual unsigned __int64 Version() const { return 0xa94b9ed9; }
    CLensConfigResource(const ::NRadEngine::CAttributesResourceInit &);
    const ::NRadEngine::CLensConfigData * ConfigData() const;
    const ::NRadEngine::CLensMapDataList & LensMapList() const;
};
}
static_assert(sizeof(::NRadEngine::CLensConfigResource) == 112, "sizeof NRadEngine::CLensConfigResource");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CLensConfigResource::Identity_() { return RAD_SYM("CLensConfigResource"); }
}

namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CLensConfigResource::Category_() { return ::NRadEngine::CAttributesResource::Category_(); }
}

namespace NRadEngine {
inline ::NRadEngine::CAttributesResourceInit::CAttributesResourceInit(::NRadEngine::CSymbol64 c, ::NRadEngine::CSymbol64 i)
    : ::NRadEngine::CPresenceInit(c, i), mem(0), memsize(0) {}

}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CLensConfigResource::RegisterResourceType() {
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0xa94b9ed9, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
inline void CLensConfigResource::ParentInfo(CSymbol64 &cat, CSymbol64 &id, unsigned __int64 depth) const { StaticParentInfo(cat, id, depth); }
inline unsigned int CLensConfigResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CLensConfigResource::StaticParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) {
    if (!depth) {
        category = CAttributesResource::Category_();
        identity = CAttributesResource::Identity_();
        return;
    }
    CAttributesResource::StaticParentInfo(category, identity, depth - 1);
}
}

namespace NRadEngine {
inline CLensConfigResource::CLensConfigResource(const CAttributesResourceInit &init) : CAttributesResource(init) {}
}

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
