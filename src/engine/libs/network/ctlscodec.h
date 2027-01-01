#pragma once

#include "engine/libs/containers/cdelegate.h"
#include "engine/libs/containers/cheaparray.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/crypt/crypttypes.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/network/cnetstreamdefragmenter.h"
#include "engine/libs/network/tls.h"
#include <stddef.h>
namespace NRadEngine { struct STlsHandshakeParams; }
namespace NRadEngine { template <class T0, __int64 N1> class CArrayView; }
namespace NRadEngine { enum ETlsConnectionEnd : unsigned char; }
namespace NRadEngine { enum ETlsAlertLevel : unsigned char; }
namespace NRadEngine { enum ETlsAlertDescription : unsigned char; }
namespace NRadEngine { enum ETlsHandshakeType : unsigned char; }
namespace NRadEngine {
class CTlsCodec {
public:
    enum EConnectionState : unsigned __int64 { eNotInitialized = 0, eWaiting = 1, eNegotiating = 2, eReady = 3, eFatalError = 4 };
    enum EHandshakeState : unsigned __int64 { eWaitingForHelloRequest = 0, eWaitingForHello = 1, eWaitingForCertificate = 2, eWaitingForKeyExchange = 3, eWaitingForHelloDone = 4, eWaitingForCertificateVerify = 5, eWaitingForChangeCipherSpec = 6, eWaitingForFinished = 7, eWaitingForNewSessionTicket = 8 };
    struct SConnectionState;
    struct SConnectionState {
    public:
        ::NRadEngine::SPad<2> pad;
        ::NRadEngine::ETlsCipherType ciphertype;
        ::NRadEngine::ETlsCompressionMethod compressionmethod;
        unsigned int encryptthenmac;
        unsigned __int64 seqnum;
        ::NRadEngine::NRadCrypt::THmacHandle hmachandle;
        void *cipherhandle;
        SConnectionState();
        ~SConnectionState();
        int Reset(const ::NRadEngine::STlsHandshakeParams &, const ::NRadEngine::CArrayView<unsigned char,0> &, ::NRadEngine::ETlsConnectionEnd);
    };
    ::NRadEngine::CTlsCodec::EConnectionState connectionstate;
    ::NRadEngine::CHeapArray<unsigned char,0> usecertificate;
    ::NRadEngine::STlsProtocolVersion negotiatedversion;
    ::NRadEngine::SPad<6> pad1;
    ::NRadEngine::CTlsCodec::SConnectionState sendparams;
    ::NRadEngine::CTlsCodec::SConnectionState recvparams;
    ::NRadEngine::CTlsCodec::EHandshakeState handshakestate;
    ::NRadEngine::STlsHandshakeParams handshakeparams;
    ::NRadEngine::CHeapArray<unsigned char,0> pendingkeyblock;
    ::NRadEngine::CTable<unsigned char> handshakecache;
    ::NRadEngine::STlsHandshakeHeader handshakeheader;
    ::NRadEngine::SPad<4> pad2;
    ::NRadEngine::CNetStreamDefragmenter handshakedefragmenter;
    ::NRadEngine::STlsRecordHeader recordheader;
    ::NRadEngine::CNetStreamDefragmenter recorddefragmenter;
    ::NRadEngine::CDelegate<int,::NRadEngine::CArrayView<unsigned char const,0>const&> sendfn;
    ::NRadEngine::CDelegate<int,::NRadEngine::CArrayView<unsigned char,0>const&> recvfn;
protected:
    static const char * ConnectionStateString(::NRadEngine::CTlsCodec::EConnectionState);
    static const char * HandshakeStateString(::NRadEngine::CTlsCodec::EHandshakeState);
    int SendFragment(::NRadEngine::ETlsContentType, const ::NRadEngine::CArrayView<unsigned char const,0> &);
public:
    int Send(const ::NRadEngine::CArrayView<unsigned char const,0> &);
protected:
    int Send(::NRadEngine::ETlsContentType, const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int SendChangeCipherSpec();
    int SendAlert(::NRadEngine::ETlsAlertLevel, ::NRadEngine::ETlsAlertDescription);
    int SendHandshakeClientHello();
    int SendHandshakeServerHello();
    int SendHandshakeClientFinished();
    int SendHandshakeServerFinished();
    int ParseChangeCipherSpecMessage(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int ParseAlertMessage(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int ParseHelloRequest(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int ParseClientHello(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int ParseServerHello(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int ParseServerCertificate(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int ParseServerKeyExchange(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int ParseCertificateRequest(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int ParseServerHelloDone(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int ParseClientCertificate(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int ParseClientKeyExchange(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int ParseCertificateVerify(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int ParseNewSessionTicket(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int ParseFinished(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int TriggerClientHandshakeStart(char *, unsigned __int64 &);
    int DeserializeHandshakeHeader(char *, unsigned __int64 &);
    int ParseHandshakeMessage(char *, unsigned __int64 &);
    int DeserializeRecordHeader(char *, unsigned __int64 &);
    int ParseRecordMessage(char *, unsigned __int64 &);
public:
    CTlsCodec(const ::NRadEngine::CDelegate<int,::NRadEngine::CArrayView<unsigned char const,0>const&> &, const ::NRadEngine::CDelegate<int,::NRadEngine::CArrayView<unsigned char,0>const&> &);
    void UseCertificate(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int InitializeClient();
    int InitializeServer();
    int StartClientHandshake();
    char *DecodeAlloc(unsigned __int64 &);
    int DecodeCommit(unsigned __int64);
    int DecodeExternal(const ::NRadEngine::CArrayView<unsigned char,0> &);
    unsigned int Initialized() const;
    unsigned int HandshakeComplete() const;
protected:
    template <class T0> int SendHandshake(::NRadEngine::ETlsHandshakeType, T0 &);
};
}
static_assert(sizeof(::NRadEngine::CTlsCodec) == 560, "sizeof NRadEngine::CTlsCodec");
static_assert(offsetof(::NRadEngine::CTlsCodec, connectionstate) == 0, "offsetof NRadEngine::CTlsCodec::connectionstate");
static_assert(offsetof(::NRadEngine::CTlsCodec, usecertificate) == 8, "offsetof NRadEngine::CTlsCodec::usecertificate");
static_assert(offsetof(::NRadEngine::CTlsCodec, negotiatedversion) == 32, "offsetof NRadEngine::CTlsCodec::negotiatedversion");
static_assert(offsetof(::NRadEngine::CTlsCodec, pad1) == 34, "offsetof NRadEngine::CTlsCodec::pad1");
static_assert(offsetof(::NRadEngine::CTlsCodec, sendparams) == 40, "offsetof NRadEngine::CTlsCodec::sendparams");
static_assert(offsetof(::NRadEngine::CTlsCodec, recvparams) == 72, "offsetof NRadEngine::CTlsCodec::recvparams");
static_assert(offsetof(::NRadEngine::CTlsCodec, handshakestate) == 104, "offsetof NRadEngine::CTlsCodec::handshakestate");
static_assert(offsetof(::NRadEngine::CTlsCodec, handshakeparams) == 112, "offsetof NRadEngine::CTlsCodec::handshakeparams");
static_assert(offsetof(::NRadEngine::CTlsCodec, pendingkeyblock) == 240, "offsetof NRadEngine::CTlsCodec::pendingkeyblock");
static_assert(offsetof(::NRadEngine::CTlsCodec, handshakecache) == 264, "offsetof NRadEngine::CTlsCodec::handshakecache");
static_assert(offsetof(::NRadEngine::CTlsCodec, handshakeheader) == 320, "offsetof NRadEngine::CTlsCodec::handshakeheader");
static_assert(offsetof(::NRadEngine::CTlsCodec, pad2) == 324, "offsetof NRadEngine::CTlsCodec::pad2");
static_assert(offsetof(::NRadEngine::CTlsCodec, handshakedefragmenter) == 328, "offsetof NRadEngine::CTlsCodec::handshakedefragmenter");
static_assert(offsetof(::NRadEngine::CTlsCodec, recordheader) == 408, "offsetof NRadEngine::CTlsCodec::recordheader");
static_assert(offsetof(::NRadEngine::CTlsCodec, recorddefragmenter) == 416, "offsetof NRadEngine::CTlsCodec::recorddefragmenter");
static_assert(offsetof(::NRadEngine::CTlsCodec, sendfn) == 496, "offsetof NRadEngine::CTlsCodec::sendfn");
static_assert(offsetof(::NRadEngine::CTlsCodec, recvfn) == 528, "offsetof NRadEngine::CTlsCodec::recvfn");
static_assert(sizeof(::NRadEngine::CTlsCodec::SConnectionState) == 32, "sizeof NRadEngine::CTlsCodec::SConnectionState");
static_assert(offsetof(::NRadEngine::CTlsCodec::SConnectionState, pad) == 0, "offsetof NRadEngine::CTlsCodec::SConnectionState::pad");
static_assert(offsetof(::NRadEngine::CTlsCodec::SConnectionState, ciphertype) == 2, "offsetof NRadEngine::CTlsCodec::SConnectionState::ciphertype");
static_assert(offsetof(::NRadEngine::CTlsCodec::SConnectionState, compressionmethod) == 3, "offsetof NRadEngine::CTlsCodec::SConnectionState::compressionmethod");
static_assert(offsetof(::NRadEngine::CTlsCodec::SConnectionState, encryptthenmac) == 4, "offsetof NRadEngine::CTlsCodec::SConnectionState::encryptthenmac");
static_assert(offsetof(::NRadEngine::CTlsCodec::SConnectionState, seqnum) == 8, "offsetof NRadEngine::CTlsCodec::SConnectionState::seqnum");
static_assert(offsetof(::NRadEngine::CTlsCodec::SConnectionState, hmachandle) == 16, "offsetof NRadEngine::CTlsCodec::SConnectionState::hmachandle");
static_assert(offsetof(::NRadEngine::CTlsCodec::SConnectionState, cipherhandle) == 24, "offsetof NRadEngine::CTlsCodec::SConnectionState::cipherhandle");

namespace NRadEngine {
inline CTlsCodec::SConnectionState::SConnectionState()
    : ciphertype(ETlsCipherType::eNull), compressionmethod(ETlsCompressionMethod::eNull), encryptthenmac(0), seqnum(0), hmachandle(), cipherhandle(0) {}
inline unsigned int CTlsCodec::HandshakeComplete() const { return connectionstate == eReady; }
}

namespace NRadEngine {
inline char *CTlsCodec::DecodeAlloc(unsigned __int64 &size) { return recorddefragmenter.DefragmentAlloc(size); }
inline int CTlsCodec::DecodeCommit(unsigned __int64 size) { return recorddefragmenter.DefragmentCommit(size); }
}

inline unsigned int NRadEngine::CTlsCodec::Initialized() const { return connectionstate != eNotInitialized; }
