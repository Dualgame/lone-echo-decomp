#include "engine/libs/network/ctlscodec.h"
#include "engine/libs/network/tls.h"
#include "engine/libs/network/ctlsstreaminspectorattach.h"
#include "engine/libs/network/ctlsstreaminspectorcomputesize.h"
#include "engine/libs/network/ctlsstreaminspectorwrite.h"
#include "engine/libs/containers/cfixedarray.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/io/cmemstream.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/os/csysstring.h"
#include "engine/libs/os/csystime.h"

#define TLS_SRC RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/network/ctlscodec.cpp"
#define TLS_ERROR(line, ...) AddErrorImpl(CErrMsg(TLS_SRC, line, RAD_SYM("tls error"), __VA_ARGS__))
#define TLS_SEND_FATAL_ALERT(description) OutputError(SendAlert(eFatal, description), NWriteLog::eError)
#define TLS_ALERT_RETURN_ERROR(line, description, ...) \
    do { \
        TLS_SEND_FATAL_ALERT(description); \
        return TLS_ERROR(line, __VA_ARGS__); \
    } while (0)
#define TLS_ALERT_RETURN_ON_ERROR(description, expr) \
    do { \
        int erval_ = (expr); \
        do { } while (0); \
        if (erval_ != 0) { \
            TLS_SEND_FATAL_ALERT(description); \
            return erval_; \
        } \
        do { do { if (erval_ != 0) ProxyHandleError(erval_); } while (0); } while (0); \
    } while (0)

namespace NRadEngine {
static const STlsProtocolVersion kTlsRequiredProtocolVersion = {3, 3};
static const STlsCipherSuite TLS_RSA_WITH_AES_128_CBC_SHA256(0x00, 0x3c);
static const STlsCipherSuite TLS_EMPTY_RENEGOTIATION_INFO_SCSV(0x00, 0xff);
static const STlsProtocolVersion kTlsInitialProtocolVersion = {3, 1};
static unsigned char expectcertificate[] = {
    0x30, 0x82, 0x04, 0x56, 0x30, 0x82, 0x03, 0x3e, 0xa0, 0x03, 0x02, 0x01, 0x02, 0x02, 0x10, 0x0b, 0x34, 0xbd, 0x4c, 0xcf, 0x13, 0xaf, 0xbb, 0x2b,
    0xcf, 0x82, 0x13, 0x86, 0xa1, 0x3b, 0xe1, 0x30, 0x0d, 0x06, 0x09, 0x2a, 0x86, 0x48, 0x86, 0xf7, 0x0d, 0x01, 0x01, 0x0b, 0x05, 0x00, 0x30, 0x46,
    0x31, 0x0b, 0x30, 0x09, 0x06, 0x03, 0x55, 0x04, 0x06, 0x13, 0x02, 0x55, 0x53, 0x31, 0x0f, 0x30, 0x0d, 0x06, 0x03, 0x55, 0x04, 0x0a, 0x13, 0x06,
    0x41, 0x6d, 0x61, 0x7a, 0x6f, 0x6e, 0x31, 0x15, 0x30, 0x13, 0x06, 0x03, 0x55, 0x04, 0x0b, 0x13, 0x0c, 0x53, 0x65, 0x72, 0x76, 0x65, 0x72, 0x20,
    0x43, 0x41, 0x20, 0x31, 0x42, 0x31, 0x0f, 0x30, 0x0d, 0x06, 0x03, 0x55, 0x04, 0x03, 0x13, 0x06, 0x41, 0x6d, 0x61, 0x7a, 0x6f, 0x6e, 0x30, 0x1e,
    0x17, 0x0d, 0x31, 0x37, 0x30, 0x34, 0x31, 0x31, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x5a, 0x17, 0x0d, 0x31, 0x38, 0x30, 0x35, 0x31, 0x31, 0x31,
    0x32, 0x30, 0x30, 0x30, 0x30, 0x5a, 0x30, 0x1c, 0x31, 0x1a, 0x30, 0x18, 0x06, 0x03, 0x55, 0x04, 0x03, 0x0c, 0x11, 0x2a, 0x2e, 0x72, 0x65, 0x61,
    0x64, 0x79, 0x61, 0x74, 0x64, 0x61, 0x77, 0x6e, 0x2e, 0x63, 0x6f, 0x6d, 0x30, 0x82, 0x01, 0x22, 0x30, 0x0d, 0x06, 0x09, 0x2a, 0x86, 0x48, 0x86,
    0xf7, 0x0d, 0x01, 0x01, 0x01, 0x05, 0x00, 0x03, 0x82, 0x01, 0x0f, 0x00, 0x30, 0x82, 0x01, 0x0a, 0x02, 0x82, 0x01, 0x01, 0x00, 0xe0, 0x42, 0x83,
    0x5c, 0x3d, 0x18, 0x3f, 0xd2, 0x57, 0x1b, 0xcb, 0xd1, 0xf0, 0xa7, 0x44, 0x2a, 0x3e, 0xa8, 0x53, 0x21, 0x3d, 0x95, 0x82, 0xfd, 0x38, 0xf3, 0xd3,
    0x3d, 0x3c, 0xb8, 0x3d, 0xaf, 0xfa, 0x7c, 0xd9, 0x0e, 0x3d, 0xef, 0x41, 0xa5, 0xe2, 0xc4, 0xde, 0x6c, 0x62, 0xa0, 0xf0, 0xcb, 0xf1, 0x1f, 0xa0,
    0x09, 0xf6, 0x2c, 0xe7, 0x56, 0x67, 0x61, 0xdd, 0x16, 0x56, 0x3c, 0xba, 0x92, 0xba, 0x59, 0xdd, 0x8c, 0xe2, 0xea, 0x51, 0x7e, 0x82, 0xe1, 0x86,
    0x27, 0x5d, 0xf4, 0x4b, 0xb6, 0x3f, 0xe6, 0xff, 0xee, 0x06, 0xb2, 0x0d, 0xb4, 0x7f, 0x3d, 0x8a, 0xe6, 0x3c, 0xf7, 0x46, 0xcc, 0xf5, 0xc3, 0xe9,
    0xd5, 0xe8, 0xe4, 0x51, 0x84, 0xf7, 0x86, 0x0c, 0x6b, 0x75, 0x24, 0x3d, 0x10, 0x86, 0x82, 0x4a, 0x8a, 0x7d, 0x47, 0x4f, 0xeb, 0xde, 0x6a, 0xb0,
    0x65, 0x58, 0x06, 0x71, 0x88, 0x8d, 0x22, 0xfc, 0xe9, 0xe6, 0x17, 0x2a, 0x04, 0xcb, 0x84, 0xbb, 0x9d, 0x02, 0xce, 0x37, 0xf4, 0x34, 0x92, 0xf2,
    0xdf, 0x23, 0xc6, 0x08, 0x24, 0x75, 0x60, 0x7a, 0x6b, 0x0c, 0x0d, 0x55, 0x38, 0x0e, 0x1a, 0xb1, 0xb3, 0x00, 0xc7, 0xb6, 0xf9, 0xc0, 0x25, 0x91,
    0x81, 0x5a, 0xb8, 0xc6, 0x4a, 0x22, 0x05, 0x60, 0x89, 0x4d, 0xad, 0x9b, 0xc6, 0x25, 0x72, 0x01, 0xcd, 0xed, 0x8a, 0xb0, 0x55, 0x56, 0x32, 0xda,
    0x87, 0x61, 0x38, 0x50, 0xc6, 0x77, 0xcd, 0x35, 0x6d, 0xc5, 0x70, 0xdc, 0xcd, 0x49, 0x45, 0xa9, 0x29, 0xb8, 0x6d, 0x5e, 0x7a, 0xa7, 0x0f, 0xae,
    0xf7, 0x82, 0xe8, 0x91, 0xa3, 0xfa, 0x67, 0x4b, 0x4a, 0x69, 0x65, 0xeb, 0xd8, 0xb4, 0xe5, 0xb9, 0x03, 0x0a, 0xc2, 0x09, 0x0a, 0x83, 0xf7, 0x1d,
    0x57, 0x37, 0x22, 0x98, 0x7d, 0x8e, 0x4d, 0x8e, 0x4f, 0x67, 0x01, 0x46, 0xe3, 0x02, 0x03, 0x01, 0x00, 0x01, 0xa3, 0x82, 0x01, 0x68, 0x30, 0x82,
    0x01, 0x64, 0x30, 0x1f, 0x06, 0x03, 0x55, 0x1d, 0x23, 0x04, 0x18, 0x30, 0x16, 0x80, 0x14, 0x59, 0xa4, 0x66, 0x06, 0x52, 0xa0, 0x7b, 0x95, 0x92,
    0x3c, 0xa3, 0x94, 0x07, 0x27, 0x96, 0x74, 0x5b, 0xf9, 0x3d, 0xd0, 0x30, 0x1d, 0x06, 0x03, 0x55, 0x1d, 0x0e, 0x04, 0x16, 0x04, 0x14, 0x8e, 0x08,
    0xb5, 0xb1, 0x1c, 0x0a, 0x12, 0x8d, 0xdf, 0xe1, 0x6b, 0x76, 0x23, 0x54, 0x73, 0xf9, 0x4d, 0x34, 0x6a, 0x03, 0x30, 0x1c, 0x06, 0x03, 0x55, 0x1d,
    0x11, 0x04, 0x15, 0x30, 0x13, 0x82, 0x11, 0x2a, 0x2e, 0x72, 0x65, 0x61, 0x64, 0x79, 0x61, 0x74, 0x64, 0x61, 0x77, 0x6e, 0x2e, 0x63, 0x6f, 0x6d,
    0x30, 0x0e, 0x06, 0x03, 0x55, 0x1d, 0x0f, 0x01, 0x01, 0xff, 0x04, 0x04, 0x03, 0x02, 0x05, 0xa0, 0x30, 0x1d, 0x06, 0x03, 0x55, 0x1d, 0x25, 0x04,
    0x16, 0x30, 0x14, 0x06, 0x08, 0x2b, 0x06, 0x01, 0x05, 0x05, 0x07, 0x03, 0x01, 0x06, 0x08, 0x2b, 0x06, 0x01, 0x05, 0x05, 0x07, 0x03, 0x02, 0x30,
    0x3b, 0x06, 0x03, 0x55, 0x1d, 0x1f, 0x04, 0x34, 0x30, 0x32, 0x30, 0x30, 0xa0, 0x2e, 0xa0, 0x2c, 0x86, 0x2a, 0x68, 0x74, 0x74, 0x70, 0x3a, 0x2f,
    0x2f, 0x63, 0x72, 0x6c, 0x2e, 0x73, 0x63, 0x61, 0x31, 0x62, 0x2e, 0x61, 0x6d, 0x61, 0x7a, 0x6f, 0x6e, 0x74, 0x72, 0x75, 0x73, 0x74, 0x2e, 0x63,
    0x6f, 0x6d, 0x2f, 0x73, 0x63, 0x61, 0x31, 0x62, 0x2e, 0x63, 0x72, 0x6c, 0x30, 0x13, 0x06, 0x03, 0x55, 0x1d, 0x20, 0x04, 0x0c, 0x30, 0x0a, 0x30,
    0x08, 0x06, 0x06, 0x67, 0x81, 0x0c, 0x01, 0x02, 0x01, 0x30, 0x75, 0x06, 0x08, 0x2b, 0x06, 0x01, 0x05, 0x05, 0x07, 0x01, 0x01, 0x04, 0x69, 0x30,
    0x67, 0x30, 0x2d, 0x06, 0x08, 0x2b, 0x06, 0x01, 0x05, 0x05, 0x07, 0x30, 0x01, 0x86, 0x21, 0x68, 0x74, 0x74, 0x70, 0x3a, 0x2f, 0x2f, 0x6f, 0x63,
    0x73, 0x70, 0x2e, 0x73, 0x63, 0x61, 0x31, 0x62, 0x2e, 0x61, 0x6d, 0x61, 0x7a, 0x6f, 0x6e, 0x74, 0x72, 0x75, 0x73, 0x74, 0x2e, 0x63, 0x6f, 0x6d,
    0x30, 0x36, 0x06, 0x08, 0x2b, 0x06, 0x01, 0x05, 0x05, 0x07, 0x30, 0x02, 0x86, 0x2a, 0x68, 0x74, 0x74, 0x70, 0x3a, 0x2f, 0x2f, 0x63, 0x72, 0x74,
    0x2e, 0x73, 0x63, 0x61, 0x31, 0x62, 0x2e, 0x61, 0x6d, 0x61, 0x7a, 0x6f, 0x6e, 0x74, 0x72, 0x75, 0x73, 0x74, 0x2e, 0x63, 0x6f, 0x6d, 0x2f, 0x73,
    0x63, 0x61, 0x31, 0x62, 0x2e, 0x63, 0x72, 0x74, 0x30, 0x0c, 0x06, 0x03, 0x55, 0x1d, 0x13, 0x01, 0x01, 0xff, 0x04, 0x02, 0x30, 0x00, 0x30, 0x0d,
    0x06, 0x09, 0x2a, 0x86, 0x48, 0x86, 0xf7, 0x0d, 0x01, 0x01, 0x0b, 0x05, 0x00, 0x03, 0x82, 0x01, 0x01, 0x00, 0x2a, 0x25, 0x77, 0x54, 0xc8, 0x4b,
    0x15, 0xa7, 0x82, 0xaa, 0x61, 0x41, 0x46, 0x7b, 0xfe, 0x23, 0xa8, 0xf6, 0x8b, 0x9a, 0x39, 0x2b, 0xa0, 0x14, 0xc7, 0x6e, 0xbe, 0x82, 0x0e, 0xdd,
    0x6c, 0x20, 0x63, 0xe8, 0x24, 0x46, 0x4a, 0x3a, 0x68, 0x0b, 0x04, 0x8e, 0x80, 0x21, 0x30, 0x1c, 0x56, 0xcb, 0xf7, 0xbf, 0xbb, 0x4d, 0x84, 0xdc,
    0xa6, 0xb0, 0x49, 0x15, 0x7c, 0x8e, 0x91, 0x9f, 0x78, 0xe7, 0x97, 0x9e, 0xa6, 0x62, 0x7e, 0x42, 0x79, 0xf5, 0xb7, 0xd9, 0x6a, 0xf6, 0x2d, 0x32,
    0xa1, 0xec, 0xbd, 0x68, 0xbf, 0x3b, 0x04, 0x3b, 0xee, 0xe1, 0x92, 0xcf, 0xbe, 0x6c, 0xa8, 0xba, 0x0f, 0xb0, 0x9c, 0x38, 0x7d, 0x81, 0x58, 0xbe,
    0xe3, 0xf6, 0x62, 0xeb, 0x95, 0x1e, 0x28, 0x26, 0x63, 0x20, 0xeb, 0x94, 0x15, 0x4a, 0x95, 0x07, 0xf9, 0x9c, 0xc6, 0x0a, 0xab, 0xaa, 0x39, 0xf2,
    0x7e, 0x96, 0x62, 0xfc, 0xfa, 0x3d, 0x6f, 0x65, 0x42, 0x39, 0xff, 0x25, 0xe6, 0x77, 0x5a, 0x92, 0x84, 0x55, 0xe7, 0xf2, 0xcb, 0xe3, 0xfd, 0xbc,
    0xbe, 0x79, 0x42, 0x00, 0x9f, 0x12, 0x3c, 0xac, 0x42, 0x22, 0xb1, 0xa2, 0xcd, 0x5e, 0x56, 0xc2, 0x7e, 0x38, 0x57, 0xdc, 0xe8, 0xae, 0xbc, 0x10,
    0xd4, 0xb5, 0x0b, 0x0f, 0x15, 0x4b, 0x02, 0x91, 0x7e, 0x07, 0x51, 0x48, 0xd5, 0x77, 0x4e, 0x68, 0x2f, 0x65, 0xa8, 0xa7, 0x1d, 0x10, 0x1c, 0x14,
    0xa8, 0x02, 0xbc, 0x48, 0x84, 0x64, 0xbf, 0x4f, 0x67, 0xef, 0xf9, 0xdf, 0x8a, 0x04, 0x30, 0x6d, 0xb3, 0xab, 0x81, 0xb2, 0x84, 0x76, 0x86, 0x11,
    0x94, 0xa2, 0x57, 0x14, 0xcc, 0x20, 0x83, 0x42, 0x56, 0xb8, 0xc8, 0x8c, 0x84, 0x0b, 0x4a, 0xcc, 0x48, 0xbe, 0x2f, 0x7c, 0x96, 0xe0, 0xec, 0x9a,
    0xa1, 0xc6, 0xa5, 0x7a, 0xcb, 0x61, 0x9a, 0x5a, 0x84, 0x19,
};
}

