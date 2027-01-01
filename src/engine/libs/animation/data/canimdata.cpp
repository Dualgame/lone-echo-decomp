#include "engine/libs/animation/data/canimdata.h"
#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/animation/data/cquantizedanimchannels.h"
#include "engine/libs/animation/data/cuncompressedanimchannels.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/animation/canimsamplemask.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/halfvectors.h"

namespace NRadEngine {
static float Hermite(unsigned short time, float blend, unsigned short starttime, unsigned short endtime, float startvalue, float endvalue, float starttangent, float endtangent) {
    const float interval = (float)(endtime - starttime);
    const float t = ((float)(time - starttime) + blend) / interval;
    const float t2 = t * t;
    const float t3 = t2 * t;
    const float tout = endtangent * interval;
    const float tin = starttangent * interval;
    const float a = (2.0f * t3 - 3.0f * t2 + 1.0f) * startvalue;
    const float b = (t3 - 2.0f * t2 + t) * tin;
    const float c = (-2.0f * t3 + 3.0f * t2) * endvalue;
    const float d = (t3 - t2) * tout;
    return a + b + c + d;
}

static void HermiteRot(unsigned short time, float blend, unsigned short starttime, unsigned short endtime, const CQuaternion &startvalue, const CQuaternion &endvalue, const CQuaternion &starttangent, const CQuaternion &endtangent, CQuaternion &out) {
    const float interval = (float)(endtime - starttime);
    const float t = ((float)(time - starttime) + blend) / interval;
    const float t2 = t * t;
    const float t3 = t2 * t;
    const CQuaternion tout = endtangent * interval;
    const CQuaternion tin = starttangent * interval;
    const CQuaternion a = (2.0f * t3 - 3.0f * t2 + 1.0f) * startvalue;
    const CQuaternion b = (t3 - 2.0f * t2 + t) * tin;
    const CQuaternion c = (-2.0f * t3 + 3.0f * t2) * endvalue;
    const CQuaternion d = (t3 - t2) * tout;
    out = CQuaternion(a + b + c + d);
}

static float SampleKeys(unsigned short time, const SCurveKeyFrame32 &start, const SCurveKeyFrame32 &end, float blend) {
    return Hermite(time, blend, start.time, end.time, start.value, end.value, start.tangent, end.tangent);
}

static float SampleKeys(unsigned short time, const SCurveKeyFrame16 &start, const SCurveKeyFrame16 &end, float blend) {
    return Hermite(time, blend, start.time, end.time, start.value, end.value, start.tangent, end.tangent);
}

static void SampleKeysRotation(unsigned short time, const CTable<SCurveKeyFrame32> &keys, unsigned short offset, const SVariableFloat &vx, const SVariableFloat &vy, const SVariableFloat &vz, const SVariableFloat &vw, float blend, CQuaternion &out) {
    const SCurveKeyFrame32 &startx = keys[vx.start + offset];
    const SCurveKeyFrame32 &starty = keys[vy.start + offset];
    const SCurveKeyFrame32 &startz = keys[vz.start + offset];
    const SCurveKeyFrame32 &startw = keys[vw.start + offset];
    const SCurveKeyFrame32 &endx = keys[vx.start + offset + 1];
    const SCurveKeyFrame32 &endy = keys[vy.start + offset + 1];
    const SCurveKeyFrame32 &endz = keys[vz.start + offset + 1];
    const SCurveKeyFrame32 &endw = keys[vw.start + offset + 1];
    const CQuaternion start(startw.value, startx.value, starty.value, startz.value);
    const CQuaternion end(endw.value, endx.value, endy.value, endz.value);
    if (endx.time - startx.time == 1) {
        out = CQuaternion::Slerp(blend, start, end);
    } else {
        const CQuaternion starttan(startw.tangent, startx.tangent, starty.tangent, startz.tangent);
        const CQuaternion endtan(endw.tangent, endx.tangent, endy.tangent, endz.tangent);
        HermiteRot(time, blend, startx.time, endx.time, start, end, starttan, endtan, out);
    }
}

static void SampleKeysRotation(unsigned short time, const CTable<SCurveKeyFrame16> &keys, unsigned short offset, const SVariableFloat &vx, const SVariableFloat &vy, const SVariableFloat &vz, const SVariableFloat &vw, float blend, CQuaternion &out) {
    const SCurveKeyFrame16 &startx = keys[vx.start + offset];
    const SCurveKeyFrame16 &starty = keys[vy.start + offset];
    const SCurveKeyFrame16 &startz = keys[vz.start + offset];
    const SCurveKeyFrame16 &startw = keys[vw.start + offset];
    const SCurveKeyFrame16 &endx = keys[vx.start + offset + 1];
    const SCurveKeyFrame16 &endy = keys[vy.start + offset + 1];
    const SCurveKeyFrame16 &endz = keys[vz.start + offset + 1];
    const SCurveKeyFrame16 &endw = keys[vw.start + offset + 1];
    const CQuaternion start(startw.value, startx.value, starty.value, startz.value);
    const CQuaternion end(endw.value, endx.value, endy.value, endz.value);
    if (endx.time - startx.time == 1) {
        out = CQuaternion::Slerp(blend, start, end);
    } else {
        const CQuaternion starttan(startw.tangent, startx.tangent, starty.tangent, startz.tangent);
        const CQuaternion endtan(endw.tangent, endx.tangent, endy.tangent, endz.tangent);
        HermiteRot(time, blend, startx.time, endx.time, start, end, starttan, endtan, out);
    }
}

template <class K> static float SampleCurve(const CTable<K> &keys, unsigned int start, unsigned int count, unsigned short time, unsigned short &hint, float frameblend) {
    const unsigned int last = start + count - 1;
    if (time >= keys[last].time) {
        hint = 0;
        return keys[last].value;
    } else if (time < keys[start].time) {
        hint = 0;
        return keys[start].value;
    } else {
        unsigned __int64 current = start + hint;
        while (1) {
            RAD_ASSERT(current >= start);
            RAD_ASSERT(current < last);
            if (keys[current].time == keys[current + 1].time && frameblend > 0.0f)
                ++current;
            if (time < keys[current].time || time >= keys[current + 1].time) {
                ++current;
                if (current >= last)
                    current = start;
            } else {
                RAD_ASSERT(current - start <= 0xffff);
                hint = (unsigned short)(current - start);
                return SampleKeys(time, keys[current], keys[current + 1], frameblend);
            }
        }
    }
}

template <class K> static void SampleCurveRotation(const CTable<K> &keys, const SVariableFloat &vx, const SVariableFloat &vy, const SVariableFloat &vz, const SVariableFloat &vw, unsigned short time, unsigned short &hint, float frameblend, CQuaternion &out) {
    RAD_ASSERT(vx.count == vy.count && vx.count == vz.count && vx.count == vw.count);
    const unsigned int last = vx.start + vx.count - 1;
    if (time >= keys[last].time) {
        hint = 0;
        out.x = keys[last].value;
        out.y = keys[vy.start + vy.count - 1].value;
        out.z = keys[vz.start + vz.count - 1].value;
        out.w = keys[vw.start + vw.count - 1].value;
    } else if (time < keys[vx.start].time) {
        hint = 0;
        out.x = keys[vx.start].value;
        out.y = keys[vy.start].value;
        out.z = keys[vz.start].value;
        out.w = keys[vw.start].value;
    } else {
        unsigned __int64 current = vx.start + hint;
        while (1) {
            RAD_ASSERT(current >= vx.start);
            RAD_ASSERT(current < last);
            if (time < keys[current].time || time >= keys[current + 1].time) {
                ++current;
                if (current >= last)
                    current = vx.start;
            } else {
                RAD_ASSERT(current - vx.start <= 0xffff);
                const unsigned short offset = (unsigned short)(current - vx.start);
                hint = offset;
                SampleKeysRotation(time, keys, offset, vx, vy, vz, vw, frameblend, out);
                break;
            }
        }
    }
}

template <class K> static float SampleIndex(unsigned int constant, unsigned short idx, unsigned short frame, unsigned short *hints, float blend, const CTable<K> &keys, const CAnimData &data) {
    if (!constant) {
        const SVariableFloat &real = data.vreals[idx];
        return SampleCurve(keys, real.start, real.count, frame, hints[idx], blend);
    } else
        return data.constreals[idx];
}

template <class K> static void SampleIndexRotation(unsigned int constant, unsigned short x, unsigned short y, unsigned short z, unsigned short w, unsigned short frame, unsigned short *hints, float blend,
                                                   const CTable<K> &keys, const CAnimData &data, CQuaternion &out) {
    if (!constant) {
        const SVariableFloat &realx = data.vreals[x];
        const SVariableFloat &realy = data.vreals[y];
        const SVariableFloat &realz = data.vreals[z];
        const SVariableFloat &realw = data.vreals[w];
        SampleCurveRotation(keys, realx, realy, realz, realw, frame, hints[x], blend, out);
    } else {
        out.x = data.constreals[x];
        out.y = data.constreals[y];
        out.z = data.constreals[z];
        out.w = data.constreals[w];
    }
}

template <class K> static void SampleReal(const SCompressedReal &channel, float &out, const CTable<K> &keys, const CAnimData &data, const SAnimSampleContext &context) {
    out = SampleIndex(channel.flags & eConstData, channel.idx, context.frame16, context.framehints, context.frameblend, keys, data);
}

template <class K> static void SampleTransform(const SCompressedTransform &transform, CTransfQS &out, const CTable<K> &keys, const CAnimData &data, const SAnimSampleContext &context) {
    const unsigned short frame = context.frame16;
    unsigned short *hints = context.framehints;
    const float blend = context.frameblend;
    if (transform.flags & eUniformPositionXYZ) {
        const float v = SampleIndex((unsigned short)(transform.flags & eConstantPositionX), transform.pxidx, frame, hints, blend, keys, data);
        out.T().Set(v, v, v);
    } else {
        out.T().x = SampleIndex((unsigned short)(transform.flags & eConstantPositionX), transform.pxidx, frame, hints, blend, keys, data);
        out.T().y = SampleIndex((unsigned short)(transform.flags & eConstantPositionY), transform.pyidx, frame, hints, blend, keys, data);
        out.T().z = SampleIndex((unsigned short)(transform.flags & eConstantPositionZ), transform.pzidx, frame, hints, blend, keys, data);
    }
    const unsigned short constx = (unsigned short)(transform.flags & eConstantRotationX);
    const unsigned short consty = (unsigned short)(transform.flags & eConstantRotationY);
    const unsigned short constz = (unsigned short)(transform.flags & eConstantRotationZ);
    const unsigned short constw = (unsigned short)(transform.flags & eConstantRotationW);
    const unsigned int constant = constx && consty && constz && constw ? 1 : 0;
    SampleIndexRotation(constant, transform.rxidx, transform.ryidx, transform.rzidx, transform.rwidx, frame, hints, blend, keys, data, out.R());
    out.R().Normalize();
    if (transform.flags & eUniformScaleXYZ) {
        const float v = SampleIndex((unsigned short)(transform.flags & eConstantScaleX), transform.sxidx, frame, hints, blend, keys, data);
        out.s.Set(v, v, v);
    } else {
        out.s.x = SampleIndex((unsigned short)(transform.flags & eConstantScaleX), transform.sxidx, frame, hints, blend, keys, data);
        out.s.y = SampleIndex((unsigned short)(transform.flags & eConstantScaleY), transform.syidx, frame, hints, blend, keys, data);
        out.s.z = SampleIndex((unsigned short)(transform.flags & eConstantScaleZ), transform.szidx, frame, hints, blend, keys, data);
    }
}

template <class K> static void SampleTransform(const SCompressedTransform &transform, CTransfQ &out, const CTable<K> &keys, const CAnimData &data, const SAnimSampleContext &context) {
    CTransfQS temp(false);
    SampleTransform(transform, temp, keys, data, context);
    out.T() = temp.T();
    out.R() = temp.R();
    out.s = temp.S().x;
    do {} while (0);
    do {} while (0);
}

static void SampleRealFormat(const SCompressedReal &channel, float &out, const CAnimData &data, const SAnimSampleContext &context) {
    if (channel.flags & eDataFormat16)
        SampleReal(channel, out, data.keys16, data, context);
    else
        SampleReal(channel, out, data.keys32, data, context);
}

template <class T> static void SampleTransformFormat(const SCompressedTransform &transform, T &out, const CAnimData &data, const SAnimSampleContext &context) {
    if (transform.flags & eDataFormat16)
        SampleTransform(transform, out, data.keys16, data, context);
    else
        SampleTransform(transform, out, data.keys32, data, context);
}

template <class T> struct SCubicMotionSampler {
    T *outdata;
    SCubicMotionSampler(T *out) : outdata(out) {}
    void Sample(unsigned int outidx, unsigned int chnlidx, const CAnimData &data, const SAnimSampleContext &context) {
        T &out = outdata[outidx];
        SampleTransformFormat(data.transforms[chnlidx], out, data, context);
    }
};
template <> inline void SCubicMotionSampler<float>::Sample(unsigned int outidx, unsigned int chnlidx, const CAnimData &data, const SAnimSampleContext &context) {
    float &out = outdata[outidx];
    SampleRealFormat(data.channels[chnlidx], out, data, context);
}

template <class C> struct SChannelSample;
template <> struct SChannelSample<SQuantizedRealChannel> { typedef float Type; };
template <> struct SChannelSample<SQuantizedTransfQChannel> { typedef CTransfQ Type; };
template <> struct SChannelSample<SQuantizedTransfQSChannel> { typedef CTransfQS Type; };
template <> struct SChannelSample<CUncompressedRealChannel> { typedef float Type; };
template <> struct SChannelSample<CUncompressedSymbolChannel> { typedef CSymbol64 Type; };
template <class T> struct SChannelSample<CUncompressedTransformChannel<T> > { typedef T Type; };

template <class C> struct SUncompressedSampler {
    const CTable<C> &channels;
    typename SChannelSample<C>::Type *outdata;
    SUncompressedSampler(const CTable<C> &ch, typename SChannelSample<C>::Type *out) : channels(ch), outdata(out) {}
    void Sample(unsigned int outidx, unsigned int chnlidx, const CAnimData &data, const SAnimSampleContext &context) {
        channels[chnlidx].Evaluate(data.data.GetString(), data.framesize, context, outdata[outidx]);
    }
};

template <class C> struct SQuantizedSampler {
    const CTable<C> &channels;
    typename SChannelSample<C>::Type *outdata;
    SQuantizedSampler(const CTable<C> &ch, typename SChannelSample<C>::Type *out) : channels(ch), outdata(out) {}
    void Sample(unsigned int outidx, unsigned int chnlidx, const CAnimData &data, const SAnimSampleContext &context) {
        channels[chnlidx].Evaluate(data.qdata.GetString(), context, data.framecount, data.qblocklists, data.qblocks, outdata[outidx]);
    }
};
}

