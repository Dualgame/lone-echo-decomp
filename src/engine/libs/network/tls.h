#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctemparray.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/uint24.h"
#include <stddef.h>
namespace NRadEngine { struct STlsProtocolVersion; }
namespace NRadEngine { template <class T0, __int64 N1> class CArrayView; }
namespace NRadEngine { struct STlsCipherSuite; }
namespace NRadEngine { enum ETlsExtensionType : unsigned short; }
namespace NRadEngine { struct STlsExtension; }
namespace NRadEngine { struct STlsSignatureAndHashAlgorithm; }
namespace NRadEngine { struct STlsAsnPoint1Cert; }
namespace NRadEngine { enum ETlsClientCertificateType : unsigned char; }
namespace NRadEngine { struct STlsDistinguishedName; }
namespace NRadEngine { struct STlsCipherParams; }
namespace NRadEngine { struct STlsMacParams; }
namespace NRadEngine { struct STlsCipherSuiteParams; }
namespace NRadEngine { template <class T0, __int64 N1> class CFixedArray; }
namespace NRadEngine { struct STlsHandshakeParams; }
namespace NRadEngine {
struct _es_ETlsBulkCipherAlg { enum ETlsBulkCipherAlg : unsigned char { eNull = 0, eRc4 = 1, e3des = 2, eAes = 3 }; };
typedef _es_ETlsBulkCipherAlg::ETlsBulkCipherAlg ETlsBulkCipherAlg;
}
namespace NRadEngine {
struct _es_ETlsChangeCipherSpecType { enum ETlsChangeCipherSpecType : unsigned char { eChangeCipherSpec = 1 }; };
typedef _es_ETlsChangeCipherSpecType::ETlsChangeCipherSpecType ETlsChangeCipherSpecType;
}
namespace NRadEngine {
enum ETlsCompressionMethod : unsigned char { eNull = 0 };
}
namespace NRadEngine {
struct _es_ETlsKeyExchangeAlg { enum ETlsKeyExchangeAlg : unsigned char { eNull = 0, eDheDss = 1, eDheRsa = 2, eDhAnon = 3, eRsa = 4, eDhDss = 5, eDhRsa = 6 }; };
typedef _es_ETlsKeyExchangeAlg::ETlsKeyExchangeAlg ETlsKeyExchangeAlg;
}
namespace NRadEngine {
struct _es_ETlsMacAlg { enum ETlsMacAlg : unsigned char { eNull = 0, eHmacMd5 = 1, eHmacSha1 = 2, eHmacSha256 = 3, eHmacSha384 = 4, eHmacSha512 = 5 }; };
typedef _es_ETlsMacAlg::ETlsMacAlg ETlsMacAlg;
}
namespace NRadEngine {
struct _es_ETlsPrfAlg { enum ETlsPrfAlg : unsigned char { eNull = 0, eTlsPrfSha256 = 1 }; };
typedef _es_ETlsPrfAlg::ETlsPrfAlg ETlsPrfAlg;
}
namespace NRadEngine {
struct STlsProtocolVersion {
public:
    unsigned char major;
    unsigned char minor;
    template <class T0> int Inspect(T0 &);
    unsigned int operator==(const ::NRadEngine::STlsProtocolVersion &) const;
    unsigned int operator!=(const ::NRadEngine::STlsProtocolVersion &) const;
    unsigned int operator<(const ::NRadEngine::STlsProtocolVersion &) const;
    unsigned int operator>(const ::NRadEngine::STlsProtocolVersion &) const;
};
}
static_assert(sizeof(::NRadEngine::STlsProtocolVersion) == 2, "sizeof NRadEngine::STlsProtocolVersion");
static_assert(offsetof(::NRadEngine::STlsProtocolVersion, major) == 0, "offsetof NRadEngine::STlsProtocolVersion::major");
static_assert(offsetof(::NRadEngine::STlsProtocolVersion, minor) == 1, "offsetof NRadEngine::STlsProtocolVersion::minor");
namespace NRadEngine {
enum ETlsContentType : unsigned char { eChangeCipherSpec = 20, eAlert = 21, eHandshake = 22, eApplicationData = 23 };
}
namespace NRadEngine {
struct STlsRecordHeader {
public:
    ::NRadEngine::SPad<3> pad;
    ::NRadEngine::ETlsContentType type;
    ::NRadEngine::STlsProtocolVersion version;
    unsigned short length;
    STlsRecordHeader();
    STlsRecordHeader(::NRadEngine::ETlsContentType, ::NRadEngine::STlsProtocolVersion, unsigned short);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsRecordHeader) == 8, "sizeof NRadEngine::STlsRecordHeader");
static_assert(offsetof(::NRadEngine::STlsRecordHeader, pad) == 0, "offsetof NRadEngine::STlsRecordHeader::pad");
static_assert(offsetof(::NRadEngine::STlsRecordHeader, type) == 3, "offsetof NRadEngine::STlsRecordHeader::type");
static_assert(offsetof(::NRadEngine::STlsRecordHeader, version) == 4, "offsetof NRadEngine::STlsRecordHeader::version");
static_assert(offsetof(::NRadEngine::STlsRecordHeader, length) == 6, "offsetof NRadEngine::STlsRecordHeader::length");
namespace NRadEngine {
struct STlsRecordHmacHeader {
public:
    unsigned __int64 seqnum;
    ::NRadEngine::STlsRecordHeader recordheader;
    STlsRecordHmacHeader(unsigned __int64, ::NRadEngine::ETlsContentType, ::NRadEngine::STlsProtocolVersion, unsigned short);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsRecordHmacHeader) == 16, "sizeof NRadEngine::STlsRecordHmacHeader");
static_assert(offsetof(::NRadEngine::STlsRecordHmacHeader, seqnum) == 0, "offsetof NRadEngine::STlsRecordHmacHeader::seqnum");
static_assert(offsetof(::NRadEngine::STlsRecordHmacHeader, recordheader) == 8, "offsetof NRadEngine::STlsRecordHmacHeader::recordheader");
namespace NRadEngine {
struct STlsChangeCipherSpec {
public:
    ::NRadEngine::ETlsChangeCipherSpecType type;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsChangeCipherSpec) == 1, "sizeof NRadEngine::STlsChangeCipherSpec");
