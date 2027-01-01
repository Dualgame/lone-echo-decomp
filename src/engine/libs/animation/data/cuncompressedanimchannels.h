#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SAnimSampleContext; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CUncompressedAnimChannel {
public:
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int offset;
protected:
    unsigned int ShouldLerpToNextFrame(const ::NRadEngine::SAnimSampleContext &) const;
public:
    CUncompressedAnimChannel();
    unsigned int Offset() const;
    void SetOffset(unsigned int);
    void SetNoInterpotation(unsigned int);
    unsigned int NoInterpotation() const;
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CUncompressedAnimChannel) == 8, "sizeof NRadEngine::CUncompressedAnimChannel");
static_assert(offsetof(::NRadEngine::CUncompressedAnimChannel, flags) == 0, "offsetof NRadEngine::CUncompressedAnimChannel::flags");
static_assert(offsetof(::NRadEngine::CUncompressedAnimChannel, offset) == 4, "offsetof NRadEngine::CUncompressedAnimChannel::offset");
namespace NRadEngine {
class CUncompressedRealChannel : public ::NRadEngine::CUncompressedAnimChannel {
public:
    float constantvalue;
    CUncompressedRealChannel();
    unsigned int FrameSize() const;
    int Initialize(const float *, unsigned __int64);
    int Pack(char *, unsigned __int64, const float *, unsigned __int64);
    void Evaluate(const char *, unsigned __int64, const ::NRadEngine::SAnimSampleContext &, float &) const;
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CUncompressedRealChannel) == 12, "sizeof NRadEngine::CUncompressedRealChannel");
static_assert(offsetof(::NRadEngine::CUncompressedRealChannel, constantvalue) == 8, "offsetof NRadEngine::CUncompressedRealChannel::constantvalue");
namespace NRadEngine {
class CUncompressedSymbolChannel : public ::NRadEngine::CUncompressedAnimChannel {
public:
    ::NRadEngine::CSymbol64 constantvalue;
    unsigned int FrameSize() const;
    int Initialize(const ::NRadEngine::CSymbol64 *, unsigned __int64);
    int Pack(char *, unsigned __int64, const ::NRadEngine::CSymbol64 *, unsigned __int64);
    void Evaluate(const char *, unsigned __int64, const ::NRadEngine::SAnimSampleContext &, ::NRadEngine::CSymbol64 &) const;
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CUncompressedSymbolChannel) == 16, "sizeof NRadEngine::CUncompressedSymbolChannel");
static_assert(offsetof(::NRadEngine::CUncompressedSymbolChannel, constantvalue) == 8, "offsetof NRadEngine::CUncompressedSymbolChannel::constantvalue");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CUncompressedAnimChannel::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(flags);
    RAD_INSPECT(offset);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CUncompressedRealChannel::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::CUncompressedAnimChannel::Inspect(inspector));
    RAD_INSPECT(constantvalue);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CUncompressedSymbolChannel::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::CUncompressedAnimChannel::Inspect(inspector));
    RAD_INSPECT(constantvalue);
    return 0;
}
}

#include "engine/libs/numerics/ctransf.h"
namespace NRadEngine {
template <class T> class CUncompressedTransformChannel : public CUncompressedAnimChannel {
public:
    T constantvalue;
    unsigned int FrameSize() const;
    int Initialize(const T *, unsigned __int64);
    int Pack(char *, unsigned __int64, const T *, unsigned __int64);
    void Evaluate(const char *, unsigned __int64, const SAnimSampleContext &, T &) const;
    int Serialize(CSerializer &);
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(CUncompressedAnimChannel::Inspect(inspector));
        RAD_INSPECT(constantvalue);
        return 0;
    }
};
static_assert(sizeof(CUncompressedTransformChannel<CTransfQ>) == 40, "sizeof CUncompressedTransformChannel<CTransfQ>");
static_assert(sizeof(CUncompressedTransformChannel<CTransfQS>) == 56, "sizeof CUncompressedTransformChannel<CTransfQS>");
}

#include "engine/libs/animation/data/animtypes.h"
inline void NRadEngine::CUncompressedSymbolChannel::Evaluate(const char *data, unsigned __int64 stride, const SAnimSampleContext &context, CSymbol64 &out) const {
    const CSymbol64 *frames;
    if (flags.False(2))
        frames = (const CSymbol64 *)(data + offset + stride * context.frame);
    else
        frames = &constantvalue;
    out = *frames;
}

#include "engine/libs/animation/canimevaluator.h"
#include <type_traits>
namespace NRadEngine {
inline unsigned int CUncompressedAnimChannel::ShouldLerpToNextFrame(const SAnimSampleContext &context) const
{
    return context.interp == 1 && context.frame != context.nextframe && flags.False(1);
}
inline float LerpScale(float t, float a, float b) { return CMath::Lerp(t, a, b); }
inline C3Vector LerpScale(float t, const C3Vector &a, const C3Vector &b) { return C3Vector::Lerp(t, a, b); }
template <class T> inline void CUncompressedTransformChannel<T>::Evaluate(const char *data, unsigned __int64 stride, const SAnimSampleContext &context, T &out) const
{
    typedef typename std::remove_reference<decltype(out.S())>::type TScale;
    out = constantvalue;
    const char *channel = data + offset;
    const unsigned __int64 frameoffset = stride * context.frame;
    const unsigned __int64 nextoffset = stride * context.nextframe;
    if (flags.False(4)) {
        const C3Vector *t = (const C3Vector *)(channel + frameoffset);
        out.T() = *t;
        if (ShouldLerpToNextFrame(context)) {
            const C3Vector *nextt = (const C3Vector *)(channel + nextoffset);
            out.T() = C3Vector::Lerp(context.frameblend, out.T(), *nextt);
        }
        channel += sizeof(C3Vector);
    }
    if (flags.False(8)) {
        const CQuaternion *r = (const CQuaternion *)(channel + frameoffset);
        out.R() = *r;
        if (ShouldLerpToNextFrame(context)) {
            const CQuaternion *nextr = (const CQuaternion *)(channel + nextoffset);
            out.R() = CQuaternion::Slerp(context.frameblend, out.R(), *nextr);
        }
        channel += sizeof(CQuaternion);
    }
    if (flags.False(16)) {
        const TScale *s = (const TScale *)(channel + frameoffset);
        out.S() = *s;
        if (ShouldLerpToNextFrame(context)) {
            const TScale *nexts = (const TScale *)(channel + nextoffset);
            out.S() = LerpScale(context.frameblend, out.S(), *nexts);
        }
    }
}
}
