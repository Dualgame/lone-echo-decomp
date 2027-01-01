#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/data/cgmeshlistdata.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CReal4; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CLinearAllocator; }
namespace NRadEngine { class CGInstancedMesh; }
namespace NRadEngine { class CGMaterial; }
namespace NRadEngine { class CGReflectionProbes; }
namespace NRadEngine { class CGIrradianceVolumes; }
namespace NRadEngine { class CGBoneCache; }
namespace NRadEngine { class CGShaderSetInstance; }
namespace NRadEngine { struct SGLightMapTextures; }
namespace NRadEngine { class CGBuffer; }
namespace NRadEngine { class CGRenderUniformsContext; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { class CGRawVertexBuffer; }
namespace NRadEngine { class CGRawIndexBuffer; }
namespace NRadEngine { struct CGStaticInstanceResourceInit; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CGMeshListData; }
namespace NRadEngine { struct SGStaticInstancesData; }
namespace NRadEngine { struct SGMeshRuntimeData; }
namespace NRadEngine {
struct SInstanceMeshIndices {
public:
    ::NRadEngine::CTableXT<unsigned short> indices;
    unsigned short lodmeshcount[16];
    unsigned short colorsetcount;
    unsigned short lodoffsets[16];
    unsigned short tiercount;
    ::NRadEngine::SPad<4> _pad0;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    void GetIndices(unsigned short, unsigned short, unsigned short **, unsigned short &) const;
    void GetIndices(unsigned short, unsigned short **, unsigned short &) const;
    unsigned short CalculateTierIndex(unsigned short, unsigned short) const;
    unsigned short CalculateMaxLOD() const;
};
}
static_assert(sizeof(::NRadEngine::SInstanceMeshIndices) == 128, "sizeof NRadEngine::SInstanceMeshIndices");
static_assert(offsetof(::NRadEngine::SInstanceMeshIndices, indices) == 0, "offsetof NRadEngine::SInstanceMeshIndices::indices");
static_assert(offsetof(::NRadEngine::SInstanceMeshIndices, lodmeshcount) == 56, "offsetof NRadEngine::SInstanceMeshIndices::lodmeshcount");
static_assert(offsetof(::NRadEngine::SInstanceMeshIndices, colorsetcount) == 88, "offsetof NRadEngine::SInstanceMeshIndices::colorsetcount");
static_assert(offsetof(::NRadEngine::SInstanceMeshIndices, lodoffsets) == 90, "offsetof NRadEngine::SInstanceMeshIndices::lodoffsets");
static_assert(offsetof(::NRadEngine::SInstanceMeshIndices, tiercount) == 122, "offsetof NRadEngine::SInstanceMeshIndices::tiercount");
static_assert(offsetof(::NRadEngine::SInstanceMeshIndices, _pad0) == 124, "offsetof NRadEngine::SInstanceMeshIndices::_pad0");
namespace NRadEngine {
struct SGStaticInstanceTypeData {
public:
    unsigned int startoffset;
    unsigned int visoffset;
    unsigned int datacount;
    unsigned int vertexsize;
    unsigned int prevxformoffset;
    unsigned int dyninstgioffset;
    unsigned int totalnuminstances;
    unsigned int lodfadecount_lodidx;
    unsigned short numinsttypes;
    unsigned short insttypeidx;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGStaticInstanceTypeData) == 36, "sizeof NRadEngine::SGStaticInstanceTypeData");
static_assert(offsetof(::NRadEngine::SGStaticInstanceTypeData, startoffset) == 0, "offsetof NRadEngine::SGStaticInstanceTypeData::startoffset");
static_assert(offsetof(::NRadEngine::SGStaticInstanceTypeData, visoffset) == 4, "offsetof NRadEngine::SGStaticInstanceTypeData::visoffset");
static_assert(offsetof(::NRadEngine::SGStaticInstanceTypeData, datacount) == 8, "offsetof NRadEngine::SGStaticInstanceTypeData::datacount");
static_assert(offsetof(::NRadEngine::SGStaticInstanceTypeData, vertexsize) == 12, "offsetof NRadEngine::SGStaticInstanceTypeData::vertexsize");
static_assert(offsetof(::NRadEngine::SGStaticInstanceTypeData, prevxformoffset) == 16, "offsetof NRadEngine::SGStaticInstanceTypeData::prevxformoffset");
static_assert(offsetof(::NRadEngine::SGStaticInstanceTypeData, dyninstgioffset) == 20, "offsetof NRadEngine::SGStaticInstanceTypeData::dyninstgioffset");
static_assert(offsetof(::NRadEngine::SGStaticInstanceTypeData, totalnuminstances) == 24, "offsetof NRadEngine::SGStaticInstanceTypeData::totalnuminstances");
static_assert(offsetof(::NRadEngine::SGStaticInstanceTypeData, lodfadecount_lodidx) == 28, "offsetof NRadEngine::SGStaticInstanceTypeData::lodfadecount_lodidx");
static_assert(offsetof(::NRadEngine::SGStaticInstanceTypeData, numinsttypes) == 32, "offsetof NRadEngine::SGStaticInstanceTypeData::numinsttypes");
static_assert(offsetof(::NRadEngine::SGStaticInstanceTypeData, insttypeidx) == 34, "offsetof NRadEngine::SGStaticInstanceTypeData::insttypeidx");
namespace NRadEngine {
struct SGStaticInstanceLODData {
public:
    struct SHierLOD;
    ::NRadEngine::CTableA<::NRadEngine::CReal4,16> nodes;
    ::NRadEngine::CTableA<::NRadEngine::CReal4,16> lodfadeslopeoffs;
    ::NRadEngine::CTable<::NRadEngine::SGStaticInstanceLODData::SHierLOD> hierlods;
    ::NRadEngine::CTable<unsigned short> nodelookup;
    unsigned __int64 totalnumlods = 0;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SGStaticInstanceLODData) == 232, "sizeof NRadEngine::SGStaticInstanceLODData");
static_assert(offsetof(::NRadEngine::SGStaticInstanceLODData, nodes) == 0, "offsetof NRadEngine::SGStaticInstanceLODData::nodes");
static_assert(offsetof(::NRadEngine::SGStaticInstanceLODData, lodfadeslopeoffs) == 56, "offsetof NRadEngine::SGStaticInstanceLODData::lodfadeslopeoffs");
static_assert(offsetof(::NRadEngine::SGStaticInstanceLODData, hierlods) == 112, "offsetof NRadEngine::SGStaticInstanceLODData::hierlods");
static_assert(offsetof(::NRadEngine::SGStaticInstanceLODData, nodelookup) == 168, "offsetof NRadEngine::SGStaticInstanceLODData::nodelookup");
static_assert(offsetof(::NRadEngine::SGStaticInstanceLODData, totalnumlods) == 224, "offsetof NRadEngine::SGStaticInstanceLODData::totalnumlods");
struct NRadEngine::SGStaticInstanceLODData::SHierLOD {
public:
    unsigned int parent;
    unsigned int firstchild;
    unsigned int numchildren;
    int Serialize(::NRadEngine::CSerializer &);
};
static_assert(sizeof(::NRadEngine::SGStaticInstanceLODData::SHierLOD) == 12, "sizeof NRadEngine::SGStaticInstanceLODData::SHierLOD");
static_assert(offsetof(::NRadEngine::SGStaticInstanceLODData::SHierLOD, parent) == 0, "offsetof NRadEngine::SGStaticInstanceLODData::SHierLOD::parent");
static_assert(offsetof(::NRadEngine::SGStaticInstanceLODData::SHierLOD, firstchild) == 4, "offsetof NRadEngine::SGStaticInstanceLODData::SHierLOD::firstchild");
static_assert(offsetof(::NRadEngine::SGStaticInstanceLODData::SHierLOD, numchildren) == 8, "offsetof NRadEngine::SGStaticInstanceLODData::SHierLOD::numchildren");
namespace NRadEngine {
struct SGStaticInstancesData {
public:
    ::NRadEngine::SGStaticInstanceLODData lod;
    ::NRadEngine::CGMeshListData meshlist;
    ::NRadEngine::CTable<unsigned int> instancescount;
    ::NRadEngine::CTable<unsigned int> instanceoffsets;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> irrsamplelocs;
    ::NRadEngine::CTable<unsigned char> dirlightmasks;
    ::NRadEngine::CTable<unsigned short> visstrlookup;
    ::NRadEngine::CTable<unsigned int> lodfadelookup;
    ::NRadEngine::CTable<::NRadEngine::CFlagsT<unsigned int,1> > ditherfadeflags;
    unsigned int totalinstances = 0;
    unsigned int numvisentries = 0;
    unsigned int instancedataoffset = 0;
    unsigned int instancedatasize = 0;
    unsigned int instancetypedataoffset = 0;
    unsigned int instancetypedatasize = 0;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SGStaticInstancesData) == 1112, "sizeof NRadEngine::SGStaticInstancesData");
static_assert(offsetof(::NRadEngine::SGStaticInstancesData, lod) == 0, "offsetof NRadEngine::SGStaticInstancesData::lod");
static_assert(offsetof(::NRadEngine::SGStaticInstancesData, meshlist) == 232, "offsetof NRadEngine::SGStaticInstancesData::meshlist");
static_assert(offsetof(::NRadEngine::SGStaticInstancesData, instancescount) == 696, "offsetof NRadEngine::SGStaticInstancesData::instancescount");
static_assert(offsetof(::NRadEngine::SGStaticInstancesData, instanceoffsets) == 752, "offsetof NRadEngine::SGStaticInstancesData::instanceoffsets");
static_assert(offsetof(::NRadEngine::SGStaticInstancesData, irrsamplelocs) == 808, "offsetof NRadEngine::SGStaticInstancesData::irrsamplelocs");
static_assert(offsetof(::NRadEngine::SGStaticInstancesData, dirlightmasks) == 864, "offsetof NRadEngine::SGStaticInstancesData::dirlightmasks");
static_assert(offsetof(::NRadEngine::SGStaticInstancesData, visstrlookup) == 920, "offsetof NRadEngine::SGStaticInstancesData::visstrlookup");
static_assert(offsetof(::NRadEngine::SGStaticInstancesData, lodfadelookup) == 976, "offsetof NRadEngine::SGStaticInstancesData::lodfadelookup");
static_assert(offsetof(::NRadEngine::SGStaticInstancesData, ditherfadeflags) == 1032, "offsetof NRadEngine::SGStaticInstancesData::ditherfadeflags");
static_assert(offsetof(::NRadEngine::SGStaticInstancesData, totalinstances) == 1088, "offsetof NRadEngine::SGStaticInstancesData::totalinstances");
static_assert(offsetof(::NRadEngine::SGStaticInstancesData, numvisentries) == 1092, "offsetof NRadEngine::SGStaticInstancesData::numvisentries");
static_assert(offsetof(::NRadEngine::SGStaticInstancesData, instancedataoffset) == 1096, "offsetof NRadEngine::SGStaticInstancesData::instancedataoffset");
static_assert(offsetof(::NRadEngine::SGStaticInstancesData, instancedatasize) == 1100, "offsetof NRadEngine::SGStaticInstancesData::instancedatasize");
static_assert(offsetof(::NRadEngine::SGStaticInstancesData, instancetypedataoffset) == 1104, "offsetof NRadEngine::SGStaticInstancesData::instancetypedataoffset");
static_assert(offsetof(::NRadEngine::SGStaticInstancesData, instancetypedatasize) == 1108, "offsetof NRadEngine::SGStaticInstancesData::instancetypedatasize");
namespace NRadEngine {
struct CGStaticInstanceResourceInit {
public:
    ::NRadEngine::CLinearAllocator * gpulinearallocator;
    ::NRadEngine::CTableXT<::NRadEngine::CGInstancedMesh> * instances;
    const ::NRadEngine::CTableXT<::NRadEngine::CGMaterial> * scenematerials;
    unsigned int enablepropediting;
    unsigned short enabledynamicsh;
    unsigned short createreflectionuniforms;
    ::NRadEngine::CGReflectionProbes * reflectionprobes;
    ::NRadEngine::CGIrradianceVolumes * irrvolumes;
    const ::NRadEngine::CGBoneCache * bonecache;
    const ::NRadEngine::CTableXT<::NRadEngine::CGShaderSetInstance> * shadersets;
    const ::NRadEngine::SGLightMapTextures * lightmaptextures;
    unsigned __int64 numlightmaptextures;
    const ::NRadEngine::CGBuffer * visbuffer;
    const ::NRadEngine::CGBuffer * globaldatabuffer;
    const ::NRadEngine::CGBuffer * lodfadeamtbuffer;
    const ::NRadEngine::CGBuffer * lodfadeoffsbuffer;
    const ::NRadEngine::CGBuffer * probeboxesbuffer;
    const ::NRadEngine::CGRenderUniformsContext * uniformcontext;
    ::NRadEngine::CLinearAllocator * drawdataallocator;
    const ::NRadEngine::SGBufferInput * dirlightbuffer;
};
}
static_assert(sizeof(::NRadEngine::CGStaticInstanceResourceInit) == 144, "sizeof NRadEngine::CGStaticInstanceResourceInit");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, gpulinearallocator) == 0, "offsetof NRadEngine::CGStaticInstanceResourceInit::gpulinearallocator");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, instances) == 8, "offsetof NRadEngine::CGStaticInstanceResourceInit::instances");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, scenematerials) == 16, "offsetof NRadEngine::CGStaticInstanceResourceInit::scenematerials");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, enablepropediting) == 24, "offsetof NRadEngine::CGStaticInstanceResourceInit::enablepropediting");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, enabledynamicsh) == 28, "offsetof NRadEngine::CGStaticInstanceResourceInit::enabledynamicsh");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, createreflectionuniforms) == 30, "offsetof NRadEngine::CGStaticInstanceResourceInit::createreflectionuniforms");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, reflectionprobes) == 32, "offsetof NRadEngine::CGStaticInstanceResourceInit::reflectionprobes");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, irrvolumes) == 40, "offsetof NRadEngine::CGStaticInstanceResourceInit::irrvolumes");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, bonecache) == 48, "offsetof NRadEngine::CGStaticInstanceResourceInit::bonecache");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, shadersets) == 56, "offsetof NRadEngine::CGStaticInstanceResourceInit::shadersets");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, lightmaptextures) == 64, "offsetof NRadEngine::CGStaticInstanceResourceInit::lightmaptextures");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, numlightmaptextures) == 72, "offsetof NRadEngine::CGStaticInstanceResourceInit::numlightmaptextures");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, visbuffer) == 80, "offsetof NRadEngine::CGStaticInstanceResourceInit::visbuffer");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, globaldatabuffer) == 88, "offsetof NRadEngine::CGStaticInstanceResourceInit::globaldatabuffer");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, lodfadeamtbuffer) == 96, "offsetof NRadEngine::CGStaticInstanceResourceInit::lodfadeamtbuffer");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, lodfadeoffsbuffer) == 104, "offsetof NRadEngine::CGStaticInstanceResourceInit::lodfadeoffsbuffer");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, probeboxesbuffer) == 112, "offsetof NRadEngine::CGStaticInstanceResourceInit::probeboxesbuffer");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, uniformcontext) == 120, "offsetof NRadEngine::CGStaticInstanceResourceInit::uniformcontext");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, drawdataallocator) == 128, "offsetof NRadEngine::CGStaticInstanceResourceInit::drawdataallocator");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResourceInit, dirlightbuffer) == 136, "offsetof NRadEngine::CGStaticInstanceResourceInit::dirlightbuffer");
namespace NRadEngine {
class CGStaticInstanceResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::SGStaticInstancesData data;
    ::NRadEngine::CTableXT<::NRadEngine::CGRawVertexBuffer> vertexbuffers;
    ::NRadEngine::CTableXT<::NRadEngine::CGRawIndexBuffer> indexbuffers;
    ::NRadEngine::CTableXT<::NRadEngine::CGBuffer> morphbuffers;
    ::NRadEngine::CTableXT<::NRadEngine::CGBuffer> morphindexbuffers;
    ::NRadEngine::CGBuffer offsetbuffer;
    ::NRadEngine::CTableXT<::NRadEngine::SGBufferInput> offsetbufferviews;
    ::NRadEngine::CGBuffer globaldatabuffer;
protected:
    void InitializeDrawData(::NRadEngine::CGStaticInstanceResourceInit &) const;
public:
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
    virtual unsigned __int64 Version() const { return 0x595b2468; }
    CGStaticInstanceResource(const CPresenceInit &init) : CResource(init) {}
    virtual ~CGStaticInstanceResource() { Reset(); }
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    int InitInstanceRange(::NRadEngine::CGStaticInstanceResourceInit &, unsigned __int64, unsigned __int64, const ::NRadEngine::CTable<::NRadEngine::C3Vector> &) const;
    const ::NRadEngine::CGMeshListData & MeshListData() const;
    const ::NRadEngine::SGStaticInstancesData & InstancesData() const;
    const ::NRadEngine::CGRawVertexBuffer & VertexBuffer(unsigned __int64) const;
    const ::NRadEngine::CGRawIndexBuffer & IndexBuffer(unsigned __int64) const;
    const ::NRadEngine::CGBuffer & MorphTargetBuffer(unsigned __int64) const;
    const ::NRadEngine::CGBuffer & MorphIndexBuffer(unsigned __int64) const;
    const ::NRadEngine::CGBuffer & GlobalDataBuffer() const;
    const ::NRadEngine::SGBufferInput & OffsetBuffer(unsigned __int64) const;
    unsigned __int64 NumMeshes() const;
    void GetMeshRuntimeData(unsigned __int64, ::NRadEngine::SGMeshRuntimeData &) const;
    unsigned int HasInstances() const;
};
}
static_assert(sizeof(::NRadEngine::CGStaticInstanceResource) == 1576, "sizeof NRadEngine::CGStaticInstanceResource");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResource, data) == 88, "offsetof NRadEngine::CGStaticInstanceResource::data");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResource, vertexbuffers) == 1200, "offsetof NRadEngine::CGStaticInstanceResource::vertexbuffers");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResource, indexbuffers) == 1256, "offsetof NRadEngine::CGStaticInstanceResource::indexbuffers");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResource, morphbuffers) == 1312, "offsetof NRadEngine::CGStaticInstanceResource::morphbuffers");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResource, morphindexbuffers) == 1368, "offsetof NRadEngine::CGStaticInstanceResource::morphindexbuffers");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResource, offsetbuffer) == 1424, "offsetof NRadEngine::CGStaticInstanceResource::offsetbuffer");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResource, offsetbufferviews) == 1472, "offsetof NRadEngine::CGStaticInstanceResource::offsetbufferviews");
static_assert(offsetof(::NRadEngine::CGStaticInstanceResource, globaldatabuffer) == 1528, "offsetof NRadEngine::CGStaticInstanceResource::globaldatabuffer");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CGStaticInstanceResource::Identity_() { return RAD_SYM("CGStaticInstanceResource"); }
}