static_assert(offsetof(::NRadEngine::STlsChangeCipherSpec, type) == 0, "offsetof NRadEngine::STlsChangeCipherSpec::type");
namespace NRadEngine {
enum ETlsAlertLevel : unsigned char { eWarning = 1, eFatal = 2 };
}
namespace NRadEngine {
enum ETlsAlertDescription : unsigned char { eCloseNotify = 0, eUnexpectedMessage = 10, eBadRecordMac = 20, eRecordOverflow = 22, eDecompressionFailure = 30, eHandshakeFailure = 40, eBadCertificate = 42, eUnsupportedCertificate = 43, eCertificateRevoked = 44, eCertificateExpired = 45, eCertificateUnknown = 46, eIllegalParameter = 47, eUnknownCa = 48, eAccessDenied = 49, eDecodeError = 50, eDecryptError = 51, eProtocolVersion = 70, eInsufficientSecurity = 71, eInternalError = 80, eUserCanceled = 90, eNoRenegotiation = 100, eUnsupportedExtension = 110 };
}
namespace NRadEngine {
struct STlsAlert {
public:
    ::NRadEngine::ETlsAlertLevel level;
    ::NRadEngine::ETlsAlertDescription description;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsAlert) == 2, "sizeof NRadEngine::STlsAlert");
static_assert(offsetof(::NRadEngine::STlsAlert, level) == 0, "offsetof NRadEngine::STlsAlert::level");
static_assert(offsetof(::NRadEngine::STlsAlert, description) == 1, "offsetof NRadEngine::STlsAlert::description");
namespace NRadEngine {
enum ETlsHandshakeType : unsigned char { eHelloRequest = 0, eClientHello = 1, eServerHello = 2, eCertificate = 11, eServerKeyExchange = 12, eCertificateRequest = 13, eServerHelloDone = 14, eCertificateVerify = 15, eClientKeyExchange = 16, eFinished = 20, eNewSessionTicket = 4 };
}
namespace NRadEngine {
struct STlsHandshakeHeader {
public:
    ::NRadEngine::ETlsHandshakeType msgtype;
    ::NRadEngine::uint24 length;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsHandshakeHeader) == 4, "sizeof NRadEngine::STlsHandshakeHeader");
static_assert(offsetof(::NRadEngine::STlsHandshakeHeader, msgtype) == 0, "offsetof NRadEngine::STlsHandshakeHeader::msgtype");
static_assert(offsetof(::NRadEngine::STlsHandshakeHeader, length) == 1, "offsetof NRadEngine::STlsHandshakeHeader::length");
typedef ::NRadEngine::CArrayView<unsigned char,28> NRadEngine_CArrayView_unsigned_char_28;
namespace NRadEngine {
template <> class CArrayView<unsigned char,28> {
public:
    unsigned char *entries;
    CArrayView() {}
    CArrayView(unsigned char *e) : entries(e) {}
    operator ::NRadEngine::CArrayView<unsigned char const,28>() const;
    operator ::NRadEngine::CArrayView<unsigned char,0>() const;
    unsigned int Contains(const unsigned char &) const;
    static unsigned __int64 Count();
    static unsigned __int64 EntrySize();
    static unsigned __int64 Size();
    unsigned char & operator[](unsigned __int64) const;
    unsigned char *Get() const;
    unsigned char *GetEnd() const;
    char *GetString() const;
    unsigned __int64 Used() const;
    unsigned __int64 UsedSize() const;
    unsigned char *begin() const;
    unsigned char *end() const;
};
}
static_assert(sizeof(::NRadEngine_CArrayView_unsigned_char_28) == 8, "sizeof NRadEngine_CArrayView_unsigned_char_28");
static_assert(offsetof(::NRadEngine_CArrayView_unsigned_char_28, entries) == 0, "offsetof NRadEngine_CArrayView_unsigned_char_28::entries");
namespace NRadEngine {
struct STlsRandom {
public:
    ::NRadEngine::SPad<4> pad;
    unsigned int gmtunixtime;
    ::NRadEngine::CArrayView<unsigned char,28> randombytes;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsRandom) == 16, "sizeof NRadEngine::STlsRandom");
static_assert(offsetof(::NRadEngine::STlsRandom, pad) == 0, "offsetof NRadEngine::STlsRandom::pad");
static_assert(offsetof(::NRadEngine::STlsRandom, gmtunixtime) == 4, "offsetof NRadEngine::STlsRandom::gmtunixtime");
static_assert(offsetof(::NRadEngine::STlsRandom, randombytes) == 8, "offsetof NRadEngine::STlsRandom::randombytes");
namespace NRadEngine {
struct STlsSessionID {
public:
    ::NRadEngine::CArrayView<unsigned char,0> data;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsSessionID) == 16, "sizeof NRadEngine::STlsSessionID");
static_assert(offsetof(::NRadEngine::STlsSessionID, data) == 0, "offsetof NRadEngine::STlsSessionID::data");
namespace NRadEngine {
struct STlsCipherSuite {
public:
    unsigned short data;
    STlsCipherSuite();
    constexpr STlsCipherSuite(unsigned char a, unsigned char b) : data((unsigned short)((a << 8) | b)) {}
    operator unsigned short() const;
    unsigned int operator==(const ::NRadEngine::STlsCipherSuite &) const;
    unsigned int operator!=(const ::NRadEngine::STlsCipherSuite &) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsCipherSuite) == 2, "sizeof NRadEngine::STlsCipherSuite");
