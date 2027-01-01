#pragma once

#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdynfixed.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CSimpleShape : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CSimpleShape::CDef & Definition();
    CSimpleShape(const ::NRadEngine::CSimpleShape::CDef &, unsigned short);
    CSimpleShape();
    ::NRadEngine::CSymbol64 parent;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CSimpleShape) == 8, "sizeof NRadEngine::CSimpleShape");
static_assert(offsetof(::NRadEngine::CSimpleShape, parent) == 0, "offsetof NRadEngine::CSimpleShape::parent");
static_assert(sizeof(::NRadEngine::CSimpleShape::CDef) == 32, "sizeof NRadEngine::CSimpleShape::CDef");
namespace NRadEngine {
class CPointData : public ::NRadEngine::CSimpleShape {
public:
    class CDef : public ::NRadEngine::CSimpleShape::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CPointData::CDef & Definition();
    CPointData(const ::NRadEngine::CPointData::CDef &, unsigned short);
    CPointData();
    ::NRadEngine::C3Vector position;
    int pad;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CPointData) == 24, "sizeof NRadEngine::CPointData");
static_assert(offsetof(::NRadEngine::CPointData, position) == 8, "offsetof NRadEngine::CPointData::position");
static_assert(offsetof(::NRadEngine::CPointData, pad) == 20, "offsetof NRadEngine::CPointData::pad");
static_assert(sizeof(::NRadEngine::CPointData::CDef) == 32, "sizeof NRadEngine::CPointData::CDef");
namespace NRadEngine {
class CTransformData : public ::NRadEngine::CSimpleShape {
public:
    class CDef : public ::NRadEngine::CSimpleShape::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CTransformData::CDef & Definition();
    CTransformData(const ::NRadEngine::CTransformData::CDef &, unsigned short);
    CTransformData();
    ::NRadEngine::CTransfQ trans;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CTransformData) == 40, "sizeof NRadEngine::CTransformData");
static_assert(offsetof(::NRadEngine::CTransformData, trans) == 8, "offsetof NRadEngine::CTransformData::trans");
static_assert(sizeof(::NRadEngine::CTransformData::CDef) == 32, "sizeof NRadEngine::CTransformData::CDef");
namespace NRadEngine {
class CSphereData : public ::NRadEngine::CSimpleShape {
public:
    class CDef : public ::NRadEngine::CSimpleShape::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CSphereData::CDef & Definition();
    CSphereData(const ::NRadEngine::CSphereData::CDef &, unsigned short);
    CSphereData();
    ::NRadEngine::CSphere sphere;
    ::NRadEngine::CSphere worldsphere;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CSphereData) == 40, "sizeof NRadEngine::CSphereData");
static_assert(offsetof(::NRadEngine::CSphereData, sphere) == 8, "offsetof NRadEngine::CSphereData::sphere");
static_assert(offsetof(::NRadEngine::CSphereData, worldsphere) == 24, "offsetof NRadEngine::CSphereData::worldsphere");
static_assert(sizeof(::NRadEngine::CSphereData::CDef) == 32, "sizeof NRadEngine::CSphereData::CDef");
namespace NRadEngine {
class CBoxData : public ::NRadEngine::CSimpleShape {
public:
    class CDef : public ::NRadEngine::CSimpleShape::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CBoxData::CDef & Definition();
    CBoxData(const ::NRadEngine::CBoxData::CDef &, unsigned short);
    CBoxData();
    ::NRadEngine::COBB box;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CBoxData) == 48, "sizeof NRadEngine::CBoxData");
static_assert(offsetof(::NRadEngine::CBoxData, box) == 8, "offsetof NRadEngine::CBoxData::box");
static_assert(sizeof(::NRadEngine::CBoxData::CDef) == 32, "sizeof NRadEngine::CBoxData::CDef");