namespace NRadEngine {
void CAnimData::SampleCubicMotion(SAnimSampleContext &context, float *reals, CTransfQ *transfs, CTransfQS *nutransfs, CSymbol64 *symbols, SPerAnimTypeTRS<CAnimPoseFlags> &valids, const CAnimSampleMask *mask) const
{
    RAD_ASSERT(flags.True(CAnimData::eCubicMotionCompressed));
    SCubicMotionSampler<float> samplereals(reals);
    SCubicMotionSampler<CTransfQ> sampletransf(transfs);
    SCubicMotionSampler<CTransfQS> sampletransfnu(nutransfs);
    SUncompressedSampler<CUncompressedSymbolChannel> samplesymbols(symbolchannels, symbols);
    const SRig &rig = rigs.GetValue(context.rigidx);
    if (mask && mask->Enabled()) {
        SampleT(context, rig, eRealChannel, valids.reals, mask->RawMasks().reals, samplereals);
        SampleT(context, rig, eTransfQChannel, valids.transfts, valids.transfrs, valids.transfss, mask->RawMasks().transfts, mask->RawMasks().transfrs, mask->RawMasks().transfss, sampletransf);
        SampleT(context, rig, eTransfQSChannel, valids.nutransfs, mask->RawMasks().nutransfs, sampletransfnu);
        SampleT(context, rig, eSymbolChannel, valids.symbols, mask->RawMasks().symbols, samplesymbols);
    } else {
        SampleT(context, rig, eRealChannel, valids.reals, samplereals);
        SampleT(context, rig, eTransfQChannel, valids.transfts, valids.transfrs, valids.transfss, sampletransf);
        SampleT(context, rig, eTransfQSChannel, valids.nutransfs, sampletransfnu);
        SampleT(context, rig, eSymbolChannel, valids.symbols, samplesymbols);
    }
}
}

