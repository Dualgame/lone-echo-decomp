#pragma once

#include "engine/libs/audio/wwise/cwwisesoundbank.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { struct SWwiseSoundBankHeader; }
namespace NRadEngine {
class CWWiseSoundBankResource : public ::NRadEngine::CResource {
public:
    static const unsigned __int64 kDataVersion;
    static const ::NRadEngine::CSymbol64 kStreamedFileResource;
    ::NRadEngine::SWWiseSoundBankA<16> bank;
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
    virtual unsigned __int64 Version() const { return 0x5870370d; }
    CWWiseSoundBankResource(const ::NRadEngine::CPresenceInit &);
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::SWwiseSoundBankHeader & Header() const;
    const ::NRadEngine::CMemBlockA<16> & Data() const;
};
}
static_assert(sizeof(::NRadEngine::CWWiseSoundBankResource) == 120, "sizeof NRadEngine::CWWiseSoundBankResource");
static_assert(offsetof(::NRadEngine::CWWiseSoundBankResource, bank) == 88, "offsetof NRadEngine::CWWiseSoundBankResource::bank");
namespace NRadEngine {
class CWWiseSoundBankInstance : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CWWiseSoundBankResource> {
public:
    virtual int Initialize();
    virtual int Shutdown();
};
}
static_assert(sizeof(::NRadEngine::CWWiseSoundBankInstance) == 24, "sizeof NRadEngine::CWWiseSoundBankInstance");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CWWiseSoundBankResource::Identity_() { return RAD_SYM("CWWiseSoundBankResource"); }
}

inline const ::NRadEngine::SWwiseSoundBankHeader &NRadEngine::CWWiseSoundBankResource::Header() const { return bank.header; }
inline const ::NRadEngine::CMemBlockA<16> &NRadEngine::CWWiseSoundBankResource::Data() const { return bank.rawbank; }

inline void NRadEngine::CWWiseSoundBankResource::RegisterResourceType() {
    for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
        CSymbol64 type = AssetType_(static_cast<EAssetSubType>(i));
        if (type != kEmptySymbol)
            CResource::RegisterAssetType(Identity_(), type, Version_(), static_cast<EAssetSubType>(i));
    }
}

namespace NRadEngine {
inline unsigned int CWWiseSoundBankResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CWWiseSoundBankResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CWWiseSoundBankResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CWWiseSoundBankResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CWWiseSoundBankResource::Category_() && a1 == ::NRadEngine::CWWiseSoundBankResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CWWiseSoundBankResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CWWiseSoundBankResource::Version_() { return 1483749133; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
