#pragma once

#include "engine/libs/containers/carrayview.h"
#include "engine/libs/containers/ctemparray.h"
namespace NRadEngine {
template <class T0, __int64 N1> class CFixedArray {
public:
    T0 entries[N1];
    operator CArrayView<T0, N1>() { CArrayView<T0, N1> view = {entries}; return view; }
    operator CArrayView<T0, 0>() { return CArrayView<T0, 0>(entries, N1); }
    operator CArrayView<const T0, 0>() const { return CArrayView<const T0, 0>(entries, N1); }
    static unsigned __int64 Count() { return N1; }
    static unsigned __int64 EntrySize() { return sizeof(T0); }
    static unsigned __int64 Size() { return Count() * EntrySize(); }
    T0 &operator[](unsigned __int64 i) { return entries[i]; }
    const T0 &operator[](unsigned __int64 i) const { return entries[i]; }
    T0 *Get() { return entries; }
    const T0 *Get() const { return entries; }
    char *GetString() { return (char *)entries; }
    const char *GetString() const { return (const char *)entries; }
    unsigned __int64 Used() const { return Count(); }
    unsigned __int64 UsedSize() const { return Size(); }
};
}
