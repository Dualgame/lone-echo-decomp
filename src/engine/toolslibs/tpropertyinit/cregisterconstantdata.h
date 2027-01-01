#pragma once

namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadTools { class CConstReg; }}
namespace NRadEngine { namespace NRadTools {
class CRegisterConstantData {
protected:
    static int Register(const ::NRadEngine::NRadTools::CConstReg &);
    static int Unregister(const ::NRadEngine::NRadTools::CConstReg &);
public:
    static unsigned int rmode;
    static ::NRadEngine::CSymbol64 rgroup;
    static int RegisterConstInteger(__int64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    static int RegisterConstUInteger(unsigned __int64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    static int RegisterConstReal(float, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    static int RegisterConstSymbol(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    static int UnregisterConstInteger(__int64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    static int UnregisterConstUInteger(unsigned __int64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    static int UnregisterConstReal(float, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    static int UnregisterConstSymbol(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    static int FindConstant(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned int &, __int64 &, __int64 &);
    static void SetMode(unsigned int);
    static void SetGroup(::NRadEngine::CSymbol64);
    static void ClearGroup();
};
}}
static_assert(sizeof(::NRadEngine::NRadTools::CRegisterConstantData) == 1, "sizeof NRadEngine::NRadTools::CRegisterConstantData");
