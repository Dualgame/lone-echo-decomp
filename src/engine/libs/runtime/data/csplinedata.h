#pragma once

#include "engine/libs/dyndata/cdynarray.h"
#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdynfixed.h"
#include "engine/libs/dyndata/cdynstruct.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSplineRealArray; }
namespace NRadEngine { class CSplineReal; }
namespace NRadEngine { class CSplineVectorArray; }
namespace NRadEngine { class CSplineVector; }
namespace NRadEngine { class CSplineData; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CNurbsCurve; }
namespace NRadEngine {
class CSplineReal : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CSplineReal::CDef & Definition();
    CSplineReal(const ::NRadEngine::CSplineReal::CDef &, unsigned short);
    CSplineReal();
    float value;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CSplineReal) == 4, "sizeof NRadEngine::CSplineReal");
static_assert(offsetof(::NRadEngine::CSplineReal, value) == 0, "offsetof NRadEngine::CSplineReal::value");
static_assert(sizeof(::NRadEngine::CSplineReal::CDef) == 32, "sizeof NRadEngine::CSplineReal::CDef");
namespace NRadEngine {
class CSplineVector : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CSplineVector::CDef & Definition();
    CSplineVector(const ::NRadEngine::CSplineVector::CDef &, unsigned short);
    CSplineVector();
    ::NRadEngine::C3Vector value;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CSplineVector) == 12, "sizeof NRadEngine::CSplineVector");
static_assert(offsetof(::NRadEngine::CSplineVector, value) == 0, "offsetof NRadEngine::CSplineVector::value");
static_assert(sizeof(::NRadEngine::CSplineVector::CDef) == 32, "sizeof NRadEngine::CSplineVector::CDef");
namespace NRadEngine {
class CSplineRealArray : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CSplineRealArray(const ::NRadEngine::CSplineRealArray &);
public:
    CSplineRealArray(const ::NRadEngine::CSplineRealArray::CDef &, unsigned __int64);
    CSplineRealArray();
private:
    const ::NRadEngine::CSplineRealArray & operator=(const ::NRadEngine::CSplineRealArray &);
public:
    static const CDef &CSplineRealArray::Definition()
    {
        static CDef def(ClassName(), Type(), CSplineReal::Type(), sizeof(CSplineReal));
        return def;
    }
    const ::NRadEngine::CSplineReal & operator[](unsigned __int64) const;
    ::NRadEngine::CSplineReal & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CSplineRealArray) == 16, "sizeof NRadEngine::CSplineRealArray");
static_assert(sizeof(::NRadEngine::CSplineRealArray::CDef) == 48, "sizeof NRadEngine::CSplineRealArray::CDef");
namespace NRadEngine {
class CSplineVectorArray : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CSplineVectorArray(const ::NRadEngine::CSplineVectorArray &);
public:
    CSplineVectorArray(const ::NRadEngine::CSplineVectorArray::CDef &, unsigned __int64);
    CSplineVectorArray();
private:
    const ::NRadEngine::CSplineVectorArray & operator=(const ::NRadEngine::CSplineVectorArray &);
public:
    static const CDef &CSplineVectorArray::Definition()
    {
        static CDef def(ClassName(), Type(), CSplineVector::Type(), sizeof(CSplineVector));
        return def;
    }
    const ::NRadEngine::CSplineVector & operator[](unsigned __int64) const;
    ::NRadEngine::CSplineVector & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CSplineVectorArray) == 16, "sizeof NRadEngine::CSplineVectorArray");
