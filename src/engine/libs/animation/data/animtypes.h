#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { enum EAnimChannelType : int; }
namespace NRadEngine { enum EAnimChannelUsage : int; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAnimPoseFlags; }
namespace NRadEngine { template <class T0> struct SPerAnimTypeTRS; }
namespace NRadEngine {
enum EAnimInterpolation : int { eAnimInterpNone = 0, eAnimInterpLinear = 1 };
}
namespace NRadEngine {
enum EAnimBlendMode : int { eAnimBlendLinear = 0, eAnimBlendAdditive = 1 };
}
namespace NRadEngine {
struct SBoneTransf {
public:
    float a0;
    float a1;
    float a2;
    float a3;
    float b0;
    float b1;
    float b2;
    float b3;
    float c0;
    float c1;
    float c2;
    float c3;
};
}
static_assert(sizeof(::NRadEngine::SBoneTransf) == 48, "sizeof NRadEngine::SBoneTransf");
static_assert(offsetof(::NRadEngine::SBoneTransf, a0) == 0, "offsetof NRadEngine::SBoneTransf::a0");
static_assert(offsetof(::NRadEngine::SBoneTransf, a1) == 4, "offsetof NRadEngine::SBoneTransf::a1");
static_assert(offsetof(::NRadEngine::SBoneTransf, a2) == 8, "offsetof NRadEngine::SBoneTransf::a2");
static_assert(offsetof(::NRadEngine::SBoneTransf, a3) == 12, "offsetof NRadEngine::SBoneTransf::a3");
static_assert(offsetof(::NRadEngine::SBoneTransf, b0) == 16, "offsetof NRadEngine::SBoneTransf::b0");
static_assert(offsetof(::NRadEngine::SBoneTransf, b1) == 20, "offsetof NRadEngine::SBoneTransf::b1");
static_assert(offsetof(::NRadEngine::SBoneTransf, b2) == 24, "offsetof NRadEngine::SBoneTransf::b2");
static_assert(offsetof(::NRadEngine::SBoneTransf, b3) == 28, "offsetof NRadEngine::SBoneTransf::b3");
static_assert(offsetof(::NRadEngine::SBoneTransf, c0) == 32, "offsetof NRadEngine::SBoneTransf::c0");
static_assert(offsetof(::NRadEngine::SBoneTransf, c1) == 36, "offsetof NRadEngine::SBoneTransf::c1");
static_assert(offsetof(::NRadEngine::SBoneTransf, c2) == 40, "offsetof NRadEngine::SBoneTransf::c2");
static_assert(offsetof(::NRadEngine::SBoneTransf, c3) == 44, "offsetof NRadEngine::SBoneTransf::c3");
namespace NRadEngine {
enum EAnimChannelType : int { eRealChannel = 0, eTransfQChannel = 1, eTransfQSChannel = 2, eSymbolChannel = 3, eNumChannelTypes = 4 };
}
namespace NRadEngine {
enum ECameraRealAnimChannels : int { eCameraFOV = 0, eCameraNear = 1, eCameraFar = 2, eCameraRefDepth = 3, eCameraLensBlend = 4, eCameraAperture = 5, eCameraBlurAmount = 6, eCameraNearDepthTweak = 7, eCameraFocusNearDepthTweak = 8, eCameraFocusFarDepthTweak = 9, eCameraFarDepthTweak = 10, eCameraCuts = 11, eNumCameraRealAnimChannels = 12 };
}
namespace NRadEngine {
enum ECameraSymbolAnimChannels : int { eCameraLensFrom = 0, eCameraLensTo = 1, eNumCameraSymbolAnimChannels = 2 };
}
namespace NRadEngine {
enum EAnimChannelUsage : int { eJointTransform = 0, eJointTransformNU = 1, eBlendShapeWeight = 2, eMaterialReal = 3, eMaterialMaskWeight = 4, eSimpleReal = 5, eCameraTransform = 6, eCameraReal = 7, eCameraSymbol = 8, eLightIntensity = 9, ePhysicsSkinCluster = 10, eGameNav = 11, eGameFootPredict = 12, eGameItemParents = 13, eNumChannelUsages = 14 };
}
namespace NRadEngine {
enum EAnimTreeMode : int { ePlayToEnd = 0, ePlayLooping = 1, ePlayOnceAndKill = 2, ePlayDefault = 3 };
}
namespace NRadEngine {
enum EEvalType : int { eEvalTypeEmpty = 0, eEvalTypeAnim = 1, eEvalTypePhysics = 2, eEvalTypeSpeed = 3, eEvalTypeScale = 4, eEvalTypeDelay = 5, eEvalTypeBlenderClock = 6, eEvalType2WayBlend = 7, eEvalType3WayBlend = 8, eEvalType2WayAdd = 9, eEvalType3WayAdd = 10, eEvalTypeMultiplex = 11, eEvalTypeAnimClock = 12, eEvalTypeAttachment = 13, eEvalTypeTwoBoneIK = 14, eEvalTypeJointOffset = 15, eEvalTypeTwistJoint = 16, eEvalTypeAimConstraint = 17, eEvalTypeLayer = 18, eEvalTypeAutoLayer = 19, eEvalTypeCurve = 20, eEvalTypeDurationBlend = 21, eEvalTypePhaseAnim = 22, eEvalTypePhaseAnimClock = 23, eEvalTypeRoot = 24, eEvalTypeSync = 25, eNumEvalTypes = 26 };
}
namespace NRadEngine {
enum EAttachmentMode : int { eAttachNone = 0, eAttachTransition = 1 };
}
namespace NRadEngine {
enum ETransitionMode : int { eLinear = 0, eDelayedLinear = 1, eAnimationSingle = 2, eAnimationLoop = 3, ePhase = 4, eNewPhase = 5 };
}
namespace NRadEngine {
struct SChannelIndicesLookup {
public:
    ::NRadEngine::CTable<unsigned int> typeoffsets;
    ::NRadEngine::CTable<unsigned int> usageoffsets;
    ::NRadEngine::CTable<unsigned int> indices;
    unsigned __int64 Count(::NRadEngine::EAnimChannelType) const;
    unsigned __int64 Count(::NRadEngine::EAnimChannelUsage) const;
    unsigned int Index(::NRadEngine::EAnimChannelType, unsigned __int64) const;
    unsigned int Index(::NRadEngine::EAnimChannelUsage, unsigned __int64) const;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SChannelIndicesLookup) == 168, "sizeof NRadEngine::SChannelIndicesLookup");