namespace NRadEngine {
template <class T> int Serialize(const char *name, T item, CTempArray<unsigned char, 0> &buffer)
{
    CTlsStreamInspectorComputeSize sizeinspector;
    RAD_RETURN_ON_ERROR(Inspect(sizeinspector, item, RAD_SYM("item")));
    buffer.Reset(sizeinspector.Size());
    CMemStream stream;
    stream.SetReadWriteMemory(buffer.GetString(), buffer.UsedSize());
    CTlsStreamInspectorWrite inspector(stream);
    RAD_RETURN_ON_ERROR(Inspect(inspector, item, RAD_SYM("item")));
    if (stream.GetPos() != stream.GetSize())
        return TLS_ERROR(366, "%s inspection wrote %tu bytes but %tu bytes were expected from size inspection", name, stream.GetPos(), stream.GetSize());
    return 0;
}
}

namespace NRadEngine {
template <class T, __int64 N, template <class, __int64> class A> int Serialize(const char *name, T item, A<unsigned char, N> &buffer)
{
    CMemStream stream;
    stream.SetReadWriteMemory(buffer.GetString(), buffer.UsedSize());
    CTlsStreamInspectorWrite inspector(stream);
    RAD_RETURN_ON_ERROR(Inspect(inspector, item, RAD_SYM("item")));
    if (stream.GetPos() != stream.GetSize())
        return TLS_ERROR(387, "%s inspection wrote %tu bytes but %tu bytes were expected for fixed buffer", name, stream.GetPos(), stream.GetSize());
    return 0;
}
}

namespace NRadEngine {
template <class T, class A> int Deserialize(const char *name, const A &buffer, T &item)
{
    CMemStream stream;
    stream.SetReadOnlyMemory(buffer.GetString(), buffer.UsedSize());
    stream.SetPersistent();
    CTlsStreamInspectorAttach inspector(stream);
    RAD_RETURN_ON_ERROR(Inspect(inspector, item, RAD_SYM("item")));
    if (stream.GetPos() != stream.GetSize())
        return TLS_ERROR(409, "%s inspection read %tu bytes but %tu bytes were available in decode buffer", name, stream.GetPos(), stream.GetSize());
    return 0;
}
}

namespace NRadEngine {
CTlsCodec::SConnectionState::~SConnectionState() {
    NRadCrypt::DestroyHmacProvider(hmachandle);
    NRadCrypt::DestroySymCryptor(cipherhandle);
}
}

