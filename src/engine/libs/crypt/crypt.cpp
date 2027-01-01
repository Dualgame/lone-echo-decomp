#include "crypt/crypt.h"
namespace NRadEngine { namespace NRadCrypt {
extern const char kBase64Default[64] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '+', '/'};
extern const char kBase64Url[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '-', '_'};
}}
#include "crypt/crypttypes.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/numerics/cmath.h"

namespace NRadEngine {
namespace NRadCrypt {
unsigned __int64 Base64Encode(void *dst_, unsigned __int64 dstlen, const void *src_, unsigned __int64 srclen, const char (&kCharset)[64], char padchar) {
    char *dst = static_cast<char *>(dst_);
    const unsigned char *src = static_cast<const unsigned char *>(src_);
    const unsigned int pad = padchar >= 0;
    unsigned __int64 dsti = 0;
    unsigned __int64 srci = 0;
    for (; srci + 2 < srclen; srci += 3, dsti += 4) {
        unsigned int srcword = *(const unsigned int *)(src + srci);
        BFlip_XU(srcword);
        dst[dsti + 0] = kCharset[(srcword >> 26) & 0x3f];
        dst[dsti + 1] = kCharset[(srcword >> 20) & 0x3f];
        dst[dsti + 2] = kCharset[(srcword >> 14) & 0x3f];
        dst[dsti + 3] = kCharset[(srcword >> 8) & 0x3f];
    }
    const unsigned __int64 srcdiff = srclen - srci;
    if (srcdiff > 0) {
        unsigned int srcword = 0;
        CMemory::Copy(&srcword, src + srci, srcdiff);
        BFlip_XU(srcword);
        dst[dsti + 0] = kCharset[(srcword >> 26) & 0x3f];
        dst[dsti + 1] = kCharset[(srcword >> 20) & 0x3f];
        if (pad) {
            if (srcdiff > 1)
                dst[dsti + 2] = kCharset[(srcword >> 14) & 0x3f];
            else
                dst[dsti + 2] = padchar;
            dst[dsti + 3] = padchar;
            dsti += 4;
        } else if (srcdiff > 1) {
            dst[dsti + 2] = kCharset[(srcword >> 14) & 0x3f];
            dsti += 3;
        } else {
            dsti += 2;
        }
    }
    return dsti;
}
}
}

namespace NRadEngine { namespace NRadCrypt {
unsigned __int64 Base64DecodeLength(unsigned __int64 len, unsigned int pad) {
    RAD_ASSERT(!pad || (len & 0x3) == 0);
    return pad ? len / 4 * 3 : len * 6 / 8;
}
int Base64Decode(void *dst_, unsigned __int64 &dstlen, const void *src_, unsigned __int64 srclen, const char (&kCharset)[64], char padchar)
{
    const char *src = static_cast<const char *>(src_);
    char *dst = static_cast<char *>(dst_);
    RAD_ASSERT(dst != nullptr);
    RAD_ASSERT(src != nullptr);
    const unsigned int pad = padchar >= 0;
    RAD_ASSERT(dstlen >= Base64DecodeLength(srclen, pad));
    const unsigned __int64 remainder = srclen & 3;
    if (remainder == 1)
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt.cpp", 135, kErrorCode, "Base64Decode: input is malformed"));
    unsigned char chartoidx[256];
    CMemory::Fill(chartoidx, 0xff, sizeof(chartoidx));
    for (unsigned char i = 0; i < 64; ++i)
        chartoidx[(unsigned char)kCharset[i]] = i;
    auto decode = [&](unsigned int &dstword, char c, unsigned int shift) -> int {
        unsigned char idx = chartoidx[(unsigned char)c];
        if (idx == 0xff)
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt.cpp", 147, kErrorCode, "Base64Decode: character '%c' is not in set", c));
        dstword |= idx << shift;
        return 0;
    };
    unsigned __int64 srci;
    unsigned __int64 dsti;
    for (dsti = 0, srci = 0; srci + 4 < srclen; dsti += 3, srci += 4) {
        *(unsigned int *)(dst + dsti) = 0;
        unsigned int &dstword = *(unsigned int *)(dst + dsti);
        RAD_RETURN_ON_ERROR(decode(dstword, src[srci], 26));
        RAD_RETURN_ON_ERROR(decode(dstword, src[srci + 1], 20));
        RAD_RETURN_ON_ERROR(decode(dstword, src[srci + 2], 14));
        RAD_RETURN_ON_ERROR(decode(dstword, src[srci + 3], 8));
        BFlip_XU(dstword);
    }
    unsigned int dstword = 0;
    RAD_RETURN_ON_ERROR(decode(dstword, src[srci], 26));
    RAD_RETURN_ON_ERROR(decode(dstword, src[srci + 1], 20));
    if (srci + 2 < srclen && src[srci + 2] != padchar) {
        RAD_RETURN_ON_ERROR(decode(dstword, src[srci + 2], 14));
        dstlen = dsti + 2;
        if (srci + 3 < srclen && src[srci + 3] != padchar) {
            RAD_RETURN_ON_ERROR(decode(dstword, src[srci + 3], 8));
            dstlen = dsti + 3;
        }
    } else {
        dstlen = dsti + 1;
    }
    BFlip_XU(dstword);
    for (unsigned __int64 i = 0; dsti + i < dstlen; ++i)
        dst[dsti + i] = ((const char *)&dstword)[i];
    return 0;
}

int Base64Decode(CTable<unsigned char> &dst, const void *src, unsigned __int64 srclen, const char (&kCharset)[64], char padchar)
{
    dst.Reset(Base64DecodeLength(srclen, padchar >= 0), 0);
    unsigned __int64 dstlen = dst.Used();
    RAD_RETURN_ON_ERROR(Base64Decode(dst.GetString(), dstlen, src, srclen, kCharset, padchar));
    dst.SetUsed(dstlen, 0);
    return 0;
}
}}