inline const ::NRadEngine::SGStaticInstancesData & NRadEngine::CGStaticInstanceResource::InstancesData() const { return data; }

#include "essentials/cstream.h"
#include "error/errormacros.h"
#include "containers/ctablext.h"
#include "simd/creal4.h"
namespace NRadEngine {
inline int SGStaticInstanceLODData::AttachToStream(CStream &stream)
{
    RAD_RETURN_ON_ERROR(nodes.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(lodfadeslopeoffs.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(hierlods.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(nodelookup.AttachToStream(stream));
    return stream.Read(1, &totalnumlods);
}
inline int SGStaticInstancesData::AttachToStream(CStream &stream)
{
    RAD_RETURN_ON_ERROR(lod.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(meshlist.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(instancescount.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(instanceoffsets.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(irrsamplelocs.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(dirlightmasks.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(visstrlookup.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(lodfadelookup.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(ditherfadeflags.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(stream.Read(1, &totalinstances));
    RAD_RETURN_ON_ERROR(stream.Read(1, &numvisentries));
    RAD_RETURN_ON_ERROR(stream.Read(1, &instancedataoffset));
    RAD_RETURN_ON_ERROR(stream.Read(1, &instancedatasize));
    RAD_RETURN_ON_ERROR(stream.Read(1, &instancetypedataoffset));
    return stream.Read(1, &instancetypedatasize);
}
}

inline const ::NRadEngine::CGMeshListData & NRadEngine::CGStaticInstanceResource::MeshListData() const { return data.meshlist; }

namespace NRadEngine {
inline void CGStaticInstanceResource::RegisterResourceType()
{
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 type = AssetType_((EAssetSubType)i);
        if (type != kEmptySymbol)
            RegisterAssetType(Identity_(), type, 0x595b2468, (EAssetSubType)i);
    }
}
}
inline const ::NRadEngine::CGBuffer & NRadEngine::CGStaticInstanceResource::GlobalDataBuffer() const { return globaldatabuffer; }
inline unsigned __int64 NRadEngine::CGStaticInstanceResource::NumMeshes() const { return data.meshlist.meshes.Used(); }

#include "gs/cgbuffer.h"
namespace NRadEngine {
inline const CGBuffer &CGStaticInstanceResource::MorphTargetBuffer(unsigned __int64 idx) const { return morphbuffers[idx]; }
inline const CGBuffer &CGStaticInstanceResource::MorphIndexBuffer(unsigned __int64 idx) const { return morphindexbuffers[idx]; }
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CGStaticInstanceResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CGStaticInstanceResource::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

#include "gs/cginstancedmesh.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CGStaticInstanceResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline unsigned int NRadEngine::CGStaticInstanceResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGStaticInstanceResource::Category_() && a1 == ::NRadEngine::CGStaticInstanceResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CGStaticInstanceResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CGStaticInstanceResource::Version_() { return 1499145320; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
}
