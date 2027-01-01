#include "error/errormacros.h"
#include "containers/cmemparms.h"
#include "containers/ctable.h"
#include "essentials/padding.h"
#include "essentials/cmemorycontext.h"
#include "essentials/cmemory.h"
#include "numerics/cmath.h"
#include "os/csysstring.h"
#include "containers/cflags.h"
#include "containers/cstring.h"
#include "json/json.h"
#include "os/network/csyshttp.h"
#include "io/chttprequest2.h"

namespace NRadEngine {

CHttpRequest2::CHttpRequest2() : reqhandle(CSysHttp::kInvalidReqHandle), resource(CMemParmsT<unsigned __int64>()) {
}
CHttpRequest2::~CHttpRequest2() {
    CSysHttp::DestroyRequest(reqhandle);
}

inline int CHttpRequest2::Create(unsigned __int64 connhandle, CSysHttp::ERequestMethod method, const char *resource) {
    this->method = method;
    this->resource = resource;
    return CSysHttp::CreateRequest(reqhandle, connhandle, method, resource);
}

int CHttpRequest2::Create(const char *host, CSysHttp::ERequestMethod method, const char *resource) {
    unsigned __int64 connhandle;
    const unsigned int https = CSysString::StartsWith(host, "https://", 0, 0);
    if (https)
        host += 8;
    RAD_CHECK(CSysHttp::CreateConnection(connhandle, host, https, CSysHttp::kAutoPort));
    const int err = Create(connhandle, method, resource);
    CSysHttp::DestroyConnection(connhandle);
    return err;
}

int CHttpRequest2::Perform() {
    return CSysHttp::PerformRequest(reqhandle, nullptr, 0);
}

int CHttpRequest2::Perform(const CString &body) { return CSysHttp::PerformRequest(reqhandle, body.Ascii(), body.Length()); }

int CHttpRequest2::Perform(const CJson &body) {
    CString bodystr((CMemParmsT<unsigned __int64>()));
    body.EncodeTo(bodystr, 0, 0, 1);
    return Perform(bodystr);
}

#if RAD_HTTP_STATUSCODE_U32
typedef unsigned int THttpStatusCode;
#else
typedef unsigned __int64 THttpStatusCode;
#endif
unsigned int CHttpRequest2::ResponseReady() const {
    return CSysHttp::ResponseReady(reqhandle);
}

unsigned int CHttpRequest2::StatusSuccess() const {
    THttpStatusCode code;
    if (OutputError(StatusCode(code), NWriteLog::eError))
        return 0;
    return code >= 200 && code < 300;
}

int CHttpRequest2::StatusCode(THttpStatusCode &code) const {
    return CSysHttp::ResponseStatusCode(reqhandle, code);
}

}

namespace NRadEngine {
int CHttpRequest2::StatusReason(const char *&reason) const {
    return CSysHttp::ResponseStatusReason(reqhandle, reason);
}
}

namespace NRadEngine {
int CHttpRequest2::ReadResponse(CJson &response) const {
    unsigned __int64 size;
    RAD_CHECK(CSysHttp::ResponseDataSize(reqhandle, size));
    CTable<char> respdata(CMemParmsT<unsigned __int64>(size, 0));
    RAD_CHECK(CSysHttp::ReadResponseData(reqhandle, respdata.GetString(), size));
    RAD_CHECK(response.DecodeFrom(respdata.Get(), size));
    return 0;
}
}
