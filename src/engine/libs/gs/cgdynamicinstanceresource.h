#pragma once
#include "gs/cgrawvertexbuffer.h"
#include "gs/cgrawindexbuffer.h"

#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/data/cgmeshlistdata.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SGDynamicInstanceLODData; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CGRawVertexBuffer; }
namespace NRadEngine { class CGRawIndexBuffer; }
namespace NRadEngine { class CGBuffer; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CGMeshListData; }
namespace NRadEngine { struct SGDynamicInstancesData; }
namespace NRadEngine { struct SGMeshRuntimeData; }
namespace NRadEngine {
struct SGDynamicInstanceLODData {
public:
    unsigned short meshindex;
    unsigned short nummeshes;
    float nearfadestart;
    float nearfadeend;
    float farfadestart;
    float farfadeend;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGDynamicInstanceLODData) == 20, "sizeof NRadEngine::SGDynamicInstanceLODData");
static_assert(offsetof(::NRadEngine::SGDynamicInstanceLODData, meshindex) == 0, "offsetof NRadEngine::SGDynamicInstanceLODData::meshindex");
static_assert(offsetof(::NRadEngine::SGDynamicInstanceLODData, nummeshes) == 2, "offsetof NRadEngine::SGDynamicInstanceLODData::nummeshes");
static_assert(offsetof(::NRadEngine::SGDynamicInstanceLODData, nearfadestart) == 4, "offsetof NRadEngine::SGDynamicInstanceLODData::nearfadestart");
static_assert(offsetof(::NRadEngine::SGDynamicInstanceLODData, nearfadeend) == 8, "offsetof NRadEngine::SGDynamicInstanceLODData::nearfadeend");
static_assert(offsetof(::NRadEngine::SGDynamicInstanceLODData, farfadestart) == 12, "offsetof NRadEngine::SGDynamicInstanceLODData::farfadestart");
static_assert(offsetof(::NRadEngine::SGDynamicInstanceLODData, farfadeend) == 16, "offsetof NRadEngine::SGDynamicInstanceLODData::farfadeend");
namespace NRadEngine {
struct SGDynamicInstancesData {
public:
    ::NRadEngine::CGMeshListData meshlist;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> materials;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> shadersets;
    ::NRadEngine::CTable<::NRadEngine::SGDynamicInstanceLODData> lods;
    ::NRadEngine::CSymbol64 lightmapsid;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SGDynamicInstancesData) == 640, "sizeof NRadEngine::SGDynamicInstancesData");
static_assert(offsetof(::NRadEngine::SGDynamicInstancesData, meshlist) == 0, "offsetof NRadEngine::SGDynamicInstancesData::meshlist");
static_assert(offsetof(::NRadEngine::SGDynamicInstancesData, materials) == 464, "offsetof NRadEngine::SGDynamicInstancesData::materials");
static_assert(offsetof(::NRadEngine::SGDynamicInstancesData, shadersets) == 520, "offsetof NRadEngine::SGDynamicInstancesData::shadersets");
static_assert(offsetof(::NRadEngine::SGDynamicInstancesData, lods) == 576, "offsetof NRadEngine::SGDynamicInstancesData::lods");
static_assert(offsetof(::NRadEngine::SGDynamicInstancesData, lightmapsid) == 632, "offsetof NRadEngine::SGDynamicInstancesData::lightmapsid");
namespace NRadEngine {
class CGDynamicInstanceResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::SGDynamicInstancesData data;
    ::NRadEngine::CTableXT<::NRadEngine::CGRawVertexBuffer> vertexbuffers;
    ::NRadEngine::CTableXT<::NRadEngine::CGRawIndexBuffer> indexbuffers;
    ::NRadEngine::CTableXT<::NRadEngine::CGBuffer> morphbuffers;
    ::NRadEngine::CTableXT<::NRadEngine::CGBuffer> morphindexbuffers;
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
    virtual unsigned __int64 Version() const { return 0x596fe2f2; }
    CGDynamicInstanceResource(const CPresenceInit &init)
        : CResource(init) {}
    virtual ~CGDynamicInstanceResource() { Reset(); }
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::CGMeshListData & MeshListData() const;
    const ::NRadEngine::SGDynamicInstancesData & InstancesData() const;
    const ::NRadEngine::CGRawVertexBuffer & VertexBuffer(unsigned __int64) const;
    const ::NRadEngine::CGRawIndexBuffer & IndexBuffer(unsigned __int64) const;
    const ::NRadEngine::CGBuffer & MorphTargetBuffer(unsigned __int64) const;
    const ::NRadEngine::CGBuffer & MorphIndexBuffer(unsigned __int64) const;
    unsigned __int64 NumMeshes() const;
    void GetMeshRuntimeData(unsigned __int64, ::NRadEngine::SGMeshRuntimeData &) const;
};
}
static_assert(sizeof(::NRadEngine::CGDynamicInstanceResource) == 952, "sizeof NRadEngine::CGDynamicInstanceResource");
static_assert(offsetof(::NRadEngine::CGDynamicInstanceResource, data) == 88, "offsetof NRadEngine::CGDynamicInstanceResource::data");
static_assert(offsetof(::NRadEngine::CGDynamicInstanceResource, vertexbuffers) == 728, "offsetof NRadEngine::CGDynamicInstanceResource::vertexbuffers");
static_assert(offsetof(::NRadEngine::CGDynamicInstanceResource, indexbuffers) == 784, "offsetof NRadEngine::CGDynamicInstanceResource::indexbuffers");
static_assert(offsetof(::NRadEngine::CGDynamicInstanceResource, morphbuffers) == 840, "offsetof NRadEngine::CGDynamicInstanceResource::morphbuffers");
static_assert(offsetof(::NRadEngine::CGDynamicInstanceResource, morphindexbuffers) == 896, "offsetof NRadEngine::CGDynamicInstanceResource::morphindexbuffers");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CGDynamicInstanceResource::Identity_() { return RAD_SYM("CGDynamicInstanceResource"); }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline const SGDynamicInstancesData &CGDynamicInstanceResource::InstancesData() const { return data; }
}

namespace NRadEngine {
inline const CGMeshListData &CGDynamicInstanceResource::MeshListData() const { return data.meshlist; }
}

#include "essentials/cstream.h"
#include "error/errormacros.h"
#include "containers/ctablext.h"
namespace NRadEngine {
inline int SGDynamicInstancesData::AttachToStream(CStream &stream)
{
    RAD_RETURN_ON_ERROR(meshlist.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(materials.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(shadersets.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(lods.AttachToStream(stream));
    return stream.Read(1, &lightmapsid);
}
}

namespace NRadEngine {
inline void CGDynamicInstanceResource::RegisterResourceType()
{
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0x596fe2f2, (EAssetSubType)i);
    }
}
}

#include "gs/cgbuffer.h"
namespace NRadEngine {
inline const CGBuffer &CGDynamicInstanceResource::MorphTargetBuffer(unsigned __int64 idx) const { return morphbuffers[idx]; }
inline const CGBuffer &CGDynamicInstanceResource::MorphIndexBuffer(unsigned __int64 idx) const { return morphindexbuffers[idx]; }
}

#include "gs/cgrawvertexbuffer.h"
#include "gs/cgrawindexbuffer.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline void CGDynamicInstanceResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { CGDynamicInstanceResource::StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
inline unsigned int CGDynamicInstanceResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CGDynamicInstanceResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CGDynamicInstanceResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGDynamicInstanceResource::Category_() && a1 == ::NRadEngine::CGDynamicInstanceResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CGDynamicInstanceResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CGDynamicInstanceResource::Version_() { return 1500504818; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
