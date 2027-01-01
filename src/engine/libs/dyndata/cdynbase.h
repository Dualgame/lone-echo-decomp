#pragma once
#include <stddef.h>
#include "essentials/csymbol.h"

namespace NRadEngine {

class CDynBase {
public:
    class CDef {
    public:
        CDef(CSymbol64 classname_, CSymbol64 type_)
        {
            construct = kEmptySymbol;
            classname = classname_;
            type = type_;
        }
        virtual ~CDef() {}
        virtual const CDef *Parent() const;
        CSymbol64 Construct() const;
        CSymbol64 ClassName() const;
        CSymbol64 Type() const;

        CSymbol64 construct;
        CSymbol64 classname;
        CSymbol64 type;
    };

    static CSymbol64 ClassName();
    static CSymbol64 Type();
    static const CDef &Definition();
    static unsigned __int64 ExtraBytes();
    CDynBase(const CDef &);
    void Initialize();
};
static_assert(sizeof(::NRadEngine::CDynBase) == 1, "sizeof NRadEngine::CDynBase");
static_assert(sizeof(CDynBase::CDef) == 32, "sizeof NRadEngine::CDynBase::CDef");
static_assert(offsetof(CDynBase::CDef, construct) == 8, "offsetof CDynBase::CDef::construct");
static_assert(offsetof(CDynBase::CDef, type) == 24, "offsetof CDynBase::CDef::type");

}
namespace NRadEngine {
inline CSymbol64 CDynBase::ClassName() { return RAD_SYM("CDynBase"); }
}
namespace NRadEngine {
inline CSymbol64 CDynBase::Type() { return RAD_SYM("DynBase"); }
}

namespace NRadEngine { inline CDynBase::CDynBase(const CDef &) {} }

namespace NRadEngine {
inline const ::NRadEngine::CDynBase::CDef *CDynBase::CDef::Parent() const { return nullptr; }
}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned __int64 NRadEngine::CDynBase::ExtraBytes() { return 0; }
inline void NRadEngine::CDynBase::Initialize() {}
inline ::NRadEngine::CSymbol64 NRadEngine::CDynBase::CDef::ClassName() const { return classname; }
inline ::NRadEngine::CSymbol64 NRadEngine::CDynBase::CDef::Construct() const { return construct; }
inline ::NRadEngine::CSymbol64 NRadEngine::CDynBase::CDef::Type() const { return type; }

namespace NRadEngine {
inline const CDynBase::CDef &CDynBase::Definition()
{
    static CDef def(ClassName(), Type());
    return def;
}
}