static_assert(offsetof(::NRadEngine::SChannelIndicesLookup, typeoffsets) == 0, "offsetof NRadEngine::SChannelIndicesLookup::typeoffsets");
static_assert(offsetof(::NRadEngine::SChannelIndicesLookup, usageoffsets) == 56, "offsetof NRadEngine::SChannelIndicesLookup::usageoffsets");
static_assert(offsetof(::NRadEngine::SChannelIndicesLookup, indices) == 112, "offsetof NRadEngine::SChannelIndicesLookup::indices");
namespace NRadEngine {
struct SAnimSampleContext {
public:
    const ::NRadEngine::CSkeletonData * skeleton;
    unsigned __int64 rigidx;
    const unsigned int * usagediffs;
    unsigned short *framehints;
    unsigned __int64 utime;
    ::NRadEngine::EAnimInterpolation interp;
    unsigned int looping;
    unsigned int frame;
    unsigned int nextframe;
    unsigned short frame16;
    unsigned short nextframe16;
    float frameblend;
    unsigned __int64 uframeremainder;
    SAnimSampleContext();
};
}
static_assert(sizeof(::NRadEngine::SAnimSampleContext) == 72, "sizeof NRadEngine::SAnimSampleContext");
static_assert(offsetof(::NRadEngine::SAnimSampleContext, skeleton) == 0, "offsetof NRadEngine::SAnimSampleContext::skeleton");
static_assert(offsetof(::NRadEngine::SAnimSampleContext, rigidx) == 8, "offsetof NRadEngine::SAnimSampleContext::rigidx");
static_assert(offsetof(::NRadEngine::SAnimSampleContext, usagediffs) == 16, "offsetof NRadEngine::SAnimSampleContext::usagediffs");
static_assert(offsetof(::NRadEngine::SAnimSampleContext, framehints) == 24, "offsetof NRadEngine::SAnimSampleContext::framehints");
static_assert(offsetof(::NRadEngine::SAnimSampleContext, utime) == 32, "offsetof NRadEngine::SAnimSampleContext::utime");
static_assert(offsetof(::NRadEngine::SAnimSampleContext, interp) == 40, "offsetof NRadEngine::SAnimSampleContext::interp");
static_assert(offsetof(::NRadEngine::SAnimSampleContext, looping) == 44, "offsetof NRadEngine::SAnimSampleContext::looping");
static_assert(offsetof(::NRadEngine::SAnimSampleContext, frame) == 48, "offsetof NRadEngine::SAnimSampleContext::frame");
static_assert(offsetof(::NRadEngine::SAnimSampleContext, nextframe) == 52, "offsetof NRadEngine::SAnimSampleContext::nextframe");
static_assert(offsetof(::NRadEngine::SAnimSampleContext, frame16) == 56, "offsetof NRadEngine::SAnimSampleContext::frame16");
static_assert(offsetof(::NRadEngine::SAnimSampleContext, nextframe16) == 58, "offsetof NRadEngine::SAnimSampleContext::nextframe16");
static_assert(offsetof(::NRadEngine::SAnimSampleContext, frameblend) == 60, "offsetof NRadEngine::SAnimSampleContext::frameblend");
static_assert(offsetof(::NRadEngine::SAnimSampleContext, uframeremainder) == 64, "offsetof NRadEngine::SAnimSampleContext::uframeremainder");
namespace NRadEngine {
struct STransitionParms {
public:
    unsigned __int64 udurationin;
    unsigned __int64 udurationout;
    unsigned __int64 starttime;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 animset;
    ::NRadEngine::EAnimTreeMode treemode;
    ::NRadEngine::ETransitionMode transmode;
    float numtransphasesinv;
    float numphasesinv;
    ::NRadEngine::CSymbol64 phaseblendlhs;
    unsigned __int64 numtransphases;
    unsigned int forcetransdelta;
    float blendcurvep;
    float blendcurves;
    float smoothin;
    float smoothout;
    unsigned int ignoretransout;
    STransitionParms(unsigned __int64 duration) {
        udurationin = duration;
        udurationout = 0;
        starttime = 0;
        name = kEmptySymbol;
        animset = kEmptySymbol;
        treemode = ePlayDefault;
        transmode = eLinear;
        numtransphasesinv = 0.0f;
        numphasesinv = 0.0f;
        phaseblendlhs = kEmptySymbol;
        numtransphases = 0;
        forcetransdelta = 0;
        smoothin = 0.0f;
        smoothout = 0.0f;
        blendcurvep = 0.0f;
        blendcurves = 0.0f;
        ignoretransout = 0;
    }
};
}
static_assert(sizeof(::NRadEngine::STransitionParms) == 96, "sizeof NRadEngine::STransitionParms");
static_assert(offsetof(::NRadEngine::STransitionParms, udurationin) == 0, "offsetof NRadEngine::STransitionParms::udurationin");
static_assert(offsetof(::NRadEngine::STransitionParms, udurationout) == 8, "offsetof NRadEngine::STransitionParms::udurationout");
static_assert(offsetof(::NRadEngine::STransitionParms, starttime) == 16, "offsetof NRadEngine::STransitionParms::starttime");
static_assert(offsetof(::NRadEngine::STransitionParms, name) == 24, "offsetof NRadEngine::STransitionParms::name");
static_assert(offsetof(::NRadEngine::STransitionParms, animset) == 32, "offsetof NRadEngine::STransitionParms::animset");
static_assert(offsetof(::NRadEngine::STransitionParms, treemode) == 40, "offsetof NRadEngine::STransitionParms::treemode");
static_assert(offsetof(::NRadEngine::STransitionParms, transmode) == 44, "offsetof NRadEngine::STransitionParms::transmode");
static_assert(offsetof(::NRadEngine::STransitionParms, numtransphasesinv) == 48, "offsetof NRadEngine::STransitionParms::numtransphasesinv");
static_assert(offsetof(::NRadEngine::STransitionParms, numphasesinv) == 52, "offsetof NRadEngine::STransitionParms::numphasesinv");
static_assert(offsetof(::NRadEngine::STransitionParms, phaseblendlhs) == 56, "offsetof NRadEngine::STransitionParms::phaseblendlhs");
static_assert(offsetof(::NRadEngine::STransitionParms, numtransphases) == 64, "offsetof NRadEngine::STransitionParms::numtransphases");
static_assert(offsetof(::NRadEngine::STransitionParms, forcetransdelta) == 72, "offsetof NRadEngine::STransitionParms::forcetransdelta");
static_assert(offsetof(::NRadEngine::STransitionParms, blendcurvep) == 76, "offsetof NRadEngine::STransitionParms::blendcurvep");
static_assert(offsetof(::NRadEngine::STransitionParms, blendcurves) == 80, "offsetof NRadEngine::STransitionParms::blendcurves");
static_assert(offsetof(::NRadEngine::STransitionParms, smoothin) == 84, "offsetof NRadEngine::STransitionParms::smoothin");
static_assert(offsetof(::NRadEngine::STransitionParms, smoothout) == 88, "offsetof NRadEngine::STransitionParms::smoothout");
static_assert(offsetof(::NRadEngine::STransitionParms, ignoretransout) == 92, "offsetof NRadEngine::STransitionParms::ignoretransout");
namespace NRadEngine {
enum EJointPoseSpace : int { eJointPoseJointSpace = 0, eJointPoseObjectSpace = 1 };
}
namespace NRadEngine {
struct SAnimPoseData {
public:
    ::NRadEngine::EJointPoseSpace space;
    unsigned int _pad;
    ::NRadEngine::CTable<float> reals;
    ::NRadEngine::CTable<::NRadEngine::CTransfQ> transforms;
    ::NRadEngine::CTable<::NRadEngine::CTransfQS> transformsnu;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> symbols;
    SAnimPoseData();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SAnimPoseData) == 232, "sizeof NRadEngine::SAnimPoseData");
