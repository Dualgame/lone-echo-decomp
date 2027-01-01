#pragma once

#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CAnimPose; }
namespace NRadEngine { class CAnimMask; }
namespace NRadEngine { enum EAnimChannelUsage : int; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
class CAnimMask {
public:
    struct STransformMask {
    public:
        unsigned char t;
        unsigned char r;
        unsigned char s;
        unsigned char pad;
        int Serialize(::NRadEngine::CSerializer &);
    };
    const ::NRadEngine::CSkeletonData * skeleton;
    ::NRadEngine::CTable<unsigned char> realweights;
    ::NRadEngine::CTable<::NRadEngine::CAnimMask::STransformMask> transformweights;
    ::NRadEngine::CTable<unsigned char> symbolweights;
    unsigned int enabled;
    unsigned int pad;
protected:
    static unsigned char ToUInt8(float);
    static float ToReal(unsigned char);
    static unsigned char CombineWeights(unsigned char, unsigned char);
public:
    CAnimMask();
    void Initialize(const ::NRadEngine::CSkeletonData &);
    void Initialize(const ::NRadEngine::CAnimPose &);
    void Initialize(const ::NRadEngine::CAnimMask &);
    void Copy(const ::NRadEngine::CAnimMask &);
    void Combine(const ::NRadEngine::CAnimMask &);
    const ::NRadEngine::CSkeletonData & Skeleton() const;
    unsigned int Enabled() const;
    void Enable();
    void Disable();
    void SetRealUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64, float);
    void SetTransformUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64, float);
    void SetTransformTUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64, float);
    void SetTransformRUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64, float);
    void SetTransformSUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64, float);
    void SetSymbolUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64, float);
    float RealUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64) const;
    float TransformTUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64) const;
    float TransformRUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64) const;
    float TransformSUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64) const;
    float SymbolUsage(::NRadEngine::EAnimChannelUsage, unsigned __int64) const;
    void Flood(float);
    float Real(unsigned __int64) const;
    float TransformT(unsigned __int64) const;
    float TransformR(unsigned __int64) const;
    float TransformS(unsigned __int64) const;
    float Symbol(unsigned __int64) const;
    void SetReal(unsigned __int64, float);
    void SetTransform(unsigned __int64, float);
    void SetTransformT(unsigned __int64, float);
    void SetTransformR(unsigned __int64, float);
    void SetTransformS(unsigned __int64, float);
    void SetSymbol(unsigned __int64, float);
    unsigned int IsRealFull(unsigned __int64) const;
    unsigned int IsTransformFull(unsigned __int64) const;
    unsigned int IsTransformTFull(unsigned __int64) const;
    unsigned int IsTransformRFull(unsigned __int64) const;
    unsigned int IsTransformSFull(unsigned __int64) const;
    unsigned int IsSymbolFull(unsigned __int64) const;
    unsigned int IsRealZero(unsigned __int64) const;
    unsigned int IsTransformZero(unsigned __int64) const;
    unsigned int IsTransformTZero(unsigned __int64) const;
    unsigned int IsTransformRZero(unsigned __int64) const;
    unsigned int IsTransformSZero(unsigned __int64) const;
    unsigned int IsSymbolZero(unsigned __int64) const;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    ::NRadEngine::CTable<unsigned char> & RealWeights();
    const ::NRadEngine::CTable<unsigned char> & RealWeights() const;
    ::NRadEngine::CTable<::NRadEngine::CAnimMask::STransformMask> & TransformWeights();
    const ::NRadEngine::CTable<::NRadEngine::CAnimMask::STransformMask> & TransformWeights() const;
    ::NRadEngine::CTable<unsigned char> & SymbolWeights();
    const ::NRadEngine::CTable<unsigned char> & SymbolWeights() const;
};
}
static_assert(sizeof(::NRadEngine::CAnimMask) == 184, "sizeof NRadEngine::CAnimMask");
static_assert(offsetof(::NRadEngine::CAnimMask, skeleton) == 0, "offsetof NRadEngine::CAnimMask::skeleton");
static_assert(offsetof(::NRadEngine::CAnimMask, realweights) == 8, "offsetof NRadEngine::CAnimMask::realweights");
static_assert(offsetof(::NRadEngine::CAnimMask, transformweights) == 64, "offsetof NRadEngine::CAnimMask::transformweights");
static_assert(offsetof(::NRadEngine::CAnimMask, symbolweights) == 120, "offsetof NRadEngine::CAnimMask::symbolweights");
static_assert(offsetof(::NRadEngine::CAnimMask, enabled) == 176, "offsetof NRadEngine::CAnimMask::enabled");
static_assert(offsetof(::NRadEngine::CAnimMask, pad) == 180, "offsetof NRadEngine::CAnimMask::pad");
static_assert(sizeof(::NRadEngine::CAnimMask::STransformMask) == 4, "sizeof NRadEngine::CAnimMask::STransformMask");
static_assert(offsetof(::NRadEngine::CAnimMask::STransformMask, t) == 0, "offsetof NRadEngine::CAnimMask::STransformMask::t");
static_assert(offsetof(::NRadEngine::CAnimMask::STransformMask, r) == 1, "offsetof NRadEngine::CAnimMask::STransformMask::r");
static_assert(offsetof(::NRadEngine::CAnimMask::STransformMask, s) == 2, "offsetof NRadEngine::CAnimMask::STransformMask::s");
static_assert(offsetof(::NRadEngine::CAnimMask::STransformMask, pad) == 3, "offsetof NRadEngine::CAnimMask::STransformMask::pad");
