#pragma once

#include "engine/libs/network/tls.h"
#include <type_traits>

#include <stddef.h>
namespace NRadEngine {
class CTlsStreamInspectorComputeSize {
public:
    unsigned __int64 size;
    CTlsStreamInspectorComputeSize();
    unsigned __int64 Size();
    template <class T0, class T1, __int64 N2> int InspectTlsDynamicArray(T0, T1 &, unsigned int, ::NRadEngine::CSymbol64);
    template <class T0, class T1, __int64 N2> int InspectTlsDynamicArray(T0, ::NRadEngine::CTable<T1> &, unsigned int, ::NRadEngine::CSymbol64);
    template <class T0, __int64 N1 = 0> int InspectTlsFixedArray(const T0 &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::uint24 &value, ::NRadEngine::CSymbol64) { size += sizeof(value); return 0; }
    template <class T, typename std::enable_if<std::is_arithmetic<T>::value, int>::type N = 0> int Inspect(T &value, ::NRadEngine::CSymbol64) { size += sizeof(value); return 0; }
    template <class T, typename std::enable_if<!std::is_arithmetic<T>::value, int>::type N = 0> int Inspect(T &value, ::NRadEngine::CSymbol64) { return value.Inspect(*this); }
};
}
static_assert(sizeof(::NRadEngine::CTlsStreamInspectorComputeSize) == 8, "sizeof NRadEngine::CTlsStreamInspectorComputeSize");
static_assert(offsetof(::NRadEngine::CTlsStreamInspectorComputeSize, size) == 0, "offsetof NRadEngine::CTlsStreamInspectorComputeSize::size");

namespace NRadEngine {
inline CTlsStreamInspectorComputeSize::CTlsStreamInspectorComputeSize() : size(0) {}
}

#include "error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
template <class T0, class T1, __int64 N2>
int CTlsStreamInspectorComputeSize::InspectTlsDynamicArray(T0 maxsize, T1 &container, unsigned int optional, CSymbol64 name) {
    if (optional && container.Used() == 0)
        return 0;
    if (container.UsedSize() > maxsize)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\network/ctlsstreaminspectorcomputesize.h", 147,
                                          RAD_SYM("RAD:DATA ERROR"), "tls dynamic array size is out of range");
    size += sizeof(T0);
    size += container.UsedSize();
    return 0;
}

template <class T0, class T1, __int64 N2>
int CTlsStreamInspectorComputeSize::InspectTlsDynamicArray(T0 maxsize, CTable<T1> &container, unsigned int optional, CSymbol64 name) {
    if (optional && container.Used() == 0)
        return 0;
    CTlsStreamInspectorComputeSize sizeinspector;
    for (unsigned __int64 i = 0; i < container.Used(); i++)
        RAD_RETURN_ON_ERROR(container[i].Inspect(sizeinspector));
    if (sizeinspector.Size() > maxsize)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\network/ctlsstreaminspectorcomputesize.h", 175,
                                          RAD_SYM("RAD:DATA ERROR"), "tls dynamic array size is out of range");
    size += sizeof(T0);
    size += sizeinspector.Size();
    return 0;
}
}

namespace NRadEngine {
template <class T0, __int64 N1> int CTlsStreamInspectorComputeSize::InspectTlsFixedArray(const T0 &container, CSymbol64 name) {
    size += container.UsedSize();
    return 0;
}
}

inline unsigned __int64 NRadEngine::CTlsStreamInspectorComputeSize::Size() { return size; }
