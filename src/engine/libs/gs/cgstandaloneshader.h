#pragma once

#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { struct SGStandaloneShaderData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine { template <class T0> class CGStandaloneShader; }
namespace NRadEngine { class CArchive; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SGVertexShader; }
namespace NRadEngine { struct SGHullShader; }
namespace NRadEngine { struct SGDomainShader; }
namespace NRadEngine { struct SGPixelShader; }
namespace NRadEngine { struct SGComputeShader; }
namespace NRadEngine {
struct SGStandaloneShaderData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CMemBlock header;
    unsigned short shadertype;
    unsigned short apitype;
    unsigned int bytecodesize;
    ::NRadEngine::CMemBlock semantics;
    SGStandaloneShaderData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SGStandaloneShaderData) == 56, "sizeof NRadEngine::SGStandaloneShaderData");
static_assert(offsetof(::NRadEngine::SGStandaloneShaderData, header) == 0, "offsetof NRadEngine::SGStandaloneShaderData::header");
static_assert(offsetof(::NRadEngine::SGStandaloneShaderData, shadertype) == 24, "offsetof NRadEngine::SGStandaloneShaderData::shadertype");
static_assert(offsetof(::NRadEngine::SGStandaloneShaderData, apitype) == 26, "offsetof NRadEngine::SGStandaloneShaderData::apitype");
static_assert(offsetof(::NRadEngine::SGStandaloneShaderData, bytecodesize) == 28, "offsetof NRadEngine::SGStandaloneShaderData::bytecodesize");
static_assert(offsetof(::NRadEngine::SGStandaloneShaderData, semantics) == 32, "offsetof NRadEngine::SGStandaloneShaderData::semantics");
namespace NRadEngine {
class CGStandaloneShaderResource : public ::NRadEngine::CResource {
public:
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SGStandaloneShaderData * shaderdata;
    ::NRadEngine::CMemBlock bytecode;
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
    virtual unsigned __int64 Version() const { return 0x1644bb232ull; }
    CGStandaloneShaderResource(const CPresenceInit &init) : CResource(init), shaderdata(0), bytecode(0, CMemoryContext::CurrentPtr()) {}
    virtual ~CGStandaloneShaderResource() { Reset(); }
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::SGStandaloneShaderData & ShaderData() const;
    const ::NRadEngine::CMemBlock & ByteCode() const;
};
}
static_assert(sizeof(::NRadEngine::CGStandaloneShaderResource) == 120, "sizeof NRadEngine::CGStandaloneShaderResource");
static_assert(offsetof(::NRadEngine::CGStandaloneShaderResource, shaderdata) == 88, "offsetof NRadEngine::CGStandaloneShaderResource::shaderdata");
static_assert(offsetof(::NRadEngine::CGStandaloneShaderResource, bytecode) == 96, "offsetof NRadEngine::CGStandaloneShaderResource::bytecode");
#include "engine/libs/archive/carchive.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/callocatorselect.h"
namespace NRadEngine {
template <class T> class CGStandaloneShader {
public:
    CResourceInstanceT<CGStandaloneShaderResource> resource;
    T shader;
    CGStandaloneShader();
    int Initialize(CSymbol64, CArchive *, CAllocator &, const CMemBlock *);
    void Shutdown();
    const T &Shader() const;
    const CMemBlock *Semantics() const;
    unsigned int Loaded() const;
};
static_assert(sizeof(CGStandaloneShader<SGVertexShader>) == 48, "sizeof CGStandaloneShader<SGVertexShader>");

int CreateStandaloneShader(const SGStandaloneShaderData &, const CMemBlock &, const CMemBlock *, const char *, SGVertexShader &);
int CreateStandaloneShader(const SGStandaloneShaderData &, const CMemBlock &, const CMemBlock *, const char *, SGHullShader &);
int CreateStandaloneShader(const SGStandaloneShaderData &, const CMemBlock &, const CMemBlock *, const char *, SGDomainShader &);
int CreateStandaloneShader(const SGStandaloneShaderData &, const CMemBlock &, const CMemBlock *, const char *, SGPixelShader &);
int CreateStandaloneShader(const SGStandaloneShaderData &, const CMemBlock &, const CMemBlock *, const char *, SGComputeShader &);
void DestroyStandaloneShader(SGVertexShader &);
void DestroyStandaloneShader(SGHullShader &);
void DestroyStandaloneShader(SGDomainShader &);
void DestroyStandaloneShader(SGPixelShader &);
void DestroyStandaloneShader(SGComputeShader &);
}
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CGStandaloneShaderResource::Identity_() { return RAD_SYM("CGStandaloneShaderResource"); }
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SGStandaloneShaderData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(header);
    RAD_INSPECT(shadertype);
    RAD_INSPECT(apitype);
    RAD_INSPECT(bytecodesize);
    RAD_INSPECT(semantics);
    return 0;
}
}
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {
inline SGOpaqueBase<ID3D11ComputeShader>::SGOpaqueBase() : data(0) {}
template <class T> CGStandaloneShader<T>::CGStandaloneShader() {}
}

namespace NRadEngine {
template <class T> inline const T &CGStandaloneShader<T>::Shader() const { RAD_ASSERT(resource.Loaded()); return shader; }
}

namespace NRadEngine {
inline const SGStandaloneShaderData &CGStandaloneShaderResource::ShaderData() const { RAD_ASSERT(shaderdata != nullptr); return *shaderdata; }
template <class T> inline const CMemBlock *CGStandaloneShader<T>::Semantics() const { RAD_ASSERT(resource.Loaded()); return &resource->ShaderData().semantics; }
}

namespace NRadEngine {
inline void CGStandaloneShaderResource::RegisterResourceType()
{
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0x1644bb232, (EAssetSubType)i);
    }
}
}

#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline const CMemBlock &CGStandaloneShaderResource::ByteCode() const { RAD_ASSERT(shaderdata != nullptr); return bytecode; }
template <class T> inline int CGStandaloneShader<T>::Initialize(CSymbol64 name, CArchive *archive, CAllocator &allocator, const CMemBlock *srt)
{
    CAllocatorSelect allocatorselect(&allocator);
    CArchiveSelect archiveselect(archive);
    RAD_CHECK(resource.LoadAndInit(name, 0));
    const SGStandaloneShaderData &shaderdata = resource->ShaderData();
    const CMemBlock &bytecode = resource->ByteCode();
    const char *debugname = name.String();
    RAD_CHECK(CreateStandaloneShader(shaderdata, bytecode, srt, debugname, shader));
    return 0;
}
}

namespace NRadEngine {
template <class T> inline void CGStandaloneShader<T>::Shutdown()
{
    DestroyStandaloneShader(shader);
    OutputError(resource.UnloadAndShutdown(), NWriteLog::eError);
}
}

namespace NRadEngine {
inline unsigned int CGStandaloneShaderResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CGStandaloneShaderResource::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CGStandaloneShaderResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CGStandaloneShaderResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGStandaloneShaderResource::Category_() && a1 == ::NRadEngine::CGStandaloneShaderResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CGStandaloneShaderResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CGStandaloneShaderResource::Version_() { return 5977649714; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
