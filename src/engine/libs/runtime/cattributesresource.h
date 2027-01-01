#pragma once

#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAttributesResourceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine {
class CAttributesResourceInit : public ::NRadEngine::CPresenceInit {
public:
    void *mem;
    unsigned __int64 memsize;
    CAttributesResourceInit(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CAttributesResourceInit) == 40, "sizeof NRadEngine::CAttributesResourceInit");
static_assert(offsetof(::NRadEngine::CAttributesResourceInit, mem) == 24, "offsetof NRadEngine::CAttributesResourceInit::mem");
static_assert(offsetof(::NRadEngine::CAttributesResourceInit, memsize) == 32, "offsetof NRadEngine::CAttributesResourceInit::memsize");
namespace NRadEngine {
class CAttributesResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::CMemBlock attribdata;
    static const unsigned __int64 kDataVersion;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    typedef ::NRadEngine::CAttributesResourceInit TInit;
    static const ::NRadEngine::CAttributesResourceInit & DefaultInit();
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
    CAttributesResource(const CAttributesResourceInit &init) : CResource(init), attribdata(0, CMemoryContext::CurrentPtr())
    {
        if (init.mem)
            attribdata.Attach(init.mem, init.memsize);
    }
    virtual ~CAttributesResource() {}
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
};
}
static_assert(sizeof(::NRadEngine::CAttributesResource) == 112, "sizeof NRadEngine::CAttributesResource");
static_assert(offsetof(::NRadEngine::CAttributesResource, attribdata) == 88, "offsetof NRadEngine::CAttributesResource::attribdata");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CAttributesResource::Category_() { return ::NRadEngine::CResource::Category_(); }
}

#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CAttributesResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
inline unsigned __int64 CAttributesResource::Version() const { return 0x546d5257; }
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CAttributesResource::Identity_() { return RAD_SYM("CAttributesResource"); }
inline unsigned int NRadEngine::CAttributesResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CAttributesResource::Category_() && a1 == ::NRadEngine::CAttributesResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CAttributesResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
