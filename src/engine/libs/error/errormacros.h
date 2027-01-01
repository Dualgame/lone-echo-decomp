#ifndef RAD_BUILD_ROOT
#define RAD_BUILD_ROOT "d:/projects5"
#define RAD_BUILD_ROOT_BS "d:\\projects5"
#endif
#ifndef RAD_BUILD_LINE
#define RAD_BUILD_LINE(line2017, line2019) line2019
#endif
#ifndef RAD_ERRORMACROS_TRACE_SCOPES
#define RAD_ERRORMACROS_TRACE_SCOPES
namespace NRadEngine {
void ErrorScopeReport(const void *scope);
void ErrorScopeTrace(const void *scope);
struct TraceScope {
    ~TraceScope() {}
};
struct ErrorScope {
    ~ErrorScope() { ErrorScopeReport(this); }
};
inline bool TraceEnabled() { return false; }
}
#define RAD_TRACE_SCOPE()
#define RAD_HANDLE_ERROR(err) do { if (err != 0) do { ::NRadEngine::ProxyHandleError(err); } while (0); } while (0)
#define RAD_TRACE_ENTRY()                                                  \
    {                                                                      \
        ::NRadEngine::TraceScope rad_trace_scope_;                         \
        if (::NRadEngine::TraceEnabled()) {                                \
            ::NRadEngine::ErrorScope rad_error_scope_;                     \
            ::NRadEngine::ErrorScopeTrace(&rad_error_scope_);              \
        }                                                                  \
    }
#define RAD_CHECK_RETURN(expr) \
    do { \
        int rad_check_err_ = (expr); \
        do { \
            do { do { } while (0); } while (0); \
            if (rad_check_err_ != 0) \
                return rad_check_err_; \
            RAD_HANDLE_ERROR(rad_check_err_); \
        } while (0); \
    } while (0)
#define RAD_RETURN_ON_ERROR(expr) \
    do { \
        int erval = (expr); \
        do { \
            do { do { } while (0); } while (0); \
            if (erval != 0) \
                return erval; \
            RAD_HANDLE_ERROR(erval); \
        } while (0); \
    } while (0)
namespace NRadEngine { void ProxyHandleError(const int &); }
#endif

#if !defined(RAD_ERRORMACROS_TRACE_ONLY) && !defined(RAD_ERRORMACROS_H)
#define RAD_ERRORMACROS_H
#include "error/cerrordb.h"

namespace NRadEngine {

namespace NWriteLog { enum ELogLevel : int; }
unsigned int OutputError(int, NWriteLog::ELogLevel);
unsigned int OutputError(int, const char *, NWriteLog::ELogLevel);
void ProxyHandleError(const int &);

class CSuppressErrorBreakSelect {
public:
    CSuppressErrorBreakSelect(unsigned int);
    ~CSuppressErrorBreakSelect();
    unsigned int previous_;
};
void ProxyHandleError(const int &);
void ProxyIgnoreRefCount(int);
void HandleSuccess(int);

#ifndef RAD_CHECK
#define RAD_CHECK(x) { int erval = (x); if (erval != 0) { if (0) ::NRadEngine::ProxyHandleError(erval); return erval; } }
#endif
#ifndef RAD_CHECK_NOBREAK
#define RAD_CHECK_NOBREAK(x) do { ::NRadEngine::CSuppressErrorBreakSelect sbs_(1); int erval = (x); RAD_HANDLE_ERROR(erval); } while (0)
#endif

void HandleSuccess(int);

}
#endif