static_assert(offsetof(::NRadEngine::STlsCipherSuite, data) == 0, "offsetof NRadEngine::STlsCipherSuite::data");
namespace NRadEngine {
enum ETlsExtensionType : unsigned short { eSignatureAlgorithms = 13, eEncryptThenMac = 22, eExtendedMasterSecret = 23, eSessionTicket = 35, eRenegotiationInfo = 65281 };
}
namespace NRadEngine {
struct STlsExtension {
public:
    ::NRadEngine::ETlsExtensionType extensiontype;
    ::NRadEngine::SPad<6> pad;
    ::NRadEngine::CArrayView<unsigned char,0> extensiondata;
    template <class T0> int Inspect(T0 &);
    STlsExtension(::NRadEngine::ETlsExtensionType, const ::NRadEngine::CArrayView<unsigned char,0> &);
};
}
static_assert(sizeof(::NRadEngine::STlsExtension) == 24, "sizeof NRadEngine::STlsExtension");
static_assert(offsetof(::NRadEngine::STlsExtension, extensiontype) == 0, "offsetof NRadEngine::STlsExtension::extensiontype");
static_assert(offsetof(::NRadEngine::STlsExtension, pad) == 2, "offsetof NRadEngine::STlsExtension::pad");
static_assert(offsetof(::NRadEngine::STlsExtension, extensiondata) == 8, "offsetof NRadEngine::STlsExtension::extensiondata");
namespace NRadEngine {
struct STlsClientHello {
public:
    ::NRadEngine::STlsProtocolVersion clientversion;
    ::NRadEngine::SPad<6> pad;
    ::NRadEngine::STlsRandom random;
    ::NRadEngine::STlsSessionID sessionid;
    ::NRadEngine::CTable<::NRadEngine::STlsCipherSuite> ciphersuites;
    ::NRadEngine::CTable<::NRadEngine::ETlsCompressionMethod> compressionmethods;
    ::NRadEngine::CTable<::NRadEngine::STlsExtension> extensions;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(clientversion);
        RAD_INSPECT(random);
        RAD_INSPECT(sessionid);
        RAD_RETURN_ON_ERROR((inspector.template InspectTlsDynamicArray<unsigned short, STlsCipherSuite, 0>(0xffff, ciphersuites, 0, RAD_INSPECT_NAME("ciphersuites"))));
        RAD_RETURN_ON_ERROR((inspector.template InspectTlsDynamicArray<unsigned char, CTable<ETlsCompressionMethod>, 0>(0xff, compressionmethods, 0, RAD_INSPECT_NAME("compressionmethods"))));
        RAD_RETURN_ON_ERROR((inspector.template InspectTlsDynamicArray<unsigned short, STlsExtension, 0>(0xffff, extensions, 1, RAD_INSPECT_NAME("extensions"))));
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::STlsClientHello) == 208, "sizeof NRadEngine::STlsClientHello");
static_assert(offsetof(::NRadEngine::STlsClientHello, clientversion) == 0, "offsetof NRadEngine::STlsClientHello::clientversion");
static_assert(offsetof(::NRadEngine::STlsClientHello, pad) == 2, "offsetof NRadEngine::STlsClientHello::pad");
static_assert(offsetof(::NRadEngine::STlsClientHello, random) == 8, "offsetof NRadEngine::STlsClientHello::random");
static_assert(offsetof(::NRadEngine::STlsClientHello, sessionid) == 24, "offsetof NRadEngine::STlsClientHello::sessionid");
static_assert(offsetof(::NRadEngine::STlsClientHello, ciphersuites) == 40, "offsetof NRadEngine::STlsClientHello::ciphersuites");
static_assert(offsetof(::NRadEngine::STlsClientHello, compressionmethods) == 96, "offsetof NRadEngine::STlsClientHello::compressionmethods");
static_assert(offsetof(::NRadEngine::STlsClientHello, extensions) == 152, "offsetof NRadEngine::STlsClientHello::extensions");
namespace NRadEngine {
struct STlsServerHello {
public:
    ::NRadEngine::STlsProtocolVersion serverversion;
    ::NRadEngine::SPad<6> pad0;
    ::NRadEngine::STlsRandom random;
    ::NRadEngine::STlsSessionID sessionid;
    ::NRadEngine::STlsCipherSuite ciphersuite;
    ::NRadEngine::ETlsCompressionMethod compressionmethod;
    ::NRadEngine::SPad<5> pad1;
    ::NRadEngine::CTable<::NRadEngine::STlsExtension> extensions;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(serverversion);
        RAD_INSPECT(random);
        RAD_INSPECT(sessionid);
        RAD_INSPECT(ciphersuite);
        RAD_INSPECT(compressionmethod);
        RAD_RETURN_ON_ERROR((inspector.template InspectTlsDynamicArray<unsigned short, STlsExtension, 0>(0xffff, extensions, 1, RAD_INSPECT_NAME("extensions"))));
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::STlsServerHello) == 104, "sizeof NRadEngine::STlsServerHello");
static_assert(offsetof(::NRadEngine::STlsServerHello, serverversion) == 0, "offsetof NRadEngine::STlsServerHello::serverversion");
static_assert(offsetof(::NRadEngine::STlsServerHello, pad0) == 2, "offsetof NRadEngine::STlsServerHello::pad0");
static_assert(offsetof(::NRadEngine::STlsServerHello, random) == 8, "offsetof NRadEngine::STlsServerHello::random");
static_assert(offsetof(::NRadEngine::STlsServerHello, sessionid) == 24, "offsetof NRadEngine::STlsServerHello::sessionid");
static_assert(offsetof(::NRadEngine::STlsServerHello, ciphersuite) == 40, "offsetof NRadEngine::STlsServerHello::ciphersuite");
static_assert(offsetof(::NRadEngine::STlsServerHello, compressionmethod) == 42, "offsetof NRadEngine::STlsServerHello::compressionmethod");
static_assert(offsetof(::NRadEngine::STlsServerHello, pad1) == 43, "offsetof NRadEngine::STlsServerHello::pad1");
static_assert(offsetof(::NRadEngine::STlsServerHello, extensions) == 48, "offsetof NRadEngine::STlsServerHello::extensions");
namespace NRadEngine {
struct _es_ETlsHashAlgorithm { enum ETlsHashAlgorithm : unsigned char { eNone = 0, eMd5 = 1, eSha1 = 2, eSha224 = 3, eSha256 = 4, eSha384 = 5, eSha512 = 6 }; };
typedef _es_ETlsHashAlgorithm::ETlsHashAlgorithm ETlsHashAlgorithm;
}
namespace NRadEngine {
struct _es_ETlsSignatureAlgorithm { enum ETlsSignatureAlgorithm : unsigned char { eAnonymous = 0, eRsa = 1, eDsa = 2, eEcdsa = 3 }; };
typedef _es_ETlsSignatureAlgorithm::ETlsSignatureAlgorithm ETlsSignatureAlgorithm;
}
namespace NRadEngine {
struct STlsSignatureAndHashAlgorithm {
public:
    ::NRadEngine::ETlsHashAlgorithm hash;
    ::NRadEngine::ETlsSignatureAlgorithm signature;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsSignatureAndHashAlgorithm) == 2, "sizeof NRadEngine::STlsSignatureAndHashAlgorithm");
static_assert(offsetof(::NRadEngine::STlsSignatureAndHashAlgorithm, hash) == 0, "offsetof NRadEngine::STlsSignatureAndHashAlgorithm::hash");
static_assert(offsetof(::NRadEngine::STlsSignatureAndHashAlgorithm, signature) == 1, "offsetof NRadEngine::STlsSignatureAndHashAlgorithm::signature");
namespace NRadEngine {
struct STlsSignatureAlgorithmsExtension {
public:
    ::NRadEngine::CTable<::NRadEngine::STlsSignatureAndHashAlgorithm> algorithms;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsSignatureAlgorithmsExtension) == 56, "sizeof NRadEngine::STlsSignatureAlgorithmsExtension");
