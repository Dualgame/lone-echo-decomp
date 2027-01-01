#pragma once

#include <stddef.h>
namespace NRadEngine { class CSymbol32; }
namespace NRadEngine {
class CSymbol32 {
public:
    int value;
    static const int * GetSymbolAddress(const char *);
    static int *GetSymbolAddress(char *);
    static int GetSymbolValue(const char *);
    CSymbol32(int);
    CSymbol32(unsigned int);
    unsigned int operator==(int) const;
    unsigned int operator==(unsigned int) const;
    unsigned int operator==(::NRadEngine::CSymbol32) const;
    operator int() const;
    unsigned int Valid() const;
    static void Initialize();
    static ::NRadEngine::CSymbol32 Append(::NRadEngine::CSymbol32, const char *);
    static int CalculateSymbolValue(const char *, int, unsigned int, unsigned __int64, unsigned int);
    const char * String() const;
    unsigned int GetString(char *, unsigned __int64) const;
    void SwapBytes();
    static __int64 Compare(const ::NRadEngine::CSymbol32 &, const ::NRadEngine::CSymbol32 &);
};
}
static_assert(sizeof(::NRadEngine::CSymbol32) == 4, "sizeof NRadEngine::CSymbol32");
static_assert(offsetof(::NRadEngine::CSymbol32, value) == 0, "offsetof NRadEngine::CSymbol32::value");
