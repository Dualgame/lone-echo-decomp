#pragma once

#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/runtime/data/csimpleshapes.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CPOIData : public ::NRadEngine::CSimpleShape {
public:
    class CDef : public ::NRadEngine::CSimpleShape::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CPOIData::CDef & Definition();
    CPOIData(const ::NRadEngine::CPOIData::CDef &, unsigned short);
    CPOIData();
    ::NRadEngine::C3Vector position;
    float priority;
    float range;
    unsigned int id;
    ::NRadEngine::CSymbol64 type;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CPOIData) == 40, "sizeof NRadEngine::CPOIData");
static_assert(offsetof(::NRadEngine::CPOIData, position) == 8, "offsetof NRadEngine::CPOIData::position");
static_assert(offsetof(::NRadEngine::CPOIData, priority) == 20, "offsetof NRadEngine::CPOIData::priority");
static_assert(offsetof(::NRadEngine::CPOIData, range) == 24, "offsetof NRadEngine::CPOIData::range");
static_assert(offsetof(::NRadEngine::CPOIData, id) == 28, "offsetof NRadEngine::CPOIData::id");
static_assert(offsetof(::NRadEngine::CPOIData, type) == 32, "offsetof NRadEngine::CPOIData::type");
static_assert(sizeof(::NRadEngine::CPOIData::CDef) == 32, "sizeof NRadEngine::CPOIData::CDef");
