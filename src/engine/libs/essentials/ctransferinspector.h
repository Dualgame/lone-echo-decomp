#pragma once
#include <type_traits>
#include <utility>
#include "error/errormacros.h"
#include "essentials/csymbol64.h"
#include "essentials/inspectutils.h"
#include "essentials/inspect.h"

namespace NRadEngine {

class CTransferInspector {
public:
    char *toobj;
    char *fromobj;
    template <class T> T &From(const T &v) const {
        const unsigned __int64 offset = (const char *)&v - toobj;
        return *(T *)(fromobj + offset);
    }
protected:
    CTransferInspector(char *to, char *from) : toobj(to), fromobj(from) {}
public:
    template <class T> static void Transfer(T &to, T &from) {
        if (&to == &from)
            return;
        CTransferInspector i((char *)&to, (char *)&from);
        RAD_CHECK_NOBREAK(::NRadEngine::Inspect(i, to, SInspectNameOf<CTransferInspector>::Get("to", RAD_SYM("to"))));
    }
private:
    template <class T> struct STransferForm {
        template <class U> static char (&Test(decltype(std::declval<U &>().Transfer(std::declval<U &>())) *))[2];
        template <class U> static char Test(...);
        template <class U> static char (&FromConst(decltype(std::declval<U &>().Transfer(std::declval<const U &>())) *))[2];
        template <class U> static char FromConst(...);
        enum { transfer = sizeof(Test<T>(0)) == 2 && sizeof(FromConst<T>(0)) == 1, inspect = !transfer && HasMethod<T, InspectMethodGetter>::value };
    };
public:
    template <class T> typename std::enable_if<STransferForm<T>::transfer, int>::type Inspect(T &v, CSymbol64, void * = 0) {
        v.Transfer(From(v));
        return 0;
    }
    template <class T> typename std::enable_if<STransferForm<T>::inspect, int>::type Inspect(T &v, CSymbol64, void * = 0) { return v.Inspect(*this); }
    template <class T> typename std::enable_if<!STransferForm<T>::transfer && !STransferForm<T>::inspect, int>::type Inspect(T &v, CSymbol64, void * = 0) {
        v = From(v);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::CTransferInspector) == 16, "sizeof NRadEngine::CTransferInspector");

}
