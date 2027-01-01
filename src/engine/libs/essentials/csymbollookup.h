#pragma once

namespace NRadEngine { class CSymbol32; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CSymbolLookup {
public:
protected:
    static const char * (* findstring32)(::NRadEngine::CSymbol32);
    static const char * (* findstring64)(::NRadEngine::CSymbol64);
    static void (* recordstring32)(::NRadEngine::CSymbol32, const char *, ::NRadEngine::CSymbol32, unsigned __int64, unsigned int);
    static void (* recordstring64)(::NRadEngine::CSymbol64, const char *, ::NRadEngine::CSymbol64, unsigned __int64, unsigned int);
public:
    static void SetFindMethod32(const char * (*)(::NRadEngine::CSymbol32));
    static void SetRecordMethod32(void (*)(::NRadEngine::CSymbol32, const char *, ::NRadEngine::CSymbol32, unsigned __int64, unsigned int));
    static void SetFindMethod64(const char * (*)(::NRadEngine::CSymbol64));
    static void SetRecordMethod64(void (*)(::NRadEngine::CSymbol64, const char *, ::NRadEngine::CSymbol64, unsigned __int64, unsigned int));
    static const char * (* GetFindMethod32())(::NRadEngine::CSymbol32);
    static const char * (* GetFindMethod64())(::NRadEngine::CSymbol64);
    static void (* GetRecordMethod32())(::NRadEngine::CSymbol32, const char *, ::NRadEngine::CSymbol32, unsigned __int64, unsigned int);
    static void (* GetRecordMethod64())(::NRadEngine::CSymbol64, const char *, ::NRadEngine::CSymbol64, unsigned __int64, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CSymbolLookup) == 1, "sizeof NRadEngine::CSymbolLookup");