namespace NRadEngine {
int CTlsCodec::SConnectionState::Reset(const STlsHandshakeParams &params, const CArrayView<unsigned char, 0> &keyblock, ETlsConnectionEnd entity)
{
    NRadCrypt::DestroyHmacProvider(hmachandle);
    NRadCrypt::DestroySymCryptor(cipherhandle);
    ciphertype = params.cipher.type;
    compressionmethod = params.compressionmethod;
    encryptthenmac = params.encryptthenmac;
    seqnum = 0;

    const CArrayView<unsigned char const, 0> mackey = TlsKeyBlockExtractMacKey(keyblock, params, entity);
    NRadCrypt::EHmacAlgorithm hmacalg;
    switch (params.mac.alg) {
    case ETlsMacAlg::eHmacMd5: hmacalg = NRadCrypt::eHmacMd5; break;
    case ETlsMacAlg::eHmacSha1: hmacalg = NRadCrypt::eHmacSha1; break;
    case ETlsMacAlg::eHmacSha256: hmacalg = NRadCrypt::eHmacSha256; break;
    case ETlsMacAlg::eHmacSha384: hmacalg = NRadCrypt::eHmacSha384; break;
    case ETlsMacAlg::eHmacSha512: hmacalg = NRadCrypt::eHmacSha512; break;
    default: return TLS_ERROR(470, "unknown hmac algorithm %hhu", params.mac.alg);
    }
    RAD_RETURN_ON_ERROR(NRadCrypt::CreateHmacProvider(hmachandle, hmacalg, mackey.Get(), mackey.Used()));

    const CArrayView<unsigned char const, 0> cipherkey = TlsKeyBlockExtractCipherKey(keyblock, params, entity);
    switch (params.cipher.bulkcipheralg) {
    case ETlsBulkCipherAlg::eAes:
        RAD_RETURN_ON_ERROR(NRadCrypt::CreateSymCryptor(cipherhandle, cipherkey.Get(), cipherkey.Used(), 0));
        break;
    default:
        return TLS_ERROR(490, "cipher algorithm %hhu is not implemented", params.cipher.bulkcipheralg);
    }
    return 0;
}
}

namespace NRadEngine {
const char *CTlsCodec::ConnectionStateString(EConnectionState state)
{
    switch (state) {
    case eNotInitialized: return "not initialized";
    case eWaiting: return "waiting";
    case eNegotiating: return "negotiating";
    case eReady: return "ready";
    case eFatalError: return "fatal error";
    default: return "invalid";
    }
}
}

namespace NRadEngine {
const char *CTlsCodec::HandshakeStateString(EHandshakeState state)
{
    switch (state) {
    case eWaitingForHelloRequest:
        return "waiting for hello request";
    case eWaitingForHello:
        return "waiting for hello";
    case eWaitingForCertificate:
        return "waiting for certificate";
    case eWaitingForKeyExchange:
        return "waiting for key exchange";
    case eWaitingForHelloDone:
        return "waiting for hello done";
    case eWaitingForCertificateVerify:
        return "waiting for certificate verify";
    case eWaitingForChangeCipherSpec:
        return "waiting for change cipher spec";
    case eWaitingForFinished:
        return "waiting for finished";
    case eWaitingForNewSessionTicket:
        return "waiting for new session ticket";
    }
    return "invalid";
}
}

namespace NRadEngine {
int CTlsCodec::SendFragment(ETlsContentType type, const CArrayView<unsigned char const, 0> &fragment)
{
    RAD_ASSERT(fragment.Used() <= 0x4000);

    unsigned __int64 compressedsize = 0;
    switch (sendparams.compressionmethod) {
    case ETlsCompressionMethod::eNull:
        compressedsize = fragment.Used();
        break;
    default:
        TLS_ALERT_RETURN_ERROR(558, eInternalError, "unknown compression method %hhu for send", sendparams.compressionmethod);
    }

    unsigned __int64 ivsize = 0;
    unsigned __int64 hmacsize = 0;
    unsigned __int64 padsize = 0;
    switch (sendparams.ciphertype) {
    case ETlsCipherType::eNull:
        break;
    case ETlsCipherType::eStream:
        hmacsize = NRadCrypt::HmacDigestSize(sendparams.hmachandle);
        break;
    case ETlsCipherType::eBlock: {
        ivsize = NRadCrypt::SymCryptBlockLen(sendparams.cipherhandle);
        hmacsize = NRadCrypt::HmacDigestSize(sendparams.hmachandle);
        unsigned __int64 unpaddedsize = compressedsize;
        if (!sendparams.encryptthenmac)
            unpaddedsize += hmacsize;
        padsize = ivsize - (unpaddedsize + 1) % ivsize + 1;
        break;
    }
    case ETlsCipherType::eAead:
        ivsize = NRadCrypt::SymCryptBlockLen(sendparams.cipherhandle);
        break;
    default:
        TLS_ALERT_RETURN_ERROR(588, eInternalError, "unknown cipher type %hhu for send", sendparams.ciphertype);
    }

    CTempArray<unsigned char, 0> outbuf(5 + ivsize + compressedsize + hmacsize + padsize);
    STlsRecordHeader header(type, negotiatedversion, (unsigned short)(ivsize + compressedsize + hmacsize + padsize));
    CArrayView<unsigned char, 5> headerpart(outbuf.Get());
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, Serialize("record header send", header, headerpart));

    unsigned char *contentptr = outbuf.Get() + 5 + ivsize;
    switch (sendparams.compressionmethod) {
    case ETlsCompressionMethod::eNull:
        CMemory::Copy(contentptr, fragment.Get(), fragment.Used());
        break;
    default:
        TLS_ALERT_RETURN_ERROR(614, eInternalError, "unknown compression method %hhu for send", sendparams.compressionmethod);
    }

    switch (sendparams.ciphertype) {
    case ETlsCipherType::eNull:
        break;
    case ETlsCipherType::eStream:
        TLS_ALERT_RETURN_ERROR(622, eInternalError, "stream cipher type is not implemented for send");
    case ETlsCipherType::eBlock: {
        unsigned char *ivptr = outbuf.Get() + 5;
        TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::Random(ivptr, ivsize));
        if (sendparams.encryptthenmac) {
            unsigned char *padptr = contentptr + compressedsize;
            CMemory::Fill(padptr, (unsigned char)(padsize - 1), padsize);
            unsigned __int64 encryptedsize = compressedsize + padsize;
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::SymEncrypt(sendparams.cipherhandle, contentptr, encryptedsize, contentptr, encryptedsize, ivptr, ivsize));
            RAD_ASSERT(encryptedsize == compressedsize + padsize);

            STlsRecordHmacHeader hmacheader(sendparams.seqnum, type, negotiatedversion, (unsigned short)(ivsize + encryptedsize));
            CFixedArray<unsigned char, 13> hmacheaderbuf;
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, Serialize("record header for recv hmac", hmacheader, hmacheaderbuf));
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::UpdateHmac(sendparams.hmachandle, hmacheaderbuf.Get(), hmacheaderbuf.Used()));
            unsigned char *hmacbodyptr = outbuf.Get() + 5;
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::UpdateHmac(sendparams.hmachandle, hmacbodyptr, hmacheader.recordheader.length));
            unsigned char *hmacptr = hmacbodyptr + hmacheader.recordheader.length;
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::FinishHmac(sendparams.hmachandle, hmacptr, hmacsize));
        } else {
            STlsRecordHmacHeader hmacheader(sendparams.seqnum, type, negotiatedversion, (unsigned short)compressedsize);
            CFixedArray<unsigned char, 13> hmacheaderbuf;
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, Serialize("record header for recv hmac", hmacheader, hmacheaderbuf));
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::UpdateHmac(sendparams.hmachandle, hmacheaderbuf.Get(), hmacheaderbuf.Used()));
            unsigned char *hmacbodyptr = outbuf.Get() + 5 + ivsize;
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::UpdateHmac(sendparams.hmachandle, hmacbodyptr, hmacheader.recordheader.length));
            unsigned char *hmacptr = hmacbodyptr + hmacheader.recordheader.length;
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::FinishHmac(sendparams.hmachandle, hmacptr, hmacsize));

            unsigned char *padptr = hmacptr + hmacsize;
            CMemory::Fill(padptr, (unsigned char)(padsize - 1), padsize);
            unsigned __int64 encryptedsize = compressedsize + hmacsize + padsize;
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::SymEncrypt(sendparams.cipherhandle, contentptr, encryptedsize, contentptr, encryptedsize, ivptr, ivsize));
            RAD_ASSERT(encryptedsize == compressedsize + hmacsize + padsize);
        }
        break;
    }
    case ETlsCipherType::eAead:
        TLS_ALERT_RETURN_ERROR(726, eInternalError, "aead cipher type is not implemented for send");
    default:
        TLS_ALERT_RETURN_ERROR(728, eInternalError, "unknown cipher type %hhu for send", sendparams.ciphertype);
    }

    TLS_ALERT_RETURN_ON_ERROR(eInternalError, sendfn(outbuf));
    ++sendparams.seqnum;
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::Send(ETlsContentType type, const CArrayView<unsigned char const, 0> &data)
{
    const unsigned char *fragmentptr = data.Get();
    const unsigned char *const bufferend = data.Get() + data.Used();
    while (fragmentptr < bufferend) {
        const unsigned __int64 fragmentsize = CMath::Min<unsigned short>(0x4000, (unsigned short)(bufferend - fragmentptr));
        RAD_RETURN_ON_ERROR(SendFragment(type, CArrayView<unsigned char const, 0>(fragmentptr, fragmentsize)));
        fragmentptr += fragmentsize;
    }
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::SendChangeCipherSpec()
{
    STlsChangeCipherSpec message;
    message.type = ETlsChangeCipherSpecType::eChangeCipherSpec;
    CFixedArray<unsigned char, 1> buffer;
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, Serialize("change cipher spec send", message, buffer));
    RAD_RETURN_ON_ERROR(Send(ETlsContentType::eChangeCipherSpec, buffer));
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::SendAlert(ETlsAlertLevel level, ETlsAlertDescription description)
{
    if (connectionstate == eFatalError)
        return 0;
    if (level == eFatal)
        connectionstate = eFatalError;
    STlsAlert alert;
    alert.level = level;
    alert.description = description;
    CFixedArray<unsigned char, 2> buffer;
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, Serialize("alert send", alert, buffer));
    RAD_RETURN_ON_ERROR(Send(ETlsContentType::eAlert, buffer));
    return 0;
}
}

namespace NRadEngine {
template <class T0> int CTlsCodec::SendHandshake(ETlsHandshakeType type, T0 &message)
{
    CTlsStreamInspectorComputeSize bodysizeinspector;
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, Inspect(bodysizeinspector, message, SInspectName<CSymbol64>::Get("message", RAD_SYM("message"))));
    STlsHandshakeHeader header = {type, uint24(bodysizeinspector.Size())};
    const unsigned __int64 messagesize = bodysizeinspector.Size() + 4;

