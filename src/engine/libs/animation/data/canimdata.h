#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/halfvectors.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { struct SVariableFloat; }
namespace NRadEngine { struct SCurveKeyFrame16; }
namespace NRadEngine { struct SCurveKeyFrame32; }
namespace NRadEngine { struct SCompressedTransform; }
namespace NRadEngine { struct SCompressedReal; }
namespace NRadEngine { class CUncompressedRealChannel; }
namespace NRadEngine { template <class T0> class CUncompressedTransformChannel; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class CUncompressedSymbolChannel; }
namespace NRadEngine { struct SQuantizedBlockList; }
namespace NRadEngine { class SQuantizedRealChannel; }
namespace NRadEngine { class SQuantizedTransfQChannel; }
namespace NRadEngine { class SQuantizedTransfQSChannel; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SAnimSampleContext; }
namespace NRadEngine { template <class T0> struct SPerAnimTypeTRS; }
namespace NRadEngine { class CAnimPoseFlags; }
namespace NRadEngine { class CAnimSampleMask; }
namespace NRadEngine { enum EAnimChannelUsage : int; }
namespace NRadEngine { enum EAnimChannelType : int; }
namespace NRadEngine { class CAnimPoseFlagsEx; }
namespace NRadEngine {
struct SCompressedTransform {
public:
    unsigned int flags;
    unsigned short pxidx;
    unsigned short pyidx;
    unsigned short pzidx;
    unsigned short rxidx;
    unsigned short ryidx;
    unsigned short rzidx;
    unsigned short rwidx;
    unsigned short sxidx;
    unsigned short syidx;
    unsigned short szidx;
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SCompressedTransform) == 24, "sizeof NRadEngine::SCompressedTransform");
static_assert(offsetof(::NRadEngine::SCompressedTransform, flags) == 0, "offsetof NRadEngine::SCompressedTransform::flags");
static_assert(offsetof(::NRadEngine::SCompressedTransform, pxidx) == 4, "offsetof NRadEngine::SCompressedTransform::pxidx");
static_assert(offsetof(::NRadEngine::SCompressedTransform, pyidx) == 6, "offsetof NRadEngine::SCompressedTransform::pyidx");
static_assert(offsetof(::NRadEngine::SCompressedTransform, pzidx) == 8, "offsetof NRadEngine::SCompressedTransform::pzidx");
static_assert(offsetof(::NRadEngine::SCompressedTransform, rxidx) == 10, "offsetof NRadEngine::SCompressedTransform::rxidx");
static_assert(offsetof(::NRadEngine::SCompressedTransform, ryidx) == 12, "offsetof NRadEngine::SCompressedTransform::ryidx");
static_assert(offsetof(::NRadEngine::SCompressedTransform, rzidx) == 14, "offsetof NRadEngine::SCompressedTransform::rzidx");
static_assert(offsetof(::NRadEngine::SCompressedTransform, rwidx) == 16, "offsetof NRadEngine::SCompressedTransform::rwidx");
static_assert(offsetof(::NRadEngine::SCompressedTransform, sxidx) == 18, "offsetof NRadEngine::SCompressedTransform::sxidx");
static_assert(offsetof(::NRadEngine::SCompressedTransform, syidx) == 20, "offsetof NRadEngine::SCompressedTransform::syidx");
static_assert(offsetof(::NRadEngine::SCompressedTransform, szidx) == 22, "offsetof NRadEngine::SCompressedTransform::szidx");
namespace NRadEngine {
struct SCompressedReal {
public:
    unsigned int flags;
    unsigned short idx;
    ::NRadEngine::SPad<2> padding;
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SCompressedReal) == 8, "sizeof NRadEngine::SCompressedReal");
static_assert(offsetof(::NRadEngine::SCompressedReal, flags) == 0, "offsetof NRadEngine::SCompressedReal::flags");
static_assert(offsetof(::NRadEngine::SCompressedReal, idx) == 4, "offsetof NRadEngine::SCompressedReal::idx");
static_assert(offsetof(::NRadEngine::SCompressedReal, padding) == 6, "offsetof NRadEngine::SCompressedReal::padding");
namespace NRadEngine {
struct SVariableFloat {
public:
    unsigned int start;
    unsigned int count;
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SVariableFloat) == 8, "sizeof NRadEngine::SVariableFloat");
static_assert(offsetof(::NRadEngine::SVariableFloat, start) == 0, "offsetof NRadEngine::SVariableFloat::start");
static_assert(offsetof(::NRadEngine::SVariableFloat, count) == 4, "offsetof NRadEngine::SVariableFloat::count");
namespace NRadEngine {
struct SCurveKeyFrame16 {
public:
    ::NRadEngine::CHalf value;
    ::NRadEngine::CHalf tangent;
    unsigned short time;
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SCurveKeyFrame16) == 6, "sizeof NRadEngine::SCurveKeyFrame16");
static_assert(offsetof(::NRadEngine::SCurveKeyFrame16, value) == 0, "offsetof NRadEngine::SCurveKeyFrame16::value");
static_assert(offsetof(::NRadEngine::SCurveKeyFrame16, tangent) == 2, "offsetof NRadEngine::SCurveKeyFrame16::tangent");
static_assert(offsetof(::NRadEngine::SCurveKeyFrame16, time) == 4, "offsetof NRadEngine::SCurveKeyFrame16::time");
namespace NRadEngine {
#pragma pack(push, 2)
struct SCurveKeyFrame32 {
public:
    float value;
    float tangent;
    unsigned short time;
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
#pragma pack(pop)
}
static_assert(sizeof(::NRadEngine::SCurveKeyFrame32) == 10, "sizeof NRadEngine::SCurveKeyFrame32");
static_assert(offsetof(::NRadEngine::SCurveKeyFrame32, value) == 0, "offsetof NRadEngine::SCurveKeyFrame32::value");
static_assert(offsetof(::NRadEngine::SCurveKeyFrame32, tangent) == 4, "offsetof NRadEngine::SCurveKeyFrame32::tangent");
static_assert(offsetof(::NRadEngine::SCurveKeyFrame32, time) == 8, "offsetof NRadEngine::SCurveKeyFrame32::time");
namespace NRadEngine {
enum ETransformFlags : int { eConstantPositionX = 1, eConstantPositionY = 2, eConstantPositionZ = 4, eConstantRotationX = 8, eConstantRotationY = 16, eConstantRotationZ = 32, eConstantRotationW = 64, eConstantScaleX = 128, eConstantScaleY = 256, eConstantScaleZ = 512, eUniformPositionXYZ = 1024, eUniformScaleXYZ = 2048, eRotationBezierSlerp = 4096, eRotation4Components = 8192, eRotation4SyncedComponents = 16384, eDataFormat16 = 32768, eDataFormat32 = 65536, eConstData = 131072 };
}
namespace NRadEngine {
struct CAnimData {
public:
    struct SRig {
    public:
        unsigned int first[4];
        unsigned int count[4];
        unsigned int usagecounts[14];
        SRig();
        int Serialize(::NRadEngine::CSerializer &);
        template <class T0> int Inspect(T0 &);
    };
    struct SUsageGroup {
    public:
        unsigned int first;
        unsigned int count;
        unsigned int usage;
        SUsageGroup();
        int Serialize(::NRadEngine::CSerializer &);
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CSymbol64 name;
    unsigned int framecount;
    unsigned int framesize;
    unsigned __int64 uduration;
    ::NRadEngine::CSymbol64 skeleton;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPad<4> _pad;
    ::NRadEngine::CTransfQ zerojointfirst;
    ::NRadEngine::CTransfQ zerojointlast;
    ::NRadEngine::CTable<::NRadEngine::SVariableFloat> vreals;
    ::NRadEngine::CTable<::NRadEngine::SCurveKeyFrame16> keys16;
    ::NRadEngine::CTable<::NRadEngine::SCurveKeyFrame32> keys32;
    ::NRadEngine::CTable<float> constreals;
    ::NRadEngine::CTable<::NRadEngine::SCompressedTransform> transforms;
    ::NRadEngine::CTable<::NRadEngine::SCompressedReal> channels;
    ::NRadEngine::CMemBlock data;
    ::NRadEngine::CTable<::NRadEngine::CUncompressedRealChannel> realchannels;
    ::NRadEngine::CTable<::NRadEngine::CUncompressedTransformChannel<::NRadEngine::CTransfQ> > transformchannels;
    ::NRadEngine::CTable<::NRadEngine::CUncompressedTransformChannel<::NRadEngine::CTransfQS> > transformnuchannels;
    ::NRadEngine::CTable<::NRadEngine::CUncompressedSymbolChannel> symbolchannels;
    ::NRadEngine::CMemBlock qdata;
    ::NRadEngine::CTable<unsigned int> qblocks;
    ::NRadEngine::CTable<::NRadEngine::SQuantizedBlockList> qblocklists;
    ::NRadEngine::CTable<::NRadEngine::SQuantizedRealChannel> qreals;
    ::NRadEngine::CTable<::NRadEngine::SQuantizedTransfQChannel> qtransforms;
    ::NRadEngine::CTable<::NRadEngine::SQuantizedTransfQSChannel> qnutransforms;
    ::NRadEngine::CTable<unsigned short> chnlindices;
    ::NRadEngine::CTable<unsigned int> usageoffsets;
    ::NRadEngine::CTable<::NRadEngine::CAnimData::SUsageGroup> usagegroups;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CAnimData::SRig> rigs;
    CAnimData();
    void SampleCubicMotion(::NRadEngine::SAnimSampleContext &, float *, ::NRadEngine::CTransfQ *, ::NRadEngine::CTransfQS *, ::NRadEngine::CSymbol64 *, ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> &, const ::NRadEngine::CAnimSampleMask *) const;
    void SampleQuantized(::NRadEngine::SAnimSampleContext &, float *, ::NRadEngine::CTransfQ *, ::NRadEngine::CTransfQS *, ::NRadEngine::CSymbol64 *, ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> &, const ::NRadEngine::CAnimSampleMask *) const;
    void SampleUncompressed(::NRadEngine::SAnimSampleContext &, float *, ::NRadEngine::CTransfQ *, ::NRadEngine::CTransfQS *, ::NRadEngine::CSymbol64 *, ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> &, const ::NRadEngine::CAnimSampleMask *) const;
    void ComputeSamplingInfo(::NRadEngine::SAnimSampleContext &) const;
    unsigned int FrameCount() const;
    unsigned int FrameSize() const;
    unsigned __int64 UDuration() const;
    ::NRadEngine::CSymbol64 Skeleton() const;
    unsigned int NeverFinish() const;
    unsigned int Looping() const;
    unsigned int Compressed() const;
    void Sample(::NRadEngine::SAnimSampleContext &, float *, ::NRadEngine::CTransfQ *, ::NRadEngine::CTransfQS *, ::NRadEngine::CSymbol64 *, ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> &, const ::NRadEngine::CAnimSampleMask *) const;
    unsigned int ChannelIndex(::NRadEngine::EAnimChannelUsage, unsigned int) const;
    void EvaluateTransform(unsigned int, const ::NRadEngine::SAnimSampleContext &, ::NRadEngine::CTransfQ &) const;
    const ::NRadEngine::CTransfQ & ZeroJointFirst() const;
    const ::NRadEngine::CTransfQ & ZeroJointLast() const;
    unsigned __int64 VariableRealCount() const;
    int Serialize(::NRadEngine::CSerializer &);
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(name);
        RAD_INSPECT(framecount);
        RAD_INSPECT(framesize);
        RAD_INSPECT(uduration);
        RAD_INSPECT(skeleton);
        RAD_INSPECT(flags);
        RAD_INSPECT(_pad);
        RAD_INSPECT(zerojointfirst);
        RAD_INSPECT(zerojointlast);
        RAD_INSPECT_TABLE(vreals, "vreals");
        RAD_INSPECT_TABLE(keys16, "keys16");
        RAD_INSPECT_TABLE(keys32, "keys32");
        RAD_INSPECT_TABLE(constreals, "constreals");
        RAD_INSPECT_TABLE(transforms, "transforms");
        RAD_INSPECT_TABLE(channels, "channels");
        RAD_INSPECT(data);
        RAD_INSPECT_TABLE(realchannels, "realchannels");
        RAD_INSPECT_TABLE(transformchannels, "transformchannels");
        RAD_INSPECT_TABLE(transformnuchannels, "transformnuchannels");
        RAD_INSPECT_TABLE(symbolchannels, "symbolchannels");
        RAD_INSPECT(qdata);
        RAD_INSPECT_TABLE(qblocks, "qblocks");
        RAD_INSPECT_TABLE(qblocklists, "qblocklists");
        RAD_INSPECT_TABLE(qreals, "qreals");
        RAD_INSPECT_TABLE(qtransforms, "qtransforms");
        RAD_INSPECT_TABLE(qnutransforms, "qnutransforms");
        RAD_INSPECT_TABLE(chnlindices, "chnlindices");
        RAD_INSPECT_TABLE(usageoffsets, "usageoffsets");
        RAD_INSPECT_TABLE(usagegroups, "usagegroups");
        RAD_INSPECT(rigs);
        return 0;
    }
    template <class S> void SampleT(SAnimSampleContext &context, const SRig &rig, EAnimChannelType ct, CAnimPoseFlags &valids, const CAnimPoseFlagsEx &mask, S sample) const {
        unsigned int counter = 0;
        for (unsigned __int64 g = 0; g < rig.count[ct]; ++g) {
            const SUsageGroup &group = usagegroups[rig.first[ct] + g];
            for (unsigned __int64 c = 0; c < group.count; ++c) {
                const unsigned short chnlidx = chnlindices[group.first + c];
                if (chnlidx != 0xffff && mask.Get(counter)) {
                    sample.Sample(counter, chnlidx, *this, context);
                    valids.Set(counter);
                }
                ++counter;
            }
            counter += context.usagediffs[group.usage];
        }
    }
    template <class S> void SampleT(SAnimSampleContext &context, const SRig &rig, EAnimChannelType ct, CAnimPoseFlags &valids, S sample) const {
        unsigned int counter = 0;
        for (unsigned __int64 g = 0; g < rig.count[ct]; ++g) {
            const SUsageGroup &group = usagegroups[rig.first[ct] + g];
            for (unsigned __int64 c = 0; c < group.count; ++c) {
                const unsigned short chnlidx = chnlindices[group.first + c];
                if (chnlidx != 0xffff) {
                    sample.Sample(counter, chnlidx, *this, context);
                    valids.Set(counter);
                }
                ++counter;
            }
            counter += context.usagediffs[group.usage];
        }
    }
    template <class S> void SampleT(SAnimSampleContext &context, const SRig &rig, EAnimChannelType ct, CAnimPoseFlags &validts, CAnimPoseFlags &validrs, CAnimPoseFlags &validss, const CAnimPoseFlagsEx &maskt, const CAnimPoseFlagsEx &maskr, const CAnimPoseFlagsEx &masks, S sample) const {
        unsigned int counter = 0;
        for (unsigned __int64 g = 0; g < rig.count[ct]; ++g) {
            const SUsageGroup &group = usagegroups[rig.first[ct] + g];
            for (unsigned __int64 c = 0; c < group.count; ++c) {
                const unsigned short chnlidx = chnlindices[group.first + c];
                const unsigned int samplet = maskt.Get(counter);
                const unsigned int sampler = maskr.Get(counter);
                const unsigned int samples = masks.Get(counter);
                if (chnlidx != 0xffff && (samplet || sampler || samples)) {
                    sample.Sample(counter, chnlidx, *this, context);
                    if (samplet)
                        validts.Set(counter);
                    if (sampler)
                        validrs.Set(counter);
                    if (samples)
                        validss.Set(counter);
                }
                ++counter;
            }
            counter += context.usagediffs[group.usage];
        }
    }
    template <class S> void SampleT(SAnimSampleContext &context, const SRig &rig, EAnimChannelType ct, CAnimPoseFlags &validts, CAnimPoseFlags &validrs, CAnimPoseFlags &validss, S sample) const {
        unsigned int counter = 0;
        for (unsigned __int64 g = 0; g < rig.count[ct]; ++g) {
            const SUsageGroup &group = usagegroups[rig.first[ct] + g];
            for (unsigned __int64 c = 0; c < group.count; ++c) {
                const unsigned short chnlidx = chnlindices[group.first + c];
                if (chnlidx != 0xffff) {
                    sample.Sample(counter, chnlidx, *this, context);
                    validts.Set(counter);
                    validrs.Set(counter);
                    validss.Set(counter);
                }
                ++counter;
            }
            counter += context.usagediffs[group.usage];
        }
    }
};
}
static_assert(sizeof(::NRadEngine::CAnimData) == 1224, "sizeof NRadEngine::CAnimData");
static_assert(offsetof(::NRadEngine::CAnimData, name) == 0, "offsetof NRadEngine::CAnimData::name");
static_assert(offsetof(::NRadEngine::CAnimData, framecount) == 8, "offsetof NRadEngine::CAnimData::framecount");
static_assert(offsetof(::NRadEngine::CAnimData, framesize) == 12, "offsetof NRadEngine::CAnimData::framesize");
static_assert(offsetof(::NRadEngine::CAnimData, uduration) == 16, "offsetof NRadEngine::CAnimData::uduration");
static_assert(offsetof(::NRadEngine::CAnimData, skeleton) == 24, "offsetof NRadEngine::CAnimData::skeleton");
static_assert(offsetof(::NRadEngine::CAnimData, flags) == 32, "offsetof NRadEngine::CAnimData::flags");
static_assert(offsetof(::NRadEngine::CAnimData, _pad) == 36, "offsetof NRadEngine::CAnimData::_pad");
static_assert(offsetof(::NRadEngine::CAnimData, zerojointfirst) == 40, "offsetof NRadEngine::CAnimData::zerojointfirst");
static_assert(offsetof(::NRadEngine::CAnimData, zerojointlast) == 72, "offsetof NRadEngine::CAnimData::zerojointlast");
static_assert(offsetof(::NRadEngine::CAnimData, vreals) == 104, "offsetof NRadEngine::CAnimData::vreals");
static_assert(offsetof(::NRadEngine::CAnimData, keys16) == 160, "offsetof NRadEngine::CAnimData::keys16");
static_assert(offsetof(::NRadEngine::CAnimData, keys32) == 216, "offsetof NRadEngine::CAnimData::keys32");
static_assert(offsetof(::NRadEngine::CAnimData, constreals) == 272, "offsetof NRadEngine::CAnimData::constreals");
static_assert(offsetof(::NRadEngine::CAnimData, transforms) == 328, "offsetof NRadEngine::CAnimData::transforms");
static_assert(offsetof(::NRadEngine::CAnimData, channels) == 384, "offsetof NRadEngine::CAnimData::channels");
static_assert(offsetof(::NRadEngine::CAnimData, data) == 440, "offsetof NRadEngine::CAnimData::data");
static_assert(offsetof(::NRadEngine::CAnimData, realchannels) == 464, "offsetof NRadEngine::CAnimData::realchannels");
static_assert(offsetof(::NRadEngine::CAnimData, transformchannels) == 520, "offsetof NRadEngine::CAnimData::transformchannels");
static_assert(offsetof(::NRadEngine::CAnimData, transformnuchannels) == 576, "offsetof NRadEngine::CAnimData::transformnuchannels");
static_assert(offsetof(::NRadEngine::CAnimData, symbolchannels) == 632, "offsetof NRadEngine::CAnimData::symbolchannels");
static_assert(offsetof(::NRadEngine::CAnimData, qdata) == 688, "offsetof NRadEngine::CAnimData::qdata");
static_assert(offsetof(::NRadEngine::CAnimData, qblocks) == 712, "offsetof NRadEngine::CAnimData::qblocks");
static_assert(offsetof(::NRadEngine::CAnimData, qblocklists) == 768, "offsetof NRadEngine::CAnimData::qblocklists");
static_assert(offsetof(::NRadEngine::CAnimData, qreals) == 824, "offsetof NRadEngine::CAnimData::qreals");
static_assert(offsetof(::NRadEngine::CAnimData, qtransforms) == 880, "offsetof NRadEngine::CAnimData::qtransforms");
static_assert(offsetof(::NRadEngine::CAnimData, qnutransforms) == 936, "offsetof NRadEngine::CAnimData::qnutransforms");
static_assert(offsetof(::NRadEngine::CAnimData, chnlindices) == 992, "offsetof NRadEngine::CAnimData::chnlindices");
static_assert(offsetof(::NRadEngine::CAnimData, usageoffsets) == 1048, "offsetof NRadEngine::CAnimData::usageoffsets");
static_assert(offsetof(::NRadEngine::CAnimData, usagegroups) == 1104, "offsetof NRadEngine::CAnimData::usagegroups");
static_assert(offsetof(::NRadEngine::CAnimData, rigs) == 1160, "offsetof NRadEngine::CAnimData::rigs");
static_assert(sizeof(::NRadEngine::CAnimData::SUsageGroup) == 12, "sizeof NRadEngine::CAnimData::SUsageGroup");
static_assert(offsetof(::NRadEngine::CAnimData::SUsageGroup, first) == 0, "offsetof NRadEngine::CAnimData::SUsageGroup::first");
static_assert(offsetof(::NRadEngine::CAnimData::SUsageGroup, count) == 4, "offsetof NRadEngine::CAnimData::SUsageGroup::count");
static_assert(offsetof(::NRadEngine::CAnimData::SUsageGroup, usage) == 8, "offsetof NRadEngine::CAnimData::SUsageGroup::usage");
static_assert(sizeof(::NRadEngine::CAnimData::SRig) == 88, "sizeof NRadEngine::CAnimData::SRig");
static_assert(offsetof(::NRadEngine::CAnimData::SRig, first) == 0, "offsetof NRadEngine::CAnimData::SRig::first");
static_assert(offsetof(::NRadEngine::CAnimData::SRig, count) == 16, "offsetof NRadEngine::CAnimData::SRig::count");
static_assert(offsetof(::NRadEngine::CAnimData::SRig, usagecounts) == 32, "offsetof NRadEngine::CAnimData::SRig::usagecounts");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline CAnimData::SUsageGroup::SUsageGroup() : first(0xffffffff), count(0), usage(0xffffffff) {}
}
namespace NRadEngine {
inline CAnimData::SRig::SRig() {}
}
namespace NRadEngine {
template <class I> int SCompressedTransform::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(flags);
    RAD_INSPECT(pxidx);
    RAD_INSPECT(pyidx);
    RAD_INSPECT(pzidx);
    RAD_INSPECT(rxidx);
    RAD_INSPECT(ryidx);
    RAD_INSPECT(rzidx);
    RAD_INSPECT(rwidx);
    RAD_INSPECT(sxidx);
    RAD_INSPECT(syidx);
    RAD_INSPECT(szidx);
    return 0;
}
}
namespace NRadEngine {
template <class I> int SCompressedReal::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(flags);
    RAD_INSPECT(idx);
    RAD_INSPECT(padding);
    return 0;
}
}
namespace NRadEngine {
template <class I> int SVariableFloat::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(start);
    RAD_INSPECT(count);
    return 0;
}
}
namespace NRadEngine {
template <class I> int SCurveKeyFrame16::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value);
    RAD_INSPECT(tangent);
    RAD_INSPECT(time);
    return 0;
}
}
namespace NRadEngine {
template <class I> int SCurveKeyFrame32::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(value);
    RAD_INSPECT(tangent);
    RAD_INSPECT(time);
    return 0;
}
}
namespace NRadEngine {
}
namespace NRadEngine {
template <class I> int CAnimData::SUsageGroup::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(first);
    RAD_INSPECT(count);
    RAD_INSPECT(usage);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CAnimData::SRig::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(first);
    RAD_INSPECT(count);
    RAD_INSPECT(usagecounts);
    return 0;
}
}

#include "engine/libs/animation/data/animtypes.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CAnimData::ChannelIndex(EAnimChannelUsage usage, unsigned int index) const {
    if (usageoffsets[usage] == 0xffffffff)
        return 0xffffffff;
    unsigned short chnlidx = chnlindices[usageoffsets[usage] + index];
    return chnlidx != 0xffff ? chnlidx : 0xffffffff;
}
}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned int NRadEngine::CAnimData::FrameCount() const { return framecount; }
inline unsigned int NRadEngine::CAnimData::Looping() const { return flags.True(1); }
inline unsigned int NRadEngine::CAnimData::NeverFinish() const { return flags.True(2); }
inline ::NRadEngine::CSymbol64 NRadEngine::CAnimData::Skeleton() const { return skeleton; }
inline unsigned __int64 NRadEngine::CAnimData::UDuration() const { return uduration; }
inline unsigned __int64 NRadEngine::CAnimData::VariableRealCount() const { return vreals.Used(); }
inline const ::NRadEngine::CTransfQ & NRadEngine::CAnimData::ZeroJointFirst() const { return zerojointfirst; }
inline const ::NRadEngine::CTransfQ & NRadEngine::CAnimData::ZeroJointLast() const { return zerojointlast; }