namespace NRadEngine {
void CAnimData::SampleQuantized(SAnimSampleContext &context, float *reals, CTransfQ *transfs, CTransfQS *nutransfs, CSymbol64 *symbols, SPerAnimTypeTRS<CAnimPoseFlags> &valids, const CAnimSampleMask *mask) const
{
    RAD_ASSERT(flags.True(CAnimData::eQuantizeCompressed));
    SQuantizedSampler<SQuantizedRealChannel> samplereals(qreals, reals);
    SQuantizedSampler<SQuantizedTransfQChannel> sampletransf(qtransforms, transfs);
    SQuantizedSampler<SQuantizedTransfQSChannel> sampletransfnu(qnutransforms, nutransfs);
    SUncompressedSampler<CUncompressedSymbolChannel> samplesymbols(symbolchannels, symbols);
    const SRig &rig = rigs.GetValue(context.rigidx);
    if (mask && mask->Enabled()) {
        SampleT(context, rig, eRealChannel, valids.reals, mask->RawMasks().reals, samplereals);
        SampleT(context, rig, eTransfQChannel, valids.transfts, valids.transfrs, valids.transfss, mask->RawMasks().transfts, mask->RawMasks().transfrs, mask->RawMasks().transfss, sampletransf);
        SampleT(context, rig, eTransfQSChannel, valids.nutransfs, mask->RawMasks().nutransfs, sampletransfnu);
        SampleT(context, rig, eSymbolChannel, valids.symbols, mask->RawMasks().symbols, samplesymbols);
    } else {
        SampleT(context, rig, eRealChannel, valids.reals, samplereals);
        SampleT(context, rig, eTransfQChannel, valids.transfts, valids.transfrs, valids.transfss, sampletransf);
        SampleT(context, rig, eTransfQSChannel, valids.nutransfs, sampletransfnu);
        SampleT(context, rig, eSymbolChannel, valids.symbols, samplesymbols);
    }
}
}

