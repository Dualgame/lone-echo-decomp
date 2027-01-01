#pragma once

#include <utility>
#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
class CTransferInspector;
class CJsonInspectorRead;
class CJsonInspectorWrite;
void ProxyHandleError(const int &);

template <class T> using InspectMethodGetter = decltype(std::declval<T &>().Inspect(std::declval<CTransferInspector &>()));
template <class T, template <class> class G> struct HasMethod {
    template <class U> static char (&Test(G<U> *))[2];
    template <class U> static char Test(...);
    enum { value = sizeof(Test<T>(0)) == 2 };
};

template <class T> struct SInspectName;
template <> struct SInspectName<const char *> {
    static const char *Get(const char *name, CSymbol64) { return name; }
};
template <> struct SInspectName<CSymbol64> {
    static CSymbol64 Get(const char *, CSymbol64 hash) { return hash; }
};
template <class I> struct SInspectNameOf : SInspectName<CSymbol64> {};
template <> struct SInspectNameOf<CJsonInspectorRead> : SInspectName<const char *> {};
template <> struct SInspectNameOf<CJsonInspectorWrite> : SInspectName<const char *> {};
}

#define RAD_INSPECT_NAME(s) ::NRadEngine::SInspectNameOf<I>::Get(s, RAD_SYM(s))
#define RAD_INSPECT_AS(member, s) do { int erval = ::NRadEngine::Inspect(inspector, member, RAD_INSPECT_NAME(s)); do { do { do { } while (0); } while (0); if (erval != 0) return erval; RAD_HANDLE_ERROR(erval); } while (0); } while (0)
#define RAD_INSPECT_TABLE(member, s) RAD_INSPECT_AS(member, s)
#define RAD_INSPECT(member) RAD_INSPECT_AS(member, #member)
#define RAD_INSPECT_FLAG(flagword, bit, s) do { int erval = ::NRadEngine::InspectFlagBit(inspector, flagword, bit, RAD_INSPECT_NAME(s)); do { do { do { } while (0); } while (0); if (erval != 0) return erval; RAD_HANDLE_ERROR(erval); } while (0); } while (0)
#define RAD_INSPECT_REPORT(member) RAD_INSPECT_REPORT_AS(member, #member)
#define RAD_INSPECT_REPORT_AS(member, s) RAD_INSPECT_AS(member, s)