static_assert(offsetof(::NRadEngine::SAnimPoseData, space) == 0, "offsetof NRadEngine::SAnimPoseData::space");
static_assert(offsetof(::NRadEngine::SAnimPoseData, _pad) == 4, "offsetof NRadEngine::SAnimPoseData::_pad");
static_assert(offsetof(::NRadEngine::SAnimPoseData, reals) == 8, "offsetof NRadEngine::SAnimPoseData::reals");
static_assert(offsetof(::NRadEngine::SAnimPoseData, transforms) == 64, "offsetof NRadEngine::SAnimPoseData::transforms");
static_assert(offsetof(::NRadEngine::SAnimPoseData, transformsnu) == 120, "offsetof NRadEngine::SAnimPoseData::transformsnu");
static_assert(offsetof(::NRadEngine::SAnimPoseData, symbols) == 176, "offsetof NRadEngine::SAnimPoseData::symbols");
namespace NRadEngine {
class CAnimPoseFlags {
protected:
    static const unsigned __int64 kBitsPerEntry;
public:
    unsigned int *data;
    unsigned __int64 size;
protected:
    void Reset();
public:
    static unsigned __int64 RequiredMemory(unsigned __int64);
    CAnimPoseFlags();
    ~CAnimPoseFlags();
    void Initialize(void *, unsigned __int64);
    void Copy(const ::NRadEngine::CAnimPoseFlags &);
    void Combine(const ::NRadEngine::CAnimPoseFlags &);
    void Merge(const ::NRadEngine::CAnimPoseFlags &);
    void InverseCombine(const ::NRadEngine::CAnimPoseFlags &);
    void Flood(unsigned int);
    unsigned int Get(unsigned __int64) const;
    void Set(unsigned __int64);
    void Clear(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CAnimPoseFlags) == 16, "sizeof NRadEngine::CAnimPoseFlags");
static_assert(offsetof(::NRadEngine::CAnimPoseFlags, data) == 0, "offsetof NRadEngine::CAnimPoseFlags::data");
static_assert(offsetof(::NRadEngine::CAnimPoseFlags, size) == 8, "offsetof NRadEngine::CAnimPoseFlags::size");
namespace NRadEngine {
class CAnimPoseFlagsEx : public ::NRadEngine::CAnimPoseFlags {
public:
    unsigned int remaindermask;
    ::NRadEngine::SPad<4> _pad;
    void Initialize(void *, unsigned __int64);
    unsigned int HasAtLeastOne() const {
        if (size > 1) {
            for (unsigned __int64 i = 0; i < size - 1; ++i) {
                if (data[i] != 0)
                    return 1;
            }
        }
        return (data[size - 1] & ~remaindermask) != 0;
    }
    unsigned int HasAll() const {
        if (size > 1)
        {
            for (unsigned __int64 i = 0; i < size - 1; ++i)
            {
                if (data[i] != 0xFFFFFFFF)
                    return 0;
            }
        }

        return (data[size - 1] | remaindermask) == 0xFFFFFFFF;
    }
    unsigned __int64 CountActive() const;
};
}
static_assert(sizeof(::NRadEngine::CAnimPoseFlagsEx) == 24, "sizeof NRadEngine::CAnimPoseFlagsEx");
static_assert(offsetof(::NRadEngine::CAnimPoseFlagsEx, remaindermask) == 16, "offsetof NRadEngine::CAnimPoseFlagsEx::remaindermask");
static_assert(offsetof(::NRadEngine::CAnimPoseFlagsEx, _pad) == 20, "offsetof NRadEngine::CAnimPoseFlagsEx::_pad");
typedef ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlags;
namespace NRadEngine {
template <> struct SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> {
public:
    ::NRadEngine::CAnimPoseFlags reals;
    ::NRadEngine::CAnimPoseFlags transfts;
    ::NRadEngine::CAnimPoseFlags transfrs;
    ::NRadEngine::CAnimPoseFlags transfss;
    ::NRadEngine::CAnimPoseFlags nutransfs;
    ::NRadEngine::CAnimPoseFlags symbols;
    void Reset(::NRadEngine::CAnimPoseFlags);
};
}
static_assert(sizeof(::NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlags) == 96, "sizeof NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlags");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlags, reals) == 0, "offsetof NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlags::reals");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlags, transfts) == 16, "offsetof NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlags::transfts");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlags, transfrs) == 32, "offsetof NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlags::transfrs");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlags, transfss) == 48, "offsetof NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlags::transfss");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlags, nutransfs) == 64, "offsetof NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlags::nutransfs");
static_assert(offsetof(::NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlags, symbols) == 80, "offsetof NRadEngine_SPerAnimTypeTRS_NRadEngine_CAnimPoseFlags::symbols");
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
}
namespace NRadEngine {
inline SAnimSampleContext::SAnimSampleContext()
    : skeleton(0), rigidx((unsigned __int64)-1), usagediffs(0), framehints(0), utime(0), interp(eAnimInterpNone), looping(0), frame(0xffffffff), nextframe(0xffffffff), frameblend(0.0f), uframeremainder(0) {}
}
namespace NRadEngine {
inline void CAnimPoseFlags::Combine(const CAnimPoseFlags& rhs) {
    for(unsigned __int64 i=0;i<size;++i) data[i] &= rhs.data[i];
}
}

