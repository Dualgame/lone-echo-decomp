#pragma once
#include "engine/libs/gs/cgbuffer.h"

#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/numerics/c44matrix.h"
#include <stddef.h>
namespace NRadEngine { struct SGIrradianceTextures; }
namespace NRadEngine { class CGBuffer; }
namespace NRadEngine { class CGIrradianceVolumesData; }
namespace NRadEngine { class CGTextureResource; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class C3iVector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { struct SGTextureData; }
namespace NRadEngine { struct SGForwardLight; }
namespace NRadEngine { struct SGIrradianceQuery; }
namespace NRadEngine { struct SGIrradianceVolumeData; }
namespace NRadEngine {
struct SGIrradianceTextures {
public:
    ::NRadEngine::SGTexture irradiance[9];
    ::NRadEngine::SGTexture dirlightshadowvolume;
    ::NRadEngine::SGTexture lightshadowvolume;
    ::NRadEngine::SGTexture diffuseirradiance;
};
}
static_assert(sizeof(::NRadEngine::SGIrradianceTextures) == 96, "sizeof NRadEngine::SGIrradianceTextures");
static_assert(offsetof(::NRadEngine::SGIrradianceTextures, irradiance) == 0, "offsetof NRadEngine::SGIrradianceTextures::irradiance");
static_assert(offsetof(::NRadEngine::SGIrradianceTextures, dirlightshadowvolume) == 72, "offsetof NRadEngine::SGIrradianceTextures::dirlightshadowvolume");
static_assert(offsetof(::NRadEngine::SGIrradianceTextures, lightshadowvolume) == 80, "offsetof NRadEngine::SGIrradianceTextures::lightshadowvolume");
static_assert(offsetof(::NRadEngine::SGIrradianceTextures, diffuseirradiance) == 88, "offsetof NRadEngine::SGIrradianceTextures::diffuseirradiance");
namespace NRadEngine {
struct SGIrradianceQuery {
public:
    ::NRadEngine::C44Matrix irradiancetransform;
    unsigned int basistype;
    unsigned int basiscount;
    unsigned int dirlightinfluencetype;
    unsigned int dirlightidx;
    unsigned int volumeindex;
    ::NRadEngine::SPad<4> _pad;
    const ::NRadEngine::SGIrradianceTextures * irradiancetextures;
    const ::NRadEngine::CGBuffer * irradiancecbuffer;
    void Reset();
};
}
static_assert(sizeof(::NRadEngine::SGIrradianceQuery) == 104, "sizeof NRadEngine::SGIrradianceQuery");
static_assert(offsetof(::NRadEngine::SGIrradianceQuery, irradiancetransform) == 0, "offsetof NRadEngine::SGIrradianceQuery::irradiancetransform");
static_assert(offsetof(::NRadEngine::SGIrradianceQuery, basistype) == 64, "offsetof NRadEngine::SGIrradianceQuery::basistype");
static_assert(offsetof(::NRadEngine::SGIrradianceQuery, basiscount) == 68, "offsetof NRadEngine::SGIrradianceQuery::basiscount");
static_assert(offsetof(::NRadEngine::SGIrradianceQuery, dirlightinfluencetype) == 72, "offsetof NRadEngine::SGIrradianceQuery::dirlightinfluencetype");
static_assert(offsetof(::NRadEngine::SGIrradianceQuery, dirlightidx) == 76, "offsetof NRadEngine::SGIrradianceQuery::dirlightidx");
static_assert(offsetof(::NRadEngine::SGIrradianceQuery, volumeindex) == 80, "offsetof NRadEngine::SGIrradianceQuery::volumeindex");
static_assert(offsetof(::NRadEngine::SGIrradianceQuery, _pad) == 84, "offsetof NRadEngine::SGIrradianceQuery::_pad");
static_assert(offsetof(::NRadEngine::SGIrradianceQuery, irradiancetextures) == 88, "offsetof NRadEngine::SGIrradianceQuery::irradiancetextures");
static_assert(offsetof(::NRadEngine::SGIrradianceQuery, irradiancecbuffer) == 96, "offsetof NRadEngine::SGIrradianceQuery::irradiancecbuffer");
namespace NRadEngine {
class CGIrradianceVolumes {
public:
    static const ::NRadEngine::CSymbol64 kIrradianceTextureName[12];
    static const ::NRadEngine::CSymbol64 kDirLightShadowVolumeName;
    static const ::NRadEngine::CSymbol64 kLightShadowVolumeName;
    const ::NRadEngine::CGIrradianceVolumesData * attacheddata;
    ::NRadEngine::CTable<::NRadEngine::SGIrradianceTextures *> irrtextures;
    ::NRadEngine::CTable<::NRadEngine::CGTextureResource *> resources;
    ::NRadEngine::CTable<::NRadEngine::CGTextureResource *> dirshadowresources;
    ::NRadEngine::CTable<::NRadEngine::CGTextureResource *> lightshadowresources;
    ::NRadEngine::CTable<::NRadEngine::CGTextureResource *> diffuseresources;
    ::NRadEngine::CTable<float> volumedensities;
    ::NRadEngine::CSimpleTable<::NRadEngine::C44Matrix> invobbtransforms;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGBuffer> irrcbuffers;
    unsigned int volumequeryoffset;
    ::NRadEngine::SPad<4> _pad0;
protected:
    static unsigned int forceirradiancerefresh;
    ::NRadEngine::C3iVector ClampIndicesToBorder(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &) const;
    int Initialize(const ::NRadEngine::CGIrradianceVolumesData &, ::NRadEngine::CTable<::NRadEngine::SGTexture> &, ::NRadEngine::CTable<::NRadEngine::SGTexture> &, ::NRadEngine::CTable<::NRadEngine::SGTexture> &, ::NRadEngine::CTable<::NRadEngine::SGTexture> &);
public:
    int Initialize(const ::NRadEngine::CGIrradianceVolumesData &);
    int Initialize(const ::NRadEngine::CGIrradianceVolumesData &, ::NRadEngine::CTable<::NRadEngine::SGTextureData> &, ::NRadEngine::CTable<::NRadEngine::SGTextureData> &, ::NRadEngine::CTable<::NRadEngine::SGTextureData> &, ::NRadEngine::CTable<::NRadEngine::SGTextureData> &);
    CGIrradianceVolumes()
        : attacheddata(0)
        , irrtextures(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
        , resources(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
        , dirshadowresources(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
        , lightshadowresources(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
        , diffuseresources(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
        , volumedensities(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
        , invobbtransforms()
        , irrcbuffers()
        , volumequeryoffset(0)
        , _pad0(0)
    {
    }
    int Shutdown();
    void QueryDistance(const ::NRadEngine::C3Vector &, float &, float &, unsigned __int64 &) const;
    void GetVolumeData(unsigned __int64, const ::NRadEngine::SGForwardLight *, unsigned int, ::NRadEngine::SGIrradianceQuery &) const;
    void UpdateOBBTransforms(const ::NRadEngine::C44Matrix &);
    const unsigned __int64 VolumeCount() const;
    const ::NRadEngine::SGIrradianceVolumeData * Volume(unsigned __int64) const;
    const ::NRadEngine::SGIrradianceTextures * Textures(unsigned __int64) const;
    unsigned int Query(const ::NRadEngine::C3Vector &, ::NRadEngine::SGIrradianceQuery &) const;
    void SubmitLightVolumes(const ::NRadEngine::C44Matrix &, const ::NRadEngine::SGForwardLight *, unsigned int);
    static const ::NRadEngine::SGIrradianceTextures * GetDefaultIrradiance();
    static const ::NRadEngine::CGBuffer & GetDefaultIrradianceCB();
    static void GetEmptyQuery(::NRadEngine::SGIrradianceQuery &);
    static unsigned int ForceRefresh();
    static void ClearForceRefresh();
};
}
static_assert(sizeof(::NRadEngine::CGIrradianceVolumes) == 416, "sizeof NRadEngine::CGIrradianceVolumes");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumes, attacheddata) == 0, "offsetof NRadEngine::CGIrradianceVolumes::attacheddata");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumes, irrtextures) == 8, "offsetof NRadEngine::CGIrradianceVolumes::irrtextures");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumes, resources) == 64, "offsetof NRadEngine::CGIrradianceVolumes::resources");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumes, dirshadowresources) == 120, "offsetof NRadEngine::CGIrradianceVolumes::dirshadowresources");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumes, lightshadowresources) == 176, "offsetof NRadEngine::CGIrradianceVolumes::lightshadowresources");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumes, diffuseresources) == 232, "offsetof NRadEngine::CGIrradianceVolumes::diffuseresources");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumes, volumedensities) == 288, "offsetof NRadEngine::CGIrradianceVolumes::volumedensities");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumes, invobbtransforms) == 344, "offsetof NRadEngine::CGIrradianceVolumes::invobbtransforms");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumes, irrcbuffers) == 376, "offsetof NRadEngine::CGIrradianceVolumes::irrcbuffers");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumes, volumequeryoffset) == 408, "offsetof NRadEngine::CGIrradianceVolumes::volumequeryoffset");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumes, _pad0) == 412, "offsetof NRadEngine::CGIrradianceVolumes::_pad0");

namespace NRadEngine {
}

inline void NRadEngine::SGIrradianceQuery::Reset()
{
    irradiancetransform = C44Matrix();
    irradiancetextures = nullptr;
    irradiancecbuffer = nullptr;
    basistype = 1;
    basiscount = 9;
    dirlightinfluencetype = 0;
    dirlightidx = 0xffff0000;
}

inline void NRadEngine::CGIrradianceVolumes::ClearForceRefresh() { forceirradiancerefresh = 0; }

inline unsigned int NRadEngine::CGIrradianceVolumes::ForceRefresh() { return forceirradiancerefresh; }
