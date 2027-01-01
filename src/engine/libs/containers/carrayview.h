#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {
template <class T0, __int64 N1> class CArrayView {
public:
    T0 *entries;
    unsigned __int64 count;
    CArrayView(T0 *e, unsigned __int64 n) : entries(e), count(n) {}
    CArrayView(const void *e, unsigned __int64 n) : entries(static_cast<T0 *>(e)), count(n) {}
    unsigned __int64 Count() const { return count; }
    static unsigned __int64 EntrySize() { return sizeof(T0); }
    unsigned __int64 Size() const { return Count() * EntrySize(); }
    T0 &operator[](unsigned __int64 i) const { RAD_ASSERT(i < Count()); RAD_ASSERT(entries != nullptr); return entries[i]; }
    T0 *Get() const { return entries; }
    T0 *GetEnd() const { return Get() + Count(); }
    const char *GetString() const { return reinterpret_cast<const char *>(Get()); }
    unsigned __int64 Used() const { return Count(); }
    unsigned __int64 UsedSize() const { return Used() * EntrySize(); }
    T0 *begin() const { return Get(); }
    T0 *end() const { return GetEnd(); }
};
}

namespace NRadEngine {
template <> class CArrayView<unsigned char, 5> {
public:
    unsigned char *entries;
    CArrayView(unsigned char *e) : entries(e) {}
    static unsigned __int64 Count() { return 5; }
    static unsigned __int64 EntrySize() { return sizeof(unsigned char); }
    static unsigned __int64 Size() { return Count() * EntrySize(); }
    unsigned char *Get() const { return entries; }
    char *GetString() const { return (char *)Get(); }
    unsigned __int64 Used() const { return Count(); }
    unsigned __int64 UsedSize() const { return Used() * EntrySize(); }
};
}