    CTempArray<unsigned char, 0> tempcache;
    CArrayView<unsigned char, 0> writebuffer;
    if (type == eHelloRequest) {
        tempcache.Reset(messagesize);
        writebuffer = tempcache;
    } else {
        handshakecache.Reserve(messagesize);
        if (!handshakecache.Get())
            TLS_ALERT_RETURN_ERROR(831, eInternalError, "failed to expand handshake cache to %tu bytes", handshakecache.Size());
        writebuffer = CArrayView<unsigned char, 0>(handshakecache.Get() + handshakecache.Used(), messagesize);
        handshakecache.SetUsed(handshakecache.Used() + messagesize, 0);
    }

    CMemStream writestream;
    writestream.SetReadWriteMemory(writebuffer.GetString(), writebuffer.UsedSize());
    CTlsStreamInspectorWrite writeinspector(writestream);
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, Inspect(writeinspector, header, SInspectName<CSymbol64>::Get("header", RAD_SYM("header"))));
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, Inspect(writeinspector, message, SInspectName<CSymbol64>::Get("message", RAD_SYM("message"))));
    RAD_RETURN_ON_ERROR(Send(ETlsContentType::eHandshake, writebuffer));
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::SendHandshakeClientHello()
{
    STlsClientHello clienthello;
    clienthello.clientversion = kTlsRequiredProtocolVersion;
    clienthello.random.gmtunixtime = CSysTime::GetTime32();
    CFixedArray<unsigned char, 28> clientrandombytes;
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::Random(clientrandombytes.Get(), clientrandombytes.Size()));
    clienthello.random.randombytes = clientrandombytes;
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, Serialize("client random from send", clienthello.random, handshakeparams.clientrandom));
    clienthello.sessionid.data = CArrayView<unsigned char, 0>((unsigned char *)0, 0);
    clienthello.ciphersuites.Grow(TLS_RSA_WITH_AES_128_CBC_SHA256);
    clienthello.ciphersuites.Grow(TLS_EMPTY_RENEGOTIATION_INFO_SCSV);
    clienthello.compressionmethods.Grow(ETlsCompressionMethod::eNull);

    STlsSignatureAlgorithmsExtension sigalgext;
    sigalgext.algorithms.Grow(STlsSignatureAndHashAlgorithm{ETlsHashAlgorithm::eSha256, ETlsSignatureAlgorithm::eRsa});
    CTempArray<unsigned char, 0> signaturealgorithmsbuffer;
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, Serialize("signature algorithms from send", sigalgext, signaturealgorithmsbuffer));
    STlsExtension signaturealgorithmsext(eSignatureAlgorithms, signaturealgorithmsbuffer);
    clienthello.extensions.Grow(signaturealgorithmsext);
    STlsExtension encryptthenmacext(eEncryptThenMac, CArrayView<unsigned char, 0>((unsigned char *)0, 0));
    clienthello.extensions.Grow(encryptthenmacext);
    STlsExtension extendedmastersecretext(eExtendedMasterSecret, CArrayView<unsigned char, 0>((unsigned char *)0, 0));
    clienthello.extensions.Grow(extendedmastersecretext);

    RAD_RETURN_ON_ERROR(SendHandshake(eClientHello, clienthello));
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::SendHandshakeServerHello()
{
    TLS_ALERT_RETURN_ERROR(967, eInternalError, "server mode is not implemented");
}
}

namespace NRadEngine {
int CTlsCodec::SendHandshakeClientFinished()
{
    if (handshakeparams.clientcertreq) {
        if (usecertificate.Used() == 0)
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "server requested certificate but none was provided"); } while (0);
        STlsCertificate certificate;
        certificate.certificatelist.Grow(STlsAsnPoint1Cert{usecertificate});
        RAD_RETURN_ON_ERROR(SendHandshake(eCertificate, certificate));
    }

    CFixedArray<unsigned char, 46> premastersecretrandom;
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::Random(premastersecretrandom.GetString(), premastersecretrandom.Size()));
    STlsPreMasterSecret premastersecret(kTlsRequiredProtocolVersion, premastersecretrandom);
    CFixedArray<unsigned char, 48> premastersecretbuffer;
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, Serialize("premaster secret from send", premastersecret, premastersecretbuffer));

    NRadCrypt::TEphemeralKey publickey;
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::RSAImportPublicKey(publickey, expectcertificate, sizeof(expectcertificate)));
    CFixedArray<unsigned char, 256> ciphertextbuf;
    unsigned __int64 ciphertextsize = ciphertextbuf.Size();
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::RSAEncrypt(publickey, premastersecretbuffer.Get(), premastersecretbuffer.Size(), ciphertextbuf.Get(), ciphertextsize));
    RAD_ASSERT(ciphertextbuf.Size() == ciphertextsize);
    STlsEncryptedPreMasterSecret encryptedpremastersecret = { { ciphertextbuf } };
    RAD_RETURN_ON_ERROR(SendHandshake(eClientKeyExchange, encryptedpremastersecret));

    if (handshakeparams.clientcertreq)
        TLS_ALERT_RETURN_ERROR(1037, eInternalError, "client certificate verification is not implemented");

    CFixedArray<unsigned char, 32> handshakehash;
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::HashSha256(handshakecache.Get(), handshakecache.Used(), handshakehash.Get(), handshakehash.Used()));

    static const char *mastersecretlabel;
    CArrayView<unsigned char, 0> mastersecretseed;
    CFixedArray<unsigned char, 64> clientserverrandom;
    if (handshakeparams.extmastersecret) {
        mastersecretlabel = "extended master secret";
        mastersecretseed = CArrayView<unsigned char, 0>(handshakehash.Get(), handshakehash.Used());
    } else {
        mastersecretlabel = "master secret";
        CMemory::Copy(clientserverrandom.Get(), handshakeparams.clientrandom.Get(), handshakeparams.clientrandom.Size());
        CMemory::Copy(clientserverrandom.Get() + handshakeparams.clientrandom.Size(), handshakeparams.serverrandom.Get(), handshakeparams.serverrandom.Size());
        mastersecretseed = CArrayView<unsigned char, 0>(clientserverrandom.Get(), clientserverrandom.Used());
    }
    const unsigned __int64 mastersecretlength = CSysString::Length(mastersecretlabel);
    switch (handshakeparams.prfalg) {
    case ETlsPrfAlg::eTlsPrfSha256:
        TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::HmacTlsPrf(NRadCrypt::eHmacSha256, handshakeparams.mastersecret.Get(), handshakeparams.mastersecret.Used(),
            premastersecretbuffer.Get(), premastersecretbuffer.Size(), mastersecretlabel, mastersecretlength, mastersecretseed.Get(), mastersecretseed.Used()));
        break;
    default:
        TLS_ALERT_RETURN_ERROR(1084, eInternalError, "unknown prf algorithm %hhu selected in handshake", handshakeparams.prfalg);
    }

    pendingkeyblock.Reset(TlsKeyBlockRequiredSize(handshakeparams), CMemoryContext::CurrentPtr());
    CFixedArray<unsigned char, 64> keyexpansionseed;
    CMemory::Copy(keyexpansionseed.Get(), handshakeparams.serverrandom.Get(), handshakeparams.serverrandom.Size());
    CMemory::Copy(keyexpansionseed.Get() + handshakeparams.serverrandom.Size(), handshakeparams.clientrandom.Get(), handshakeparams.clientrandom.Size());
    static char keyexpansionlabel[] = "key expansion";
    switch (handshakeparams.prfalg) {
    case ETlsPrfAlg::eTlsPrfSha256:
        TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::HmacTlsPrf(NRadCrypt::eHmacSha256, pendingkeyblock.Get(), pendingkeyblock.Used(),
            handshakeparams.mastersecret.Get(), handshakeparams.mastersecret.Size(), keyexpansionlabel, sizeof(keyexpansionlabel) - 1, keyexpansionseed.Get(), keyexpansionseed.Used()));
        break;
    default:
        TLS_ALERT_RETURN_ERROR(1116, eInternalError, "unknown prf algorithm %hhu selected in handshake", handshakeparams.prfalg);
    }

    RAD_RETURN_ON_ERROR(SendChangeCipherSpec());
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, sendparams.Reset(handshakeparams, pendingkeyblock, handshakeparams.entity));

    CTempArray<unsigned char, 0> verifydata(handshakeparams.verifydatalen);
    static char clientfinishedlabel[] = "client finished";
    switch (handshakeparams.prfalg) {
    case ETlsPrfAlg::eTlsPrfSha256:
        TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::HmacTlsPrf(NRadCrypt::eHmacSha256, verifydata.Get(), verifydata.Used(),
            handshakeparams.mastersecret.Get(), handshakeparams.mastersecret.Size(), clientfinishedlabel, sizeof(clientfinishedlabel) - 1, handshakehash.Get(), handshakehash.Used()));
        break;
    default:
        TLS_ALERT_RETURN_ERROR(1148, eInternalError, "unknown prf algorithm %hhu selected in handshake", handshakeparams.prfalg);
    }
    STlsFinished clientfinished(verifydata);
    RAD_RETURN_ON_ERROR(SendHandshake(eFinished, clientfinished));
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::SendHandshakeServerFinished()
{
    TLS_ALERT_RETURN_ERROR(1162, eInternalError, "server mode is not implemented");
}
}

namespace NRadEngine {
int CTlsCodec::ParseChangeCipherSpecMessage(const CArrayView<unsigned char const, 0> &data)
{
    STlsChangeCipherSpec message;
    TLS_ALERT_RETURN_ON_ERROR(eDecodeError, Deserialize("change cipher spec recv", data, message));
    switch (message.type) {
    case ETlsChangeCipherSpecType::eChangeCipherSpec:
        if (handshakestate != eWaitingForChangeCipherSpec)
            TLS_ALERT_RETURN_ERROR(1178, eUnexpectedMessage, "received change cipher spec message with handshake %s", HandshakeStateString(handshakestate));
        switch (handshakeparams.entity) {
        case eServer:
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, recvparams.Reset(handshakeparams, pendingkeyblock, eClient));
            break;
        case eClient:
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, recvparams.Reset(handshakeparams, pendingkeyblock, eServer));
            break;
        default:
            TLS_ALERT_RETURN_ERROR(1193, eInternalError, "invalid handshake entity");
        }
        handshakestate = eWaitingForFinished;
        return 0;
    default:
        TLS_ALERT_RETURN_ERROR(1203, eDecodeError, "unknown type %hhu in change cipher spec message", message.type);
    }
}
}