static_assert(sizeof(::NRadEngine::CSplineVectorArray::CDef) == 48, "sizeof NRadEngine::CSplineVectorArray::CDef");
namespace NRadEngine {
class CSplineData : public ::NRadEngine::CDynStruct {
public:
    class CDef : public ::NRadEngine::CDynStruct::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        CDef();
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
        virtual unsigned __int64 Count() const;
        virtual unsigned int IsValidType(unsigned __int64, ::NRadEngine::CSymbol64) const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CSplineData(const ::NRadEngine::CSplineData &);
public:
    CSplineData(const ::NRadEngine::CSplineData::CDef &, unsigned __int64);
    CSplineData();
private:
    const ::NRadEngine::CSplineData & operator=(const ::NRadEngine::CSplineData &);
public:
    static const ::NRadEngine::CSplineData::CDef & Definition();
    unsigned int KnotsValid() const;
    ::NRadEngine::CSymbol64 KnotsType() const;
    const ::NRadEngine::CSplineRealArray & Knots() const;
    ::NRadEngine::CSplineRealArray & Knots();
    unsigned int KnotsIsA(::NRadEngine::CSymbol64) const;
    unsigned __int64 KnotsCount() const;
    unsigned int ControlPointsValid() const;
    ::NRadEngine::CSymbol64 ControlPointsType() const;
    const ::NRadEngine::CSplineVectorArray & ControlPoints() const;
    ::NRadEngine::CSplineVectorArray & ControlPoints();
    unsigned int ControlPointsIsA(::NRadEngine::CSymbol64) const;
    unsigned __int64 ControlPointsCount() const { CSplineVectorArray *result = CDynStruct::Get<CSplineVectorArray>(1); if (!result) return 0; return result->Count(); }
    unsigned int SamplesValid() const;
    ::NRadEngine::CSymbol64 SamplesType() const;
    const ::NRadEngine::CSplineVectorArray & Samples() const;
    ::NRadEngine::CSplineVectorArray & Samples();
    unsigned int SamplesIsA(::NRadEngine::CSymbol64) const;
    unsigned __int64 SamplesCount() const;
    unsigned int DerivativesValid() const;
    ::NRadEngine::CSymbol64 DerivativesType() const;
    const ::NRadEngine::CSplineVectorArray & Derivatives() const;
    ::NRadEngine::CSplineVectorArray & Derivatives();
    unsigned int DerivativesIsA(::NRadEngine::CSymbol64) const;
    unsigned __int64 DerivativesCount() const;
    ::NRadEngine::CSymbol64 parent;
    unsigned int degree;
    unsigned int form;
    void Initialize();
    const float * KnotData() const;
    float *KnotData();
    const ::NRadEngine::C3Vector * ControlPointData() const;
    ::NRadEngine::C3Vector * ControlPointData();
    const ::NRadEngine::C3Vector * SampleData() const;
    ::NRadEngine::C3Vector * SampleData();
    const ::NRadEngine::C3Vector * DerivativeData() const;
    ::NRadEngine::C3Vector * DerivativeData();
    void SetupNurbsCurve(CNurbsCurve &curve) const
    {
        const float *knotdata = KnotData();
        const C3Vector *pointdata = ControlPointData();
        RAD_ASSERT(knotdata != 0 && pointdata != 0);
        curve.Initialize(degree, knotdata, KnotsCount(), pointdata, ControlPointsCount(), form);
        const C3Vector *sampledata = SampleData();
        if (sampledata != 0)
            curve.SetSamples(sampledata, SamplesCount());
        const C3Vector *derivativedata = DerivativeData();
        if (derivativedata != 0)
            curve.SetDerivatives(derivativedata, DerivativesCount());
    }
    int ValidateNurbsCurve(::NRadEngine::CNurbsCurve &) const;
};
}
static_assert(sizeof(::NRadEngine::CSplineData) == 24, "sizeof NRadEngine::CSplineData");
static_assert(offsetof(::NRadEngine::CSplineData, parent) == 8, "offsetof NRadEngine::CSplineData::parent");
static_assert(offsetof(::NRadEngine::CSplineData, degree) == 16, "offsetof NRadEngine::CSplineData::degree");
static_assert(offsetof(::NRadEngine::CSplineData, form) == 20, "offsetof NRadEngine::CSplineData::form");
static_assert(sizeof(::NRadEngine::CSplineData::CDef) == 32, "sizeof NRadEngine::CSplineData::CDef");

