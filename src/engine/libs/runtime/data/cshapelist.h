#pragma once

#include "engine/libs/dyndata/cdynarray.h"
#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdyndata.h"
#include "engine/libs/dyndata/cdyndataroot.h"
#include "engine/libs/dyndata/cdynfixed.h"
#include "engine/libs/dyndata/cdynlist.h"
#include "engine/libs/dyndata/cdynstruct.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSimpleShapeList; }
namespace NRadEngine { class CSimpleShape; }
namespace NRadEngine { class CSplineList; }
namespace NRadEngine { class CSplineData; }
namespace NRadEngine { class CShapeRefArray; }
namespace NRadEngine { class CShapeRef; }
namespace NRadEngine { class CShapeNameRefArray; }
namespace NRadEngine { class CShapeNameRef; }
namespace NRadEngine { template <class T0> class CDynTarget; }
namespace NRadEngine { class CShapeList; }
namespace NRadEngine { class CPointData; }
namespace NRadEngine { class CTransformData; }
namespace NRadEngine { class CSphereData; }
namespace NRadEngine { class CBoxData; }
namespace NRadEngine { class CPOIData; }
namespace NRadEngine { class CShapeListRoot; }
namespace NRadEngine {
class CShapeRef : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CShapeRef::CDef & Definition();
    CShapeRef(const ::NRadEngine::CShapeRef::CDef &, unsigned short);
    CShapeRef();
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CDynOffset shape;
    unsigned int type;
    unsigned int _pad;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CShapeRef) == 24, "sizeof NRadEngine::CShapeRef");