namespace NRadEngine {
int CTlsCodec::ParseAlertMessage(const CArrayView<unsigned char const, 0> &data)
{
    STlsAlert alert;
    TLS_ALERT_RETURN_ON_ERROR(eDecodeError, Deserialize("alert recv", data, alert));

    const char *description;
    switch (alert.description) {
    case eCloseNotify: description = "close notify"; break;
    case eUnexpectedMessage: description = "unexpected message"; break;
    case eBadRecordMac: description = "bad record mac"; break;
    case eRecordOverflow: description = "record overflow"; break;
    case eDecompressionFailure: description = "decompression failure"; break;
    case eHandshakeFailure: description = "handshake failure"; break;
    case eBadCertificate: description = "bad certificate"; break;
    case eUnsupportedCertificate: description = "unsupported certificate"; break;
    case eCertificateRevoked: description = "certificate revoked"; break;
    case eCertificateExpired: description = "certificate expired"; break;
    case eCertificateUnknown: description = "certificate unknown"; break;
    case eIllegalParameter: description = "illegal parameter"; break;
    case eUnknownCa: description = "unknown ca"; break;
    case eAccessDenied: description = "access denied"; break;
    case eDecodeError: description = "decode error"; break;
    case eDecryptError: description = "decrypt error"; break;
    case eProtocolVersion: description = "protocol version"; break;
    case eInsufficientSecurity: description = "insufficient security"; break;
    case eInternalError: description = "internal error"; break;
    case eUserCanceled: description = "user canceled"; break;
    case eNoRenegotiation: description = "no renegotiation"; break;
    case eUnsupportedExtension: description = "unsupported extension"; break;
    default: description = "unknown"; break;
    }

    switch (alert.level) {
    case eWarning:
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "received tls warning alert: %s (%hhu)", description, alert.description); } while (0);
        return 0;
    case eFatal:
        connectionstate = eFatalError;
        return TLS_ERROR(1299, "received tls fatal error alert: %s (%hhu)", description, alert.description);
    default:
        TLS_ALERT_RETURN_ERROR(1303, eDecodeError, "received tls alert with invalid level %hhu and description %s (%hhu)", alert.level, description, alert.description);
    }
}
}

namespace NRadEngine {
int CTlsCodec::ParseHelloRequest(const CArrayView<unsigned char const, 0> &data)
{
    if (handshakestate != eWaitingForHelloRequest) {
        if (handshakestate == eWaitingForHello || handshakeparams.entity != eClient)
            TLS_ALERT_RETURN_ERROR(1316, eUnexpectedMessage, "received hello request message with handshake %s", HandshakeStateString(handshakestate));
        return 0;
    }
    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "server requested renegotiation but it is not supported"); } while (0);
    RAD_RETURN_ON_ERROR(SendAlert(eWarning, eNoRenegotiation));
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::ParseClientHello(const CArrayView<unsigned char const, 0> &message)
{
    if (handshakestate != eWaitingForHello)
        TLS_ALERT_RETURN_ERROR(1334, eUnexpectedMessage, "received client hello message with handshake %s", HandshakeStateString(handshakestate));
    if (HandshakeComplete()) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "client requested renegotiation but it is not supported"); } while (0);
        RAD_RETURN_ON_ERROR(SendAlert(eWarning, eNoRenegotiation));
        return 0;
    }

    STlsClientHello clienthello;
    TLS_ALERT_RETURN_ON_ERROR(eDecodeError, Deserialize("client hello", message, clienthello));
    if (clienthello.clientversion < kTlsRequiredProtocolVersion)
        TLS_ALERT_RETURN_ERROR(1352, eProtocolVersion, "client version %hhu.%hhu is not supported", clienthello.clientversion.major, clienthello.clientversion.minor);
    if (clienthello.sessionid.data.Used() > 0)
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "client requested session resume but it is not supported"); } while (0);

    unsigned int ciphersuiteokay = 0;
    STlsCipherSuite ciphersuite;
    for (unsigned __int64 cipheri = 0; cipheri < clienthello.ciphersuites.Used() && !ciphersuiteokay; ++cipheri) {
        switch (clienthello.ciphersuites[cipheri]) {
        case 0x003c:
            ciphersuiteokay = 1;
            ciphersuite = TLS_RSA_WITH_AES_128_CBC_SHA256;
            break;
        }
    }
    if (!ciphersuiteokay)
        TLS_ALERT_RETURN_ERROR(1373, eHandshakeFailure, "client did not offer any supported cipher suites");

    unsigned int compressionmethodokay = 0;
    ETlsCompressionMethod compressionmethod = ETlsCompressionMethod::eNull;
    for (unsigned __int64 compressi = 0; compressi < clienthello.compressionmethods.Used() && !compressionmethodokay; ++compressi) {
        switch (clienthello.compressionmethods[compressi]) {
        case ETlsCompressionMethod::eNull:
            compressionmethodokay = 1;
            compressionmethod = ETlsCompressionMethod::eNull;
            break;
        }
    }
    if (!compressionmethodokay)
        TLS_ALERT_RETURN_ERROR(1390, eHandshakeFailure, "client did not offer any supported compression methods");

    unsigned int encryptthenmac = 0;
    unsigned int extmastersecret = 0;
    unsigned int sessionticket = 0;
    unsigned int renegotiationind = 0;
    for (unsigned __int64 exti = 0; exti < clienthello.extensions.Used(); ++exti) {
        const STlsExtension &extension = clienthello.extensions[exti];
        switch (extension.extensiontype) {
        case eEncryptThenMac:
            if (extension.extensiondata.Used() > 0)
                TLS_ALERT_RETURN_ERROR(1405, eDecodeError, "unexpected data in encrypt then mac extension");
            encryptthenmac = 1;
            break;
        case eExtendedMasterSecret:
            if (extension.extensiondata.Used() > 0)
                TLS_ALERT_RETURN_ERROR(1410, eDecodeError, "unexpected data in master secret extension");
            extmastersecret = 1;
            break;
        case eSessionTicket:
            if (extension.extensiondata.Used() > 0)
                TLS_ALERT_RETURN_ERROR(1415, eDecodeError, "unexpected data in session ticket extension");
            sessionticket = 1;
            break;
        case eRenegotiationInfo: {
            STlsRenegotiationInfoExtension renegotiationinfo;
            TLS_ALERT_RETURN_ON_ERROR(eDecodeError, Deserialize("renegotiation info extension data", extension.extensiondata, renegotiationinfo));
            if (renegotiationinfo.renegotiatedconnection.Used() > 0)
                TLS_ALERT_RETURN_ERROR(1425, eDecodeError, "unexpected data in renegotiation info extension");
            renegotiationind = 1;
            break;
        }
        default:
            break;
        }
    }
    if (!renegotiationind) {
        for (unsigned __int64 cipheri = 0; cipheri < clienthello.ciphersuites.Used(); ++cipheri) {
            if (clienthello.ciphersuites[cipheri] == TLS_EMPTY_RENEGOTIATION_INFO_SCSV) {
                renegotiationind = 1;
                break;
            }
        }
    }

    STlsCipherSuiteParams ciphersuiteparams = TlsCipherSuiteParams(ciphersuite);
    if (ciphersuiteparams == STlsCipherSuiteParams())
        TLS_ALERT_RETURN_ERROR(1443, eInternalError, "failed to find parameters for cipher suite 0x%04X", ciphersuite.data);

    handshakeparams.entity = eServer;
    handshakeparams.keyexchange = ciphersuiteparams.keyexchange;
    handshakeparams.prfalg = ciphersuiteparams.prfalg;
    handshakeparams.verifyhashalg = ciphersuiteparams.verifyhashalg;
    handshakeparams.verifydatalen = ciphersuiteparams.verifydatalen;
    handshakeparams.cipher = ciphersuiteparams.cipher;
    handshakeparams.mac = ciphersuiteparams.mac;
    handshakeparams.compressionmethod = compressionmethod;
    handshakeparams.encryptthenmac = encryptthenmac != 0;
    handshakeparams.extmastersecret = extmastersecret != 0;
    handshakeparams.sessionticket = sessionticket != 0;
    handshakeparams.renegotiationind = renegotiationind != 0;
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, Serialize("client random from recv", clienthello.random, handshakeparams.clientrandom));

    RAD_RETURN_ON_ERROR(SendHandshakeServerHello());
    if (handshakeparams.clientcertreq)
        handshakestate = eWaitingForCertificate;
    else
        handshakestate = eWaitingForKeyExchange;
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::ParseServerHello(const CArrayView<unsigned char const, 0> &message)
{
    if (handshakestate != eWaitingForHello)
        TLS_ALERT_RETURN_ERROR(1483, eUnexpectedMessage, "received server hello message with handshake %s", HandshakeStateString(handshakestate));

    STlsServerHello serverhello;
    TLS_ALERT_RETURN_ON_ERROR(eDecodeError, Deserialize("server hello", message, serverhello));
    if (serverhello.serverversion != kTlsRequiredProtocolVersion)
        TLS_ALERT_RETURN_ERROR(1493, eProtocolVersion, "invalid version %hhu.%hhu in server hello", serverhello.serverversion.major, serverhello.serverversion.minor);
    if (serverhello.ciphersuite != TLS_RSA_WITH_AES_128_CBC_SHA256)
        TLS_ALERT_RETURN_ERROR(1497, eDecodeError, "unsupported cipher suite in server hello");
    STlsCipherSuiteParams ciphersuiteparams = TlsCipherSuiteParams(serverhello.ciphersuite);
    if (ciphersuiteparams == STlsCipherSuiteParams())
        TLS_ALERT_RETURN_ERROR(1504, eHandshakeFailure, "unknown cipher suite 0x%04X in server hello", serverhello.ciphersuite.data);
    if (ciphersuiteparams.keyexchange != ETlsKeyExchangeAlg::eRsa)
        TLS_ALERT_RETURN_ERROR(1509, eInternalError, "key exchange algorithm %hhu in server hello is not supported", ciphersuiteparams.keyexchange);
    if (ciphersuiteparams.cipher.type != ETlsCipherType::eBlock)
        TLS_ALERT_RETURN_ERROR(1512, eInternalError, "cipher type %hhu in server hello is not supported", ciphersuiteparams.cipher.type);
    if (ciphersuiteparams.mac.alg != ETlsMacAlg::eHmacSha256)
        TLS_ALERT_RETURN_ERROR(1515, eInternalError, "mac algorithm %hhu in server hello is not supported", ciphersuiteparams.mac.alg);
    if (serverhello.compressionmethod != ETlsCompressionMethod::eNull)
        TLS_ALERT_RETURN_ERROR(1520, eInternalError, "compression method %hhu in server hello is not supported", serverhello.compressionmethod);

    unsigned int encryptthenmac = 0;
    unsigned int extmastersecret = 0;
    unsigned int sessionticket = 0;
    unsigned int renegotiationind = 0;
    for (unsigned __int64 exti = 0; exti < serverhello.extensions.Used(); ++exti) {
        const STlsExtension &extension = serverhello.extensions[exti];
        switch (extension.extensiontype) {
        case eEncryptThenMac:
            if (extension.extensiondata.Used() > 0)
                TLS_ALERT_RETURN_ERROR(1533, eDecodeError, "unexpected data in encrypt then mac extension");
            encryptthenmac = 1;
            break;
        case eExtendedMasterSecret:
            if (extension.extensiondata.Used() > 0)
                TLS_ALERT_RETURN_ERROR(1538, eDecodeError, "unexpected data in extended master secret extension");
            extmastersecret = 1;
            break;
        case eSessionTicket:
            if (extension.extensiondata.Used() > 0)
                TLS_ALERT_RETURN_ERROR(1543, eDecodeError, "unexpected data in session ticket extension");
            sessionticket = 1;
            break;
        case eRenegotiationInfo: {
            STlsRenegotiationInfoExtension renegotiationinfo;
            TLS_ALERT_RETURN_ON_ERROR(eDecodeError, Deserialize("renegotiation info extension data", extension.extensiondata, renegotiationinfo));
            if (renegotiationinfo.renegotiatedconnection.Used() > 0)
                TLS_ALERT_RETURN_ERROR(1553, eDecodeError, "unexpected data in renegotiation info extension");
            renegotiationind = 1;
            break;
        }
        default:
            TLS_ALERT_RETURN_ERROR(1560, eUnsupportedExtension, "unsupported extension %hu in server hello", extension.extensiontype);
        }
    }
    if (ciphersuiteparams.cipher.type != ETlsCipherType::eBlock && encryptthenmac)
        TLS_ALERT_RETURN_ERROR(1566, eDecodeError, "encrypt then mac set but ciher type is %hhu not block", ciphersuiteparams.cipher.type);

    negotiatedversion = serverhello.serverversion;
    handshakeparams.entity = eClient;
    handshakeparams.keyexchange = ciphersuiteparams.keyexchange;
    handshakeparams.prfalg = ciphersuiteparams.prfalg;
    handshakeparams.verifyhashalg = ciphersuiteparams.verifyhashalg;
    handshakeparams.verifydatalen = ciphersuiteparams.verifydatalen;
    handshakeparams.cipher = ciphersuiteparams.cipher;
    handshakeparams.mac = ciphersuiteparams.mac;
    handshakeparams.compressionmethod = serverhello.compressionmethod;
    handshakeparams.encryptthenmac = encryptthenmac != 0;
    handshakeparams.extmastersecret = extmastersecret != 0;
    handshakeparams.sessionticket = sessionticket != 0;
    handshakeparams.renegotiationind = renegotiationind != 0;
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, Serialize("server random from recv", serverhello.random, handshakeparams.serverrandom));

    if (handshakeparams.keyexchange == ETlsKeyExchangeAlg::eDhAnon)
        handshakestate = eWaitingForHelloDone;
    else
        handshakestate = eWaitingForCertificate;
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::ParseServerCertificate(const CArrayView<unsigned char const, 0> &data)
{
    if (handshakeparams.entity != eClient || handshakestate != eWaitingForCertificate)
        TLS_ALERT_RETURN_ERROR(1607, eUnexpectedMessage, "received certificate message with handshake %s", HandshakeStateString(handshakestate));

    STlsCertificate message;
    TLS_ALERT_RETURN_ON_ERROR(eDecodeError, Deserialize("server certificate", data, message));
    if (message.certificatelist.Used() < 1 || message.certificatelist[0].data.Used() != sizeof(expectcertificate)
        || CMemory::Compare(message.certificatelist[0].data.Get(), expectcertificate, sizeof(expectcertificate)) != 0)
        TLS_ALERT_RETURN_ERROR(1620, eUnsupportedCertificate, "received unexpected certificate from server");

    if (handshakeparams.keyexchange == ETlsKeyExchangeAlg::eDheDss || handshakeparams.keyexchange == ETlsKeyExchangeAlg::eDheRsa
        || handshakeparams.keyexchange == ETlsKeyExchangeAlg::eDhAnon)
        handshakestate = eWaitingForKeyExchange;
    else
        handshakestate = eWaitingForHelloDone;
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::ParseServerKeyExchange(const CArrayView<unsigned char const, 0> &data)
{
    if (handshakeparams.entity != eClient || handshakestate != eWaitingForKeyExchange)
        TLS_ALERT_RETURN_ERROR(1641, eUnexpectedMessage, "received server key exchange message with handshake %s", HandshakeStateString(handshakestate));
    TLS_ALERT_RETURN_ERROR(1644, eInternalError, "received server key exchange but it is not supported");
}
}