namespace NRadEngine {
inline const CSplineReal &CSplineRealArray::operator[](unsigned __int64 i) const { const CDynBase *result = (const CDynBase *)Get(i); RAD_ASSERT(result != 0); return *(const CSplineReal *)result; }
inline const CSplineVector &CSplineVectorArray::operator[](unsigned __int64 i) const { const CDynBase *result = (const CDynBase *)Get(i); RAD_ASSERT(result != 0); return *(const CSplineVector *)result; }
inline const CSplineRealArray &CSplineData::Knots() const { const CSplineRealArray *result = CDynStruct::Get<const CSplineRealArray>(0); RAD_ASSERT(result != 0); return *result; }
inline const CSplineVectorArray &CSplineData::ControlPoints() const { const CSplineVectorArray *result = CDynStruct::Get<const CSplineVectorArray>(1); RAD_ASSERT(result != 0); return *result; }
inline const CSplineVectorArray &CSplineData::Samples() const { const CSplineVectorArray *result = CDynStruct::Get<const CSplineVectorArray>(2); RAD_ASSERT(result != 0); return *result; }
inline const CSplineVectorArray &CSplineData::Derivatives() const { const CSplineVectorArray *result = CDynStruct::Get<const CSplineVectorArray>(3); RAD_ASSERT(result != 0); return *result; }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline const C3Vector *CSplineData::ControlPointData() const { if (!ControlPointsValid()) return 0; return &ControlPoints()[0].value; }
}

namespace NRadEngine {
inline const float *CSplineData::KnotData() const { if (!KnotsValid()) return 0; return &Knots()[0].value; }
}

namespace NRadEngine {
inline const C3Vector *CSplineData::DerivativeData() const { if (!DerivativesValid()) return 0; return &Derivatives()[0].value; }
}

namespace NRadEngine {
inline const C3Vector *CSplineData::SampleData() const { if (!SamplesValid()) return 0; return &Samples()[0].value; }
}
#include "engine/libs/numerics/cnurbscurve.h"
inline int NRadEngine::CSplineData::ValidateNurbsCurve(::NRadEngine::CNurbsCurve &curve) const { return curve.Validate(); }

namespace NRadEngine {
inline unsigned __int64 CSplineData::KnotsCount() const { CSplineRealArray *result = CDynStruct::Get<CSplineRealArray>(0); if (!result) return 0; return result->Count(); }
inline unsigned __int64 CSplineData::SamplesCount() const { CSplineVectorArray *result = CDynStruct::Get<CSplineVectorArray>(2); if (!result) return 0; return result->Count(); }
inline unsigned __int64 CSplineData::DerivativesCount() const { CSplineVectorArray *result = CDynStruct::Get<CSplineVectorArray>(3); if (!result) return 0; return result->Count(); }
}

namespace NRadEngine {
inline CSplineRealArray::CDef::CDef(CSymbol64 classname_, CSymbol64 type_, CSymbol64 contains_, unsigned __int64 itemsize_) : CDynArray::CDef(classname_, type_, contains_, itemsize_)
{
    for (unsigned int i = 0; i < sizeof(pad); ++i)
        pad[i] = 0;
}
inline CSplineVectorArray::CDef::CDef(CSymbol64 classname_, CSymbol64 type_, CSymbol64 contains_, unsigned __int64 itemsize_) : CDynArray::CDef(classname_, type_, contains_, itemsize_)
{
    for (unsigned int i = 0; i < sizeof(pad); ++i)
        pad[i] = 0;
}
}

namespace NRadEngine {
inline const ::NRadEngine::CDynBase::CDef *CSplineRealArray::CDef::Parent() const { return &CDynArray::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CSplineVectorArray::CDef::Parent() const { return &CDynArray::Definition(); }
}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned int NRadEngine::CSplineData::ControlPointsValid() const { return Valid(1); }
inline unsigned int NRadEngine::CSplineData::DerivativesValid() const { return Valid(3); }
inline unsigned int NRadEngine::CSplineData::KnotsValid() const { return Valid(0); }
inline unsigned int NRadEngine::CSplineData::SamplesValid() const { return Valid(2); }
inline ::NRadEngine::CSymbol64 NRadEngine::CSplineReal::Type() { return RAD_SYM("SplineReal"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CSplineRealArray::ClassName() { return RAD_SYM("CSplineRealArray"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CSplineRealArray::Type() { return RAD_SYM("SplineRealArray"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CSplineVector::Type() { return RAD_SYM("SplineVector"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CSplineVectorArray::ClassName() { return RAD_SYM("CSplineVectorArray"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CSplineVectorArray::Type() { return RAD_SYM("SplineVectorArray"); }
