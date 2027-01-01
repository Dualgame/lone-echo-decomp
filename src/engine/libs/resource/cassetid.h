#pragma once
#include "essentials/csymbol64.h"

namespace NRadEngine {

class CAssetID {
public:
    CSymbol64 type;
    CSymbol64 name;
    CAssetID(CSymbol64 type_, CSymbol64 name_) : type(type_), name(name_) {}
    CSymbol64 Name() const { return name; }
    template <class I> int Inspect(I &);
    int Serialize(class CSerializer &);
};

}
static_assert(sizeof(::NRadEngine::CAssetID) == 16, "sizeof NRadEngine::CAssetID");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CAssetID::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(type);
    RAD_INSPECT(name);
    return 0;
}
}
