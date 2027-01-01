#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadTools { class CConstReg; }}
namespace NRadEngine { namespace NRadTools {
class CConstReg {
public:
    ::NRadEngine::CSymbol64 group;
    ::NRadEngine::CSymbol64 name;
    __int64 value;
    int type;
    int pad;
    CConstReg(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    static __int64 Compare(const ::NRadEngine::NRadTools::CConstReg &, const ::NRadEngine::NRadTools::CConstReg &);
};
}}
static_assert(sizeof(::NRadEngine::NRadTools::CConstReg) == 32, "sizeof NRadEngine::NRadTools::CConstReg");
static_assert(offsetof(::NRadEngine::NRadTools::CConstReg, group) == 0, "offsetof NRadEngine::NRadTools::CConstReg::group");
static_assert(offsetof(::NRadEngine::NRadTools::CConstReg, name) == 8, "offsetof NRadEngine::NRadTools::CConstReg::name");
static_assert(offsetof(::NRadEngine::NRadTools::CConstReg, value) == 16, "offsetof NRadEngine::NRadTools::CConstReg::value");
static_assert(offsetof(::NRadEngine::NRadTools::CConstReg, type) == 24, "offsetof NRadEngine::NRadTools::CConstReg::type");
static_assert(offsetof(::NRadEngine::NRadTools::CConstReg, pad) == 28, "offsetof NRadEngine::NRadTools::CConstReg::pad");
namespace NRadEngine { namespace NRadTools {
class CFindConstantName {
public:
    static const char * Ascii();
};
}}
static_assert(sizeof(::NRadEngine::NRadTools::CFindConstantName) == 1, "sizeof NRadEngine::NRadTools::CFindConstantName");
namespace NRadEngine { namespace NRadTools {
class CRegisterConstantName {
public:
    static const char * Ascii();
};
}}
static_assert(sizeof(::NRadEngine::NRadTools::CRegisterConstantName) == 1, "sizeof NRadEngine::NRadTools::CRegisterConstantName");
namespace NRadEngine { namespace NRadTools {
class CUnregisterConstantName {
public:
    static const char * Ascii();
};
}}
static_assert(sizeof(::NRadEngine::NRadTools::CUnregisterConstantName) == 1, "sizeof NRadEngine::NRadTools::CUnregisterConstantName");
