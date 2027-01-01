#pragma once

#include "engine/libs/essentials/inspect.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/io/serialize.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/runtime/data/ssplinedata.h"
namespace NRadEngine {
template <class T0> struct SShapeListT {
    static const unsigned __int64 kDataVersion;
    CMap<CSymbol64, unsigned __int64> nodeidlookup;
    CMap<CSymbol64, unsigned __int64> namelookup;
    CTableXT<T0> list;
    SShapeListT() {}
    unsigned __int64 Index(CSymbol64 id) const { return nodeidlookup.FindKey(id); }
    void LookupRange(CSymbol64 name, unsigned __int64 &start, unsigned __int64 &end) const {
        if (namelookup.FindKey(name, start)) {
            end = start;
            while (start > 0 && namelookup[start - 1].identifier == name)
                --start;
            while (end < namelookup.Used() && namelookup[end].identifier == name)
                ++end;
        } else {
            start = (unsigned __int64)-1;
            end = (unsigned __int64)-1;
        }
    }
    unsigned __int64 Used() const { return list.Used(); }
    const T0 &operator[](unsigned __int64) const;
    const T0 *Shape(CSymbol64 id) const {
        unsigned __int64 index;
        if (nodeidlookup.FindKey(id, index))
            return &list[nodeidlookup.GetValue(index)];
        return 0;
    }
    unsigned __int64 Count(CSymbol64 name) const {
        unsigned __int64 start, end;
        LookupRange(name, start, end);
        unsigned __int64 count = end - start;
        if (nodeidlookup.FindKey(name) != (unsigned __int64)-1)
            ++count;
        return count;
    }
    void Shapes(CSymbol64 name, CTable<const T0 *> &shapes) const {
        unsigned __int64 start, end;
        LookupRange(name, start, end);
        for (unsigned __int64 i = start; i < end; ++i)
            shapes.Grow(&list[namelookup[i].value]);
        unsigned __int64 index = nodeidlookup.FindKey(name);
        if (index != (unsigned __int64)-1)
            shapes.Grow(&list[nodeidlookup[index].value]);
    }
    void Shapes(CSymbol64 name, CTable<T0> &shapes) const {
        unsigned __int64 start, end;
        LookupRange(name, start, end);
        for (unsigned __int64 i = start; i < end; ++i)
            shapes.Grow(list[namelookup[i].value]);
        unsigned __int64 index = nodeidlookup.FindKey(name);
        if (index != (unsigned __int64)-1)
            shapes.Grow(list[nodeidlookup[index].value]);
    }
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT(nodeidlookup);
        RAD_INSPECT(namelookup);
        RAD_INSPECT(list);
        return 0;
    }
    void Detach() {
        nodeidlookup.Detach();
        namelookup.Detach();
        list.Detach();
    }
    int Serialize(CSerializer &s) {
        RAD_RETURN_ON_ERROR(SerializeItem(s, nodeidlookup, RAD_SYM("nodeidlookup")));
        RAD_RETURN_ON_ERROR(SerializeItem(s, namelookup, RAD_SYM("namelookup")));
        RAD_RETURN_ON_ERROR(SerializeItem(s, list, RAD_SYM("list")));
        return 0;
    }
};
}

