#include "essentials/csymbollookup.h"
#include "os/csysstring.h"
#include "essentials/csymbol64.h"
namespace NRadEngine {
static unsigned __int64 precache[256] = {0xFFFFFFFFFFFFFFFFull};
static __declspec(noinline) void FillTable(unsigned __int64 (&table)[256])
{
    for (__int64 i = 0; i < 256; ++i) {
        unsigned __int64 value = 0;
        for (__int64 bit = 7; bit >= 0; --bit) {
            if (i & (1ull << bit))
                value ^= 0x95AC9329AC4BC9B5ull;
            value <<= 1;
        }
        table[i] = value;
    }
}
void CSymbol64::Initialize()
{
    FillTable(precache);
}
CSymbol64 CSymbol64::Append(CSymbol64 base, const char *str, unsigned int record)
{
    __int64 value = CalculateSymbolValue(str, base.value, record, (unsigned __int64)-1, 1);
    return CSymbol64(value);
}
__int64 CSymbol64::CalculateSymbolValue(const char *str, __int64 base, unsigned int record, unsigned __int64 maxlen, unsigned int upload)
{
    if (!str || !str[0])
        return base;
    __int64 result = base;
    const unsigned char *top = &((const unsigned char *)&result)[7];
    const char *pos = str;
    unsigned __int64 lengthremaining = maxlen;
    while (*pos && lengthremaining--) {
        result = ((result & 0x00FFFFFFFFFFFFFFll) << 8) ^ precache[*top];
        char s = *pos;
        if (s >= 'A' && s <= 'Z')
            s += 'a' - 'A';
        result ^= s;
        ++pos;
    }
    if (record) {
        void (*recordstring)(CSymbol64, const char *, CSymbol64, unsigned __int64, unsigned int) = CSymbolLookup::GetRecordMethod64();
        if (recordstring)
            recordstring(CSymbol64(result), str, CSymbol64(base), maxlen, upload);
    }
    return result;
}
const char *CSymbol64::String() const
{
    const char *(*findstring)(CSymbol64) = CSymbolLookup::GetFindMethod64();
    if (!findstring || value == -1) {
        static __declspec(thread) char gLocalBuffer[16 * 32];
        static __declspec(thread) char gLocalBufferIndex;
        gLocalBufferIndex = (gLocalBufferIndex + 1) % 16;
        char *data = &gLocalBuffer[gLocalBufferIndex * 32];
        CSysString::SNPrintF(data, 32, "0x%016llX", value);
        return data;
    }
    if (value == 0)
        return "Invalid Symbol";
    return findstring(value);
}
__int64 CSymbol64::Compare(const CSymbol64 &data, const CSymbol64 &key)
{
    if (data.value > key.value)
        return 1;
    return data.value == key.value ? 0 : -1;
}
}
