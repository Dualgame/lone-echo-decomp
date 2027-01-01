#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgindexbuffer.h"
#include "engine/libs/gs/cgmaterial.h"
#include "engine/libs/gs/cgrawindexbuffer.h"
#include "engine/libs/gs/data/cgvertexformat.h"
#include <stddef.h>
namespace NRadEngine { class CGDynamicDrawData; }
namespace NRadEngine { class CGMaterial; }
namespace NRadEngine { class CGVertexFormat; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { class CGRenderCollector; }
namespace NRadEngine { class CGSprite; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class CColorTransform; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGShaderSetInstance; }
namespace NRadEngine {
class CGSpriteRenderer {
public:
    struct SGMaterialDrawData {
    public:
        ::NRadEngine::CSymbol64 materialname;
        ::NRadEngine::CGMaterial material;
        ::NRadEngine::CTable<::NRadEngine::CGDynamicDrawData *> drawdata;
        unsigned __int64 used;
        __int64 references;
        unsigned int renderpool;
        ::NRadEngine::SPad<4> padding;
        SGMaterialDrawData()
            : materialname(-1LL)
            , material()
            , drawdata(NRadEngine::CMemParmsT<unsigned __int64>(0, 0x20, NRadEngine::CMemoryContext::CurrentPtr()))
            , used(0)
            , references(0)
            , renderpool(0xffffffff)
            , padding(0)
        {
        }
    };
    ::NRadEngine::CTable<::NRadEngine::CGSpriteRenderer::SGMaterialDrawData> materials;
    ::NRadEngine::CGVertexFormat format;
    ::NRadEngine::CGIndexBuffer ib;
    ::NRadEngine::CGRawIndexBuffer rawib;
protected:
    ::NRadEngine::CGDynamicDrawData * CreateDrawData(::NRadEngine::CGMaterial &, const ::NRadEngine::CGVertexFormat &, unsigned int);
    void DestroyMaterialDrawData(::NRadEngine::CGSpriteRenderer::SGMaterialDrawData &);
public:
    CGSpriteRenderer() : materials(), format(1), ib(), rawib() {}
    ~CGSpriteRenderer();
    void Initialize();
    void Shutdown();
    void Reset();
    void Render(::NRadEngine::CGRenderer &, ::NRadEngine::CGRenderCollector &, const ::NRadEngine::CGSprite &, int, const ::NRadEngine::C44Matrix &, const ::NRadEngine::CColorTransform &, unsigned int);
    void Render(::NRadEngine::CGRenderer &, ::NRadEngine::CGRenderCollector &, const ::NRadEngine::CGSprite &, int, unsigned int);
    void RenderFinished();
    unsigned __int64 AddMaterial(::NRadEngine::CSymbol64, unsigned int);
    void DerefMaterial(unsigned __int64);
    unsigned __int64 GetMaterialIndex(::NRadEngine::CSymbol64);
    const ::NRadEngine::CGMaterial & GetMaterial(unsigned __int64);
    const ::NRadEngine::CGShaderSetInstance & GetShaderSet(unsigned __int64);
    ::NRadEngine::CSymbol64 GetMaterialName(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CGSpriteRenderer) == 424, "sizeof NRadEngine::CGSpriteRenderer");
static_assert(offsetof(::NRadEngine::CGSpriteRenderer, materials) == 0, "offsetof NRadEngine::CGSpriteRenderer::materials");
static_assert(offsetof(::NRadEngine::CGSpriteRenderer, format) == 56, "offsetof NRadEngine::CGSpriteRenderer::format");
static_assert(offsetof(::NRadEngine::CGSpriteRenderer, ib) == 352, "offsetof NRadEngine::CGSpriteRenderer::ib");
static_assert(offsetof(::NRadEngine::CGSpriteRenderer, rawib) == 376, "offsetof NRadEngine::CGSpriteRenderer::rawib");
static_assert(sizeof(::NRadEngine::CGSpriteRenderer::SGMaterialDrawData) == 232, "sizeof NRadEngine::CGSpriteRenderer::SGMaterialDrawData");
static_assert(offsetof(::NRadEngine::CGSpriteRenderer::SGMaterialDrawData, materialname) == 0, "offsetof NRadEngine::CGSpriteRenderer::SGMaterialDrawData::materialname");
static_assert(offsetof(::NRadEngine::CGSpriteRenderer::SGMaterialDrawData, material) == 8, "offsetof NRadEngine::CGSpriteRenderer::SGMaterialDrawData::material");
static_assert(offsetof(::NRadEngine::CGSpriteRenderer::SGMaterialDrawData, drawdata) == 152, "offsetof NRadEngine::CGSpriteRenderer::SGMaterialDrawData::drawdata");
static_assert(offsetof(::NRadEngine::CGSpriteRenderer::SGMaterialDrawData, used) == 208, "offsetof NRadEngine::CGSpriteRenderer::SGMaterialDrawData::used");
static_assert(offsetof(::NRadEngine::CGSpriteRenderer::SGMaterialDrawData, references) == 216, "offsetof NRadEngine::CGSpriteRenderer::SGMaterialDrawData::references");
static_assert(offsetof(::NRadEngine::CGSpriteRenderer::SGMaterialDrawData, renderpool) == 224, "offsetof NRadEngine::CGSpriteRenderer::SGMaterialDrawData::renderpool");
static_assert(offsetof(::NRadEngine::CGSpriteRenderer::SGMaterialDrawData, padding) == 228, "offsetof NRadEngine::CGSpriteRenderer::SGMaterialDrawData::padding");

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {

}

namespace NRadEngine {
inline CGSpriteRenderer::~CGSpriteRenderer() {}
}
