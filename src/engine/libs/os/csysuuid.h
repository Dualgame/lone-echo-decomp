#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine { struct SUuid; }
namespace NRadEngine { class CUuidString; }
namespace NRadEngine {
class CUuidString : public ::NRadEngine::CFixedStringT<40> {
public:
    static const char * const kInvalid;
    static const char * const kFormat;
    using CFixedStringT<40>::CFixedStringT;
};
}
static_assert(sizeof(::NRadEngine::CUuidString) == 40, "sizeof NRadEngine::CUuidString");
namespace NRadEngine {
struct SUuid {
    static const ::NRadEngine::SUuid kInvalid;
    unsigned int data1;
    unsigned short data2;
    unsigned short data3;
    unsigned char data4[8];
    SUuid();
    SUuid(unsigned char);
    SUuid(const ::NRadEngine::CUuidString &);
    unsigned int operator==(const ::NRadEngine::SUuid &) const;
    unsigned int operator!=(const ::NRadEngine::SUuid &) const;
    void ToString(char *, unsigned __int64, const char *) const;
    void ToString(::NRadEngine::CUuidString &) const;
    ::NRadEngine::CUuidString ToString() const;
    void FromString(const char *, const char *);
    void FromString(const ::NRadEngine::CUuidString &);
    operator unsigned __int64() const;
};
}
static_assert(sizeof(::NRadEngine::SUuid) == 16, "sizeof NRadEngine::SUuid");
static_assert(offsetof(::NRadEngine::SUuid, data1) == 0, "offsetof NRadEngine::SUuid::data1");
static_assert(offsetof(::NRadEngine::SUuid, data2) == 4, "offsetof NRadEngine::SUuid::data2");
static_assert(offsetof(::NRadEngine::SUuid, data3) == 6, "offsetof NRadEngine::SUuid::data3");
static_assert(offsetof(::NRadEngine::SUuid, data4) == 8, "offsetof NRadEngine::SUuid::data4");
namespace NRadEngine {
class CSysUuid {
public:
    static int Generate(::NRadEngine::SUuid &);
    static int Generate(::NRadEngine::CUuidString &);
};
}
static_assert(sizeof(::NRadEngine::CSysUuid) == 1, "sizeof NRadEngine::CSysUuid");

#include "engine/libs/essentials/cmemory.h"
inline NRadEngine::SUuid::SUuid() { *this = kInvalid; }
inline NRadEngine::SUuid::SUuid(unsigned char c) { CMemory::Fill(this, c, sizeof(SUuid)); }
inline unsigned int NRadEngine::SUuid::operator==(const SUuid &rhs) const { return CMemory::Compare(this, &rhs, sizeof(SUuid)) == 0; }
inline unsigned int NRadEngine::SUuid::operator!=(const SUuid &rhs) const { return CMemory::Compare(this, &rhs, sizeof(SUuid)) != 0; }
inline NRadEngine::SUuid::operator unsigned __int64() const {
    return reinterpret_cast<const unsigned __int64 *>(this)[0] ^ reinterpret_cast<const unsigned __int64 *>(this)[1];
}
inline void NRadEngine::SUuid::ToString(CUuidString &str) const { ToString(str.data, sizeof(str.data), CUuidString::kFormat); }
inline NRadEngine::CUuidString NRadEngine::SUuid::ToString() const {
    CUuidString str;
    ToString(str);
    return str;
}

inline void NRadEngine::SUuid::FromString(const CUuidString &str) { FromString(str.Ascii(), CUuidString::kFormat); }

namespace NRadEngine {
inline SUuid::SUuid(const CUuidString &str) { FromString(str); }
}
