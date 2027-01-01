#pragma once

#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPassthroughResourceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine {
class CPassthroughResourceInit : public ::NRadEngine::CPresenceInit {
public:
    CPassthroughResourceInit(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CPassthroughResourceInit) == 24, "sizeof NRadEngine::CPassthroughResourceInit");
namespace NRadEngine {
class CPassthroughResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::CMemBlock data;
    static const unsigned __int64 kDataVersion;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    typedef ::NRadEngine::CPassthroughResourceInit TInit;
    static const NRadEngine::CPassthroughResourceInit &DefaultInit()
    {
        static NRadEngine::CPassthroughResourceInit init(CResource::Category_(), Identity_());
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
    virtual unsigned __int64 Version() const { return 0x543d784e; }
    CPassthroughResource(const CPassthroughResourceInit &init) : CResource(init), data(0, CMemoryContext::CurrentPtr()) {}
    virtual ~CPassthroughResource() {}
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::CMemBlock & Data() const;
    ::NRadEngine::CMemBlock & Data();
};
}
static_assert(sizeof(::NRadEngine::CPassthroughResource) == 112, "sizeof NRadEngine::CPassthroughResource");
static_assert(offsetof(::NRadEngine::CPassthroughResource, data) == 88, "offsetof NRadEngine::CPassthroughResource::data");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CPassthroughResource::Identity_() { return RAD_SYM("CPassthroughResource"); }
}

namespace NRadEngine {
inline NRadEngine::CPassthroughResourceInit::CPassthroughResourceInit(NRadEngine::CSymbol64 c, NRadEngine::CSymbol64 i)
    : NRadEngine::CPresenceInit(c, i)
{
}

}

namespace NRadEngine {
}

namespace NRadEngine {
}

inline const ::NRadEngine::CMemBlock &NRadEngine::CPassthroughResource::Data() const { return data; }
inline ::NRadEngine::CMemBlock &NRadEngine::CPassthroughResource::Data() { return data; }

namespace NRadEngine {
inline void CPassthroughResource::RegisterResourceType() {
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0x543d784e, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
inline unsigned int CPassthroughResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CPassthroughResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CPassthroughResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CPassthroughResource::Category_() && a1 == ::NRadEngine::CPassthroughResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CPassthroughResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CPassthroughResource::Version_() { return 1413314638; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