namespace NRadEngine {
inline void CAnimPoseFlags::Copy(const CAnimPoseFlags& rhs) {
    for(unsigned __int64 i=0;i<size;++i) data[i] = rhs.data[i];
}
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CAnimPoseFlags::Reset() { data = 0; size = 0; }
inline CAnimPoseFlags::CAnimPoseFlags() { Reset(); }
inline void CAnimPoseFlags::Set(unsigned __int64 index) { RAD_ASSERT(index / kBitsPerEntry < size); data[index / 32] |= 1u << (index % 32); }
inline void CAnimPoseFlags::Clear(unsigned __int64 index) { RAD_ASSERT(index / kBitsPerEntry < size); data[index / 32] &= ~(1u << (index % 32)); }
}

namespace NRadEngine {
inline unsigned int CAnimPoseFlags::Get(unsigned __int64 index) const { RAD_ASSERT(index / 32 < size); return (data[index / 32] & (1u << (index % 32))) != 0; }
}

namespace NRadEngine {
inline void CAnimPoseFlags::Merge(const CAnimPoseFlags &rhs) {
    RAD_ASSERT(size == rhs.size);
    for (unsigned __int64 i = 0; i < size; ++i)
        data[i] |= rhs.data[i];
}
}

namespace NRadEngine {
inline void CAnimPoseFlags::Flood(unsigned int state) {
    const unsigned int value = state ? 0xffffffff : 0;
    for (unsigned __int64 i = 0; i < size; ++i)
        data[i] = value;
}
}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/ctransf.h"
inline NRadEngine::SAnimPoseData::SAnimPoseData() : _pad(0) {}