namespace NRadEngine {
void CAnimData::SampleUncompressed(SAnimSampleContext &context, float *reals, CTransfQ *transfs, CTransfQS *nutransfs, CSymbol64 *symbols, SPerAnimTypeTRS<CAnimPoseFlags> &valids, const CAnimSampleMask *mask) const
{
    RAD_ASSERT(!Compressed());
    SUncompressedSampler<CUncompressedRealChannel> samplereals(realchannels, reals);
    SUncompressedSampler<CUncompressedTransformChannel<CTransfQ> > sampletransf(transformchannels, transfs);
    SUncompressedSampler<CUncompressedTransformChannel<CTransfQS> > sampletransfnu(transformnuchannels, nutransfs);
    SUncompressedSampler<CUncompressedSymbolChannel> samplesymbols(symbolchannels, symbols);
    const SRig &rig = rigs.GetValue(context.rigidx);
    if (mask && mask->Enabled()) {
        SampleT(context, rig, eRealChannel, valids.reals, mask->RawMasks().reals, samplereals);
        SampleT(context, rig, eTransfQChannel, valids.transfts, valids.transfrs, valids.transfss, mask->RawMasks().transfts, mask->RawMasks().transfrs, mask->RawMasks().transfss, sampletransf);
        SampleT(context, rig, eTransfQSChannel, valids.nutransfs, mask->RawMasks().nutransfs, sampletransfnu);
        SampleT(context, rig, eSymbolChannel, valids.symbols, mask->RawMasks().symbols, samplesymbols);
    } else {
        SampleT(context, rig, eRealChannel, valids.reals, samplereals);
        SampleT(context, rig, eTransfQChannel, valids.transfts, valids.transfrs, valids.transfss, sampletransf);
        SampleT(context, rig, eTransfQSChannel, valids.nutransfs, sampletransfnu);
        SampleT(context, rig, eSymbolChannel, valids.symbols, samplesymbols);
    }
}
}

