#pragma once

#include "engine/libs/presence/cpresence.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/runtime/data/cvodata.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CVOResourceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CVOData; }
namespace NRadEngine {
class CVOResourceInit : public ::NRadEngine::CPresenceInit {
public:
    CVOResourceInit(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CVOResourceInit) == 24, "sizeof NRadEngine::CVOResourceInit");
namespace NRadEngine {
class CVOResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::CVOData vodata;
    static const unsigned __int64 kDataVersion;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    typedef ::NRadEngine::CVOResourceInit TInit;
    static const CVOResourceInit &DefaultInit()
    {
        static CVOResourceInit init(Category_(), Identity_());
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
    virtual unsigned __int64 Version() const { return 0x53bd7d0f; }
    CVOResource(const ::NRadEngine::CVOResourceInit &);
    virtual ~CVOResource() {}
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::CVOData & Data() const;
    ::NRadEngine::CVOData & Data();
};
}
static_assert(sizeof(::NRadEngine::CVOResource) == 144, "sizeof NRadEngine::CVOResource");
static_assert(offsetof(::NRadEngine::CVOResource, vodata) == 88, "offsetof NRadEngine::CVOResource::vodata");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CVOResource::Identity_() { return RAD_SYM("CVOResource"); }
}

namespace NRadEngine {
inline CSymbol64 CVOResource::Category_() { return CResource::Category_(); }

inline CVOResourceInit::CVOResourceInit(CSymbol64 c, CSymbol64 i) : CPresenceInit(c, i) {}

}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CVOResource::RegisterResourceType() {
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0x53bd7d0f, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
inline unsigned int CVOResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline CVOResource::CVOResource(const CVOResourceInit &init) : CResource(init) {}
}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned int NRadEngine::CVOResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CVOResource::Category_() && a1 == ::NRadEngine::CVOResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CVOResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