static_assert(offsetof(::NRadEngine::STlsSignatureAlgorithmsExtension, algorithms) == 0, "offsetof NRadEngine::STlsSignatureAlgorithmsExtension::algorithms");
namespace NRadEngine {
struct STlsRenegotiationInfoExtension {
public:
    ::NRadEngine::CArrayView<unsigned char,0> renegotiatedconnection;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsRenegotiationInfoExtension) == 16, "sizeof NRadEngine::STlsRenegotiationInfoExtension");
static_assert(offsetof(::NRadEngine::STlsRenegotiationInfoExtension, renegotiatedconnection) == 0, "offsetof NRadEngine::STlsRenegotiationInfoExtension::renegotiatedconnection");
namespace NRadEngine {
struct STlsAsnPoint1Cert {
public:
    ::NRadEngine::CArrayView<unsigned char,0> data;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsAsnPoint1Cert) == 16, "sizeof NRadEngine::STlsAsnPoint1Cert");
static_assert(offsetof(::NRadEngine::STlsAsnPoint1Cert, data) == 0, "offsetof NRadEngine::STlsAsnPoint1Cert::data");
namespace NRadEngine {
struct STlsCertificate {
public:
    ::NRadEngine::CTable<::NRadEngine::STlsAsnPoint1Cert> certificatelist;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsCertificate) == 56, "sizeof NRadEngine::STlsCertificate");
static_assert(offsetof(::NRadEngine::STlsCertificate, certificatelist) == 0, "offsetof NRadEngine::STlsCertificate::certificatelist");
namespace NRadEngine {
struct STlsDistinguishedName {
public:
    ::NRadEngine::CArrayView<unsigned char,0> data;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsDistinguishedName) == 16, "sizeof NRadEngine::STlsDistinguishedName");
static_assert(offsetof(::NRadEngine::STlsDistinguishedName, data) == 0, "offsetof NRadEngine::STlsDistinguishedName::data");
namespace NRadEngine {
struct STlsCertificateRequest {
public:
    ::NRadEngine::CTable<::NRadEngine::ETlsClientCertificateType> certificatetypes;
    ::NRadEngine::CTable<::NRadEngine::STlsDistinguishedName> certificateauthorities;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsCertificateRequest) == 112, "sizeof NRadEngine::STlsCertificateRequest");
static_assert(offsetof(::NRadEngine::STlsCertificateRequest, certificatetypes) == 0, "offsetof NRadEngine::STlsCertificateRequest::certificatetypes");
static_assert(offsetof(::NRadEngine::STlsCertificateRequest, certificateauthorities) == 56, "offsetof NRadEngine::STlsCertificateRequest::certificateauthorities");
namespace NRadEngine {
struct STlsServerHelloDone {
public:
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsServerHelloDone) == 1, "sizeof NRadEngine::STlsServerHelloDone");
typedef ::NRadEngine::CArrayView<unsigned char,46> NRadEngine_CArrayView_unsigned_char_46;
namespace NRadEngine {
template <> class CArrayView<unsigned char,46> {
public:
    unsigned char *entries;
    operator ::NRadEngine::CArrayView<unsigned char const,46>() const;
    operator ::NRadEngine::CArrayView<unsigned char,0>() const;
    unsigned int Contains(const unsigned char &) const;
    static unsigned __int64 Count();
    static unsigned __int64 EntrySize();
    static unsigned __int64 Size();
    unsigned char & operator[](unsigned __int64) const;
    unsigned char *Get() const;
    unsigned char *GetEnd() const;
    char *GetString() const;
    unsigned __int64 Used() const;
    unsigned __int64 UsedSize() const;
    unsigned char *begin() const;
    unsigned char *end() const;
};
}
static_assert(sizeof(::NRadEngine_CArrayView_unsigned_char_46) == 8, "sizeof NRadEngine_CArrayView_unsigned_char_46");
static_assert(offsetof(::NRadEngine_CArrayView_unsigned_char_46, entries) == 0, "offsetof NRadEngine_CArrayView_unsigned_char_46::entries");
namespace NRadEngine {
struct STlsPreMasterSecret {
public:
    ::NRadEngine::STlsProtocolVersion clientversion;
    ::NRadEngine::SPad<6> pad;
    ::NRadEngine::CArrayView<unsigned char,46> random;
    template <class T0> int Inspect(T0 &);
    STlsPreMasterSecret(::NRadEngine::STlsProtocolVersion, const ::NRadEngine::CArrayView<unsigned char,46> &);
};
}
static_assert(sizeof(::NRadEngine::STlsPreMasterSecret) == 16, "sizeof NRadEngine::STlsPreMasterSecret");
static_assert(offsetof(::NRadEngine::STlsPreMasterSecret, clientversion) == 0, "offsetof NRadEngine::STlsPreMasterSecret::clientversion");
static_assert(offsetof(::NRadEngine::STlsPreMasterSecret, pad) == 2, "offsetof NRadEngine::STlsPreMasterSecret::pad");
static_assert(offsetof(::NRadEngine::STlsPreMasterSecret, random) == 8, "offsetof NRadEngine::STlsPreMasterSecret::random");
namespace NRadEngine {
struct STlsEncryptedPreMasterSecret {
public:
    struct {
    public:
        ::NRadEngine::CArrayView<unsigned char,0> premastersecret;
    } publickeyencrypted;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsEncryptedPreMasterSecret) == 16, "sizeof NRadEngine::STlsEncryptedPreMasterSecret");
