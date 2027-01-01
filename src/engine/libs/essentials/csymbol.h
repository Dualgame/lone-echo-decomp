#pragma once
#include "essentials/csymbol64.h"

namespace NRadEngine {
const CSymbol64 kSymbolMin(0x8000000000000000ULL);
const CSymbol64 kSymbolMax(0x7fffffffffffffffULL);
const CSymbol64 kEmptySymbol;

inline CSymbol64 TmpSym(const char *str) { return CSymbol64(CSymbol64::CalculateSymbolValue(str, -1, 0, (unsigned __int64)-1, 1)); }
inline CSymbol64 LocalSym(const char *str) { return CSymbol64(CSymbol64::CalculateSymbolValue(str, -1, 1, (unsigned __int64)-1, 0)); }
inline CSymbol64 TmpSym(CSymbol64 sym, const char *str) { return CSymbol64::Append(sym, str, 0); }
}
