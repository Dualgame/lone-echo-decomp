#include "engine/libs/broadcast/cpacketencoder.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/logging/writelog.h"

namespace NRadEngine {
unsigned int CPacketEncoder::WriteSecureHash(void *packet, unsigned __int64 packetsize) const
{
    const char *msg = static_cast<const char *>(packet) + hashsize;
    const unsigned __int64 mlen = packetsize - hashsize;
    return OutputError(NRadCrypt::HmacPbkdf2(hmachandle, packet, hashsize, msg, mlen, hashiter), NWriteLog::eError) == 0;
}
unsigned int CPacketEncoder::VerifySecureHash(const void *packet, unsigned __int64 packetsize) const
{
    const char *msg = static_cast<const char *>(packet) + hashsize;
    const unsigned __int64 mlen = packetsize - hashsize;
    return NRadCrypt::CheckHmacPbkdf2(hmachandle, packet, hashsize, msg, mlen, hashiter);
}
}

namespace NRadEngine {
unsigned int CPacketEncoder::Initialize(const SPacketEncoderConfig &cfg, unsigned int decoding)
{
    Shutdown();
    if (cfg.integrity && (!cfg.hashsecret || !cfg.hashsecretsize || !cfg.hashsize || !cfg.seqidx))
        return 0;
    if (cfg.encryption && (!cfg.cryptsecret || !cfg.streamsecret || !cfg.cryptsecretsize || !cfg.streamsecretsize))
        return 0;
    if (cfg.integrity) {
        hashsize = cfg.hashsize;
        hashiter = cfg.hashiter;
        if (OutputError(NRadCrypt::CreateHmacProvider(hmachandle, NRadCrypt::eHmacSha512, cfg.hashsecret, cfg.hashsecretsize), NWriteLog::eError))
            return 0;
    }
    if (cfg.encryption) {
        const unsigned __int64 streaminitblocks = cfg.streamsecretsize / sizeof(unsigned __int64);
        if (streaminitblocks * sizeof(unsigned __int64) != cfg.streamsecretsize)
            return 0;
        if (OutputError(NRadCrypt::CreateSymCryptor(crypthandle, cfg.cryptsecret, cfg.cryptsecretsize, 1), NWriteLog::eError))
            return 0;
        nextvecidx = 0;
        vecsize = NRadCrypt::SymCryptBlockLen(crypthandle);
        streamgen = CRandom1600(static_cast<const unsigned __int64 *>(cfg.streamsecret), streaminitblocks);
        if (decoding) {
            streamdata.RemoveAll();
            streamdata.Grow(nullptr, BlocksPerVec() * 64);
            streamdata.Zero();
        }
    }
    initialized = 1;
    encryption = cfg.encryption;
    integrity = cfg.integrity;
    receiving = decoding;
    history = ~0ull;
    nextseqidx = cfg.seqidx & 0x7fffffffffffffff;
    return 1;
}
}

namespace NRadEngine {
void CPacketEncoder::Shutdown()
{
    if (initialized) {
        if (encryption && crypthandle) {
            NRadCrypt::DestroySymCryptor(crypthandle);
            crypthandle = nullptr;
        }
        if (integrity)
            NRadCrypt::DestroyHmacProvider(hmachandle);
        initialized = 0;
    }
}
}

namespace NRadEngine {
extern const unsigned __int64 kBroadcasterMTU;

unsigned int CPacketEncoder::Encode(void *output, unsigned __int64 &outsize, const void *input, unsigned __int64 insize)
{
    if (!initialized) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Encoder not initialized"); } while (0);
        return 0;
    }
    if (receiving || insize > MaxPacketPayloadSize())
        return 0;
    SequenceIndex(output) = nextseqidx++;
    const unsigned __int64 hsiz = HeaderSize();
    unsigned __int64 payloadsize = encryption ? outsize : insize;
    if (encryption) {
        const unsigned __int64 bpv = BlocksPerVec();
        CTempArray<unsigned __int64, 0> blocks(bpv);
        for (unsigned __int64 i = 0; i < bpv; ++i)
            blocks[i] = streamgen.Next((unsigned __int64)0);
        if (OutputError(NRadCrypt::SymEncrypt(crypthandle, input, insize, static_cast<char *>(output) + hsiz, payloadsize, blocks.Get(), vecsize), NWriteLog::eError))
            return 0;
    } else {
        if (hsiz + payloadsize > outsize) {
            RAD_ASSERT(false);
            return 0;
        }
        CMemory::Copy(static_cast<char *>(output) + hsiz, input, payloadsize);
    }
    outsize = hsiz + payloadsize;
    if (integrity)
        WriteSecureHash(output, outsize);
    return 1;
}
}

namespace NRadEngine {
unsigned int CPacketEncoder::Decode(void *output, unsigned __int64 &outsize, const void *input, unsigned __int64 insize)
{
    if (!initialized) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Decoder not initialized"); } while (0);
        return 0;
    }
    if (!receiving || insize <= HeaderSize())
        return 0;
    const unsigned char *payload = reinterpret_cast<const unsigned char *>(Payload(input));
    const unsigned __int64 payloadsiz = PayloadSize(insize);
    const unsigned __int64 seqidx = SequenceIndex(input);
    if (seqidx + 64 < nextseqidx)
        return 0;
    if (nextseqidx + 0x10000 < seqidx)
        return 0;
    if (seqidx < nextseqidx) {
        const unsigned __int64 shift = nextseqidx - (seqidx + 1);
        if (shift < 64 && (history & (1ull << shift)))
            return 0;
    }
    if (integrity && !VerifySecureHash(input, insize))
        return 0;
    if (encryption) {
        const unsigned __int64 bpv = BlocksPerVec();
        unsigned __int64 *cur = VecBeg(nextvecidx);
        while (nextseqidx <= seqidx) {
            for (unsigned __int64 i = 0; i < bpv; ++i)
                *cur++ = streamgen.Next((unsigned __int64)0);
            history <<= 1;
            ++nextseqidx;
            ++nextvecidx;
            RAD_ASSERT(nextvecidx < 64);
            if (nextvecidx == 0)
                cur = VecBufBeg();
        }
        const unsigned char *iv = reinterpret_cast<const unsigned char *>(VecFromSeqIdx(seqidx));
        if (OutputError(NRadCrypt::SymDecrypt(crypthandle, payload, payloadsiz, output, outsize, iv, vecsize), NWriteLog::eError))
            return 0;
    } else {
        while (nextseqidx <= seqidx) {
            history <<= 1;
            ++nextseqidx;
        }
    }
    const unsigned __int64 shift = nextseqidx - seqidx;
    RAD_ASSERT(shift < 64);
    history |= 1ull << shift;
    if (!encryption) {
        RAD_ASSERT(outsize >= payloadsiz);
        outsize = payloadsiz;
        CMemory::Copy(output, payload, payloadsiz);
    }
    return 1;
}
}
namespace NRadEngine {

unsigned __int64 CPacketEncoder::MaxPacketPayloadSize() const
{
    unsigned __int64 size = kBroadcasterMTU;
    if (initialized) {
        size -= HeaderSize();
        if (encryption)
            size -= vecsize;
    }
    return size;
}
}
