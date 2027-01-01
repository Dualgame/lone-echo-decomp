#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/crypt/crypttypes.h"
#include "engine/libs/numerics/clocalrand.h"
#include <stddef.h>
namespace NRadEngine { struct SPacketEncoderConfig; }
namespace NRadEngine {
struct SPacketEncoderConfig {
public:
    union {
        unsigned __int64 opts = 0;
        struct {
            unsigned __int64 encryption : 1;
            unsigned __int64 integrity : 1;
            unsigned __int64 hashsize : 12;
            unsigned __int64 hashiter : 12;
            unsigned __int64 hashsecretsize : 12;
            unsigned __int64 cryptsecretsize : 12;
            unsigned __int64 streamsecretsize : 12;
            unsigned __int64 : 2;
        };
    };
    unsigned __int64 seqidx = 0xffffffffffffffff;
    const void *hashsecret = nullptr;
    const void *cryptsecret = nullptr;
    const void *streamsecret = nullptr;
};
}
static_assert(sizeof(::NRadEngine::SPacketEncoderConfig) == 40, "sizeof NRadEngine::SPacketEncoderConfig");
static_assert(offsetof(::NRadEngine::SPacketEncoderConfig, opts) == 0, "offsetof NRadEngine::SPacketEncoderConfig::opts");
static_assert(offsetof(::NRadEngine::SPacketEncoderConfig, seqidx) == 8, "offsetof NRadEngine::SPacketEncoderConfig::seqidx");
static_assert(offsetof(::NRadEngine::SPacketEncoderConfig, hashsecret) == 16, "offsetof NRadEngine::SPacketEncoderConfig::hashsecret");
static_assert(offsetof(::NRadEngine::SPacketEncoderConfig, cryptsecret) == 24, "offsetof NRadEngine::SPacketEncoderConfig::cryptsecret");
static_assert(offsetof(::NRadEngine::SPacketEncoderConfig, streamsecret) == 32, "offsetof NRadEngine::SPacketEncoderConfig::streamsecret");
namespace NRadEngine {
class CPacketEncoder {
public:
    union {
        unsigned __int64 opts;
        struct {
            unsigned __int64 initialized : 1;
            unsigned __int64 encryption : 1;
            unsigned __int64 integrity : 1;
            unsigned __int64 receiving : 1;
            unsigned __int64 hashsize : 12;
            unsigned __int64 hashiter : 12;
            unsigned __int64 vecsize : 12;
            unsigned __int64 nextvecidx : 6;
            unsigned __int64 : 18;
        };
    };
    unsigned __int64 history;
    unsigned __int64 nextseqidx;
    void *crypthandle;
    ::NRadEngine::NRadCrypt::THmacHandle hmachandle;
    ::NRadEngine::CRandom1600 streamgen;
    ::NRadEngine::CTable<unsigned __int64> streamdata;
protected:
    unsigned __int64 BlocksPerVec() const;
    unsigned __int64 *VecBeg(unsigned __int64);
    const unsigned __int64 * VecBeg(unsigned __int64) const;
    const unsigned __int64 * VecEnd(unsigned __int64) const;
    unsigned __int64 *VecBufBeg();
    const unsigned __int64 * VecBufBeg() const;
    const unsigned __int64 * VecBufEnd() const;
    unsigned __int64 VecIndexFromSeqIdx(unsigned __int64) const;
    unsigned __int64 *VecFromSeqIdx(unsigned __int64);
    const unsigned __int64 * VecFromSeqIdx(unsigned __int64) const;
    unsigned __int64 & SequenceIndex(void *) const;
    unsigned __int64 SequenceIndex(const void *) const;
    unsigned __int64 HeaderSize() const;
    unsigned __int64 PayloadSize(unsigned __int64) const;
    char *Payload(void *) const;
    const char * Payload(const void *) const;
    unsigned int WriteSecureHash(void *, unsigned __int64) const;
    unsigned int VerifySecureHash(const void *, unsigned __int64) const;
public:
    CPacketEncoder()
        : initialized(0)
        , history(~0ull)
        , nextseqidx(~0ull)
        , crypthandle(0)
        , hmachandle()
        , streamgen()
        , streamdata(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    {
    }
    ~CPacketEncoder() { Shutdown(); }
    unsigned int Initialize(const ::NRadEngine::SPacketEncoderConfig &, unsigned int);
    void Shutdown();
    unsigned int Encode(void *, unsigned __int64 &, const void *, unsigned __int64);
    unsigned int Decode(void *, unsigned __int64 &, const void *, unsigned __int64);
    unsigned int Initialized() const;
    unsigned __int64 MaxPacketPayloadSize() const;
};
}
static_assert(sizeof(::NRadEngine::CPacketEncoder) == 296, "sizeof NRadEngine::CPacketEncoder");
static_assert(offsetof(::NRadEngine::CPacketEncoder, opts) == 0, "offsetof NRadEngine::CPacketEncoder::opts");
static_assert(offsetof(::NRadEngine::CPacketEncoder, history) == 8, "offsetof NRadEngine::CPacketEncoder::history");
static_assert(offsetof(::NRadEngine::CPacketEncoder, nextseqidx) == 16, "offsetof NRadEngine::CPacketEncoder::nextseqidx");
static_assert(offsetof(::NRadEngine::CPacketEncoder, crypthandle) == 24, "offsetof NRadEngine::CPacketEncoder::crypthandle");
static_assert(offsetof(::NRadEngine::CPacketEncoder, hmachandle) == 32, "offsetof NRadEngine::CPacketEncoder::hmachandle");
static_assert(offsetof(::NRadEngine::CPacketEncoder, streamgen) == 40, "offsetof NRadEngine::CPacketEncoder::streamgen");
static_assert(offsetof(::NRadEngine::CPacketEncoder, streamdata) == 240, "offsetof NRadEngine::CPacketEncoder::streamdata");

namespace NRadEngine {
}
inline unsigned int NRadEngine::CPacketEncoder::Initialized() const { return initialized; }

#include "engine/libs/essentials/utils.h"
namespace NRadEngine {
inline unsigned __int64 CPacketEncoder::BlocksPerVec() const { return align<8, unsigned __int64>(vecsize) / sizeof(unsigned __int64); }
inline unsigned __int64 *CPacketEncoder::VecBeg(unsigned __int64 idx) { return VecBufBeg() + BlocksPerVec() * idx; }
inline unsigned __int64 CPacketEncoder::VecIndexFromSeqIdx(unsigned __int64 seqidx) const
{
    if (seqidx == ~0ull || seqidx + 64 < nextseqidx || nextseqidx <= seqidx)
        return ~0ull;
    return (nextvecidx - nextseqidx + seqidx) % 64;
}
inline unsigned __int64 *CPacketEncoder::VecFromSeqIdx(unsigned __int64 seqidx)
{
    const unsigned __int64 idx = VecIndexFromSeqIdx(seqidx);
    return idx < 64 ? VecBeg(idx) : nullptr;
}
inline unsigned __int64 &CPacketEncoder::SequenceIndex(void *packet) const { return *reinterpret_cast<unsigned __int64 *>(static_cast<char *>(packet) + (integrity ? hashsize : 0)); }
inline unsigned __int64 CPacketEncoder::SequenceIndex(const void *packet) const { return *reinterpret_cast<const unsigned __int64 *>(static_cast<const char *>(packet) + (integrity ? hashsize : 0)); }
inline unsigned __int64 CPacketEncoder::HeaderSize() const { return integrity ? hashsize + sizeof(unsigned __int64) : sizeof(unsigned __int64); }
inline unsigned __int64 CPacketEncoder::PayloadSize(unsigned __int64 packetsize) const { return packetsize - HeaderSize(); }
inline const char *CPacketEncoder::Payload(const void *packet) const { return static_cast<const char *>(packet) + HeaderSize(); }
}

namespace NRadEngine {
}

inline unsigned __int64 * NRadEngine::CPacketEncoder::VecBufBeg() { return streamdata.Get(); }