#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> struct SShapeListT; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { struct SSplineData; }
namespace NRadEngine { class CStream; }
typedef ::NRadEngine::SShapeListT<::NRadEngine::C3Vector> NRadEngine_SShapeListT_NRadEngine_C3Vector;
typedef ::NRadEngine::SShapeListT<::NRadEngine::CTransfQ> NRadEngine_SShapeListT_NRadEngine_CTransfQ;
typedef ::NRadEngine::SShapeListT<::NRadEngine::CSphere> NRadEngine_SShapeListT_NRadEngine_CSphere;
typedef ::NRadEngine::SShapeListT<::NRadEngine::COBB> NRadEngine_SShapeListT_NRadEngine_COBB;
typedef ::NRadEngine::SShapeListT<::NRadEngine::SSplineData> NRadEngine_SShapeListT_NRadEngine_SSplineData;
static_assert(sizeof(::NRadEngine_SShapeListT_NRadEngine_C3Vector) == 184, "sizeof NRadEngine_SShapeListT_NRadEngine_C3Vector");
static_assert(offsetof(::NRadEngine_SShapeListT_NRadEngine_C3Vector, nodeidlookup) == 0, "offsetof NRadEngine_SShapeListT_NRadEngine_C3Vector::nodeidlookup");
static_assert(offsetof(::NRadEngine_SShapeListT_NRadEngine_C3Vector, namelookup) == 64, "offsetof NRadEngine_SShapeListT_NRadEngine_C3Vector::namelookup");
static_assert(offsetof(::NRadEngine_SShapeListT_NRadEngine_C3Vector, list) == 128, "offsetof NRadEngine_SShapeListT_NRadEngine_C3Vector::list");
namespace NRadEngine {
struct SPointList : public ::NRadEngine::SShapeListT<::NRadEngine::C3Vector> {
public:
    static const unsigned __int64 kDataVersion;
};
}
static_assert(sizeof(::NRadEngine::SPointList) == 184, "sizeof NRadEngine::SPointList");
static_assert(sizeof(::NRadEngine_SShapeListT_NRadEngine_CTransfQ) == 184, "sizeof NRadEngine_SShapeListT_NRadEngine_CTransfQ");
static_assert(offsetof(::NRadEngine_SShapeListT_NRadEngine_CTransfQ, nodeidlookup) == 0, "offsetof NRadEngine_SShapeListT_NRadEngine_CTransfQ::nodeidlookup");
static_assert(offsetof(::NRadEngine_SShapeListT_NRadEngine_CTransfQ, namelookup) == 64, "offsetof NRadEngine_SShapeListT_NRadEngine_CTransfQ::namelookup");
static_assert(offsetof(::NRadEngine_SShapeListT_NRadEngine_CTransfQ, list) == 128, "offsetof NRadEngine_SShapeListT_NRadEngine_CTransfQ::list");
namespace NRadEngine {
struct STransformList : public ::NRadEngine::SShapeListT<::NRadEngine::CTransfQ> {
public:
    static const unsigned __int64 kDataVersion;
};
}
static_assert(sizeof(::NRadEngine::STransformList) == 184, "sizeof NRadEngine::STransformList");
static_assert(sizeof(::NRadEngine_SShapeListT_NRadEngine_CSphere) == 184, "sizeof NRadEngine_SShapeListT_NRadEngine_CSphere");
static_assert(offsetof(::NRadEngine_SShapeListT_NRadEngine_CSphere, nodeidlookup) == 0, "offsetof NRadEngine_SShapeListT_NRadEngine_CSphere::nodeidlookup");
static_assert(offsetof(::NRadEngine_SShapeListT_NRadEngine_CSphere, namelookup) == 64, "offsetof NRadEngine_SShapeListT_NRadEngine_CSphere::namelookup");
static_assert(offsetof(::NRadEngine_SShapeListT_NRadEngine_CSphere, list) == 128, "offsetof NRadEngine_SShapeListT_NRadEngine_CSphere::list");
namespace NRadEngine {
struct SSphereList : public ::NRadEngine::SShapeListT<::NRadEngine::CSphere> {
public:
    static const unsigned __int64 kDataVersion;
};
}
static_assert(sizeof(::NRadEngine::SSphereList) == 184, "sizeof NRadEngine::SSphereList");
static_assert(sizeof(::NRadEngine_SShapeListT_NRadEngine_COBB) == 184, "sizeof NRadEngine_SShapeListT_NRadEngine_COBB");
static_assert(offsetof(::NRadEngine_SShapeListT_NRadEngine_COBB, nodeidlookup) == 0, "offsetof NRadEngine_SShapeListT_NRadEngine_COBB::nodeidlookup");
static_assert(offsetof(::NRadEngine_SShapeListT_NRadEngine_COBB, namelookup) == 64, "offsetof NRadEngine_SShapeListT_NRadEngine_COBB::namelookup");
static_assert(offsetof(::NRadEngine_SShapeListT_NRadEngine_COBB, list) == 128, "offsetof NRadEngine_SShapeListT_NRadEngine_COBB::list");
namespace NRadEngine {
struct SBoxList : public ::NRadEngine::SShapeListT<::NRadEngine::COBB> {
public:
    static const unsigned __int64 kDataVersion;
};
}
static_assert(sizeof(::NRadEngine::SBoxList) == 184, "sizeof NRadEngine::SBoxList");
static_assert(sizeof(::NRadEngine_SShapeListT_NRadEngine_SSplineData) == 184, "sizeof NRadEngine_SShapeListT_NRadEngine_SSplineData");
static_assert(offsetof(::NRadEngine_SShapeListT_NRadEngine_SSplineData, nodeidlookup) == 0, "offsetof NRadEngine_SShapeListT_NRadEngine_SSplineData::nodeidlookup");
static_assert(offsetof(::NRadEngine_SShapeListT_NRadEngine_SSplineData, namelookup) == 64, "offsetof NRadEngine_SShapeListT_NRadEngine_SSplineData::namelookup");
static_assert(offsetof(::NRadEngine_SShapeListT_NRadEngine_SSplineData, list) == 128, "offsetof NRadEngine_SShapeListT_NRadEngine_SSplineData::list");
namespace NRadEngine {
struct SSplineList : public ::NRadEngine::SShapeListT<::NRadEngine::SSplineData> {
public:
    static const unsigned __int64 kDataVersion;
};
}
static_assert(sizeof(::NRadEngine::SSplineList) == 184, "sizeof NRadEngine::SSplineList");
namespace NRadEngine {
struct SShapeLists {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SPointList pointlist;
    ::NRadEngine::STransformList transformlist;
    ::NRadEngine::SSphereList spherelist;
    ::NRadEngine::SBoxList boxlist;
    ::NRadEngine::SSplineList splinelist;
    unsigned __int64 ShapeCount() const;
    const ::NRadEngine::C3Vector * Point(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CTransfQ * Transform(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CSphere * Sphere(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::COBB * Box(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::SSplineData * Spline(::NRadEngine::CSymbol64) const;
    unsigned __int64 PointCount(::NRadEngine::CSymbol64) const;
    unsigned __int64 TransformCount(::NRadEngine::CSymbol64) const;
    unsigned __int64 SphereCount(::NRadEngine::CSymbol64) const;
    unsigned __int64 BoxCount(::NRadEngine::CSymbol64) const;
    unsigned __int64 SplineCount(::NRadEngine::CSymbol64) const;
    void Points(::NRadEngine::CSymbol64, ::NRadEngine::CTable<::NRadEngine::C3Vector const *> &) const;
    void Points(::NRadEngine::CSymbol64, ::NRadEngine::CTable<::NRadEngine::C3Vector> &) const;
    void Transforms(::NRadEngine::CSymbol64, ::NRadEngine::CTable<::NRadEngine::CTransfQ const *> &) const;
    void Transforms(::NRadEngine::CSymbol64, ::NRadEngine::CTable<::NRadEngine::CTransfQ> &) const;
    void Spheres(::NRadEngine::CSymbol64, ::NRadEngine::CTable<::NRadEngine::CSphere const *> &) const;
    void Spheres(::NRadEngine::CSymbol64, ::NRadEngine::CTable<::NRadEngine::CSphere> &) const;
    void Boxes(::NRadEngine::CSymbol64, ::NRadEngine::CTable<::NRadEngine::COBB const *> &) const;
    void Boxes(::NRadEngine::CSymbol64, ::NRadEngine::CTable<::NRadEngine::COBB> &) const;
    void Splines(::NRadEngine::CSymbol64, ::NRadEngine::CTable<::NRadEngine::SSplineData const *> &) const;
    void Splines(::NRadEngine::CSymbol64, ::NRadEngine::CTable<::NRadEngine::SSplineData> &) const;
    void Detach();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SShapeLists) == 920, "sizeof NRadEngine::SShapeLists");
static_assert(offsetof(::NRadEngine::SShapeLists, pointlist) == 0, "offsetof NRadEngine::SShapeLists::pointlist");
static_assert(offsetof(::NRadEngine::SShapeLists, transformlist) == 184, "offsetof NRadEngine::SShapeLists::transformlist");
static_assert(offsetof(::NRadEngine::SShapeLists, spherelist) == 368, "offsetof NRadEngine::SShapeLists::spherelist");
static_assert(offsetof(::NRadEngine::SShapeLists, boxlist) == 552, "offsetof NRadEngine::SShapeLists::boxlist");
static_assert(offsetof(::NRadEngine::SShapeLists, splinelist) == 736, "offsetof NRadEngine::SShapeLists::splinelist");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SShapeLists::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(pointlist);
    RAD_INSPECT(transformlist);
    RAD_INSPECT(spherelist);
    RAD_INSPECT(boxlist);
    RAD_INSPECT(splinelist);
    return 0;
}
}

namespace NRadEngine {
inline void SShapeLists::Boxes(CSymbol64 name, CTable<const COBB *> &boxes) const { boxlist.Shapes(name, boxes); }
inline void SShapeLists::Spheres(CSymbol64 name, CTable<const CSphere *> &spheres) const { spherelist.Shapes(name, spheres); }
inline void SShapeLists::Spheres(CSymbol64 name, CTable<CSphere> &spheres) const { spherelist.Shapes(name, spheres); }
}

inline void NRadEngine::SShapeLists::Points(CSymbol64 name, CTable<C3Vector> &points) const { pointlist.Shapes(name, points); }
inline void NRadEngine::SShapeLists::Transforms(CSymbol64 name, CTable<CTransfQ> &transforms) const { transformlist.Shapes(name, transforms); }

namespace NRadEngine {
inline void SShapeLists::Points(CSymbol64 name, CTable<const C3Vector *> &points) const { pointlist.Shapes(name, points); }
inline void SShapeLists::Transforms(CSymbol64 name, CTable<const CTransfQ *> &transforms) const { transformlist.Shapes(name, transforms); }
}

#include "engine/libs/essentials/csymbol64.h"
inline const ::NRadEngine::COBB * NRadEngine::SShapeLists::Box(::NRadEngine::CSymbol64 a0) const { return boxlist.Shape(a0); }
inline unsigned __int64 NRadEngine::SShapeLists::BoxCount(::NRadEngine::CSymbol64 a0) const { return boxlist.Count(a0); }
inline unsigned __int64 NRadEngine::SShapeLists::PointCount(::NRadEngine::CSymbol64 a0) const { return pointlist.Count(a0); }
inline const ::NRadEngine::CSphere * NRadEngine::SShapeLists::Sphere(::NRadEngine::CSymbol64 a0) const { return spherelist.Shape(a0); }
inline unsigned __int64 NRadEngine::SShapeLists::SphereCount(::NRadEngine::CSymbol64 a0) const { return spherelist.Count(a0); }
inline unsigned __int64 NRadEngine::SShapeLists::TransformCount(::NRadEngine::CSymbol64 a0) const { return transformlist.Count(a0); }