namespace NRadEngine {
int CTlsCodec::ParseCertificateRequest(const CArrayView<unsigned char const, 0> &data)
{
    if (handshakeparams.entity != eClient || handshakestate != eWaitingForHelloDone)
        TLS_ALERT_RETURN_ERROR(1654, eUnexpectedMessage, "received certificate request message with handshake %s", HandshakeStateString(handshakestate));
    STlsCertificateRequest message;
    TLS_ALERT_RETURN_ON_ERROR(eDecodeError, Deserialize("certificate request", data, message));
    handshakeparams.clientcertreq = 1;
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::ParseServerHelloDone(const CArrayView<unsigned char const, 0> &data)
{
    if (handshakeparams.entity != eClient || handshakestate != eWaitingForHelloDone)
        TLS_ALERT_RETURN_ERROR(1674, eUnexpectedMessage, "received server hello done message with handshake %s", HandshakeStateString(handshakestate));
    STlsServerHelloDone message;
    TLS_ALERT_RETURN_ON_ERROR(eDecodeError, Deserialize("server hello done", data, message));
    RAD_RETURN_ON_ERROR(SendHandshakeClientFinished());
    if (handshakeparams.sessionticket)
        handshakestate = eWaitingForNewSessionTicket;
    else
        handshakestate = eWaitingForChangeCipherSpec;
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::ParseClientCertificate(const CArrayView<unsigned char const, 0> &data)
{
    if (handshakestate != eWaitingForCertificate)
        TLS_ALERT_RETURN_ERROR(1699, eUnexpectedMessage, "received certificate message with handshake %s", HandshakeStateString(handshakestate));

    STlsCertificate message;
    TLS_ALERT_RETURN_ON_ERROR(eDecodeError, Deserialize("client certificate", data, message));
    if (message.certificatelist.Used() < 1 || message.certificatelist[0].data.Used() != sizeof(expectcertificate)
        || CMemory::Compare(message.certificatelist[0].data.Get(), expectcertificate, sizeof(expectcertificate)) != 0)
        TLS_ALERT_RETURN_ERROR(1712, eUnsupportedCertificate, "received unexpected certificate from client");

    handshakestate = eWaitingForKeyExchange;
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::ParseClientKeyExchange(const CArrayView<unsigned char const, 0> &data)
{
    if (handshakeparams.entity != eServer || handshakestate != eWaitingForKeyExchange)
        TLS_ALERT_RETURN_ERROR(1728, eUnexpectedMessage, "received client key exchange message with handshake %s", HandshakeStateString(handshakestate));

    switch (handshakeparams.keyexchange) {
    case ETlsKeyExchangeAlg::eRsa: {
        STlsEncryptedPreMasterSecret message;
        TLS_ALERT_RETURN_ON_ERROR(eDecodeError, Deserialize("client key exchange", data, message));
        TLS_ALERT_RETURN_ERROR(1740, eInternalError, "client key exchange decryption is not implemented");
    }
    case ETlsKeyExchangeAlg::eDheDss:
    case ETlsKeyExchangeAlg::eDheRsa:
    case ETlsKeyExchangeAlg::eDhAnon:
    case ETlsKeyExchangeAlg::eDhDss:
    case ETlsKeyExchangeAlg::eDhRsa:
        TLS_ALERT_RETURN_ERROR(1747, eInternalError, "duffie-hillman key exchange is not supported");
    default:
        TLS_ALERT_RETURN_ERROR(1750, eInternalError, "unknown algorithm %hhu for client key exchange", handshakeparams.keyexchange);
    }
}
}

namespace NRadEngine {
int CTlsCodec::ParseCertificateVerify(const CArrayView<unsigned char const, 0> &data)
{
    if (handshakeparams.entity != eServer || handshakestate != eWaitingForChangeCipherSpec)
        TLS_ALERT_RETURN_ERROR(1761, eUnexpectedMessage, "received certificate verify message with handshake %s", HandshakeStateString(handshakestate));
    TLS_ALERT_RETURN_ERROR(1764, eInternalError, "client certificate verification is not implemented");
}
}

namespace NRadEngine {
int CTlsCodec::ParseNewSessionTicket(const CArrayView<unsigned char const, 0> &data)
{
    if (handshakeparams.entity != eClient || handshakestate != eWaitingForNewSessionTicket)
        TLS_ALERT_RETURN_ERROR(1774, eUnexpectedMessage, "received waiting for new session ticket message with handshake %s", HandshakeStateString(handshakestate));
    STlsNewSessionTicket message;
    TLS_ALERT_RETURN_ON_ERROR(eDecodeError, Deserialize("new session ticket", data, message));
    TLS_ALERT_RETURN_ERROR(1787, eInternalError, "received session ticket but it is not implemented");
}
}

namespace NRadEngine {
int CTlsCodec::ParseFinished(const CArrayView<unsigned char const, 0> &message)
{
    if (handshakestate != eWaitingForFinished)
        TLS_ALERT_RETURN_ERROR(1797, eUnexpectedMessage, "received finished message with handshake %s", HandshakeStateString(handshakestate));

    STlsFinished finished(handshakeparams.verifydatalen);
    TLS_ALERT_RETURN_ON_ERROR(eDecodeError, Deserialize("finished", message, finished));
    CFixedArray<unsigned char, 32> handshakehash;
    TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::HashSha256(handshakecache.Get(), handshakecache.Used(), handshakehash.Get(), handshakehash.Used()));

    CTempArray<unsigned char, 0> verifydata(handshakeparams.verifydatalen);
    const char *finishedlabelstr;
    switch (handshakeparams.entity) {
    case eClient:
        finishedlabelstr = "server finished";
        break;
    case eServer:
        finishedlabelstr = "client finished";
        break;
    default:
        TLS_ALERT_RETURN_ERROR(1823, eInternalError, "invalid handshake connection end %hhu", handshakeparams.entity);
    }
    const unsigned __int64 finishedlabellen = CSysString::Length(finishedlabelstr);
    switch (handshakeparams.prfalg) {
    case ETlsPrfAlg::eTlsPrfSha256:
        TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::HmacTlsPrf(NRadCrypt::eHmacSha256, verifydata.Get(), verifydata.Used(),
            handshakeparams.mastersecret.Get(), handshakeparams.mastersecret.Size(), finishedlabelstr, finishedlabellen, handshakehash.Get(), handshakehash.Used()));
        break;
    default:
        TLS_ALERT_RETURN_ERROR(1842, eInternalError, "unknown prf algorithm %hhu selected in finished", handshakeparams.prfalg);
    }

    if (CMemory::Compare(finished.verifydata.Get(), verifydata.Get(), verifydata.Used()) != 0) {
        switch (handshakeparams.entity) {
        case eClient:
            TLS_ALERT_RETURN_ERROR(1851, eDecodeError, "verification data mismatch for server finished");
            break;
        case eServer:
            TLS_ALERT_RETURN_ERROR(1854, eDecodeError, "verification data mismatch for client finished");
            break;
        default:
            TLS_ALERT_RETURN_ERROR(1858, eInternalError, "invalid handshake connection end %hhu", handshakeparams.entity);
        }
    }

    connectionstate = eReady;
    switch (handshakeparams.entity) {
    case eClient:
        handshakestate = eWaitingForHelloRequest;
        break;
    case eServer:
        RAD_RETURN_ON_ERROR(SendHandshakeServerFinished());
        handshakestate = eWaitingForHello;
        break;
    default:
        TLS_ALERT_RETURN_ERROR(1874, eInternalError, "invalid handshake connection end %hhu", handshakeparams.entity);
    }
    handshakeparams = STlsHandshakeParams();
    pendingkeyblock.Reset();
    handshakecache.Reset();
    RAD_RETURN_ON_ERROR(recvfn(CArrayView<unsigned char, 0>()));
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::TriggerClientHandshakeStart(char *data, unsigned __int64 &size)
{
    connectionstate = eNegotiating;
    RAD_RETURN_ON_ERROR(SendHandshakeClientHello());
    handshakedefragmenter.QueueReceive({this, &CTlsCodec::DeserializeHandshakeHeader}, 4);
    handshakestate = eWaitingForHello;
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::DeserializeHandshakeHeader(char *data, unsigned __int64 &size)
{
    TLS_ALERT_RETURN_ON_ERROR(eDecodeError, Deserialize("handshake header", CArrayView<unsigned char const, 0>(data, size), handshakeheader));
    if (handshakeheader.length > handshakedefragmenter.Capacity())
        TLS_ALERT_RETURN_ERROR(1931, eInternalError, "handshake message of length %tu exceeds allocation of %tu", handshakeheader.length, (unsigned __int64)0x4800);
    handshakedefragmenter.QueueReceive({this, &CTlsCodec::ParseHandshakeMessage}, handshakeheader.length);
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::ParseHandshakeMessage(char *data, unsigned __int64 &size)
{
    RAD_ASSERT(size == handshakeheader.length);
    RAD_ASSERT(connectionstate == eNegotiating);

    const CArrayView<unsigned char const, 0> message(data, size);
    if (handshakeheader.msgtype != eHelloRequest && handshakeheader.msgtype != eFinished) {
        handshakecache.Reserve(message.Used() + 4);
        if (!handshakecache.Get())
            TLS_ALERT_RETURN_ERROR(1957, eInternalError, "failed to expand handshake cache to %tu bytes", handshakecache.Size());
        CMemStream stream;
        stream.SetReadWriteMemory(handshakecache.GetString() + handshakecache.Used(), message.Used() + 4);
        CTlsStreamInspectorWrite inspector(stream);
        TLS_ALERT_RETURN_ON_ERROR(eInternalError, Inspect(inspector, handshakeheader, RAD_SYM("handshakeheader")));
        TLS_ALERT_RETURN_ON_ERROR(eInternalError, inspector.InspectTlsFixedArray(message, RAD_SYM("message")));
        handshakecache.SetUsed(handshakecache.Used() + stream.GetPos(), 0);
    }

    switch (handshakeheader.msgtype) {
    case eHelloRequest:
        RAD_RETURN_ON_ERROR(ParseHelloRequest(message));
        break;
    case eClientHello:
        RAD_RETURN_ON_ERROR(ParseClientHello(message));
        break;
    case eServerHello:
        RAD_RETURN_ON_ERROR(ParseServerHello(message));
        break;
    case eCertificate:
        switch (handshakeparams.entity) {
        case eClient:
            RAD_RETURN_ON_ERROR(ParseServerCertificate(message));
            break;
        case eServer:
            RAD_RETURN_ON_ERROR(ParseClientCertificate(message));
            break;
        default:
            TLS_ALERT_RETURN_ERROR(1991, eInternalError, "invalid handshake connection end %hhu", handshakeparams.entity);
        }
        break;
    case eServerKeyExchange:
        RAD_RETURN_ON_ERROR(ParseServerKeyExchange(message));
        break;
    case eCertificateRequest:
        RAD_RETURN_ON_ERROR(ParseCertificateRequest(message));
        break;
    case eServerHelloDone:
        RAD_RETURN_ON_ERROR(ParseServerHelloDone(message));
        break;
    case eCertificateVerify:
        RAD_RETURN_ON_ERROR(ParseCertificateVerify(message));
        break;
    case eClientKeyExchange:
        RAD_RETURN_ON_ERROR(ParseClientKeyExchange(message));
        break;
    case eNewSessionTicket:
        RAD_RETURN_ON_ERROR(ParseNewSessionTicket(message));
        break;
    case eFinished:
        RAD_RETURN_ON_ERROR(ParseFinished(message));
        break;
    default:
        TLS_ALERT_RETURN_ERROR(2019, eUnexpectedMessage, "unknown type %hhu in handshake message header", handshakeheader.msgtype);
    }
    handshakedefragmenter.QueueReceive({this, &CTlsCodec::DeserializeHandshakeHeader}, 4);
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::DeserializeRecordHeader(char *data, unsigned __int64 &size)
{
    TLS_ALERT_RETURN_ON_ERROR(eDecodeError, Deserialize("record header", CArrayView<unsigned char const, 0>(data, size), recordheader));
    if (recordheader.version < negotiatedversion || recordheader.version > kTlsRequiredProtocolVersion)
        TLS_ALERT_RETURN_ERROR(2050, eProtocolVersion, "record header version %hhu.%hhu with negotiated version %hhu.%hhu (connection %s, handshake %s)",
                               recordheader.version.major, recordheader.version.minor, negotiatedversion.major, negotiatedversion.minor,
                               ConnectionStateString(connectionstate), HandshakeStateString(handshakestate));
    if (recordheader.length > recorddefragmenter.Capacity())
        TLS_ALERT_RETURN_ERROR(2056, eRecordOverflow, "ciphertext record overflow with length %tu", recordheader.length);
    recorddefragmenter.QueueReceive({this, &CTlsCodec::ParseRecordMessage}, recordheader.length);
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::ParseRecordMessage(char *data, unsigned __int64 &size)
{
    const CArrayView<unsigned char, 0> message(data, size);
    CArrayView<unsigned char, 0> compressedbuffer;
    switch (recvparams.ciphertype) {
    case ETlsCipherType::eNull:
        compressedbuffer = message;
        break;
    case ETlsCipherType::eStream:
        TLS_ALERT_RETURN_ERROR(2081, eInternalError, "stream cipher type is not implemented for recv");
    case ETlsCipherType::eBlock: {
        const unsigned __int64 ivsize = NRadCrypt::SymCryptBlockLen(recvparams.cipherhandle);
        const unsigned __int64 hmacsize = NRadCrypt::HmacDigestSize(recvparams.hmachandle);
        if (recordheader.length % ivsize != 0)
            TLS_ALERT_RETURN_ERROR(2091, eDecodeError, "ciphertext length %hu was not a multiple of block size %tu", recordheader.length, ivsize);
        if (recordheader.length < hmacsize + ivsize * 2)
            TLS_ALERT_RETURN_ERROR(2096, eDecodeError, "ciphertext length %hu too small for block size %tu and hmac size %tu", recordheader.length, ivsize, hmacsize);

        if (recvparams.encryptthenmac) {
            const unsigned __int64 contentsize = recordheader.length - (ivsize + hmacsize);
            STlsRecordHmacHeader hmacheader(recvparams.seqnum, recordheader.type, negotiatedversion, (unsigned short)(ivsize + contentsize));
            CFixedArray<unsigned char, 13> hmacheaderbuf;
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, Serialize("record header for recv hmac", hmacheader, hmacheaderbuf));
            CTempArray<unsigned char, 0> expectedhmac(hmacsize);
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::UpdateHmac(recvparams.hmachandle, hmacheaderbuf.Get(), hmacheaderbuf.Used()));
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::UpdateHmac(recvparams.hmachandle, message.Get(), hmacheader.recordheader.length));
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::FinishHmac(recvparams.hmachandle, expectedhmac.Get(), expectedhmac.Used()));
            const unsigned char *receivedhmac = message.Get() + hmacheader.recordheader.length;
            if (CMemory::Compare(expectedhmac.Get(), receivedhmac, hmacsize) != 0) {
                CTempArray<char, 0> expectedhmacstr(hmacsize * 2 + 1);
                CSysString::DataToHex(expectedhmac.GetString(), hmacsize, expectedhmacstr.Get(), expectedhmacstr.Size());
                CTempArray<char, 0> receivedhmacstr(hmacsize * 2 + 1);
                CSysString::DataToHex(reinterpret_cast<const char *>(receivedhmac), hmacsize, receivedhmacstr.Get(), receivedhmacstr.Size());
                TLS_ALERT_RETURN_ERROR(2155, eBadRecordMac, "received encrypt then mac message with bad record mac\nexpected: %s\nreceived: %s", expectedhmacstr.Get(), receivedhmacstr.Get());
            }

            unsigned char *contentptr = message.Get() + ivsize;
            unsigned __int64 decryptsize = contentsize;
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::SymDecrypt(recvparams.cipherhandle, contentptr, contentsize, contentptr, decryptsize, message.Get(), ivsize));
            const unsigned char padval = (contentptr + decryptsize)[-1];
            if (padval >= decryptsize)
                TLS_ALERT_RETURN_ERROR(2176, eDecryptError, "invalid padding value %hhu with %tu bytes of content", padval, decryptsize);
            unsigned char *contentend = contentptr + decryptsize - padval - 1;
            for (unsigned char padi = 0; padi < padval; ++padi) {
                if (contentend[padi] != padval)
                    TLS_ALERT_RETURN_ERROR(2186, eDecryptError, "padding byte %hhu value %hhu expected %hhu", padi, contentend[padi], padval);
            }
            compressedbuffer = CArrayView<unsigned char, 0>(contentptr, contentend - contentptr);
        } else {
            unsigned char *contentptr = message.Get() + ivsize;
            const unsigned __int64 encryptedsize = recordheader.length - ivsize;
            unsigned __int64 decryptsize = encryptedsize;
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::SymDecrypt(recvparams.cipherhandle, contentptr, encryptedsize, contentptr, decryptsize, message.Get(), ivsize));
            const unsigned char padval = (contentptr + decryptsize)[-1];
            if (padval >= decryptsize)
                TLS_ALERT_RETURN_ERROR(2212, eDecryptError, "invalid padding value %hhu with %tu bytes of content", padval, decryptsize);
            unsigned char *contentend = contentptr + decryptsize - padval - 1;
            for (unsigned char padi = 0; padi < padval; ++padi) {
                if (contentend[padi] != padval)
                    TLS_ALERT_RETURN_ERROR(2222, eDecryptError, "padding byte %hhu value %hhu expected %hhu", padi, contentend[padi], padval);
            }

            const unsigned __int64 contentsize = contentend - contentptr - hmacsize;
            STlsRecordHmacHeader hmacheader(recvparams.seqnum, recordheader.type, negotiatedversion, (unsigned short)contentsize);
            CFixedArray<unsigned char, 13> hmacheaderbuf;
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, Serialize("record header for recv hmac", hmacheader, hmacheaderbuf));
            CTempArray<unsigned char, 0> expectedhmac(hmacsize);
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::UpdateHmac(recvparams.hmachandle, hmacheaderbuf.Get(), hmacheaderbuf.Used()));
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::UpdateHmac(recvparams.hmachandle, contentptr, hmacheader.recordheader.length));
            TLS_ALERT_RETURN_ON_ERROR(eInternalError, NRadCrypt::FinishHmac(recvparams.hmachandle, expectedhmac.Get(), expectedhmac.Used()));
            const unsigned char *receivedhmac = contentptr + hmacheader.recordheader.length;
            if (CMemory::Compare(expectedhmac.Get(), receivedhmac, hmacsize) != 0) {
                CTempArray<char, 0> expectedhmacstr(hmacsize * 2 + 1);
                CSysString::DataToHex(expectedhmac.GetString(), hmacsize, expectedhmacstr.Get(), expectedhmacstr.Size());
                CTempArray<char, 0> receivedhmacstr(hmacsize * 2 + 1);
                CSysString::DataToHex(reinterpret_cast<const char *>(receivedhmac), hmacsize, receivedhmacstr.Get(), receivedhmacstr.Size());
                TLS_ALERT_RETURN_ERROR(2280, eBadRecordMac, "received mac then encrypt message with bad record mac\nexpected: %s\nreceived: %s", expectedhmacstr.Get(), receivedhmacstr.Get());
            }
            compressedbuffer = CArrayView<unsigned char, 0>(contentptr, contentsize);
        }
        break;
    }
    case ETlsCipherType::eAead:
        TLS_ALERT_RETURN_ERROR(2289, eInternalError, "aead cipher type is not implemented for recv");
    default:
        TLS_ALERT_RETURN_ERROR(2291, eInternalError, "unknown cipher type %hhu for recv", recvparams.ciphertype);
    }
    if (compressedbuffer.UsedSize() > 0x4400)
        TLS_ALERT_RETURN_ERROR(2298, eRecordOverflow, "compressed record overflow with length %tu", compressedbuffer.UsedSize());

    CArrayView<unsigned char, 0> plaintextbuffer;
    switch (recvparams.compressionmethod) {
    case ETlsCompressionMethod::eNull:
        plaintextbuffer = compressedbuffer;
        break;
    default:
        TLS_ALERT_RETURN_ERROR(2308, eInternalError, "unknown compression method %hhu for recv", recvparams.compressionmethod);
    }
    if (plaintextbuffer.UsedSize() > 0x4000)
        TLS_ALERT_RETURN_ERROR(2315, eRecordOverflow, "plaintext record overflow with length %tu", plaintextbuffer.Used());

    ++recvparams.seqnum;
    switch (recordheader.type) {
    case ETlsContentType::eAlert:
        RAD_RETURN_ON_ERROR(ParseAlertMessage(plaintextbuffer));
        break;
    case ETlsContentType::eChangeCipherSpec:
        RAD_RETURN_ON_ERROR(ParseChangeCipherSpecMessage(plaintextbuffer));
        break;
    case ETlsContentType::eHandshake:
        RAD_RETURN_ON_ERROR(handshakedefragmenter.DefragmentExternal(plaintextbuffer));
        break;
    case ETlsContentType::eApplicationData:
        TLS_ALERT_RETURN_ON_ERROR(eInternalError, recvfn(plaintextbuffer));
        break;
    default:
        TLS_ALERT_RETURN_ERROR(2336, eDecodeError, "unknown content type %hhu in plaintext header", recordheader.type);
    }
    recorddefragmenter.QueueReceive({this, &CTlsCodec::DeserializeRecordHeader}, 5);
    return 0;
}
}

