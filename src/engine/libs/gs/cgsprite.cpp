#include "numerics/cirange.h"
#include "gs/cgsprite.h"
#include "gs/svertextypes.h"
#include "gs/cgspriterenderer.h"
#include "essentials/cglobal.h"
#include "engine/libs/numerics/cimvector.h"

namespace NRadEngine {
int CGSprite::Load(::NRadEngine::CSymbol64, unsigned int) { return 0; }
}
namespace NRadEngine {
int CGSprite::Unload(unsigned int) { return 0; }
}

namespace NRadEngine {
int CGSprite::Initialize() { return 0; }
}
namespace NRadEngine {
int CGSprite::Shutdown()
{
    unsigned __int64 used = matindices.Used();
    for (unsigned __int64 i = 0; i < used; ++i)
        CGlobal<CGSpriteRenderer>::Instance()->DerefMaterial(matindices[i]);
    ranges.RemoveAll();
    matindices.RemoveAll();
    primtypes.RemoveAll();
    vertices.RemoveAll();
    return 0;
}
}

namespace NRadEngine {
void CGSprite::Reset()
{
    OutputError(Shutdown(), NWriteLog::eError);
    OutputError(Initialize(), NWriteLog::eError);
}
}

namespace NRadEngine {
unsigned __int64 CGSprite::AddPrimitive(CSymbol64 material, EPrimType primtype, unsigned __int64 numverts, unsigned int flags)
{
    const unsigned int start = (unsigned int)vertices.Used();
    ranges.Grow(CiRange(start, start + (unsigned int)numverts));
    primtypes.Grow(primtype);
    const unsigned __int64 matidx = CGlobal<CGSpriteRenderer>::Instance()->AddMaterial(material, flags);
    matindices.Grow(matidx);
    vertices.Grow((const SPosTexColor *)0, numverts);
    return ranges.Used() - 1;
}
}

namespace NRadEngine {
unsigned __int64 CGSprite::AddQuadPrimitive(CSymbol64 matid, unsigned __int64 numquads, unsigned int text)
{
    return AddPrimitive(matid, (EPrimType)4, numquads * 6, text);
}
}

namespace NRadEngine {
void CGSprite::SetQuad(unsigned __int64 prim, unsigned __int64 ix, const CQuad &pos, const CQuad &uv, CImVector color)
{
    SetQuadPosition(prim, ix, pos);
    SetQuadUVs(prim, ix, uv);
    SetQuadColor(prim, ix, color);
}
}

namespace NRadEngine {
void CGSprite::SetQuadPosition(unsigned __int64 prim, unsigned __int64 ix, const CQuad &pos)
{
    RAD_ASSERT(prim < ranges.Used());
    RAD_ASSERT((ix * 6 + 5) < (unsigned __int64)ranges[prim].Magnitude());
    unsigned __int64 start = ranges[prim].Low() + ix * 6;
    vertices[start++].pos = C3Vector(pos.BottomLeft());
    vertices[start++].pos = C3Vector(pos.BottomRight());
    vertices[start++].pos = C3Vector(pos.TopRight());
    vertices[start++].pos = C3Vector(pos.TopRight());
    vertices[start++].pos = C3Vector(pos.TopLeft());
    vertices[start++].pos = C3Vector(pos.BottomLeft());
    Expand(pos);
}
}

namespace NRadEngine {
void CGSprite::SetQuadUVs(unsigned __int64 prim, unsigned __int64 ix, const CQuad &uv) {
    RAD_ASSERT(prim < ranges.Used());
    unsigned __int64 start = ranges[prim].Low() + ix * 6;
    vertices[start++].uv = uv.BottomLeft();
    vertices[start++].uv = uv.BottomRight();
    vertices[start++].uv = uv.TopRight();
    vertices[start++].uv = uv.TopRight();
    vertices[start++].uv = uv.TopLeft();
    vertices[start++].uv = uv.BottomLeft();
}
}

namespace NRadEngine {
inline void CGSprite::SetQuadColor(unsigned __int64 prim, unsigned __int64 ix, const CImVector &color)
{
    const unsigned __int64 base = ranges[prim].Low() + ix * 6;
    for (unsigned __int64 i = 0; i < 6; ++i)
        vertices[base + i].color = color;
}
}
