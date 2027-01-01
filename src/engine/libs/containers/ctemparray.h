#pragma once

#include <stddef.h>
namespace NRadEngine { template <class T0, __int64 N1> class CArrayView; }
typedef ::NRadEngine::CArrayView<unsigned char,0> NRadEngine_CArrayView_unsigned_char_0;
namespace NRadEngine {
template <> class CArrayView<unsigned char,0> {
public:
    unsigned char *entries;
    unsigned __int64 count;
    CArrayView() = default;
    CArrayView(unsigned char *, unsigned __int64);
    CArrayView(void *, unsigned __int64);
    operator ::NRadEngine::CArrayView<unsigned char const,0>() const;
    unsigned int Contains(const unsigned char &) const;
    unsigned __int64 Count() const;
    static unsigned __int64 EntrySize();
    unsigned __int64 Size() const;
    unsigned char & operator[](unsigned __int64) const;
    unsigned char *Get() const;
    unsigned char *GetEnd() const;
    char *GetString() const;
    unsigned __int64 Used() const;
    unsigned __int64 UsedSize() const;
    unsigned char *begin() const;
    unsigned char *end() const;
};
}
static_assert(sizeof(::NRadEngine_CArrayView_unsigned_char_0) == 16, "sizeof NRadEngine_CArrayView_unsigned_char_0");
static_assert(offsetof(::NRadEngine_CArrayView_unsigned_char_0, entries) == 0, "offsetof NRadEngine_CArrayView_unsigned_char_0::entries");
static_assert(offsetof(::NRadEngine_CArrayView_unsigned_char_0, count) == 8, "offsetof NRadEngine_CArrayView_unsigned_char_0::count");

#include "engine/libs/containers/carrayview.h"

namespace NRadEngine {
inline CArrayView<unsigned char,0>::CArrayView(unsigned char *e, unsigned __int64 n) : entries(e), count(n) {}
inline CArrayView<unsigned char,0>::CArrayView(void *e, unsigned __int64 n) : entries(static_cast<unsigned char *>(e)), count(n) {}
inline CArrayView<unsigned char,0>::operator CArrayView<unsigned char const,0>() const { return CArrayView<unsigned char const,0>(entries, count); }
inline unsigned __int64 CArrayView<unsigned char,0>::Count() const { return count; }
inline unsigned __int64 CArrayView<unsigned char,0>::EntrySize() { return sizeof(unsigned char); }
inline unsigned __int64 CArrayView<unsigned char,0>::Size() const { return Count() * EntrySize(); }
inline unsigned char &CArrayView<unsigned char,0>::operator[](unsigned __int64 i) const { return entries[i]; }
inline unsigned char *CArrayView<unsigned char,0>::Get() const { return entries; }
inline unsigned char *CArrayView<unsigned char,0>::GetEnd() const { return Get() + Count(); }
inline char *CArrayView<unsigned char,0>::GetString() const { return (char *)entries; }
inline unsigned __int64 CArrayView<unsigned char,0>::Used() const { return Count(); }
inline unsigned __int64 CArrayView<unsigned char,0>::UsedSize() const { return Used() * EntrySize(); }
inline unsigned char *CArrayView<unsigned char,0>::begin() const { return Get(); }
inline unsigned char *CArrayView<unsigned char,0>::end() const { return GetEnd(); }
}