namespace NRadEngine { namespace NRadCrypt {
int WriteHmac(THmacHandle hnd, void *hmacout, unsigned __int64 hsiz, const void *msgin, unsigned __int64 mlen)
{
    RAD_RETURN_ON_ERROR(UpdateHmac(hnd, msgin, mlen));
    const unsigned __int64 hashlen = HmacDigestSize(hnd);
    if (hsiz < hashlen) {
        CTempArray<char, 0> temp(hashlen);
        const int ret = FinishHmac(hnd, temp.Get(), hashlen);
        CMemory::Copy(hmacout, temp.Get(), hsiz);
        return ret;
    }
    return FinishHmac(hnd, hmacout, hsiz);
}
}}

namespace NRadEngine { namespace NRadCrypt {
int HmacPbkdf2(THmacHandle hnd, void *hmacout, unsigned __int64 hsiz, const void *msgin, unsigned __int64 mlen, unsigned __int64 iters)
{
    if (iters == 0)
        return WriteHmac(hnd, hmacout, hsiz, msgin, mlen);
    const unsigned __int64 hashlen = HmacDigestSize(hnd);
    if (hsiz > hashlen)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt.cpp", 230, RAD_SYM("RAD:CODE ERROR"), "HMAC %llu too large, maximum is %llu", hsiz, hashlen);
    if (hsiz % sizeof(unsigned __int64) != 0)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt.cpp", 233, RAD_SYM("RAD:CODE ERROR"), "HMAC %llu is not a multiple of 64 bits", hsiz);
    const unsigned __int64 blockcount = hsiz / sizeof(unsigned __int64);
    const unsigned __int64 firstsize = mlen + 4;
    unsigned __int64 *hmacblocks = static_cast<unsigned __int64 *>(hmacout);
    CTempArray<unsigned char, 0> temp(CMath::Max(firstsize, hashlen));
    CMemory::Copy(temp.Get(), msgin, mlen);
    unsigned char *blockindex = temp.Get() + mlen;
    blockindex[0] = 0;
    blockindex[1] = 0;
    blockindex[2] = 0;
    blockindex[3] = 1;
    RAD_RETURN_ON_ERROR(WriteHmac(hnd, temp.Get(), hashlen, temp.Get(), firstsize));
    CMemory::Copy(hmacblocks, temp.Get(), hsiz);
    for (unsigned int c = 1; c < iters; ++c) {
        RAD_RETURN_ON_ERROR(WriteHmac(hnd, temp.Get(), hashlen, temp.Get(), hashlen));
        for (unsigned __int64 i = 0; i < blockcount; ++i)
            hmacblocks[i] ^= ((const unsigned __int64 *)temp.Get())[i];
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadCrypt {
unsigned int CheckHmacPbkdf2(THmacHandle hnd, const void *hmacin, unsigned __int64 hsiz, const void *msgin, unsigned __int64 mlen, unsigned __int64 iters)
{
    CTempArray<char, 0> hmac(hsiz);
    return !OutputError(HmacPbkdf2(hnd, hmac.Get(), hsiz, msgin, mlen, iters), (NWriteLog::ELogLevel)8) && CMemory::Compare(hmacin, hmac.Get(), hsiz) == 0;
}
}}

namespace NRadEngine { namespace NRadCrypt {
int HmacTlsPrf(THmacHandle hnd, void *outputbuf, unsigned __int64 outputlen, const void *labelbuf, unsigned __int64 labellen, const void *seedbuf,
               unsigned __int64 seedlen)
{
    const unsigned __int64 hashlen = HmacDigestSize(hnd);
    CTempArray<unsigned char, 0> hashseed(labellen + seedlen);
    CMemory::Copy(hashseed.Get(), labelbuf, labellen);
    CMemory::Copy(hashseed.Get() + labellen, seedbuf, seedlen);
    CTempArray<unsigned char, 0> a(hashlen);
    RAD_RETURN_ON_ERROR(WriteHmac(hnd, a.Get(), a.Used(), hashseed.Get(), hashseed.Used()));
    char *writeptr = static_cast<char *>(outputbuf);
    char *endptr = writeptr + outputlen;
    for (;;) {
        CTempArray<unsigned char, 0> iterseed(a.Used() + hashseed.Used());
        CMemory::Copy(iterseed.Get(), a.Get(), a.Used());
        CMemory::Copy(iterseed.Get() + a.Used(), hashseed.Get(), hashseed.Used());
        unsigned __int64 writelen = CMath::Min<unsigned __int64>(hashlen, endptr - writeptr);
        RAD_RETURN_ON_ERROR(WriteHmac(hnd, writeptr, writelen, iterseed.Get(), iterseed.Used()));
        writeptr += hashlen;
        if (writeptr >= endptr)
            return 0;
        RAD_RETURN_ON_ERROR(WriteHmac(hnd, a.Get(), a.Used(), a.Get(), a.Used()));
    }
}
}}

namespace NRadEngine { namespace NRadCrypt {

int CreateHmacProvider(THmacHandle &hnd, EHmacAlgorithm alg, const void *keybuf, unsigned __int64 keylen);
int HmacTlsPrf(THmacHandle hnd, void *outputbuf, unsigned __int64 outputlen, const void *labelbuf,
               unsigned __int64 labellen, const void *seedbuf, unsigned __int64 seedlen);
void DestroyHmacProvider(THmacHandle &hnd);

int HmacTlsPrf(EHmacAlgorithm alg, void *outputbuf, unsigned __int64 outputlen, const void *keybuf,
               unsigned __int64 keylen, const void *labelbuf, unsigned __int64 labellen,
               const void *seedbuf, unsigned __int64 seedlen)
{
    THmacHandle hnd;
    int erval = CreateHmacProvider(hnd, alg, keybuf, keylen);
    if (erval != 0)
        return erval;
    erval = HmacTlsPrf(hnd, outputbuf, outputlen, labelbuf, labellen, seedbuf, seedlen);
    DestroyHmacProvider(hnd);
    return erval;
}

}}

namespace NRadEngine {
namespace NRadCrypt {
int SymCrypt(void *hnd, const void *input, unsigned __int64 inlen, void *output, unsigned __int64 &outlen, const void *iv, unsigned __int64 ivlen, ECryptMode mode);
int SymEncrypt(void *hnd, const void *input, unsigned __int64 inlen, void *output, unsigned __int64 &outlen, const void *iv, unsigned __int64 ivlen) { return SymCrypt(hnd, input, inlen, output, outlen, iv, ivlen, eEncrypt); }
int SymDecrypt(void *hnd, const void *input, unsigned __int64 inlen, void *output, unsigned __int64 &outlen, const void *iv, unsigned __int64 ivlen) { return SymCrypt(hnd, input, inlen, output, outlen, iv, ivlen, eDecrypt); }
}
}
