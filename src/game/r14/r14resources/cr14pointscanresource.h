#pragma once

#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14PointScanData; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { namespace NRadGame {
class CR14PointScanResource : public ::NRadEngine::CResource {
public:
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::NRadGame::SR14PointScanData * data;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CR14PointScanResource(const ::NRadEngine::CPresenceInit &);
    virtual ~CR14PointScanResource();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    virtual void Reset();
    const ::NRadEngine::NRadGame::SR14PointScanData & Data() const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PointScanResource) == 96, "sizeof NRadEngine::NRadGame::CR14PointScanResource");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PointScanResource, data) == 88, "offsetof NRadEngine::NRadGame::CR14PointScanResource::data");

namespace NRadEngine { namespace NRadGame {
inline CR14PointScanResource::~CR14PointScanResource() {}
}}
namespace NRadEngine { namespace NRadGame {
inline ::NRadEngine::CSymbol64 CR14PointScanResource::Identity_() { return RAD_SYM("CR14PointScanResource"); }
}}

inline const ::NRadEngine::NRadGame::SR14PointScanData &NRadEngine::NRadGame::CR14PointScanResource::Data() const { return *data; }

#include "io/cbinarystreaminspectorattach.h"
#include "game/r14/r14data/sr14pointscandata.h"
namespace NRadEngine { namespace NRadGame {
inline int CR14PointScanResource::Load(SResourceLoadContext &context) {
    CBinaryStreamInspectorAttach attach(context.data[0]);
    return attach.Fixup(data);
}
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14PointScanResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14PointScanResource::RegisterResourceType() {
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0xae635978, (EAssetSubType)i);
    }
}
inline void CR14PointScanResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14PointScanResource::Reset() { data = nullptr; }
}}

namespace NRadEngine { namespace NRadGame {
inline CR14PointScanResource::CR14PointScanResource(const CPresenceInit &init) : CResource(init) {}
inline CSymbol64 CR14PointScanResource::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CR14PointScanResource::Version() const { return 0xae635978; }
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14PointScanResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::NRadGame::CR14PointScanResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PointScanResource::Category_() && a1 == ::NRadEngine::NRadGame::CR14PointScanResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14PointScanResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::NRadGame::CR14PointScanResource::Version_() { return 2925746552; }

inline const ::NRadEngine::CPresenceInit &NRadEngine::NRadGame::CR14PointScanResource::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine { namespace NRadGame {
inline CSymbol64 CR14PointScanResource::AssetType_(EAssetSubType subtype) {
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
}}
