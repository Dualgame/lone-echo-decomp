#pragma once

#include "engine/libs/containers/cdelegate.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/chashtable.h"
#include "engine/libs/containers/cstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/network/cnetstreamdefragmenter.h"
#include "engine/libs/network/curicontainer.h"
#include <stddef.h>
namespace NRadEngine { template <class T0, __int64 N1> class CFixedArray; }
namespace NRadEngine { template <class T0, __int64 N1> class CArrayView; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CUriContainer; }
namespace NRadEngine { class CString; }
typedef ::NRadEngine::CFixedArray<unsigned char,16> NRadEngine_CFixedArray_unsigned_char_16;
namespace NRadEngine {
template <> class CFixedArray<unsigned char,16> {
public:
    unsigned char entries[16];
    operator ::NRadEngine::CArrayView<unsigned char,16>();
    operator ::NRadEngine::CArrayView<unsigned char const,16>() const;
    operator ::NRadEngine::CArrayView<unsigned char,0>();
    operator ::NRadEngine::CArrayView<unsigned char const,0>() const;
    unsigned int operator==(const ::NRadEngine::CFixedArray<unsigned char,16> &) const;
    unsigned int operator!=(const ::NRadEngine::CFixedArray<unsigned char,16> &) const;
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
static_assert(sizeof(::NRadEngine_CFixedArray_unsigned_char_16) == 16, "sizeof NRadEngine_CFixedArray_unsigned_char_16");
static_assert(offsetof(::NRadEngine_CFixedArray_unsigned_char_16, entries) == 0, "offsetof NRadEngine_CFixedArray_unsigned_char_16::entries");
namespace NRadEngine {
class CWebSocketCodec {
public:
    enum EConnectionState : unsigned __int64 { eNotInitialized = 0, eWaiting = 1, eNegotiating = 2, eReady = 3 };
    enum EConnectionMode : unsigned __int64 { eServer = 0, eClient = 1 };
    enum EOpcode : unsigned char { eContinuation = 0, eText = 1, eBinary = 2, eClose = 8, ePing = 9, ePong = 10 };
    ::NRadEngine::CWebSocketCodec::EConnectionState connectionstate;
    ::NRadEngine::CWebSocketCodec::EConnectionMode connectionmode;
    ::NRadEngine::CFixedArray<unsigned char,16> nonce;
    ::NRadEngine::CUriContainer uri;
    ::NRadEngine::CHashTable<::NRadEngine::CString,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > headerfields;
    ::NRadEngine::CSymbol64 partialheaderkey;
    unsigned char recvfin : 1;
    unsigned char recvmask : 1;
    unsigned char unused : 6;
    unsigned char recvpayloadlen;
    ::NRadEngine::CWebSocketCodec::EOpcode recvopcode;
    unsigned char recvmaskoffs;
    unsigned int recvmaskingkey;
    unsigned __int64 messagelength;
    ::NRadEngine::CNetStreamDefragmenter messagedefragmenter;
    ::NRadEngine::CDelegate<int,::NRadEngine::CArrayView<unsigned char const,0>const&> sendfn;
    ::NRadEngine::CDelegate<int,::NRadEngine::CArrayView<unsigned char,0>const&> recvfn;
protected:
    int ComputeServerAccept(::NRadEngine::CFixedStringT<29> &);
    int SendHandshakeRequest();
    int SendHandshakeResponse();
    int ValidateHandshakeRequest();
    int ValidateHandshakeResponse();
    int HandshakeStartClientCB(char *, unsigned __int64 &);
    int HandshakeRequestCB(char *, unsigned __int64 &);
    int HandshakeResponseCB(char *, unsigned __int64 &);
    int HandshakeHeaderFieldCB(char *, unsigned __int64 &);
    int SendFrame(const char *, unsigned __int64, ::NRadEngine::CWebSocketCodec::EOpcode);
    int InitialHeaderCB(char *, unsigned __int64 &);
    int ExtendedHeaderCB(char *, unsigned __int64 &);
    int MessageBodyCB(char *, unsigned __int64 &);
public:
    static const ::NRadEngine::CSymbol64 kWebSocketHealthCheck;
    CWebSocketCodec(const ::NRadEngine::CDelegate<int,::NRadEngine::CArrayView<unsigned char const,0>const&> &, const ::NRadEngine::CDelegate<int,::NRadEngine::CArrayView<unsigned char,0>const&> &);
    int InitializeClient(const ::NRadEngine::CUriContainer &);
    int InitializeServer(const ::NRadEngine::CUriContainer &);
    int StartClientHandshake();
    char *DecodeAlloc(unsigned __int64 &);
    int DecodeCommit(unsigned __int64);
    int DecodeExternal(const CArrayView<unsigned char, 0> &encoded) { return messagedefragmenter.DefragmentExternal(encoded); }
    unsigned int Initialized() const;
    unsigned int HandshakeComplete() const;
    const ::NRadEngine::CString * HeaderValue(::NRadEngine::CSymbol64) const;
    int Send(const ::NRadEngine::CArrayView<unsigned char const,0> &);
    int Ping();
};
}
static_assert(sizeof(::NRadEngine::CWebSocketCodec) == 616, "sizeof NRadEngine::CWebSocketCodec");
static_assert(offsetof(::NRadEngine::CWebSocketCodec, connectionstate) == 0, "offsetof NRadEngine::CWebSocketCodec::connectionstate");
static_assert(offsetof(::NRadEngine::CWebSocketCodec, connectionmode) == 8, "offsetof NRadEngine::CWebSocketCodec::connectionmode");
static_assert(offsetof(::NRadEngine::CWebSocketCodec, nonce) == 16, "offsetof NRadEngine::CWebSocketCodec::nonce");
static_assert(offsetof(::NRadEngine::CWebSocketCodec, uri) == 32, "offsetof NRadEngine::CWebSocketCodec::uri");
static_assert(offsetof(::NRadEngine::CWebSocketCodec, headerfields) == 320, "offsetof NRadEngine::CWebSocketCodec::headerfields");
static_assert(offsetof(::NRadEngine::CWebSocketCodec, partialheaderkey) == 448, "offsetof NRadEngine::CWebSocketCodec::partialheaderkey");
static_assert(offsetof(::NRadEngine::CWebSocketCodec, recvpayloadlen) == 457, "offsetof NRadEngine::CWebSocketCodec::recvpayloadlen");
static_assert(offsetof(::NRadEngine::CWebSocketCodec, recvopcode) == 458, "offsetof NRadEngine::CWebSocketCodec::recvopcode");
static_assert(offsetof(::NRadEngine::CWebSocketCodec, recvmaskoffs) == 459, "offsetof NRadEngine::CWebSocketCodec::recvmaskoffs");
static_assert(offsetof(::NRadEngine::CWebSocketCodec, recvmaskingkey) == 460, "offsetof NRadEngine::CWebSocketCodec::recvmaskingkey");
static_assert(offsetof(::NRadEngine::CWebSocketCodec, messagelength) == 464, "offsetof NRadEngine::CWebSocketCodec::messagelength");
static_assert(offsetof(::NRadEngine::CWebSocketCodec, messagedefragmenter) == 472, "offsetof NRadEngine::CWebSocketCodec::messagedefragmenter");
static_assert(offsetof(::NRadEngine::CWebSocketCodec, sendfn) == 552, "offsetof NRadEngine::CWebSocketCodec::sendfn");
static_assert(offsetof(::NRadEngine::CWebSocketCodec, recvfn) == 584, "offsetof NRadEngine::CWebSocketCodec::recvfn");

namespace NRadEngine {
inline unsigned int CWebSocketCodec::HandshakeComplete() const { return connectionstate == eReady; }
inline unsigned __int64 CFixedArray<unsigned char, 16>::Count() { return 16; }
inline unsigned __int64 CFixedArray<unsigned char, 16>::EntrySize() { return sizeof(unsigned char); }
inline unsigned __int64 CFixedArray<unsigned char, 16>::Size() { return Count() * EntrySize(); }
inline unsigned char *CFixedArray<unsigned char, 16>::Get() { return entries; }
inline char *CFixedArray<unsigned char, 16>::GetString() { return (char *)entries; }
inline unsigned __int64 CFixedArray<unsigned char, 16>::Used() const { return Count(); }
}

inline int NRadEngine::CWebSocketCodec::DecodeCommit(unsigned __int64 a0) { return messagedefragmenter.DefragmentCommit(a0); }

namespace NRadEngine {
}

inline char * NRadEngine::CWebSocketCodec::DecodeAlloc(unsigned __int64 &a0) { return messagedefragmenter.DefragmentAlloc(a0); }
