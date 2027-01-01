#pragma once

#include "engine/libs/containers/ctablext.h"
#include "engine/libs/gs/cgshaderinput.h"
#include "engine/libs/gs/cgshaderset.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CGShaderSet; }
namespace NRadEngine { class CGShaderInput; }
namespace NRadEngine { enum EShaderType : int; }
namespace NRadEngine {
class CGShaderSetResource : public ::NRadEngine::CResource {
public:
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CGShaderSet shadersetresdata;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    static CSymbol64 AssetType_(EAssetSubType subtype) {
        static unsigned int subtypes = 1 << ePrimarySubType | 1 << eGPUSubType;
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
    virtual unsigned __int64 Version() const { return 0x164799b90ull; }
    CGShaderSetResource(const ::NRadEngine::CPresenceInit &);
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::CGShaderSet & ShaderSet() const;
};
}
static_assert(sizeof(::NRadEngine::CGShaderSetResource) == 496, "sizeof NRadEngine::CGShaderSetResource");
static_assert(offsetof(::NRadEngine::CGShaderSetResource, shadersetresdata) == 88, "offsetof NRadEngine::CGShaderSetResource::shadersetresdata");
namespace NRadEngine {
class CGShaderSetInstance : public ::NRadEngine::CResourceInstance {
public:
    const ::NRadEngine::CGShaderSet * shaderset;
    ::NRadEngine::CTableXT<::NRadEngine::CGShaderInput> shaderinputs[5];
    CGShaderSetInstance() : shaderset(nullptr)
    {
    }
    virtual int Load(::NRadEngine::CSymbol64, unsigned int);
    virtual int Unload(unsigned int);
    virtual int Initialize();
    virtual int Shutdown();
    const ::NRadEngine::CGShaderSet & ShaderSet() const;
    const ::NRadEngine::CTableXT<::NRadEngine::CGShaderInput> & ShaderInputs(::NRadEngine::EShaderType) const;
    ::NRadEngine::CSymbol64 PermutationID() const;
};
}
static_assert(sizeof(::NRadEngine::CGShaderSetInstance) == 312, "sizeof NRadEngine::CGShaderSetInstance");
static_assert(offsetof(::NRadEngine::CGShaderSetInstance, shaderset) == 24, "offsetof NRadEngine::CGShaderSetInstance::shaderset");
static_assert(offsetof(::NRadEngine::CGShaderSetInstance, shaderinputs) == 32, "offsetof NRadEngine::CGShaderSetInstance::shaderinputs");
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
inline const CGShaderSet & CGShaderSetInstance::ShaderSet() const { return *shaderset; }
}

namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CGShaderSetResource::Identity_() { return RAD_SYM("CGShaderSetResource"); }
}

namespace NRadEngine {
inline void CGShaderSetResource::RegisterResourceType()
{
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0x164799b90, (EAssetSubType)i);
    }
}
}

inline const ::NRadEngine::CTableXT<::NRadEngine::CGShaderInput> & NRadEngine::CGShaderSetInstance::ShaderInputs(::NRadEngine::EShaderType type) const { return shaderinputs[type]; }
inline ::NRadEngine::CSymbol64 NRadEngine::CGShaderSetInstance::PermutationID() const { RAD_ASSERT(shaderset != 0); return shaderset->PermutationID(); }

inline const NRadEngine::CGShaderSet & NRadEngine::CGShaderSetResource::ShaderSet() const { return shadersetresdata; }

namespace NRadEngine {
inline unsigned int CGShaderSetResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CGShaderSetResource::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CGShaderSetResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CGShaderSetResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGShaderSetResource::Category_() && a1 == ::NRadEngine::CGShaderSetResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CGShaderSetResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CGShaderSetResource::Version_() { return 5980658576; }

namespace NRadEngine {
inline CGShaderSetResource::CGShaderSetResource(const NRadEngine::CPresenceInit &data)
    : NRadEngine::CResource(data)
{
}
}
namespace NRadEngine {
}

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