static_assert(offsetof(::NRadEngine::STlsEncryptedPreMasterSecret, publickeyencrypted) == 0, "offsetof NRadEngine::STlsEncryptedPreMasterSecret::publickeyencrypted");
namespace NRadEngine {
struct STlsFinished {
public:
    ::NRadEngine::CArrayView<unsigned char,0> verifydata;
    template <class T0> int Inspect(T0 &);
    STlsFinished(const ::NRadEngine::CArrayView<unsigned char,0> &);
    STlsFinished(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::STlsFinished) == 16, "sizeof NRadEngine::STlsFinished");
static_assert(offsetof(::NRadEngine::STlsFinished, verifydata) == 0, "offsetof NRadEngine::STlsFinished::verifydata");
namespace NRadEngine {
struct STlsNewSessionTicket {
public:
    unsigned int ticketlifetimehint;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::CArrayView<unsigned char,0> ticket;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::STlsNewSessionTicket) == 24, "sizeof NRadEngine::STlsNewSessionTicket");
static_assert(offsetof(::NRadEngine::STlsNewSessionTicket, ticketlifetimehint) == 0, "offsetof NRadEngine::STlsNewSessionTicket::ticketlifetimehint");
static_assert(offsetof(::NRadEngine::STlsNewSessionTicket, pad) == 4, "offsetof NRadEngine::STlsNewSessionTicket::pad");
static_assert(offsetof(::NRadEngine::STlsNewSessionTicket, ticket) == 8, "offsetof NRadEngine::STlsNewSessionTicket::ticket");
namespace NRadEngine {
enum ETlsConnectionEnd : unsigned char { eNotSet = 0, eServer = 1, eClient = 2 };
}
namespace NRadEngine {
struct _es_ETlsCipherType { enum ETlsCipherType : unsigned char { eNull = 0, eStream = 1, eBlock = 2, eAead = 3 }; };
typedef _es_ETlsCipherType::ETlsCipherType ETlsCipherType;
}
namespace NRadEngine {
struct STlsCipherParams {
public:
    ::NRadEngine::ETlsBulkCipherAlg bulkcipheralg;
    ::NRadEngine::ETlsCipherType type;
    unsigned char keymaterial;
    unsigned char ivsize;
    unsigned char blocksize;
    STlsCipherParams();
    STlsCipherParams(::NRadEngine::ETlsBulkCipherAlg, ::NRadEngine::ETlsCipherType, unsigned char, unsigned char, unsigned char);
};
}
static_assert(sizeof(::NRadEngine::STlsCipherParams) == 5, "sizeof NRadEngine::STlsCipherParams");
static_assert(offsetof(::NRadEngine::STlsCipherParams, bulkcipheralg) == 0, "offsetof NRadEngine::STlsCipherParams::bulkcipheralg");
static_assert(offsetof(::NRadEngine::STlsCipherParams, type) == 1, "offsetof NRadEngine::STlsCipherParams::type");
static_assert(offsetof(::NRadEngine::STlsCipherParams, keymaterial) == 2, "offsetof NRadEngine::STlsCipherParams::keymaterial");
static_assert(offsetof(::NRadEngine::STlsCipherParams, ivsize) == 3, "offsetof NRadEngine::STlsCipherParams::ivsize");
static_assert(offsetof(::NRadEngine::STlsCipherParams, blocksize) == 4, "offsetof NRadEngine::STlsCipherParams::blocksize");
namespace NRadEngine {
struct STlsMacParams {
public:
    ::NRadEngine::ETlsMacAlg alg;
    unsigned char length;
    unsigned char keylength;
    STlsMacParams();
    STlsMacParams(::NRadEngine::ETlsMacAlg, unsigned char, unsigned char);
};
}
static_assert(sizeof(::NRadEngine::STlsMacParams) == 3, "sizeof NRadEngine::STlsMacParams");
static_assert(offsetof(::NRadEngine::STlsMacParams, alg) == 0, "offsetof NRadEngine::STlsMacParams::alg");
static_assert(offsetof(::NRadEngine::STlsMacParams, length) == 1, "offsetof NRadEngine::STlsMacParams::length");
static_assert(offsetof(::NRadEngine::STlsMacParams, keylength) == 2, "offsetof NRadEngine::STlsMacParams::keylength");
namespace NRadEngine {
struct STlsCipherSuiteParams {
public:
    ::NRadEngine::ETlsKeyExchangeAlg keyexchange;
    ::NRadEngine::ETlsPrfAlg prfalg;
    ::NRadEngine::ETlsMacAlg verifyhashalg;
    unsigned char verifydatalen;
    ::NRadEngine::STlsCipherParams cipher;
    ::NRadEngine::STlsMacParams mac;
    STlsCipherSuiteParams();
    STlsCipherSuiteParams(::NRadEngine::ETlsKeyExchangeAlg, ::NRadEngine::ETlsPrfAlg, ::NRadEngine::ETlsMacAlg, unsigned char, ::NRadEngine::STlsCipherParams, ::NRadEngine::STlsMacParams);
    unsigned int operator==(const ::NRadEngine::STlsCipherSuiteParams &);
    unsigned int operator!=(const ::NRadEngine::STlsCipherSuiteParams &);
};
}
static_assert(sizeof(::NRadEngine::STlsCipherSuiteParams) == 12, "sizeof NRadEngine::STlsCipherSuiteParams");
static_assert(offsetof(::NRadEngine::STlsCipherSuiteParams, keyexchange) == 0, "offsetof NRadEngine::STlsCipherSuiteParams::keyexchange");
static_assert(offsetof(::NRadEngine::STlsCipherSuiteParams, prfalg) == 1, "offsetof NRadEngine::STlsCipherSuiteParams::prfalg");
static_assert(offsetof(::NRadEngine::STlsCipherSuiteParams, verifyhashalg) == 2, "offsetof NRadEngine::STlsCipherSuiteParams::verifyhashalg");
static_assert(offsetof(::NRadEngine::STlsCipherSuiteParams, verifydatalen) == 3, "offsetof NRadEngine::STlsCipherSuiteParams::verifydatalen");
static_assert(offsetof(::NRadEngine::STlsCipherSuiteParams, cipher) == 4, "offsetof NRadEngine::STlsCipherSuiteParams::cipher");
static_assert(offsetof(::NRadEngine::STlsCipherSuiteParams, mac) == 9, "offsetof NRadEngine::STlsCipherSuiteParams::mac");
typedef ::NRadEngine::CFixedArray<unsigned char,32> NRadEngine_CFixedArray_unsigned_char_32;
namespace NRadEngine {
template <> class CFixedArray<unsigned char,32> {
public:
    unsigned char entries[32];
    operator ::NRadEngine::CArrayView<unsigned char,32>();
    operator ::NRadEngine::CArrayView<unsigned char const,32>() const;
    operator ::NRadEngine::CArrayView<unsigned char,0>();
    operator ::NRadEngine::CArrayView<unsigned char const,0>() const;
    unsigned int operator==(const ::NRadEngine::CFixedArray<unsigned char,32> &) const;
    unsigned int operator!=(const ::NRadEngine::CFixedArray<unsigned char,32> &) const;
    static unsigned __int64 Count();
    static unsigned __int64 EntrySize();
    static unsigned __int64 Size();
    unsigned char & operator[](unsigned __int64);
    const unsigned char & operator[](unsigned __int64) const;
    unsigned char *Get();
    const unsigned char * Get() const;
    unsigned char *GetEnd();
    const unsigned char * GetEnd() const;
    char *GetString();
    const char * GetString() const;
    unsigned __int64 Used() const;
    unsigned __int64 UsedSize() const;
    unsigned char *begin();
    const unsigned char * begin() const;
    unsigned char *end();
    const unsigned char * end() const;
};
}
static_assert(sizeof(::NRadEngine_CFixedArray_unsigned_char_32) == 32, "sizeof NRadEngine_CFixedArray_unsigned_char_32");
static_assert(offsetof(::NRadEngine_CFixedArray_unsigned_char_32, entries) == 0, "offsetof NRadEngine_CFixedArray_unsigned_char_32::entries");
typedef ::NRadEngine::CFixedArray<unsigned char,48> NRadEngine_CFixedArray_unsigned_char_48;
namespace NRadEngine {
template <> class CFixedArray<unsigned char,48> {
public:
    unsigned char entries[48];
    operator ::NRadEngine::CArrayView<unsigned char,48>();
    operator ::NRadEngine::CArrayView<unsigned char const,48>() const;
    operator ::NRadEngine::CArrayView<unsigned char,0>();
    operator ::NRadEngine::CArrayView<unsigned char const,0>() const;
    unsigned int operator==(const ::NRadEngine::CFixedArray<unsigned char,48> &) const;
    unsigned int operator!=(const ::NRadEngine::CFixedArray<unsigned char,48> &) const;
    static unsigned __int64 Count();
    static unsigned __int64 EntrySize();
    static unsigned __int64 Size();
    unsigned char & operator[](unsigned __int64);
    const unsigned char & operator[](unsigned __int64) const;
    unsigned char *Get();
    const unsigned char * Get() const;
    unsigned char *GetEnd();
    const unsigned char * GetEnd() const;
    char *GetString();
    const char * GetString() const;
    unsigned __int64 Used() const;
    unsigned __int64 UsedSize() const;
    unsigned char *begin();
    const unsigned char * begin() const;
    unsigned char *end();
    const unsigned char * end() const;
};
}
static_assert(sizeof(::NRadEngine_CFixedArray_unsigned_char_48) == 48, "sizeof NRadEngine_CFixedArray_unsigned_char_48");
static_assert(offsetof(::NRadEngine_CFixedArray_unsigned_char_48, entries) == 0, "offsetof NRadEngine_CFixedArray_unsigned_char_48::entries");
namespace NRadEngine {
struct STlsHandshakeParams {
public:
    ::NRadEngine::ETlsConnectionEnd entity;
    ::NRadEngine::ETlsKeyExchangeAlg keyexchange;
    ::NRadEngine::ETlsPrfAlg prfalg;
    ::NRadEngine::ETlsMacAlg verifyhashalg;
    unsigned char verifydatalen;
    ::NRadEngine::STlsCipherParams cipher;
    ::NRadEngine::STlsMacParams mac;
    ::NRadEngine::ETlsCompressionMethod compressionmethod;
    unsigned char clientcertreq;
    unsigned char encryptthenmac : 1;
    unsigned char extmastersecret : 1;
    unsigned char sessionticket : 1;
    unsigned char renegotiationind : 1;
    unsigned char unused : 4;
    ::NRadEngine::CFixedArray<unsigned char,32> clientrandom;
    ::NRadEngine::CFixedArray<unsigned char,32> serverrandom;
    ::NRadEngine::CFixedArray<unsigned char,48> mastersecret;
    STlsHandshakeParams();
};
}
static_assert(sizeof(::NRadEngine::STlsHandshakeParams) == 128, "sizeof NRadEngine::STlsHandshakeParams");
static_assert(offsetof(::NRadEngine::STlsHandshakeParams, entity) == 0, "offsetof NRadEngine::STlsHandshakeParams::entity");
static_assert(offsetof(::NRadEngine::STlsHandshakeParams, keyexchange) == 1, "offsetof NRadEngine::STlsHandshakeParams::keyexchange");
static_assert(offsetof(::NRadEngine::STlsHandshakeParams, prfalg) == 2, "offsetof NRadEngine::STlsHandshakeParams::prfalg");
static_assert(offsetof(::NRadEngine::STlsHandshakeParams, verifyhashalg) == 3, "offsetof NRadEngine::STlsHandshakeParams::verifyhashalg");
static_assert(offsetof(::NRadEngine::STlsHandshakeParams, verifydatalen) == 4, "offsetof NRadEngine::STlsHandshakeParams::verifydatalen");
static_assert(offsetof(::NRadEngine::STlsHandshakeParams, cipher) == 5, "offsetof NRadEngine::STlsHandshakeParams::cipher");
static_assert(offsetof(::NRadEngine::STlsHandshakeParams, mac) == 10, "offsetof NRadEngine::STlsHandshakeParams::mac");
static_assert(offsetof(::NRadEngine::STlsHandshakeParams, compressionmethod) == 13, "offsetof NRadEngine::STlsHandshakeParams::compressionmethod");
static_assert(offsetof(::NRadEngine::STlsHandshakeParams, clientcertreq) == 14, "offsetof NRadEngine::STlsHandshakeParams::clientcertreq");
static_assert(offsetof(::NRadEngine::STlsHandshakeParams, clientrandom) == 16, "offsetof NRadEngine::STlsHandshakeParams::clientrandom");
static_assert(offsetof(::NRadEngine::STlsHandshakeParams, serverrandom) == 48, "offsetof NRadEngine::STlsHandshakeParams::serverrandom");
static_assert(offsetof(::NRadEngine::STlsHandshakeParams, mastersecret) == 80, "offsetof NRadEngine::STlsHandshakeParams::mastersecret");
namespace NRadEngine {
struct STlsSecurityParams {
public:
    ::NRadEngine::STlsCipherParams cipher;
    ::NRadEngine::STlsMacParams mac;
    ::NRadEngine::ETlsCompressionMethod compressionmethod;
    ::NRadEngine::SPad<6> pad;
    unsigned char encryptthenmac : 1;
    unsigned char extmastersecret : 1;
    unsigned char sessionticket : 1;
    unsigned char renegotiationind : 1;
    unsigned char unused : 4;
    STlsSecurityParams();
    STlsSecurityParams(const ::NRadEngine::STlsHandshakeParams &);
};
}
static_assert(sizeof(::NRadEngine::STlsSecurityParams) == 16, "sizeof NRadEngine::STlsSecurityParams");
static_assert(offsetof(::NRadEngine::STlsSecurityParams, cipher) == 0, "offsetof NRadEngine::STlsSecurityParams::cipher");
static_assert(offsetof(::NRadEngine::STlsSecurityParams, mac) == 5, "offsetof NRadEngine::STlsSecurityParams::mac");
static_assert(offsetof(::NRadEngine::STlsSecurityParams, compressionmethod) == 8, "offsetof NRadEngine::STlsSecurityParams::compressionmethod");
static_assert(offsetof(::NRadEngine::STlsSecurityParams, pad) == 9, "offsetof NRadEngine::STlsSecurityParams::pad");
#include "engine/libs/essentials/cmemory.h"

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int STlsRecordHeader::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(type);
    RAD_INSPECT(version);
    RAD_INSPECT(length);
    return 0;
}
}
namespace NRadEngine {
template <class I> int STlsRecordHmacHeader::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(seqnum);
    RAD_INSPECT(recordheader);
    return 0;
}
}
namespace NRadEngine {
template <class I> int STlsChangeCipherSpec::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(type);
    return 0;
}
}
namespace NRadEngine {
template <class I> int STlsCipherSuite::Inspect(I &inspector) {
    return ::NRadEngine::Inspect(inspector, data, RAD_INSPECT_NAME("data"));
}
}
namespace NRadEngine {
template <class I> int STlsServerHelloDone::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();