namespace NRadEngine {
CTlsCodec::CTlsCodec(const CDelegate<int, const CArrayView<unsigned char const, 0> &> &send, const CDelegate<int, const CArrayView<unsigned char, 0> &> &recv)
    : connectionstate(eNotInitialized)
    , negotiatedversion(kTlsInitialProtocolVersion)
    , handshakestate(eWaitingForHelloRequest)
    , handshakecache(CMemParmsT<unsigned __int64>(0, 0x400, CMemoryContext::CurrentPtr()))
    , sendfn(send)
    , recvfn(recv)
{
}
}

namespace NRadEngine {
int CTlsCodec::InitializeClient()
{
    if (connectionstate != eNotInitialized)
        TLS_ALERT_RETURN_ERROR(2379, eInternalError, "codec already initialized");
    RAD_RETURN_ON_ERROR(handshakedefragmenter.Initialize(0x4800, CMemoryContext::CurrentPtr()));
    RAD_RETURN_ON_ERROR(recorddefragmenter.Initialize(0x4800, CMemoryContext::CurrentPtr()));
    connectionstate = eWaiting;
    handshakedefragmenter.QueueReceive({this, &CTlsCodec::TriggerClientHandshakeStart}, 0);
    recorddefragmenter.QueueReceive({this, &CTlsCodec::DeserializeRecordHeader}, 5);
    handshakestate = eWaitingForHelloRequest;
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::StartClientHandshake()
{
    if (connectionstate == eNotInitialized)
        return CErrMsg::CreateAndAddError(TLS_SRC, 2434, RAD_SYM("RAD:CODE ERROR"), "codec not initialized");
    if (connectionstate != eWaiting)
        TLS_ALERT_RETURN_ERROR(2436, eInternalError, "codec already started");
    RAD_RETURN_ON_ERROR(handshakedefragmenter.DefragmentExternal(CArrayView<unsigned char, 0>()));
    return 0;
}
}

namespace NRadEngine {
int CTlsCodec::Send(const CArrayView<unsigned char const, 0> &data)
{
    switch (connectionstate) {
    case eNotInitialized:
        return sendfn(data);
    case eWaiting:
        return CErrMsg::CreateAndAddError(TLS_SRC, 2453, RAD_SYM("RAD:CODE ERROR"), "codec not started");
    case eNegotiating:
        TLS_ALERT_RETURN_ERROR(2455, eInternalError, "codec handshake not complete");
    case eReady:
        if (data.Used() > 0)
            RAD_RETURN_ON_ERROR(Send(ETlsContentType::eApplicationData, data));
        return 0;
    case eFatalError:
        return CErrMsg::CreateAndAddError(TLS_SRC, 2461, RAD_SYM("RAD:CODE ERROR"), "codec has failed");
    default:
        return CErrMsg::CreateAndAddError(TLS_SRC, 2463, RAD_SYM("RAD:CODE ERROR"), "invalid connection state");
    }
}
}
