#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/cquantizer.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CQuantizer; }
namespace NRadEngine { class CRange; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine {
class CQuantizerResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::CQuantizer q;
    static const unsigned __int64 kDataVersion;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return CQuantizerResource::StaticIsA(category, identity); }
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
    virtual unsigned __int64 Version() const { return 0x50904b02; }
    CQuantizerResource(const ::NRadEngine::CPresenceInit &);
    virtual ~CQuantizerResource();
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::CQuantizer & Quantizer() const;
};
}
static_assert(sizeof(::NRadEngine::CQuantizerResource) == 160, "sizeof NRadEngine::CQuantizerResource");
static_assert(offsetof(::NRadEngine::CQuantizerResource, q) == 88, "offsetof NRadEngine::CQuantizerResource::q");
namespace NRadEngine {
class CQuantizerInstance : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CQuantizerResource> {
public:
    const ::NRadEngine::CQuantizer & Quantizer() const;
    unsigned int IsReady() const;
    unsigned __int64 Samples() const;
    const ::NRadEngine::CRange & Range() const;
    unsigned int LinearInterpolation() const;
    float GetEntry(float) const;
    float operator[](float) const;
    const ::NRadEngine::CTable<::NRadEngine::C2Vector> & QSamples() const;
};
}
static_assert(sizeof(::NRadEngine::CQuantizerInstance) == 24, "sizeof NRadEngine::CQuantizerInstance");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CQuantizerResource::Identity_() { return RAD_SYM("CQuantizerResource"); }
}

namespace NRadEngine {
inline const CQuantizer &CQuantizerInstance::Quantizer() const {
    const CQuantizerResource *res = Resource();
    RAD_ASSERT(res);
    return res->Quantizer();
}
inline unsigned int CQuantizerInstance::IsReady() const { return resource && Quantizer().IsReady(); }
}
inline float NRadEngine::CQuantizerInstance::operator[](float x) const { return Quantizer()[x]; }

namespace NRadEngine {
}

namespace NRadEngine {
inline void CQuantizerResource::RegisterResourceType() {
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0x50904b02, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
inline void CQuantizerResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CQuantizerResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CQuantizerResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CQuantizerResource::Category_() && a1 == ::NRadEngine::CQuantizerResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CQuantizerResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CQuantizerResource::Version_() { return 1351633666; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
