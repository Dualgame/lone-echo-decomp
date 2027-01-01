namespace NRadEngine {
enum ETlsCipherParameters : int { TLS_CIPHER_NULL = 0, TLS_CIPHER_RC4_128 = 1, TLS_CIPHER_3DES_EDE_CBC = 2, TLS_CIPHER_AES_128_CBC = 3, TLS_CIPHER_AES_256_CBC = 4 };
}
namespace NRadEngine {
enum ETlsMacParams : int { TLS_MAC_NULL = 0, TLS_MAC_MD5 = 1, TLS_MAC_SHA = 2, TLS_MAC_SHA256 = 3 };
}

#include "network/tls.h"
namespace NRadEngine {
static const STlsCipherParams kTlsCipherParams[] = {
    STlsCipherParams(ETlsBulkCipherAlg::eNull, ETlsCipherType::eNull, 0, 0, 0),
    STlsCipherParams(ETlsBulkCipherAlg::eRc4, ETlsCipherType::eStream, 16, 0, 0),
    STlsCipherParams(ETlsBulkCipherAlg::e3des, ETlsCipherType::eBlock, 24, 8, 8),
    STlsCipherParams(ETlsBulkCipherAlg::eAes, ETlsCipherType::eBlock, 16, 16, 16),
    STlsCipherParams(ETlsBulkCipherAlg::eAes, ETlsCipherType::eBlock, 32, 16, 16),
};
static const STlsMacParams kTlsMacParams[] = {
    STlsMacParams(ETlsMacAlg::eNull, 0, 0),
    STlsMacParams(ETlsMacAlg::eHmacMd5, 16, 16),
    STlsMacParams(ETlsMacAlg::eHmacSha1, 20, 20),
    STlsMacParams(ETlsMacAlg::eHmacSha256, 32, 32),
};
STlsCipherSuiteParams TlsCipherSuiteParams(const STlsCipherSuite &ciphersuite)
{
    switch (ciphersuite) {
    case 0x0001:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_NULL], kTlsMacParams[TLS_MAC_MD5]);
    case 0x0002:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_NULL], kTlsMacParams[TLS_MAC_SHA]);
    case 0x003b:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_NULL], kTlsMacParams[TLS_MAC_SHA256]);
    case 0x0004:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_RC4_128], kTlsMacParams[TLS_MAC_MD5]);
    case 0x0005:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_RC4_128], kTlsMacParams[TLS_MAC_SHA]);
    case 0x000a:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_3DES_EDE_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x002f:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_128_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x0035:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_256_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x003c:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_128_CBC], kTlsMacParams[TLS_MAC_SHA256]);
    case 0x003d:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_256_CBC], kTlsMacParams[TLS_MAC_SHA256]);
    case 0x000d:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDhDss, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_3DES_EDE_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x0010:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDhRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_3DES_EDE_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x0013:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDheDss, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_3DES_EDE_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x0016:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDheRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_3DES_EDE_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x0018:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDhAnon, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_RC4_128], kTlsMacParams[TLS_MAC_MD5]);
    case 0x001b:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDhAnon, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_3DES_EDE_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x0030:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDhDss, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_128_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x0031:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDhRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_128_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x0032:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDheDss, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_128_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x0033:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDheRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_128_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x0034:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDhAnon, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_128_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x0036:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDhDss, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_256_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x0037:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDhRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_256_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x0038:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDheDss, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_256_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x0039:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDheRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_256_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x003a:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDhAnon, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_256_CBC], kTlsMacParams[TLS_MAC_SHA]);
    case 0x003e:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDhDss, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_128_CBC], kTlsMacParams[TLS_MAC_SHA256]);
    case 0x003f:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDhRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_128_CBC], kTlsMacParams[TLS_MAC_SHA256]);
    case 0x0040:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDheDss, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_128_CBC], kTlsMacParams[TLS_MAC_SHA256]);
    case 0x0067:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDheRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_128_CBC], kTlsMacParams[TLS_MAC_SHA256]);
    case 0x006c:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDhAnon, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_128_CBC], kTlsMacParams[TLS_MAC_SHA256]);
    case 0x0068:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDhDss, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_256_CBC], kTlsMacParams[TLS_MAC_SHA256]);
    case 0x0069:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDhRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_256_CBC], kTlsMacParams[TLS_MAC_SHA256]);
    case 0x006a:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDheDss, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_256_CBC], kTlsMacParams[TLS_MAC_SHA256]);
    case 0x006b:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDheRsa, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_256_CBC], kTlsMacParams[TLS_MAC_SHA256]);
    case 0x006d:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eDhAnon, ETlsPrfAlg::eTlsPrfSha256, ETlsMacAlg::eHmacSha256, 12, kTlsCipherParams[TLS_CIPHER_AES_256_CBC], kTlsMacParams[TLS_MAC_SHA256]);
    default:
        return STlsCipherSuiteParams(ETlsKeyExchangeAlg::eNull, ETlsPrfAlg::eNull, ETlsMacAlg::eNull, 0, kTlsCipherParams[TLS_CIPHER_NULL], kTlsMacParams[TLS_MAC_NULL]);
    }
}
}

namespace NRadEngine {
unsigned __int64 TlsKeyBlockRequiredSize(const STlsHandshakeParams &params)
{
    return 2 * ((unsigned __int64)params.mac.keylength + params.cipher.ivsize + params.cipher.keymaterial);
}
CArrayView<const unsigned char, 0> TlsKeyBlockExtractMacKey(const CArrayView<const unsigned char, 0> &keyblock, const STlsHandshakeParams &params, ETlsConnectionEnd entity)
{
    const char *key = keyblock.GetString();
    switch (entity) {
    case eServer:
        return CArrayView<const unsigned char, 0>(key + params.mac.keylength, params.mac.keylength);
    case eClient:
        return CArrayView<const unsigned char, 0>(key, params.mac.keylength);
    }
    return CArrayView<const unsigned char, 0>(static_cast<const unsigned char *>(0), 0);
}
CArrayView<const unsigned char, 0> TlsKeyBlockExtractCipherKey(const CArrayView<const unsigned char, 0> &keyblock, const STlsHandshakeParams &params, ETlsConnectionEnd entity)
{
    const char *key = keyblock.GetString() + params.mac.keylength * 2;
    switch (entity) {
    case eServer:
        return CArrayView<const unsigned char, 0>(key + params.cipher.keymaterial, params.cipher.keymaterial);
    case eClient:
        return CArrayView<const unsigned char, 0>(key, params.cipher.keymaterial);
    }
    return CArrayView<const unsigned char, 0>(static_cast<const unsigned char *>(0), 0);
}
}
