#pragma once

#include "engine/libs/gs/cgmaterial.h"
#include "engine/libs/gs/cgtexture.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/cimvector.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { class CFontResource; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct STextSpec; }
namespace NRadEngine { class CQuad; }
namespace NRadEngine { class CGSprite; }
namespace NRadEngine { class CGTexture; }
namespace NRadEngine {
struct STextSpec {
public:
    ::NRadEngine::CImVector color;
    ::NRadEngine::C2Vector pivot;
    ::NRadEngine::C2Vector offset;
    unsigned int alignment;
    STextSpec();
};
}
static_assert(sizeof(::NRadEngine::STextSpec) == 24, "sizeof NRadEngine::STextSpec");
static_assert(offsetof(::NRadEngine::STextSpec, color) == 0, "offsetof NRadEngine::STextSpec::color");
static_assert(offsetof(::NRadEngine::STextSpec, pivot) == 4, "offsetof NRadEngine::STextSpec::pivot");
static_assert(offsetof(::NRadEngine::STextSpec, offset) == 12, "offsetof NRadEngine::STextSpec::offset");
static_assert(offsetof(::NRadEngine::STextSpec, alignment) == 20, "offsetof NRadEngine::STextSpec::alignment");
namespace NRadEngine {
class CFont : public ::NRadEngine::CResourceInstance {
public:
    ::NRadEngine::CFontResource * resource;
    ::NRadEngine::CGMaterial material;
    ::NRadEngine::CGTexture texture;
protected:
    int LoadFont(::NRadEngine::CSymbol64);
    void GetTextExtents(const char *, const ::NRadEngine::STextSpec &, ::NRadEngine::CQuad &, unsigned __int64 &, float &, float &) const;
public:
    CFont();
    virtual ~CFont();
    virtual int Load(::NRadEngine::CSymbol64, unsigned int);
    virtual int Unload(unsigned int);
    virtual int Initialize();
    virtual int Shutdown();
    unsigned __int64 Print(::NRadEngine::CGSprite &, const char *, const ::NRadEngine::STextSpec &, ::NRadEngine::CQuad *);
    void MeasureString(const char *, ::NRadEngine::CQuad &, const ::NRadEngine::STextSpec &);
    const ::NRadEngine::CFontResource * Resource() const;
    const ::NRadEngine::CGTexture & Texture() const;
};
}
static_assert(sizeof(::NRadEngine::CFont) == 200, "sizeof NRadEngine::CFont");
static_assert(offsetof(::NRadEngine::CFont, resource) == 24, "offsetof NRadEngine::CFont::resource");
static_assert(offsetof(::NRadEngine::CFont, material) == 32, "offsetof NRadEngine::CFont::material");
static_assert(offsetof(::NRadEngine::CFont, texture) == 176, "offsetof NRadEngine::CFont::texture");
