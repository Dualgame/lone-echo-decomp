#include "types.h"
#include "essentials/csymbol32.h"
#include "essentials/csymbol64.h"
#include "essentials/csymbollookup.h"

namespace NRadEngine {

const char *(*CSymbolLookup::GetFindMethod32())(CSymbol32)
{
    return findstring32;
}

const char *(*CSymbolLookup::GetFindMethod64())(CSymbol64)
{
    return findstring64;
}

void (*CSymbolLookup::GetRecordMethod32())(CSymbol32, const char *, CSymbol32, unsigned __int64, unsigned int)
{
    return recordstring32;
}

void (*CSymbolLookup::GetRecordMethod64())(CSymbol64, const char *, CSymbol64, unsigned __int64, unsigned int)
{
    return recordstring64;
}

}

namespace NRadEngine {
const char *(*CSymbolLookup::findstring32)(CSymbol32);
const char *(*CSymbolLookup::findstring64)(CSymbol64);
void (*CSymbolLookup::recordstring32)(CSymbol32, const char *, CSymbol32, unsigned __int64, unsigned int);
void (*CSymbolLookup::recordstring64)(CSymbol64, const char *, CSymbol64, unsigned __int64, unsigned int);
}
