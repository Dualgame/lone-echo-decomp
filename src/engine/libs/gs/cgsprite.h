#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/cquad.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { class CiRange; }
namespace NRadEngine { enum EPrimType : int; }
namespace NRadEngine { struct SPosTexColor; }
namespace NRadEngine { class CQuad; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CImVector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
class CGSprite : public ::NRadEngine::CResourceInstance {
public:
    ::NRadEngine::CTable<::NRadEngine::CiRange> ranges;
    ::NRadEngine::CTable<::NRadEngine::EPrimType> primtypes;
    ::NRadEngine::CTable<unsigned __int64> matindices;
    ::NRadEngine::CTable<::NRadEngine::SPosTexColor> vertices;
    ::NRadEngine::C2Vector emin;
    ::NRadEngine::C2Vector emax;
protected:
    void Expand(const CQuad &quad)
    {
        Expand(quad.BottomLeft());
        Expand(quad.TopRight());
    }
    void Expand(const C2Vector &point)
    {
        emin = C2Vector::Min(emin, point);
        emax = C2Vector::Max(emax, point);
    }
public:
    CGSprite()
        : CResourceInstance(), ranges(CMemParmsT<unsigned __int64>(0, 32)), primtypes(CMemParmsT<unsigned __int64>(0, 32)), matindices(CMemParmsT<unsigned __int64>(0, 32)), vertices(CMemParmsT<unsigned __int64>(0, 32)),
          emin(FLT_MAX), emax(-FLT_MAX)
    {
    }
    virtual ~CGSprite() {}
    virtual int Load(::NRadEngine::CSymbol64, unsigned int);
    virtual int Unload(unsigned int);
    virtual int Initialize();
    virtual int Shutdown();
    void Reset();
    void SetAllocator(::NRadEngine::CAllocator &);
    unsigned __int64 NumPrimitives() const;
    unsigned __int64 NumVertices(unsigned __int64) const;
    ::NRadEngine::CQuad Extents() const;
    ::NRadEngine::C2Vector VertexPosition(unsigned __int64, unsigned __int64) const;
    ::NRadEngine::C2Vector VertexUV(unsigned __int64, unsigned __int64) const;
    ::NRadEngine::CImVector VertexColor(unsigned __int64, unsigned __int64) const;
    ::NRadEngine::CQuad QuadPositions(unsigned __int64, unsigned __int64);
    ::NRadEngine::CQuad QuadUVs(unsigned __int64, unsigned __int64);
    ::NRadEngine::CImVector QuadVertexColor(unsigned __int64, unsigned __int64, unsigned __int64);
    unsigned __int64 AddPrimitive(::NRadEngine::CSymbol64, ::NRadEngine::EPrimType, unsigned __int64, unsigned int);
    void SetPrimitiveType(unsigned __int64, ::NRadEngine::EPrimType);
    void SetPrimitiveColor(unsigned __int64, const ::NRadEngine::CImVector &);
    void SetVertexPosition(unsigned __int64, unsigned __int64, const ::NRadEngine::C3Vector &);
    void SetVertexColor(unsigned __int64, unsigned int, const ::NRadEngine::CImVector &);
    void SetVertexUV(unsigned __int64, unsigned int, const ::NRadEngine::C2Vector &);
    void RemovePrimitive(unsigned __int64);
    unsigned __int64 AddQuadPrimitive(::NRadEngine::CSymbol64, unsigned __int64, unsigned int);
    void SetQuadFromMaterial(unsigned __int64, unsigned __int64, const ::NRadEngine::C2Vector &, const ::NRadEngine::CImVector &);
    void SetQuad(unsigned __int64, unsigned __int64, const ::NRadEngine::CQuad &, const ::NRadEngine::CQuad &, ::NRadEngine::CImVector);
    void SetQuadPosition(unsigned __int64, unsigned __int64, const ::NRadEngine::CQuad &);
    void SetQuadUVs(unsigned __int64, unsigned __int64, const ::NRadEngine::CQuad &);
    void SetQuadColor(unsigned __int64, unsigned __int64, const ::NRadEngine::CImVector &);
    void SetQuadVertexColor(unsigned __int64, unsigned __int64, unsigned int, const ::NRadEngine::CImVector &);
    void OffsetQuadPosition(unsigned __int64, unsigned __int64, const ::NRadEngine::C2Vector &);
};
}
static_assert(sizeof(::NRadEngine::CGSprite) == 264, "sizeof NRadEngine::CGSprite");
static_assert(offsetof(::NRadEngine::CGSprite, ranges) == 24, "offsetof NRadEngine::CGSprite::ranges");
static_assert(offsetof(::NRadEngine::CGSprite, primtypes) == 80, "offsetof NRadEngine::CGSprite::primtypes");
static_assert(offsetof(::NRadEngine::CGSprite, matindices) == 136, "offsetof NRadEngine::CGSprite::matindices");
static_assert(offsetof(::NRadEngine::CGSprite, vertices) == 192, "offsetof NRadEngine::CGSprite::vertices");
static_assert(offsetof(::NRadEngine::CGSprite, emin) == 248, "offsetof NRadEngine::CGSprite::emin");
static_assert(offsetof(::NRadEngine::CGSprite, emax) == 256, "offsetof NRadEngine::CGSprite::emax");

#include <float.h>
#include "engine/libs/gs/svertextypes.h"
#include "engine/libs/numerics/cirange.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}
