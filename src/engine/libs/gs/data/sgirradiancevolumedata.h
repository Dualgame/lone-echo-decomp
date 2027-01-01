#pragma once
#include "engine/libs/numerics/srbftypes.h"

#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/cobb.h"
#include <stddef.h>
namespace NRadEngine { class C3iVector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C34Matrix; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { struct SGIrradianceVolumeData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { class CGIrradianceVolumesData; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class C3HVector; }
namespace NRadEngine { class C4HVector; }
namespace NRadEngine { enum EBasisType : int; }
namespace NRadEngine {
struct SGIrradianceVolumeData {
    static const unsigned __int64 kDataVersion;
    unsigned __int64 sampleoffset;
    unsigned __int64 diffusesampleoffset;
    unsigned __int64 dirshadowsampleoffset;
    unsigned __int64 lightshadowsampleoffset;
    unsigned __int64 samplecount;
    unsigned __int64 textureoffset;
    unsigned int shadowbake;
    unsigned int primarylighttype;
    unsigned int dirlightidx;
    float xstep;
    float ystep;
    float zstep;
    unsigned int basistype;
    ::NRadEngine::COBB obb;
    unsigned int ignoredynamic;
    unsigned __int64 TotalSampleSize() const;
    unsigned __int64 TotalDirShadowSampleSize() const;
    unsigned __int64 TotalLightShadowSampleSize() const;
    ::NRadEngine::C3iVector CalculateSampleCounts(unsigned int) const;
    ::NRadEngine::C3Vector CalculateSampleCountsReal(unsigned int) const;
    void LocalToWorldMatrix(::NRadEngine::C34Matrix &) const;
    void CalculateSampleGrid(::NRadEngine::C3Vector &, ::NRadEngine::C3Vector &, unsigned int) const;
    void CalculateSamplePoints(::NRadEngine::CTable<::NRadEngine::C3Vector> &, unsigned int) const;
    ::NRadEngine::C44Matrix CalculateObbToWorld() const;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGIrradianceVolumeData) == 120, "sizeof NRadEngine::SGIrradianceVolumeData");
static_assert(offsetof(::NRadEngine::SGIrradianceVolumeData, sampleoffset) == 0, "offsetof NRadEngine::SGIrradianceVolumeData::sampleoffset");
static_assert(offsetof(::NRadEngine::SGIrradianceVolumeData, diffusesampleoffset) == 8, "offsetof NRadEngine::SGIrradianceVolumeData::diffusesampleoffset");
static_assert(offsetof(::NRadEngine::SGIrradianceVolumeData, dirshadowsampleoffset) == 16, "offsetof NRadEngine::SGIrradianceVolumeData::dirshadowsampleoffset");
static_assert(offsetof(::NRadEngine::SGIrradianceVolumeData, lightshadowsampleoffset) == 24, "offsetof NRadEngine::SGIrradianceVolumeData::lightshadowsampleoffset");
static_assert(offsetof(::NRadEngine::SGIrradianceVolumeData, samplecount) == 32, "offsetof NRadEngine::SGIrradianceVolumeData::samplecount");
static_assert(offsetof(::NRadEngine::SGIrradianceVolumeData, textureoffset) == 40, "offsetof NRadEngine::SGIrradianceVolumeData::textureoffset");
static_assert(offsetof(::NRadEngine::SGIrradianceVolumeData, shadowbake) == 48, "offsetof NRadEngine::SGIrradianceVolumeData::shadowbake");
static_assert(offsetof(::NRadEngine::SGIrradianceVolumeData, primarylighttype) == 52, "offsetof NRadEngine::SGIrradianceVolumeData::primarylighttype");
static_assert(offsetof(::NRadEngine::SGIrradianceVolumeData, dirlightidx) == 56, "offsetof NRadEngine::SGIrradianceVolumeData::dirlightidx");
static_assert(offsetof(::NRadEngine::SGIrradianceVolumeData, xstep) == 60, "offsetof NRadEngine::SGIrradianceVolumeData::xstep");
static_assert(offsetof(::NRadEngine::SGIrradianceVolumeData, ystep) == 64, "offsetof NRadEngine::SGIrradianceVolumeData::ystep");
static_assert(offsetof(::NRadEngine::SGIrradianceVolumeData, zstep) == 68, "offsetof NRadEngine::SGIrradianceVolumeData::zstep");
static_assert(offsetof(::NRadEngine::SGIrradianceVolumeData, basistype) == 72, "offsetof NRadEngine::SGIrradianceVolumeData::basistype");
static_assert(offsetof(::NRadEngine::SGIrradianceVolumeData, obb) == 76, "offsetof NRadEngine::SGIrradianceVolumeData::obb");
static_assert(offsetof(::NRadEngine::SGIrradianceVolumeData, ignoredynamic) == 116, "offsetof NRadEngine::SGIrradianceVolumeData::ignoredynamic");
namespace NRadEngine {
class CGIrradianceVolumesData {
public:
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTable<::NRadEngine::SGIrradianceVolumeData> volumes;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> texturenames;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> dirshadowvolumenames;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> lightshadowvolumenames;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> diffusetexturenames;
    ::NRadEngine::CMemBlock samples;
    ::NRadEngine::CMemBlock dirshadowsamples;
    ::NRadEngine::CMemBlock lightshadowsamples;
    ::NRadEngine::CMemBlock diffusesamples;
    unsigned __int64 attached;
protected:
    unsigned __int64 SampleOffset(unsigned __int64) const;
    unsigned __int64 DirShadowSampleOffset(unsigned __int64) const;
    unsigned __int64 LightShadowSampleOffset(unsigned __int64) const;
    unsigned __int64 DiffuseSampleOffset(unsigned __int64) const;
    void AddIrradianceVolume(const ::NRadEngine::SGIrradianceVolumeData &);
public:
    void AddIrradianceVolume(const ::NRadEngine::SGIrradianceVolumeData &, const ::NRadEngine::CMemBlock &, const ::NRadEngine::CMemBlock &, const ::NRadEngine::CMemBlock &);
    void AddIrradianceVolume(const ::NRadEngine::SGIrradianceVolumeData &, unsigned __int64);
    CGIrradianceVolumesData()
        : volumes(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())),
          texturenames(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())),
          dirshadowvolumenames(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())),
          lightshadowvolumenames(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())),
          diffusetexturenames(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())),
          samples(0, CMemoryContext::CurrentPtr()),
          dirshadowsamples(0, CMemoryContext::CurrentPtr()),
          lightshadowsamples(0, CMemoryContext::CurrentPtr()),
          diffusesamples(0, CMemoryContext::CurrentPtr()),
          attached(0) {}
    ~CGIrradianceVolumesData()
    {
        if (attached)
            Detach();
    }
    void ApplyTint(unsigned __int64, const ::NRadEngine::C3Vector &);
    void CopySamples(const void *, unsigned __int64);
    void CopyDirShadowSamples(const void *, unsigned __int64);
    void CopyLightShadowSamples(const void *, unsigned __int64);
    void CopyDiffuseSamples(const void *, unsigned __int64);
    void MarkSamplesPointsAsInValid(const ::NRadEngine::COBB &);
    void FloodFillEmptyIrradianceSamples(unsigned __int64);
    void ComputeDiffuseSamples();
    void DebugPrint();
    int Merge(const ::NRadEngine::CGIrradianceVolumesData &);
    void Reset();
    void ResetSamples();
    void ResetDirShadowSamples();
    void ResetLightShadowSamples();
    void ResetDiffuseSamples();
    void Detach();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    ::NRadEngine::C3HVector SampleBasisAs3Vec(unsigned __int64, unsigned __int64, unsigned __int64) const;
    ::NRadEngine::C4HVector SampleBasisAs4Vec(unsigned __int64, unsigned __int64, unsigned __int64) const;
    void SetSampleBasisAs3Vec(unsigned __int64, unsigned __int64, unsigned __int64, const ::NRadEngine::C3HVector &);
    void SetSampleBasisAs3Vec(unsigned __int64, unsigned __int64, unsigned __int64, const ::NRadEngine::C3Vector &);
    void SetDiffuseSampleAs3Vec(unsigned __int64, unsigned __int64, const ::NRadEngine::C3Vector &);
    void SetSample(unsigned __int64, unsigned __int64, const void *);
    const char * Sample(unsigned __int64, unsigned __int64) const;
    char *Sample(unsigned __int64, unsigned __int64);
    const char * DirShadowSample(unsigned __int64, unsigned __int64) const;
    char *DirShadowSample(unsigned __int64, unsigned __int64);
    unsigned short DirShadowSampleAsReal16(unsigned __int64, unsigned __int64) const;
    const char * LightShadowSample(unsigned __int64, unsigned __int64) const;
    char *LightShadowSample(unsigned __int64, unsigned __int64);
    unsigned short LightShadowSampleAsReal16(unsigned __int64, unsigned __int64) const;
    const char * DiffuseSample(unsigned __int64, unsigned __int64) const;
    char *DiffuseSample(unsigned __int64, unsigned __int64);
    ::NRadEngine::C3HVector DiffuseSampleAsVec3H(unsigned __int64, unsigned __int64) const;
    ::NRadEngine::C4HVector DiffuseSampleAsVec4H(unsigned __int64, unsigned __int64) const;
    ::NRadEngine::CSymbol64 BasisTextureName(unsigned __int64, unsigned __int64) const;
    ::NRadEngine::CSymbol64 DirShadowVolumeName(unsigned __int64) const;
    ::NRadEngine::CSymbol64 LightShadowVolumeName(unsigned __int64) const;
    ::NRadEngine::CSymbol64 DiffuseTextureName(unsigned __int64) const;
    void SetBasisTextureName(::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64);
    void SetBasisType(unsigned __int64, ::NRadEngine::EBasisType);
    void SetDirShadowVolumeName(::NRadEngine::CSymbol64, unsigned __int64);
    void SetLightShadowVolumeName(::NRadEngine::CSymbol64, unsigned __int64);
    void SetDiffuseTextureName(::NRadEngine::CSymbol64, unsigned __int64);
    const ::NRadEngine::SGIrradianceVolumeData & Volume(unsigned __int64) const;
    ::NRadEngine::SGIrradianceVolumeData & Volume(unsigned __int64);
    unsigned __int64 VolumeCount() const;
    unsigned __int64 BasisCount(unsigned __int64) const;
    unsigned int DirLightIdx(unsigned __int64) const;
    unsigned __int64 TotalSampleCount() const;
    unsigned __int64 TotalSampleMemSize() const;
    unsigned __int64 TotalDirShadowSampleMemSize() const;
    unsigned __int64 TotalLightShadowSampleMemSize() const;
    unsigned __int64 TotalDiffuseSampleMemSize() const;
    ::NRadEngine::EBasisType SampleType(unsigned __int64) const;
    unsigned __int64 SampleMemSize(unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CGIrradianceVolumesData) == 384, "sizeof NRadEngine::CGIrradianceVolumesData");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumesData, volumes) == 0, "offsetof NRadEngine::CGIrradianceVolumesData::volumes");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumesData, texturenames) == 56, "offsetof NRadEngine::CGIrradianceVolumesData::texturenames");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumesData, dirshadowvolumenames) == 112, "offsetof NRadEngine::CGIrradianceVolumesData::dirshadowvolumenames");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumesData, lightshadowvolumenames) == 168, "offsetof NRadEngine::CGIrradianceVolumesData::lightshadowvolumenames");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumesData, diffusetexturenames) == 224, "offsetof NRadEngine::CGIrradianceVolumesData::diffusetexturenames");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumesData, samples) == 280, "offsetof NRadEngine::CGIrradianceVolumesData::samples");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumesData, dirshadowsamples) == 304, "offsetof NRadEngine::CGIrradianceVolumesData::dirshadowsamples");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumesData, lightshadowsamples) == 328, "offsetof NRadEngine::CGIrradianceVolumesData::lightshadowsamples");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumesData, diffusesamples) == 352, "offsetof NRadEngine::CGIrradianceVolumesData::diffusesamples");
