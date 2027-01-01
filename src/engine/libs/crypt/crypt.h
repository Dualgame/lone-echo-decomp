#pragma once

namespace NRadEngine { namespace NRadCrypt {
enum EHmacAlgorithm : int { eHmacMd5 = 0, eHmacSha1 = 1, eHmacSha256 = 2, eHmacSha384 = 3, eHmacSha512 = 4 };
}}
namespace NRadEngine { namespace NRadCrypt {
enum ECryptMode : int { eEncrypt = 0, eDecrypt = 1 };
}}

#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine { namespace NRadCrypt {
static ::NRadEngine::CSymbol64 kErrorCode = RAD_SYM("Cryptography Error");
}}

#include "engine/libs/crypt/crypttypes.h"
namespace NRadEngine { template <class T> class CTable; }
namespace NRadEngine { namespace NRadCrypt {
extern const char kBase64Default[64];
int Random(void *buf, unsigned __int64 len);
int HashSha1(const void *buf, unsigned __int64 len, void *digestbuf, unsigned __int64 digestlen);
int HashSha256(const void *buf, unsigned __int64 len, void *digestbuf, unsigned __int64 digestlen);
int RSAImportPublicKey(TEphemeralKey &hnd, const void *buf, unsigned __int64 len);
int RSAEncrypt(TEphemeralKey hnd, const void *srcbuf, unsigned __int64 srclen, void *dstbuf, unsigned __int64 &dstlen);
unsigned __int64 Base64Encode(void *dstbuf, unsigned __int64 dstlen, const void *srcbuf, unsigned __int64 srclen, const char (&alphabet)[64], char padding);
int Base64Decode(CTable<unsigned char> &dstbuf, const void *srcbuf, unsigned __int64 srclen, const char (&alphabet)[64], char padchar);
int Base64Decode(void *dstbuf, unsigned __int64 &dstlen, const void *srcbuf, unsigned __int64 srclen, const char (&alphabet)[64], char padding);
int CreateHmacProvider(THmacHandle &hnd, EHmacAlgorithm alg, const void *keybuf, unsigned __int64 keylen);
void DestroyHmacProvider(THmacHandle &hnd);
unsigned __int64 HmacDigestSize(THmacHandle hnd);
int UpdateHmac(THmacHandle hnd, const void *buf, unsigned __int64 len);
int FinishHmac(THmacHandle hnd, void *digestbuf, unsigned __int64 digestlen);
int WriteHmac(THmacHandle hnd, void *hmacout, unsigned __int64 hsiz, const void *msgin, unsigned __int64 mlen);
int HmacPbkdf2(THmacHandle hnd, void *hmacout, unsigned __int64 hsiz, const void *msgin, unsigned __int64 mlen, unsigned __int64 iters);
unsigned int CheckHmacPbkdf2(THmacHandle hnd, const void *hmacin, unsigned __int64 hsiz, const void *msgin, unsigned __int64 mlen, unsigned __int64 iters);
int HmacTlsPrf(EHmacAlgorithm alg, void *dstbuf, unsigned __int64 dstlen, const void *secretbuf, unsigned __int64 secretlen, const void *label, unsigned __int64 labellen, const void *seedbuf, unsigned __int64 seedlen);
int CreateSymCryptor(void *&hnd, const void *keybuf, unsigned __int64 keylen, unsigned int);
void DestroySymCryptor(void *&hnd);
unsigned __int64 SymCryptBlockLen(void *hnd);
int SymEncrypt(void *hnd, const void *srcbuf, unsigned __int64 srclen, void *dstbuf, unsigned __int64 &dstlen, const void *ivbuf, unsigned __int64 ivlen);
int SymDecrypt(void *hnd, const void *srcbuf, unsigned __int64 srclen, void *dstbuf, unsigned __int64 &dstlen, const void *ivbuf, unsigned __int64 ivlen);
}}