    return 0;
}
}

namespace NRadEngine {
template <class I> int STlsExtension::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(extensiontype);
    RAD_RETURN_ON_ERROR((inspector.template InspectTlsDynamicArray<unsigned short, CArrayView<unsigned char, 0>, 0>(0xffff, extensiondata, 0, RAD_INSPECT_NAME("extensiondata"))));
    return 0;
}
template <class I> int STlsSignatureAndHashAlgorithm::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(hash);
    RAD_INSPECT(signature);
    return 0;
}
template <class I> int STlsAsnPoint1Cert::Inspect(I &inspector) {
    return inspector.template InspectTlsDynamicArray<uint24, CArrayView<unsigned char, 0>, 0>(kUInt24Max, data, 0, RAD_INSPECT_NAME("data"));
}
template <class I> int STlsDistinguishedName::Inspect(I &inspector) {
    return inspector.template InspectTlsDynamicArray<unsigned short, CArrayView<unsigned char, 0>, 0>(0xffff, data, 0, RAD_INSPECT_NAME("data"));
}
}

namespace NRadEngine {
inline unsigned char *CArrayView<unsigned char,28>::Get() const { return entries; }
inline unsigned __int64 CArrayView<unsigned char,28>::Count() { return 28; }
inline unsigned __int64 CArrayView<unsigned char,28>::Used() const { return Count(); }
inline unsigned __int64 CArrayView<unsigned char,28>::EntrySize() { return sizeof(unsigned char); }
inline unsigned __int64 CArrayView<unsigned char,28>::UsedSize() const { return Used() * EntrySize(); }
inline unsigned char *CArrayView<unsigned char,46>::Get() const { return entries; }
inline unsigned __int64 CArrayView<unsigned char,46>::Count() { return 46; }
inline unsigned __int64 CArrayView<unsigned char,46>::Used() const { return Count(); }

inline unsigned __int64 CFixedArray<unsigned char,32>::Count() { return 32; }
inline unsigned __int64 CFixedArray<unsigned char,32>::EntrySize() { return sizeof(unsigned char); }
inline unsigned __int64 CFixedArray<unsigned char,32>::Size() { return Count() * EntrySize(); }
inline char *CFixedArray<unsigned char,32>::GetString() { return (char *)entries; }
inline unsigned __int64 CFixedArray<unsigned char,32>::UsedSize() const { return Size(); }
inline unsigned __int64 CFixedArray<unsigned char,48>::Count() { return 48; }
inline unsigned __int64 CFixedArray<unsigned char,48>::EntrySize() { return sizeof(unsigned char); }
inline unsigned __int64 CFixedArray<unsigned char,48>::Size() { return Count() * EntrySize(); }
inline char *CFixedArray<unsigned char,48>::GetString() { return (char *)entries; }
inline unsigned __int64 CFixedArray<unsigned char,48>::UsedSize() const { return Size(); }

inline unsigned int STlsProtocolVersion::operator<(const STlsProtocolVersion &rhs) const { return major < rhs.major || (major == rhs.major && minor < rhs.minor); }
inline unsigned int STlsProtocolVersion::operator>(const STlsProtocolVersion &rhs) const { return major > rhs.major || (major == rhs.major && minor > rhs.minor); }

inline STlsRecordHeader::STlsRecordHeader() : type((ETlsContentType)0), version(STlsProtocolVersion{0, 0}), length(0) {}
inline STlsRecordHeader::STlsRecordHeader(ETlsContentType t, STlsProtocolVersion v, unsigned short l) : type(t), version(v), length(l) {}
inline STlsRecordHmacHeader::STlsRecordHmacHeader(unsigned __int64 s, ETlsContentType t, STlsProtocolVersion v, unsigned short l) : seqnum(s), recordheader(t, v, l) {}
inline STlsCipherParams::STlsCipherParams() : bulkcipheralg(ETlsBulkCipherAlg::eNull), type(ETlsCipherType::eNull), keymaterial(0), ivsize(0), blocksize(0) {}
inline STlsMacParams::STlsMacParams() : alg(ETlsMacAlg::eNull), length(0), keylength(0) {}
inline STlsHandshakeParams::STlsHandshakeParams()
    : entity(eNotSet), keyexchange(ETlsKeyExchangeAlg::eNull), prfalg(ETlsPrfAlg::eNull), verifyhashalg(ETlsMacAlg::eNull), verifydatalen(0)
    , compressionmethod(ETlsCompressionMethod::eNull), clientcertreq(0), encryptthenmac(0), extmastersecret(0), sessionticket(0), renegotiationind(0)
    , clientrandom(), serverrandom(), mastersecret() {}

template <class I> int STlsProtocolVersion::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(major);
    RAD_INSPECT(minor);
    return 0;
}
template <class I> int STlsAlert::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(level);
    RAD_INSPECT(description);
    return 0;
}
template <class I> int STlsHandshakeHeader::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(msgtype);
    RAD_INSPECT(length);
    return 0;
}
template <class I> int STlsRandom::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(gmtunixtime);
    RAD_RETURN_ON_ERROR(inspector.InspectTlsFixedArray(randombytes, RAD_INSPECT_NAME("randombytes")));
    return 0;
}
template <class I> int STlsSignatureAlgorithmsExtension::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_RETURN_ON_ERROR((inspector.template InspectTlsDynamicArray<unsigned short, STlsSignatureAndHashAlgorithm, 0>(0xffff, algorithms, 0, RAD_INSPECT_NAME("algorithms"))));
    return 0;
}
template <class I> int STlsRenegotiationInfoExtension::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_RETURN_ON_ERROR((inspector.template InspectTlsDynamicArray<unsigned char, CArrayView<unsigned char, 0>, 0>(0xff, renegotiatedconnection, 0, RAD_INSPECT_NAME("renegotiatedconnection"))));
    return 0;
}
template <class I> int STlsCertificate::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_RETURN_ON_ERROR((inspector.template InspectTlsDynamicArray<uint24, STlsAsnPoint1Cert, 0>(kUInt24Max, certificatelist, 0, RAD_INSPECT_NAME("certificatelist"))));
    return 0;
}
template <class I> int STlsCertificateRequest::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_RETURN_ON_ERROR((inspector.template InspectTlsDynamicArray<unsigned char, CTable<ETlsClientCertificateType>, 0>(0xff, certificatetypes, 0, RAD_INSPECT_NAME("certificatetypes"))));
    RAD_RETURN_ON_ERROR((inspector.template InspectTlsDynamicArray<unsigned short, STlsDistinguishedName, 0>(0xffff, certificateauthorities, 0, RAD_INSPECT_NAME("certificateauthorities"))));
    return 0;
}
template <class I> int STlsPreMasterSecret::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(clientversion);
    RAD_RETURN_ON_ERROR(inspector.InspectTlsFixedArray(random, RAD_INSPECT_NAME("random")));
    return 0;
}
template <class I> int STlsEncryptedPreMasterSecret::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_RETURN_ON_ERROR((inspector.template InspectTlsDynamicArray<unsigned short, CArrayView<unsigned char, 0>, 0>(0xffff, publickeyencrypted.premastersecret, 0, RAD_INSPECT_NAME("publickeyencrypted.premastersecret"))));
    return 0;
}
template <class I> int STlsFinished::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_RETURN_ON_ERROR(inspector.InspectTlsFixedArray(verifydata, RAD_INSPECT_NAME("verifydata")));
    return 0;
}
template <class I> int STlsNewSessionTicket::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(ticketlifetimehint);
    RAD_RETURN_ON_ERROR((inspector.template InspectTlsDynamicArray<unsigned short, CArrayView<unsigned char, 0>, 0>(0xffff, ticket, 0, RAD_INSPECT_NAME("ticket"))));
    return 0;
}