static_assert(offsetof(::NRadEngine::CGIrradianceVolumesData, attached) == 376, "offsetof NRadEngine::CGIrradianceVolumesData::attached");
namespace NRadEngine {
inline const SGIrradianceVolumeData& CGIrradianceVolumesData::Volume(unsigned __int64 i) const { return volumes[i]; }
}
namespace NRadEngine {
inline unsigned __int64 CGIrradianceVolumesData::VolumeCount() const { return volumes.Used(); }
}

namespace NRadEngine {

}

namespace NRadEngine {
static const C3Vector kIrradianceInvalid(4444.0f, 2222.0f, 1111.0f);
inline unsigned __int64 CGIrradianceVolumesData::BasisCount(unsigned __int64 volume) const { return kBasisCount[Volume(volume).basistype]; }
inline CSymbol64 CGIrradianceVolumesData::BasisTextureName(unsigned __int64 volume, unsigned __int64 basis) const { return texturenames[Volume(volume).textureoffset + basis]; }
inline CSymbol64 CGIrradianceVolumesData::DiffuseTextureName(unsigned __int64 volume) const { return diffusetexturenames[volume]; }
inline CSymbol64 CGIrradianceVolumesData::DirShadowVolumeName(unsigned __int64 volume) const { return dirshadowvolumenames[volume]; }
inline CSymbol64 CGIrradianceVolumesData::LightShadowVolumeName(unsigned __int64 volume) const { return lightshadowvolumenames[volume]; }
}

namespace NRadEngine {
}
