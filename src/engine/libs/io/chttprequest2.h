#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cstring.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/os/network/csyshttp.h"
#include <stddef.h>
namespace NRadEngine { class CHttpRequest2; }
namespace NRadEngine { class CString; }
namespace NRadEngine { class CJson; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CHttpRequest2 {
public:
    void *reqhandle;
    ::NRadEngine::CSysHttp::ERequestMethod method;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::CString resource;
    CHttpRequest2();
    CHttpRequest2(const ::NRadEngine::CHttpRequest2 &);
    CHttpRequest2(::NRadEngine::CHttpRequest2 &&);
    ~CHttpRequest2();
    ::NRadEngine::CHttpRequest2 & operator=(const ::NRadEngine::CHttpRequest2 &);
    ::NRadEngine::CHttpRequest2 & operator=(::NRadEngine::CHttpRequest2 &&);
    ::NRadEngine::CSysHttp::ERequestMethod Method() const;
    const char * Resource() const;
    int Create(unsigned __int64, ::NRadEngine::CSysHttp::ERequestMethod, const char *);
    int Create(const char *, ::NRadEngine::CSysHttp::ERequestMethod, const char *);
    int SetHeader(const char *, const char *);
    int SetClientCertificate(const unsigned char *, unsigned __int64);
    int Perform();
    int Perform(const ::NRadEngine::CString &);
    int Perform(const ::NRadEngine::CJson &);
    int PerformAndWait(unsigned __int64, unsigned __int64);
    int PerformAndWait(const ::NRadEngine::CString &, unsigned __int64, unsigned __int64);
    int PerformAndWait(const ::NRadEngine::CJson &, unsigned __int64, unsigned __int64);
    int Wait() const;
    unsigned int ResponseReady() const;
    unsigned int StatusSuccess() const;
    ::NRadEngine::CFixedStringT<128> StatusLine() const;
    int StatusCode(unsigned __int64 &) const;
    int StatusReason(const char * &) const;
    int HeaderValue(::NRadEngine::CSymbol64, const char * &) const;
    int ReadResponse(::NRadEngine::CString &) const;
    int ReadResponse(::NRadEngine::CJson &) const;
    template <class T0> void StatusLine(T0 &line) const
    {
        unsigned __int64 code = 0;
        RAD_CHECK_NOBREAK(StatusCode(code));
        const char *reason = 0;
        RAD_CHECK_NOBREAK(StatusReason(reason));
        if (reason == 0 || reason[0] == 0)
            line.SPrintF("%03llu", code);
        else
            line.SPrintF("%03llu %s", code, reason);
    }
};
}
static_assert(sizeof(::NRadEngine::CHttpRequest2) == 72, "sizeof NRadEngine::CHttpRequest2");
static_assert(offsetof(::NRadEngine::CHttpRequest2, reqhandle) == 0, "offsetof NRadEngine::CHttpRequest2::reqhandle");
static_assert(offsetof(::NRadEngine::CHttpRequest2, method) == 8, "offsetof NRadEngine::CHttpRequest2::method");
static_assert(offsetof(::NRadEngine::CHttpRequest2, pad) == 12, "offsetof NRadEngine::CHttpRequest2::pad");
static_assert(offsetof(::NRadEngine::CHttpRequest2, resource) == 16, "offsetof NRadEngine::CHttpRequest2::resource");

namespace NRadEngine {
}

inline ::NRadEngine::CSysHttp::ERequestMethod NRadEngine::CHttpRequest2::Method() const { return method; }
inline const char * NRadEngine::CHttpRequest2::Resource() const { return resource.Ascii(); }

namespace NRadEngine {
inline CFixedStringT<128> CHttpRequest2::StatusLine() const {
    CFixedStringT<128> res;
    StatusLine(res);
    return res;
}
}
