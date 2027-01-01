#pragma once
#include "essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"

namespace NRadEngine {

class CSerializer;

class CAssetName : public CSymbol64 {
public:
    CAssetName() {}
    CAssetName(const CSymbol64 &s) : CSymbol64(s) {}
    int Serialize(CSerializer &);
    template <class I> int Inspect(I &inspector) { return NRadEngine::Inspect(inspector, static_cast<CSymbol64 &>(*this), RAD_INSPECT_NAME("Name")); }
};

}
static_assert(sizeof(::NRadEngine::CAssetName) == 8, "sizeof NRadEngine::CAssetName");
