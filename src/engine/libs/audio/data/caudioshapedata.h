#pragma once

#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdynfixed.h"
#include "engine/libs/dyndata/cdynlist.h"
#include "engine/libs/runtime/data/cconnection.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAudioShapeDataList; }
namespace NRadEngine { class CAudioShapeData; }
namespace NRadEngine {
class CAudioShapeData : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CAudioShapeData::CDef & Definition();
    CAudioShapeData(const ::NRadEngine::CAudioShapeData::CDef &, unsigned short);
    CAudioShapeData();
    ::NRadEngine::CConnection shapeconnectionid;
};
}
static_assert(sizeof(::NRadEngine::CAudioShapeData) == 16, "sizeof NRadEngine::CAudioShapeData");
static_assert(offsetof(::NRadEngine::CAudioShapeData, shapeconnectionid) == 0, "offsetof NRadEngine::CAudioShapeData::shapeconnectionid");
static_assert(sizeof(::NRadEngine::CAudioShapeData::CDef) == 32, "sizeof NRadEngine::CAudioShapeData::CDef");
namespace NRadEngine {
class CAudioShapeDataList : public ::NRadEngine::CDynList {
public:
    class CDef : public ::NRadEngine::CDynList::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CAudioShapeDataList(const ::NRadEngine::CAudioShapeDataList &);
public:
    CAudioShapeDataList(const ::NRadEngine::CAudioShapeDataList::CDef &, unsigned __int64);
    CAudioShapeDataList();
private:
    const ::NRadEngine::CAudioShapeDataList & operator=(const ::NRadEngine::CAudioShapeDataList &);
public:
    static const ::NRadEngine::CAudioShapeDataList::CDef & Definition();
    const ::NRadEngine::CAudioShapeData & operator[](unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CAudioShapeDataList) == 8, "sizeof NRadEngine::CAudioShapeDataList");
static_assert(sizeof(::NRadEngine::CAudioShapeDataList::CDef) == 40, "sizeof NRadEngine::CAudioShapeDataList::CDef");
namespace NRadEngine {
class CCurveAudioShapeData : public ::NRadEngine::CAudioShapeData {
public:
    class CDef : public ::NRadEngine::CAudioShapeData::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CCurveAudioShapeData::CDef & Definition();
    CCurveAudioShapeData(const ::NRadEngine::CCurveAudioShapeData::CDef &, unsigned short);
    CCurveAudioShapeData();
    static ::NRadEngine::CSymbol64 AudioShapeID();
};
}
static_assert(sizeof(::NRadEngine::CCurveAudioShapeData) == 16, "sizeof NRadEngine::CCurveAudioShapeData");
static_assert(sizeof(::NRadEngine::CCurveAudioShapeData::CDef) == 32, "sizeof NRadEngine::CCurveAudioShapeData::CDef");
namespace NRadEngine {
class CLinearAudioShapeData : public ::NRadEngine::CCurveAudioShapeData {
public:
    class CDef : public ::NRadEngine::CCurveAudioShapeData::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CLinearAudioShapeData::CDef & Definition();
    CLinearAudioShapeData(const ::NRadEngine::CLinearAudioShapeData::CDef &, unsigned short);
    CLinearAudioShapeData();
    static ::NRadEngine::CSymbol64 AudioShapeID();
};
}
static_assert(sizeof(::NRadEngine::CLinearAudioShapeData) == 16, "sizeof NRadEngine::CLinearAudioShapeData");
static_assert(sizeof(::NRadEngine::CLinearAudioShapeData::CDef) == 32, "sizeof NRadEngine::CLinearAudioShapeData::CDef");
namespace NRadEngine {
class CBoxAudioShapeData : public ::NRadEngine::CAudioShapeData {
public:
    class CDef : public ::NRadEngine::CAudioShapeData::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CBoxAudioShapeData::CDef & Definition();
    CBoxAudioShapeData(const ::NRadEngine::CBoxAudioShapeData::CDef &, unsigned short);
    CBoxAudioShapeData();
    static ::NRadEngine::CSymbol64 AudioShapeID();
};
}
static_assert(sizeof(::NRadEngine::CBoxAudioShapeData) == 16, "sizeof NRadEngine::CBoxAudioShapeData");
static_assert(sizeof(::NRadEngine::CBoxAudioShapeData::CDef) == 32, "sizeof NRadEngine::CBoxAudioShapeData::CDef");
namespace NRadEngine {
class CSphereAudioShapeData : public ::NRadEngine::CAudioShapeData {
public:
    class CDef : public ::NRadEngine::CAudioShapeData::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CSphereAudioShapeData::CDef & Definition();
    CSphereAudioShapeData(const ::NRadEngine::CSphereAudioShapeData::CDef &, unsigned short);
    CSphereAudioShapeData();
    static ::NRadEngine::CSymbol64 AudioShapeID();
};
}
static_assert(sizeof(::NRadEngine::CSphereAudioShapeData) == 16, "sizeof NRadEngine::CSphereAudioShapeData");
static_assert(sizeof(::NRadEngine::CSphereAudioShapeData::CDef) == 32, "sizeof NRadEngine::CSphereAudioShapeData::CDef");

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CAudioShapeData::Type() { return RAD_SYM("AudioShape"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CBoxAudioShapeData::Type() { return RAD_SYM("BoxAudioShape"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CCurveAudioShapeData::Type() { return RAD_SYM("CurveAudioShape"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CLinearAudioShapeData::Type() { return RAD_SYM("LinearAudioShape"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CSphereAudioShapeData::Type() { return RAD_SYM("SphereAudioShape"); }