namespace NRadEngine {
void CAnimData::Sample(SAnimSampleContext &context, float *reals, CTransfQ *transfs, CTransfQS *nutransfs, CSymbol64 *symbols, SPerAnimTypeTRS<CAnimPoseFlags> &valids, const CAnimSampleMask *mask) const
{
    if (flags.True(4))
        SampleCubicMotion(context, reals, transfs, nutransfs, symbols, valids, mask);
    else if (flags.True(8))
        SampleQuantized(context, reals, transfs, nutransfs, symbols, valids, mask);
    else
        SampleUncompressed(context, reals, transfs, nutransfs, symbols, valids, mask);
}
}

namespace NRadEngine {
void CAnimData::EvaluateTransform(unsigned int chnlidx, const SAnimSampleContext &context, CTransfQ &out) const
{
    if (flags.True(4))
        SampleTransformFormat(transforms[chnlidx], out, *this, context);
    else if (flags.True(8))
        qtransforms[chnlidx].Evaluate(qdata.GetString(), context, framecount, qblocklists, qblocks, out);
    else
        transformchannels[chnlidx].Evaluate(data.GetString(), framesize, context, out);
}
}

namespace NRadEngine {
void CAnimData::ComputeSamplingInfo(SAnimSampleContext &context) const
{
    __int64 normtime = context.utime;
    if (uduration == 0) {
        normtime = 0;
    } else if (context.looping) {
        normtime = normtime % uduration;
        while (normtime < 0)
            normtime += uduration;
    } else {
        normtime = CMath::Clamp<__int64>(normtime, 0, uduration);
    }
    context.frame = framecount > 1 ? (unsigned int)(normtime * (framecount - 1) / uduration) : 0;
    RAD_ASSERT(context.frame <= 0xffff);
    context.frame16 = (unsigned short)context.frame;
    if (context.looping)
        context.nextframe = (context.frame + 1) % framecount;
    else if (context.frame < framecount - 1)
        context.nextframe = context.frame + 1;
    else
        context.nextframe = framecount - 1;
    RAD_ASSERT(context.nextframe <= 0xffff);
    context.nextframe16 = (unsigned short)context.nextframe;
    if (framecount < 2 || context.interp == eAnimInterpNone || context.nextframe == context.frame) {
        context.uframeremainder = 0;
        context.frameblend = 0.0f;
    } else {
        const unsigned __int64 framelength = uduration / (framecount - 1);
        context.uframeremainder = context.utime % framelength;
        context.frameblend = (float)context.uframeremainder / (float)framelength;
    }
    RAD_ASSERT(context.frameblend >= 0.0f && context.frameblend < 1.0f);
}
}
