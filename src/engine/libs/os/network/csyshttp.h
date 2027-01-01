#pragma once

namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CString; }
namespace NRadEngine {
class CSysHttp {
public:
    static const unsigned short kAutoPort;
    static const unsigned __int64 kInvalidConnHandle;
    static void * const kInvalidReqHandle;
    enum ERequestMethod : int { eGet = 0, ePost = 1, ePut = 2, eRequestMethodCount = 3 };
    static const char * kRequestMethodStrings[];
    static int Initialize();
    static void Shutdown();
    static int CreateConnection(unsigned __int64 &, const char *, unsigned int, unsigned short);
    static void DestroyConnection(unsigned __int64 &);
    static int CreateRequest(void *&, unsigned __int64, ::NRadEngine::CSysHttp::ERequestMethod, const char *);
    static void DestroyRequest(void *&);
    static int SetRequestHeader(void *, const char *, const char *);
    static int SetClientCertificate(void *, const unsigned char *, unsigned __int64);
    static int PerformRequest(void *);
    static int PerformRequest(void *, const char *, unsigned __int64);
    static int WaitOnRequest(void *);
    static unsigned int ResponseReady(void *);
    static int ResponseStatusCode(void *, unsigned __int64 &);
    static int ResponseStatusReason(void *, const char * &);
    static int ResponseHeaderValue(void *, ::NRadEngine::CSymbol64, const char * &);
    static int ResponseDataSize(void *, unsigned __int64 &);
    static int ReadResponseData(void *, char *, unsigned __int64);
    static ::NRadEngine::CString UriEncode(const char *);
    static unsigned int IsStatusLine(const char *, unsigned __int64);
    static unsigned int ParseStatusLine(const char *, unsigned __int64, unsigned __int64 &, ::NRadEngine::CString &);
    static unsigned int ParseFieldLine(const char *, unsigned __int64, ::NRadEngine::CSymbol64 &, ::NRadEngine::CString &);
};
}
static_assert(sizeof(::NRadEngine::CSysHttp) == 1, "sizeof NRadEngine::CSysHttp");

inline int NRadEngine::CSysHttp::PerformRequest(void *reqhandle) { return PerformRequest(reqhandle, 0, 0); }
