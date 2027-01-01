#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CPlane; }
namespace NRadEngine {
class CConvexHullBuilder {
public:
    struct SFace {
    public:
        unsigned int idx;
        unsigned int cnt;
        unsigned int flags;
        SFace(unsigned int, unsigned int);
    };
    struct SEdge {
    public:
        unsigned int p0;
        unsigned int p1;
        unsigned int flags;
        SEdge(unsigned int, unsigned int);
    };
    struct SVertex {
    public:
        ::NRadEngine::C3Vector pos;
        unsigned int flags;
        SVertex(const ::NRadEngine::C3Vector &);
    };
    ::NRadEngine::CTable<::NRadEngine::CConvexHullBuilder::SVertex> verts;
    ::NRadEngine::CTable<::NRadEngine::CConvexHullBuilder::SEdge> edges;
    ::NRadEngine::CTable<::NRadEngine::CConvexHullBuilder::SFace> faces;
    ::NRadEngine::CTable<unsigned int> edgeidx;
    CConvexHullBuilder();
    void SetAABB(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    void SetTriangle(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    void Cut(const ::NRadEngine::CPlane &);
    unsigned int Valid() const;
    void ReserveParts(unsigned __int64);
    void ReserveEdges(unsigned __int64);
    void ReserveTriangles(unsigned __int64);
    void AddPart(const ::NRadEngine::C3Vector &);
    void AddEdge(unsigned int, unsigned int);
    void AddTriangle(unsigned int, unsigned int, unsigned int);
    ::NRadEngine::C3Vector VolumetricCenter() const;
};
}
static_assert(sizeof(::NRadEngine::CConvexHullBuilder) == 224, "sizeof NRadEngine::CConvexHullBuilder");
static_assert(offsetof(::NRadEngine::CConvexHullBuilder, verts) == 0, "offsetof NRadEngine::CConvexHullBuilder::verts");
static_assert(offsetof(::NRadEngine::CConvexHullBuilder, edges) == 56, "offsetof NRadEngine::CConvexHullBuilder::edges");
static_assert(offsetof(::NRadEngine::CConvexHullBuilder, faces) == 112, "offsetof NRadEngine::CConvexHullBuilder::faces");
static_assert(offsetof(::NRadEngine::CConvexHullBuilder, edgeidx) == 168, "offsetof NRadEngine::CConvexHullBuilder::edgeidx");
static_assert(sizeof(::NRadEngine::CConvexHullBuilder::SVertex) == 16, "sizeof NRadEngine::CConvexHullBuilder::SVertex");
static_assert(offsetof(::NRadEngine::CConvexHullBuilder::SVertex, pos) == 0, "offsetof NRadEngine::CConvexHullBuilder::SVertex::pos");
static_assert(offsetof(::NRadEngine::CConvexHullBuilder::SVertex, flags) == 12, "offsetof NRadEngine::CConvexHullBuilder::SVertex::flags");
static_assert(sizeof(::NRadEngine::CConvexHullBuilder::SEdge) == 12, "sizeof NRadEngine::CConvexHullBuilder::SEdge");
static_assert(offsetof(::NRadEngine::CConvexHullBuilder::SEdge, p0) == 0, "offsetof NRadEngine::CConvexHullBuilder::SEdge::p0");
static_assert(offsetof(::NRadEngine::CConvexHullBuilder::SEdge, p1) == 4, "offsetof NRadEngine::CConvexHullBuilder::SEdge::p1");
static_assert(offsetof(::NRadEngine::CConvexHullBuilder::SEdge, flags) == 8, "offsetof NRadEngine::CConvexHullBuilder::SEdge::flags");
static_assert(sizeof(::NRadEngine::CConvexHullBuilder::SFace) == 12, "sizeof NRadEngine::CConvexHullBuilder::SFace");
static_assert(offsetof(::NRadEngine::CConvexHullBuilder::SFace, idx) == 0, "offsetof NRadEngine::CConvexHullBuilder::SFace::idx");
static_assert(offsetof(::NRadEngine::CConvexHullBuilder::SFace, cnt) == 4, "offsetof NRadEngine::CConvexHullBuilder::SFace::cnt");
static_assert(offsetof(::NRadEngine::CConvexHullBuilder::SFace, flags) == 8, "offsetof NRadEngine::CConvexHullBuilder::SFace::flags");
