#pragma once
#include "dyndata/cdynbase.h"

namespace NRadEngine {

class CDynFixed : public CDynBase {
public:
    class CDef : public CDynBase::CDef {
    public:
        CDef(CSymbol64 classname_, CSymbol64 type_) : CDynBase::CDef(classname_, type_)
        {
            construct = CDynFixed::Construct();
        }
        CDef();
    };

    static CSymbol64 ClassName();
    static CSymbol64 Type();
    static CSymbol64 Construct() { return RAD_SYM("Fixed"); }
    CDynFixed(const CDef &, unsigned short);
};
static_assert(sizeof(::NRadEngine::CDynFixed) == 1, "sizeof NRadEngine::CDynFixed");

}

namespace NRadEngine { inline CDynFixed::CDynFixed(const CDef &definition, unsigned short) : CDynBase(definition) {} }

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CDynFixed::ClassName() { return RAD_SYM("CDynFixed"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CDynFixed::Type() { return RAD_SYM("Fixed"); }