CArrayView<unsigned char const, 0> TlsKeyBlockExtractMacKey(const CArrayView<unsigned char const, 0> &keyblock, const STlsHandshakeParams &params, ETlsConnectionEnd entity);
CArrayView<unsigned char const, 0> TlsKeyBlockExtractCipherKey(const CArrayView<unsigned char const, 0> &keyblock, const STlsHandshakeParams &params, ETlsConnectionEnd entity);
}

namespace NRadEngine {
inline STlsCipherSuite::operator unsigned short() const { return data; }
inline unsigned int STlsCipherSuite::operator==(const STlsCipherSuite &rhs) const { return data == rhs.data; }
inline unsigned int STlsCipherSuite::operator!=(const STlsCipherSuite &rhs) const { return data != rhs.data; }
inline unsigned int STlsProtocolVersion::operator!=(const STlsProtocolVersion &rhs) const { return major != rhs.major || minor != rhs.minor; }
inline STlsCipherSuiteParams::STlsCipherSuiteParams()
    : keyexchange(ETlsKeyExchangeAlg::eNull), prfalg(ETlsPrfAlg::eNull), verifyhashalg(ETlsMacAlg::eNull), verifydatalen(0), cipher(), mac() {}
inline unsigned int STlsCipherSuiteParams::operator==(const STlsCipherSuiteParams &rhs) { return CMemory::Compare(this, &rhs, sizeof(*this)) == 0; }
inline STlsExtension::STlsExtension(ETlsExtensionType type, const CArrayView<unsigned char, 0> &data) : extensiontype(type), extensiondata(data) {}
inline STlsPreMasterSecret::STlsPreMasterSecret(STlsProtocolVersion version, const CArrayView<unsigned char, 46> &r) : clientversion(version), random(r) {}
inline STlsFinished::STlsFinished(const CArrayView<unsigned char, 0> &data) : verifydata(data) {}
inline STlsFinished::STlsFinished(unsigned __int64 size) : verifydata((unsigned char *)0, size) {}
inline unsigned char *CFixedArray<unsigned char,32>::Get() { return entries; }
inline unsigned __int64 CFixedArray<unsigned char,32>::Used() const { return Count(); }
inline unsigned char *CFixedArray<unsigned char,48>::Get() { return entries; }
inline unsigned __int64 CFixedArray<unsigned char,48>::Used() const { return Count(); }

STlsCipherSuiteParams TlsCipherSuiteParams(const STlsCipherSuite &ciphersuite);
unsigned __int64 TlsKeyBlockRequiredSize(const STlsHandshakeParams &params);
}

