#pragma once

#include "engine/libs/containers/ctablext.h"
#include "engine/libs/gs/data/sggpupsysdata.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CGBuffer; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CGGPUParticleEffectData; }
namespace NRadEngine {
class CGPUParticleEffectResource : public ::NRadEngine::CResource {
public:
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CGGPUParticleEffectData data;
    ::NRadEngine::CTableXT<::NRadEngine::CGBuffer> shapeoffsets;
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
    virtual unsigned __int64 Version() const { return 0x58dc5b6b; }
    CGPUParticleEffectResource(const CPresenceInit &init) : CResource(init) {}
    virtual ~CGPUParticleEffectResource() { Reset(); }
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    virtual void AddDebugTweaks();
    const ::NRadEngine::CGGPUParticleEffectData & Data() const;
    const ::NRadEngine::CTableXT<::NRadEngine::CGBuffer> & ShapeOffsetBuffers() const;
};
}
static_assert(sizeof(::NRadEngine::CGPUParticleEffectResource) == 384, "sizeof NRadEngine::CGPUParticleEffectResource");
static_assert(offsetof(::NRadEngine::CGPUParticleEffectResource, data) == 88, "offsetof NRadEngine::CGPUParticleEffectResource::data");
static_assert(offsetof(::NRadEngine::CGPUParticleEffectResource, shapeoffsets) == 328, "offsetof NRadEngine::CGPUParticleEffectResource::shapeoffsets");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CGPUParticleEffectResource::Identity_() { return RAD_SYM("CGPUParticleEffectResource"); }
}

namespace NRadEngine {
inline const CTableXT<CGBuffer> &CGPUParticleEffectResource::ShapeOffsetBuffers() const { return shapeoffsets; }
inline const CGGPUParticleEffectData &CGPUParticleEffectResource::Data() const { return data; }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CGPUParticleEffectResource::RegisterResourceType()
{
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0x58dc5b6b, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CGPUParticleEffectResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CGPUParticleEffectResource::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

#include "gs/cgbuffer.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CGPUParticleEffectResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CGPUParticleEffectResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGPUParticleEffectResource::Category_() && a1 == ::NRadEngine::CGPUParticleEffectResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CGPUParticleEffectResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CGPUParticleEffectResource::Version_() { return 1490836331; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
