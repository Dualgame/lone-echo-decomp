#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/gs/data/cgmeshlistdata.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CGMeshData; }
namespace NRadEngine { class CGVertexBufferData; }
namespace NRadEngine { class CGIndexBufferData; }
namespace NRadEngine { class CGRenderParams; }
namespace NRadEngine { class CGRawVertexBuffer; }
namespace NRadEngine { class CGRawIndexBuffer; }
namespace NRadEngine { class CGBuffer; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CGMeshListData; }
namespace NRadEngine { struct SGMeshRuntimeData; }
namespace NRadEngine {
struct SGMeshRuntimeData {
public:
    const ::NRadEngine::CGMeshData * meshdata;
    const ::NRadEngine::CGVertexBufferData * vbdata;
    const ::NRadEngine::CGIndexBufferData * ibdata;
    const ::NRadEngine::CGVertexBufferData * morphdata;
    const ::NRadEngine::CGIndexBufferData * mibdata;
    const ::NRadEngine::CGRenderParams * renderparams;
    const ::NRadEngine::CGRawVertexBuffer * rawvb;
    const ::NRadEngine::CGRawIndexBuffer * rawib;
    const ::NRadEngine::CGBuffer * cbuffer;
    SGMeshRuntimeData();
};
}
static_assert(sizeof(::NRadEngine::SGMeshRuntimeData) == 72, "sizeof NRadEngine::SGMeshRuntimeData");
static_assert(offsetof(::NRadEngine::SGMeshRuntimeData, meshdata) == 0, "offsetof NRadEngine::SGMeshRuntimeData::meshdata");
static_assert(offsetof(::NRadEngine::SGMeshRuntimeData, vbdata) == 8, "offsetof NRadEngine::SGMeshRuntimeData::vbdata");
static_assert(offsetof(::NRadEngine::SGMeshRuntimeData, ibdata) == 16, "offsetof NRadEngine::SGMeshRuntimeData::ibdata");
static_assert(offsetof(::NRadEngine::SGMeshRuntimeData, morphdata) == 24, "offsetof NRadEngine::SGMeshRuntimeData::morphdata");
static_assert(offsetof(::NRadEngine::SGMeshRuntimeData, mibdata) == 32, "offsetof NRadEngine::SGMeshRuntimeData::mibdata");
static_assert(offsetof(::NRadEngine::SGMeshRuntimeData, renderparams) == 40, "offsetof NRadEngine::SGMeshRuntimeData::renderparams");
static_assert(offsetof(::NRadEngine::SGMeshRuntimeData, rawvb) == 48, "offsetof NRadEngine::SGMeshRuntimeData::rawvb");
static_assert(offsetof(::NRadEngine::SGMeshRuntimeData, rawib) == 56, "offsetof NRadEngine::SGMeshRuntimeData::rawib");
static_assert(offsetof(::NRadEngine::SGMeshRuntimeData, cbuffer) == 64, "offsetof NRadEngine::SGMeshRuntimeData::cbuffer");
namespace NRadEngine {
class CGMeshListResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::CGMeshListData data;
    ::NRadEngine::CTableXT<::NRadEngine::CGRawVertexBuffer> vertexbuffers;
    ::NRadEngine::CTableXT<::NRadEngine::CGRawIndexBuffer> indexbuffers;
    ::NRadEngine::CTableXT<::NRadEngine::CGBuffer> morphbuffers;
    ::NRadEngine::CTableXT<::NRadEngine::CGBuffer> morphindexbuffers;
    ::NRadEngine::CTable<void *> vbmem;
    ::NRadEngine::CTable<void *> ibmem;
    ::NRadEngine::CTableXT<::NRadEngine::CGBuffer> cbuffers;
    static const unsigned __int64 kDataVersion;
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
    virtual unsigned __int64 Version() const;
    CGMeshListResource(const ::NRadEngine::CPresenceInit &);
    virtual ~CGMeshListResource();
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::CGMeshListData & Data() const;
    const ::NRadEngine::CGRawVertexBuffer & VertexBuffer(unsigned __int64) const;
    const ::NRadEngine::CGRawIndexBuffer & IndexBuffer(unsigned __int64) const;
    const ::NRadEngine::CGBuffer & MorphTargetBuffer(unsigned __int64) const;
    const ::NRadEngine::CGBuffer & MorphIndexBuffer(unsigned __int64) const;
    void * const VertexMemory(unsigned __int64) const;
    void * const IndexMemory(unsigned __int64) const;
    void GetMeshRuntimeData(unsigned __int64, ::NRadEngine::SGMeshRuntimeData &) const;
};
}
static_assert(sizeof(::NRadEngine::CGMeshListResource) == 944, "sizeof NRadEngine::CGMeshListResource");
static_assert(offsetof(::NRadEngine::CGMeshListResource, data) == 88, "offsetof NRadEngine::CGMeshListResource::data");
static_assert(offsetof(::NRadEngine::CGMeshListResource, vertexbuffers) == 552, "offsetof NRadEngine::CGMeshListResource::vertexbuffers");
static_assert(offsetof(::NRadEngine::CGMeshListResource, indexbuffers) == 608, "offsetof NRadEngine::CGMeshListResource::indexbuffers");
static_assert(offsetof(::NRadEngine::CGMeshListResource, morphbuffers) == 664, "offsetof NRadEngine::CGMeshListResource::morphbuffers");
static_assert(offsetof(::NRadEngine::CGMeshListResource, morphindexbuffers) == 720, "offsetof NRadEngine::CGMeshListResource::morphindexbuffers");
static_assert(offsetof(::NRadEngine::CGMeshListResource, vbmem) == 776, "offsetof NRadEngine::CGMeshListResource::vbmem");
static_assert(offsetof(::NRadEngine::CGMeshListResource, ibmem) == 832, "offsetof NRadEngine::CGMeshListResource::ibmem");
static_assert(offsetof(::NRadEngine::CGMeshListResource, cbuffers) == 888, "offsetof NRadEngine::CGMeshListResource::cbuffers");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CGMeshListResource::Identity_() { return RAD_SYM("CGMeshListResource"); }
}

inline const ::NRadEngine::CGMeshListData & NRadEngine::CGMeshListResource::Data() const { return data; }

namespace NRadEngine {
inline void CGMeshListResource::RegisterResourceType()
{
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0x595b2468, (EAssetSubType)i);
    }
}
}

#include "gs/cgbuffer.h"
namespace NRadEngine {
inline const CGBuffer &CGMeshListResource::MorphTargetBuffer(unsigned __int64 idx) const { return morphbuffers[idx]; }
inline const CGBuffer &CGMeshListResource::MorphIndexBuffer(unsigned __int64 idx) const { return morphindexbuffers[idx]; }
}

namespace NRadEngine {
inline unsigned int CGMeshListResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline unsigned __int64 CGMeshListResource::Version() const { return 0x595b2468; }
}

namespace NRadEngine {
inline void CGMeshListResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

#include "gs/cgrawindexbuffer.h"
#include "gs/cgrawvertexbuffer.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SGMeshRuntimeData::SGMeshRuntimeData() : meshdata(nullptr), vbdata(nullptr), ibdata(nullptr), morphdata(nullptr), mibdata(nullptr), renderparams(nullptr), rawvb(nullptr), rawib(nullptr), cbuffer(nullptr) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CGMeshListResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CGMeshListResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGMeshListResource::Category_() && a1 == ::NRadEngine::CGMeshListResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CGMeshListResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CGMeshListResource::Version_() { return 1499145320; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