namespace NRadEngine {
inline STlsCipherParams::STlsCipherParams(ETlsBulkCipherAlg bulkcipheralg_, ETlsCipherType type_, unsigned char keymaterial_, unsigned char ivsize_, unsigned char blocksize_)
    : bulkcipheralg(bulkcipheralg_), type(type_), keymaterial(keymaterial_), ivsize(ivsize_), blocksize(blocksize_) {}
inline STlsMacParams::STlsMacParams(ETlsMacAlg alg_, unsigned char length_, unsigned char keylength_) : alg(alg_), length(length_), keylength(keylength_) {}
inline STlsCipherSuiteParams::STlsCipherSuiteParams(ETlsKeyExchangeAlg keyexchange_, ETlsPrfAlg prfalg_, ETlsMacAlg verifyhashalg_, unsigned char verifydatalen_, STlsCipherParams cipher_, STlsMacParams mac_)
    : keyexchange(keyexchange_), prfalg(prfalg_), verifyhashalg(verifyhashalg_), verifydatalen(verifydatalen_), cipher(cipher_), mac(mac_) {}
}

namespace NRadEngine {
template <class I> int STlsSessionID::Inspect(I &inspector) {
    return inspector.template InspectTlsDynamicArray<unsigned char, CArrayView<unsigned char, 0>, 0>(0x20, data, 0, RAD_INSPECT_NAME("data"));
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::STlsCipherSuite::STlsCipherSuite() : data(0) {}
