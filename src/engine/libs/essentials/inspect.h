#pragma once

namespace NRadEngine {
enum EAngleUnits : int { eRadians = 0, eDegrees = 1 };
}
namespace NRadEngine {
enum ETimeUnits : int { eSeconds = 0, eMilliseconds = 1, eMicroseconds = 2, eFrames = 3 };
}

#include "engine/libs/essentials/csymbol.h"

namespace NRadEngine {
const ::NRadEngine::CSymbol64 kAngleUnitIdentifiers[] = {
    RAD_SYM("Degrees"),
    RAD_SYM("Radians"),
};
const ::NRadEngine::CSymbol64 kTimeUnitIdentifiers[] = {
    RAD_SYM("Seconds"),
    RAD_SYM("Milliseconds"),
    RAD_SYM("Microseconds"),
    RAD_SYM("Frames"),
};
}

#include "engine/libs/essentials/inspectutils.h"
#include <type_traits>

namespace NRadEngine {
template <class T, __int64 N> class CFlagsT;
template <class I, class T, typename std::enable_if<!std::is_enum<T>::value, int>::type N = 0> int Inspect(I &inspector, T &value, CSymbol64 name) { return inspector.Inspect(value, name); }
template <class I, class T, typename std::enable_if<!std::is_enum<T>::value, int>::type N = 0> inline int Inspect(I &inspector, T &value, const char *name) { return inspector.Inspect(value, name); }
template <class I, class T, typename std::enable_if<std::is_enum<T>::value, int>::type N = 0> inline int Inspect(I &inspector, T &value, CSymbol64 name) { return inspector.Inspect((typename std::underlying_type<T>::type &)value, name); }
template <class I, class T, typename std::enable_if<std::is_enum<T>::value, int>::type N = 0> inline int Inspect(I &inspector, T &value, const char *name) { return inspector.Inspect((typename std::underlying_type<T>::type &)value, name); }
template <int N = 0, class I, class T, typename std::enable_if<!std::is_const<T>::value && !std::is_same<T, char>::value, int>::type M = 0> inline int Inspect(I &inspector, T *&value, CSymbol64 name) { return inspector.template Inspect<N>(value, name); }
template <ETimeUnits U, class I, class T> inline int InspectTime(I &inspector, T &value, CSymbol64 name) { return inspector.template InspectTime<U>(value, name); }
template <ETimeUnits U, class I, class T> inline int InspectTime(I &inspector, T &value, const char *name) { return inspector.template InspectTime<U>(value, name); }
template <class I, class T> inline int InspectFlagBit(I &inspector, T &flags, T mask, CSymbol64 name) { return inspector.InspectFlagBit(flags, mask, name); }
template <class I, class T> inline int InspectFlagBit(I &inspector, T &flags, T mask, const char *name) { return inspector.InspectFlagBit(flags, mask, name); }
template <class I, class T, class E, class S> inline int InspectFlagBit(I &inspector, CFlagsT<T, 1> &flags, E mask, S name) {
    return InspectFlagBit(inspector, flags.Flags(0), (T)mask, name);
}
}