static_assert(offsetof(::NRadEngine::CShapeRef, name) == 0, "offsetof NRadEngine::CShapeRef::name");
static_assert(offsetof(::NRadEngine::CShapeRef, shape) == 8, "offsetof NRadEngine::CShapeRef::shape");
static_assert(offsetof(::NRadEngine::CShapeRef, type) == 16, "offsetof NRadEngine::CShapeRef::type");
static_assert(offsetof(::NRadEngine::CShapeRef, _pad) == 20, "offsetof NRadEngine::CShapeRef::_pad");
static_assert(sizeof(::NRadEngine::CShapeRef::CDef) == 32, "sizeof NRadEngine::CShapeRef::CDef");
namespace NRadEngine {
class CShapeNameRef : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CShapeNameRef::CDef & Definition();
    CShapeNameRef(const ::NRadEngine::CShapeNameRef::CDef &, unsigned short);
    CShapeNameRef();
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CDynOffset shaperef;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CShapeNameRef) == 16, "sizeof NRadEngine::CShapeNameRef");
static_assert(offsetof(::NRadEngine::CShapeNameRef, name) == 0, "offsetof NRadEngine::CShapeNameRef::name");
static_assert(offsetof(::NRadEngine::CShapeNameRef, shaperef) == 8, "offsetof NRadEngine::CShapeNameRef::shaperef");
static_assert(sizeof(::NRadEngine::CShapeNameRef::CDef) == 32, "sizeof NRadEngine::CShapeNameRef::CDef");
namespace NRadEngine {
class CSimpleShapeList : public ::NRadEngine::CDynList {
public:
    class CDef : public ::NRadEngine::CDynList::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CSimpleShapeList(const ::NRadEngine::CSimpleShapeList &);
public:
    CSimpleShapeList(const ::NRadEngine::CSimpleShapeList::CDef &, unsigned __int64);
    CSimpleShapeList();
private:
    const ::NRadEngine::CSimpleShapeList & operator=(const ::NRadEngine::CSimpleShapeList &);
public:
    static const ::NRadEngine::CSimpleShapeList::CDef & Definition();
    const ::NRadEngine::CSimpleShape & operator[](unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CSimpleShapeList) == 8, "sizeof NRadEngine::CSimpleShapeList");
static_assert(sizeof(::NRadEngine::CSimpleShapeList::CDef) == 40, "sizeof NRadEngine::CSimpleShapeList::CDef");
namespace NRadEngine {
class CSplineList : public ::NRadEngine::CDynList {
public:
    class CDef : public ::NRadEngine::CDynList::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CSplineList(const ::NRadEngine::CSplineList &);
public:
    CSplineList(const ::NRadEngine::CSplineList::CDef &, unsigned __int64);
    CSplineList();
private:
    const ::NRadEngine::CSplineList & operator=(const ::NRadEngine::CSplineList &);
public:
    static const ::NRadEngine::CSplineList::CDef & Definition();
    const ::NRadEngine::CSplineData & operator[](unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CSplineList) == 8, "sizeof NRadEngine::CSplineList");
static_assert(sizeof(::NRadEngine::CSplineList::CDef) == 40, "sizeof NRadEngine::CSplineList::CDef");
namespace NRadEngine {
class CShapeRefArray : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CShapeRefArray(const ::NRadEngine::CShapeRefArray &);
public:
    CShapeRefArray(const ::NRadEngine::CShapeRefArray::CDef &, unsigned __int64);
    CShapeRefArray();
private:
    const ::NRadEngine::CShapeRefArray & operator=(const ::NRadEngine::CShapeRefArray &);
public:
    static const CDef &CShapeRefArray::Definition()
    {
        static CDef def(ClassName(), Type(), CShapeRef::Type(), sizeof(CShapeRef));
        return def;
    }
    const ::NRadEngine::CShapeRef & operator[](unsigned __int64) const;
    ::NRadEngine::CShapeRef & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CShapeRefArray) == 16, "sizeof NRadEngine::CShapeRefArray");
static_assert(sizeof(::NRadEngine::CShapeRefArray::CDef) == 48, "sizeof NRadEngine::CShapeRefArray::CDef");
namespace NRadEngine {
class CShapeNameRefArray : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CShapeNameRefArray(const ::NRadEngine::CShapeNameRefArray &);
public:
    CShapeNameRefArray(const ::NRadEngine::CShapeNameRefArray::CDef &, unsigned __int64);
    CShapeNameRefArray();
private:
    const ::NRadEngine::CShapeNameRefArray & operator=(const ::NRadEngine::CShapeNameRefArray &);
public:
    static const CDef &CShapeNameRefArray::Definition()
    {
        static CDef def(ClassName(), Type(), CShapeNameRef::Type(), sizeof(CShapeNameRef));
        return def;
    }
    const ::NRadEngine::CShapeNameRef & operator[](unsigned __int64) const;
    ::NRadEngine::CShapeNameRef & operator[](unsigned __int64);
    static __int64 Compare(const ::NRadEngine::CShapeNameRef &, ::NRadEngine::CSymbol64);
    static __int64 Compare(const ::NRadEngine::CShapeNameRef &, const ::NRadEngine::CShapeNameRef &);
    void Sort();
    unsigned __int64 IndexOf(CSymbol64 name) const
    {
        return BinarySearch<CShapeNameRefArray, CShapeNameRefArray>(*this, (unsigned __int64)count, name);
    }
    unsigned int InsertIndex(::NRadEngine::CSymbol64, unsigned __int64 &) const;
    const ::NRadEngine::CShapeNameRef * Find(::NRadEngine::CSymbol64) const;
    unsigned int Find(const ::NRadEngine::CShapeNameRef * &, ::NRadEngine::CSymbol64) const;
    unsigned int Find(::NRadEngine::CDynTarget<::NRadEngine::CShapeNameRef> &, ::NRadEngine::CSymbol64);
    unsigned int FindOrAdd(::NRadEngine::CDynTarget<::NRadEngine::CShapeNameRef> &, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CShapeNameRefArray) == 16, "sizeof NRadEngine::CShapeNameRefArray");
static_assert(sizeof(::NRadEngine::CShapeNameRefArray::CDef) == 48, "sizeof NRadEngine::CShapeNameRefArray::CDef");
namespace NRadEngine {
class CShapeList : public ::NRadEngine::CDynStruct {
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
    unsigned __int64 Type(unsigned __int64) const;
    unsigned __int64 Type(::NRadEngine::CSymbol64) const;
private:
    CShapeList(const ::NRadEngine::CShapeList &);
public:
    CShapeList(const ::NRadEngine::CShapeList::CDef &, unsigned __int64);
    CShapeList();
private:
    const ::NRadEngine::CShapeList & operator=(const ::NRadEngine::CShapeList &);
public:
    static const CDef & CShapeList::Definition()
    {
        static CDef def;
        return def;
    }
protected:
    unsigned int SimpleShapesValid() const;
    ::NRadEngine::CSymbol64 SimpleShapesType() const;
    const ::NRadEngine::CSimpleShapeList & SimpleShapes() const;
    ::NRadEngine::CSimpleShapeList & SimpleShapes();
    unsigned int SimpleShapesIsA(::NRadEngine::CSymbol64) const;
    unsigned __int64 SimpleShapesCount() const;
    unsigned int SplinesValid() const;
    ::NRadEngine::CSymbol64 SplinesType() const;
    const ::NRadEngine::CSplineList & Splines() const;
    ::NRadEngine::CSplineList & Splines();
    unsigned int SplinesIsA(::NRadEngine::CSymbol64) const;
    unsigned __int64 SplinesCount() const;
    unsigned int ShapeRefsValid() const;
    ::NRadEngine::CSymbol64 ShapeRefsType() const;
    const ::NRadEngine::CShapeRefArray & ShapeRefs() const;
    ::NRadEngine::CShapeRefArray & ShapeRefs();
    unsigned int ShapeRefsIsA(::NRadEngine::CSymbol64) const;
    unsigned __int64 ShapeRefsCount() const { CShapeRefArray *result = CDynStruct::Get<CShapeRefArray>(2); if (!result) return 0; return result->Count(); }
    unsigned int ShapeNameRefsValid() const;
    ::NRadEngine::CSymbol64 ShapeNameRefsType() const;
    const ::NRadEngine::CShapeNameRefArray & ShapeNameRefs() const;
    ::NRadEngine::CShapeNameRefArray & ShapeNameRefs();
    unsigned int ShapeNameRefsIsA(::NRadEngine::CSymbol64) const;
    unsigned __int64 ShapeNameRefsCount() const;
public:
    unsigned __int64 IndexOfName(::NRadEngine::CSymbol64) const;
    unsigned __int64 Count() const;
    ::NRadEngine::CSymbol64 Name(unsigned __int64) const;
    const ::NRadEngine::CPointData * Point(unsigned __int64) const;
    const ::NRadEngine::CPointData * Point(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CTransformData * Transform(unsigned __int64) const;
    const ::NRadEngine::CTransformData * Transform(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CSplineData * Spline(unsigned __int64) const;
    const ::NRadEngine::CSplineData * Spline(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CSphereData * Sphere(unsigned __int64) const;
    const ::NRadEngine::CSphereData * Sphere(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CBoxData * Box(unsigned __int64) const;
    const ::NRadEngine::CBoxData * Box(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CPOIData * POI(unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CShapeList) == 8, "sizeof NRadEngine::CShapeList");
static_assert(sizeof(::NRadEngine::CShapeList::CDef) == 32, "sizeof NRadEngine::CShapeList::CDef");
namespace NRadEngine {
class CShapeListRoot : public ::NRadEngine::CDynDataRoot {
public:
    class CDef : public ::NRadEngine::CDynDataRoot::CDef {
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
    CShapeListRoot(const ::NRadEngine::CShapeListRoot &);
public:
    CShapeListRoot(const ::NRadEngine::CShapeListRoot::CDef &, unsigned __int64);
    CShapeListRoot();
private:
    const ::NRadEngine::CShapeListRoot & operator=(const ::NRadEngine::CShapeListRoot &);
public:
    static const ::NRadEngine::CShapeListRoot::CDef & Definition();
    unsigned int ShapeListValid() const;
    ::NRadEngine::CSymbol64 ShapeListType() const;
    const ::NRadEngine::CShapeList & ShapeList() const;
    ::NRadEngine::CShapeList & ShapeList();
    unsigned int ShapeListIsA(::NRadEngine::CSymbol64) const;
};
}
static_assert(sizeof(::NRadEngine::CShapeListRoot) == 16, "sizeof NRadEngine::CShapeListRoot");
static_assert(sizeof(::NRadEngine::CShapeListRoot::CDef) == 32, "sizeof NRadEngine::CShapeListRoot::CDef");

namespace NRadEngine {
inline CSymbol64 CShapeList::ClassName()
{
    return RAD_SYM("CShapeList");
}

inline CSymbol64 CShapeList::Type()
{
    return RAD_SYM("ShapeList");
}

inline CShapeList::CDef::CDef()
    : CDynStruct::CDef(CShapeList::ClassName(), CShapeList::Type())
{
}

}

#include "engine/libs/essentials/utils.h"
namespace NRadEngine {
inline unsigned __int64 CShapeList::IndexOfName(CSymbol64 name) const {
    if (!ShapeNameRefsValid())
        return (unsigned __int64)-1;
    const unsigned __int64 namerefidx = ShapeNameRefs().IndexOf(name);
    if (namerefidx == (unsigned __int64)-1)
        return (unsigned __int64)-1;
    const char *ptr = ShapeNameRefs()[namerefidx].shaperef.Pointer();
    const __int64 diff = ptr - (const char *)&ShapeRefs()[0];
    return diff / sizeof(CShapeRef);
}
}

namespace NRadEngine {
inline const CShapeNameRefArray &CShapeList::ShapeNameRefs() const { const CShapeNameRefArray *result = CDynStruct::Get<const CShapeNameRefArray>(3); RAD_ASSERT(result != 0); return *result; }
}

namespace NRadEngine {
inline const CShapeRefArray &CShapeList::ShapeRefs() const { const CShapeRefArray *result = CDynStruct::Get<const CShapeRefArray>(2); RAD_ASSERT(result != 0); return *result; }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline __int64 CShapeNameRefArray::Compare(const CShapeNameRef &item, CSymbol64 name) { return item.name < name ? -1 : (name < item.name ? 1 : 0); }
}
namespace NRadEngine {
}
#include "engine/libs/dyndata/cdynarray.h"
#include "engine/libs/dyndata/cdyndata.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
inline CShapeRefArray::CDef::CDef(CSymbol64 classname_, CSymbol64 type_, CSymbol64 contains_, unsigned __int64 itemsize_) : CDynArray::CDef(classname_, type_, contains_, itemsize_)
{
    for (unsigned __int64 i = 0; i < sizeof(pad); ++i)
        pad[i] = 0;
}
inline const CShapeRef &CShapeRefArray::operator[](unsigned __int64 index) const
{
    const CShapeRef *result = (const CShapeRef *)Get(index);
    RAD_ASSERT(result != 0);
    return *result;
}
inline const CDynBase::CDef *CShapeRefArray::CDef::Parent() const { return &CDynArray::Definition(); }
inline CShapeNameRefArray::CDef::CDef(CSymbol64 classname_, CSymbol64 type_, CSymbol64 contains_, unsigned __int64 itemsize_) : CDynArray::CDef(classname_, type_, contains_, itemsize_)
{
    for (unsigned __int64 i = 0; i < sizeof(pad); ++i)
        pad[i] = 0;
}
inline const CShapeNameRef &CShapeNameRefArray::operator[](unsigned __int64 index) const
{
    const CShapeNameRef *result = (const CShapeNameRef *)Get(index);
    RAD_ASSERT(result != 0);
    return *result;
}
inline unsigned int CShapeList::CDef::IsValidType(unsigned __int64 index, CSymbol64 type) const
{
    do { } while (0);
    if (index == 0 && type == CSimpleShapeList::Type())
        return 1;
    if (index == 1 && type == CSplineList::Type())
        return 1;
    if (index == 2 && type == CShapeRefArray::Type())
        return 1;
    if (index == 3 && type == CShapeNameRefArray::Type())
        return 1;
    return CDynStruct::Definition().IsValidType(index, type);
}
inline const CTransformData *CShapeList::Transform(unsigned __int64 index) const
{
    if (ShapeRefsCount() <= index)
        return 0;
    const CShapeRef &ref = ShapeRefs()[index];
    if (ref.type != 1)
        return 0;
    return (const CTransformData *)ref.shape.Pointer();
}
inline const CSplineData *CShapeList::Spline(unsigned __int64 index) const
{
    if (ShapeRefsCount() <= index)
        return 0;
    const CShapeRef &ref = ShapeRefs()[index];
    if (ref.type != 2)
        return 0;
    return (const CSplineData *)ref.shape.Pointer();
}
inline const CSphereData *CShapeList::Sphere(unsigned __int64 index) const
{
    if (ShapeRefsCount() <= index)
        return 0;
    const CShapeRef &ref = ShapeRefs()[index];
    if (ref.type != 3)
        return 0;
    return (const CSphereData *)ref.shape.Pointer();
}
inline const CBoxData *CShapeList::Box(unsigned __int64 index) const
{
    if (ShapeRefsCount() <= index)
        return 0;
    const CShapeRef &ref = ShapeRefs()[index];
    if (ref.type != 4)
        return 0;
    return (const CBoxData *)ref.shape.Pointer();
}
}

inline const ::NRadEngine::CTransformData *NRadEngine::CShapeList::Transform(::NRadEngine::CSymbol64 name) const { return Transform(IndexOfName(name)); }
inline const ::NRadEngine::CSplineData *NRadEngine::CShapeList::Spline(::NRadEngine::CSymbol64 name) const { return Spline(IndexOfName(name)); }

namespace NRadEngine {
inline const CDynBase::CDef *CShapeList::CDef::Parent() const { return &CDynStruct::Definition(); }
}

namespace NRadEngine {
inline unsigned __int64 CShapeList::CDef::Count() const { return 4; }
}

namespace NRadEngine {
inline const ::NRadEngine::CDynBase::CDef *CShapeNameRefArray::CDef::Parent() const { return &CDynArray::Definition(); }
}

namespace NRadEngine {
inline CShapeList &CShapeListRoot::ShapeList() { return *Get<CShapeList>(1); }
inline unsigned __int64 CShapeList::Type(unsigned __int64 index) const {
    if (ShapeRefsCount() <= index) return 6;
    const CShapeRef &ref = ShapeRefs()[index];
    return ref.type;
}
}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned __int64 NRadEngine::CShapeList::Count() const { return ShapeRefsCount(); }
inline unsigned int NRadEngine::CShapeList::ShapeNameRefsValid() const { return Valid(3); }
inline ::NRadEngine::CSymbol64 NRadEngine::CShapeNameRef::Type() { return RAD_SYM("ShapeNameRef"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CShapeNameRefArray::ClassName() { return RAD_SYM("CShapeNameRefArray"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CShapeNameRefArray::Type() { return RAD_SYM("ShapeNameRefArray"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CShapeRef::Type() { return RAD_SYM("ShapeRef"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CShapeRefArray::ClassName() { return RAD_SYM("CShapeRefArray"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CShapeRefArray::Type() { return RAD_SYM("ShapeRefArray"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CSimpleShapeList::Type() { return RAD_SYM("SimpleShapeList"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CSplineList::Type() { return RAD_SYM("SplineList"); }
