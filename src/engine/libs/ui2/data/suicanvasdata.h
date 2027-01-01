#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/containers/cstringtable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/cquad.h"
#include <stddef.h>
namespace NRadEngine { class CQuad; }
namespace NRadEngine { struct SUI2Primitive; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
enum EUICoordinateSpace : int { eCanvasSpace = 0, eUVSpace = 1, eWorldSpace = 2 };
}
namespace NRadEngine {
struct SUI2Primitive {
    union UData;
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 name;
    unsigned int type;
    ::NRadEngine::CFlagsT<unsigned int,1> disabled;
    ::NRadEngine::CQuad quad;
    ::NRadEngine::CQuad anchor;
    ::NRadEngine::CQuad anchoroffset;
    ::NRadEngine::C2Vector pivot;
    unsigned int parentid;
    unsigned int id;
    unsigned int childcount;
    unsigned int interactive;
    float zdepth;
    ::NRadEngine::SPad<4> pad;
    union UData {
    public:
        struct SChildCanvas;
        struct SRenderPool;
        struct SEndMask;
        struct SMask;
        struct SSprite;
        struct SPanel;
        struct SText;
        struct SChildCanvas {
        public:
            ::NRadEngine::CSymbol64 assetname;
            unsigned __int64 childid;
            ::NRadEngine::SPad<32> pad_;
        };
        struct SRenderPool {
        public:
            unsigned int type;
            ::NRadEngine::SPad<44> pad_;
        };
        struct SEndMask {
        public:
            unsigned int index;
            ::NRadEngine::SPad<44> pad_;
        };
        struct SMask {
        public:
            ::NRadEngine::CSymbol64 texturename;
            ::NRadEngine::CQuad uvs;
            unsigned int index;
            ::NRadEngine::SPad<20> pad_;
        };
        struct SSprite {
        public:
            ::NRadEngine::C4Vector color;
            ::NRadEngine::CSymbol64 texturename;
            ::NRadEngine::CQuad uvs;
            ::NRadEngine::SPad<8> pad_;
        };
        struct SPanel {
        public:
            ::NRadEngine::C4Vector color;
            ::NRadEngine::SPad<32> pad_;
        };
        struct SText {
        public:
            ::NRadEngine::C4Vector color;
            ::NRadEngine::CSymbol64 stylename;
            unsigned int index;
            unsigned int maxlen;
            unsigned int wordwrap;
            ::NRadEngine::C2Vector align;
            ::NRadEngine::SPad<4> pad_;
        };
        ::NRadEngine::SUI2Primitive::UData::SText text;
        ::NRadEngine::SUI2Primitive::UData::SPanel panel;
        ::NRadEngine::SUI2Primitive::UData::SSprite sprite;
        ::NRadEngine::SUI2Primitive::UData::SMask mask;
        ::NRadEngine::SUI2Primitive::UData::SEndMask endmask;
        ::NRadEngine::SUI2Primitive::UData::SRenderPool renderpool;
        ::NRadEngine::SUI2Primitive::UData::SChildCanvas childcanvas;
        UData();
    };
    ::NRadEngine::SUI2Primitive::UData data;
    SUI2Primitive();
    void RecomputeConstraints(::NRadEngine::CQuad);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SUI2Primitive) == 144, "sizeof NRadEngine::SUI2Primitive");
static_assert(offsetof(::NRadEngine::SUI2Primitive, name) == 0, "offsetof NRadEngine::SUI2Primitive::name");
static_assert(offsetof(::NRadEngine::SUI2Primitive, type) == 8, "offsetof NRadEngine::SUI2Primitive::type");
static_assert(offsetof(::NRadEngine::SUI2Primitive, disabled) == 12, "offsetof NRadEngine::SUI2Primitive::disabled");
static_assert(offsetof(::NRadEngine::SUI2Primitive, quad) == 16, "offsetof NRadEngine::SUI2Primitive::quad");
static_assert(offsetof(::NRadEngine::SUI2Primitive, anchor) == 32, "offsetof NRadEngine::SUI2Primitive::anchor");
static_assert(offsetof(::NRadEngine::SUI2Primitive, anchoroffset) == 48, "offsetof NRadEngine::SUI2Primitive::anchoroffset");
static_assert(offsetof(::NRadEngine::SUI2Primitive, pivot) == 64, "offsetof NRadEngine::SUI2Primitive::pivot");
static_assert(offsetof(::NRadEngine::SUI2Primitive, parentid) == 72, "offsetof NRadEngine::SUI2Primitive::parentid");
static_assert(offsetof(::NRadEngine::SUI2Primitive, id) == 76, "offsetof NRadEngine::SUI2Primitive::id");
static_assert(offsetof(::NRadEngine::SUI2Primitive, childcount) == 80, "offsetof NRadEngine::SUI2Primitive::childcount");
static_assert(offsetof(::NRadEngine::SUI2Primitive, interactive) == 84, "offsetof NRadEngine::SUI2Primitive::interactive");
static_assert(offsetof(::NRadEngine::SUI2Primitive, zdepth) == 88, "offsetof NRadEngine::SUI2Primitive::zdepth");
static_assert(offsetof(::NRadEngine::SUI2Primitive, pad) == 92, "offsetof NRadEngine::SUI2Primitive::pad");
static_assert(offsetof(::NRadEngine::SUI2Primitive, data) == 96, "offsetof NRadEngine::SUI2Primitive::data");
static_assert(sizeof(::NRadEngine::SUI2Primitive::UData) == 48, "sizeof NRadEngine::SUI2Primitive::UData");
static_assert(sizeof(::NRadEngine::SUI2Primitive::UData::SChildCanvas) == 48, "sizeof NRadEngine::SUI2Primitive::UData::SChildCanvas");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SChildCanvas, assetname) == 0, "offsetof NRadEngine::SUI2Primitive::UData::SChildCanvas::assetname");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SChildCanvas, childid) == 8, "offsetof NRadEngine::SUI2Primitive::UData::SChildCanvas::childid");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SChildCanvas, pad_) == 16, "offsetof NRadEngine::SUI2Primitive::UData::SChildCanvas::pad_");
static_assert(sizeof(::NRadEngine::SUI2Primitive::UData::SRenderPool) == 48, "sizeof NRadEngine::SUI2Primitive::UData::SRenderPool");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SRenderPool, type) == 0, "offsetof NRadEngine::SUI2Primitive::UData::SRenderPool::type");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SRenderPool, pad_) == 4, "offsetof NRadEngine::SUI2Primitive::UData::SRenderPool::pad_");
static_assert(sizeof(::NRadEngine::SUI2Primitive::UData::SEndMask) == 48, "sizeof NRadEngine::SUI2Primitive::UData::SEndMask");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SEndMask, index) == 0, "offsetof NRadEngine::SUI2Primitive::UData::SEndMask::index");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SEndMask, pad_) == 4, "offsetof NRadEngine::SUI2Primitive::UData::SEndMask::pad_");
static_assert(sizeof(::NRadEngine::SUI2Primitive::UData::SMask) == 48, "sizeof NRadEngine::SUI2Primitive::UData::SMask");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SMask, texturename) == 0, "offsetof NRadEngine::SUI2Primitive::UData::SMask::texturename");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SMask, uvs) == 8, "offsetof NRadEngine::SUI2Primitive::UData::SMask::uvs");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SMask, index) == 24, "offsetof NRadEngine::SUI2Primitive::UData::SMask::index");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SMask, pad_) == 28, "offsetof NRadEngine::SUI2Primitive::UData::SMask::pad_");
static_assert(sizeof(::NRadEngine::SUI2Primitive::UData::SSprite) == 48, "sizeof NRadEngine::SUI2Primitive::UData::SSprite");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SSprite, color) == 0, "offsetof NRadEngine::SUI2Primitive::UData::SSprite::color");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SSprite, texturename) == 16, "offsetof NRadEngine::SUI2Primitive::UData::SSprite::texturename");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SSprite, uvs) == 24, "offsetof NRadEngine::SUI2Primitive::UData::SSprite::uvs");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SSprite, pad_) == 40, "offsetof NRadEngine::SUI2Primitive::UData::SSprite::pad_");
static_assert(sizeof(::NRadEngine::SUI2Primitive::UData::SPanel) == 48, "sizeof NRadEngine::SUI2Primitive::UData::SPanel");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SPanel, color) == 0, "offsetof NRadEngine::SUI2Primitive::UData::SPanel::color");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SPanel, pad_) == 16, "offsetof NRadEngine::SUI2Primitive::UData::SPanel::pad_");
static_assert(sizeof(::NRadEngine::SUI2Primitive::UData::SText) == 48, "sizeof NRadEngine::SUI2Primitive::UData::SText");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SText, color) == 0, "offsetof NRadEngine::SUI2Primitive::UData::SText::color");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SText, stylename) == 16, "offsetof NRadEngine::SUI2Primitive::UData::SText::stylename");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SText, index) == 24, "offsetof NRadEngine::SUI2Primitive::UData::SText::index");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SText, maxlen) == 28, "offsetof NRadEngine::SUI2Primitive::UData::SText::maxlen");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SText, wordwrap) == 32, "offsetof NRadEngine::SUI2Primitive::UData::SText::wordwrap");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SText, align) == 36, "offsetof NRadEngine::SUI2Primitive::UData::SText::align");
static_assert(offsetof(::NRadEngine::SUI2Primitive::UData::SText, pad_) == 44, "offsetof NRadEngine::SUI2Primitive::UData::SText::pad_");
namespace NRadEngine {
struct SUICanvasData {
    static const unsigned __int64 kDataVersion;
    enum ERenderMode : unsigned int { eOrthographic2D = 0, ePerspective2D = 1, eTexture3D = 2, eFlat3D = 3, eFlatTexture3D = 4 };
    enum EBillboardMode : unsigned int { eNone = 0, eAxisY = 1 };
    enum ECullingMode : unsigned int { eCullNone = 0, eCullFront = 1, eCullBack = 2 };
    ::NRadEngine::CSymbol64 name;
    unsigned int ures;
    unsigned int vres;
    unsigned int width;
    unsigned int height;
    unsigned int rmode;
    unsigned int bmode;
    unsigned int cmode;
    unsigned int texturecount;
    unsigned int vcount;
    unsigned int icount;
    ::NRadEngine::C4Vector tint;
    ::NRadEngine::C2Vector pivot;
    ::NRadEngine::CTable<::NRadEngine::SUI2Primitive> primitives;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CQuad> spriteuvs;
    ::NRadEngine::CStringTable strings;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CPair<::NRadEngine::CSymbol64,::NRadEngine::CSymbol64> > fullpathelements;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SUICanvasData) == 376, "sizeof NRadEngine::SUICanvasData");
static_assert(offsetof(::NRadEngine::SUICanvasData, name) == 0, "offsetof NRadEngine::SUICanvasData::name");
static_assert(offsetof(::NRadEngine::SUICanvasData, ures) == 8, "offsetof NRadEngine::SUICanvasData::ures");
static_assert(offsetof(::NRadEngine::SUICanvasData, vres) == 12, "offsetof NRadEngine::SUICanvasData::vres");
static_assert(offsetof(::NRadEngine::SUICanvasData, width) == 16, "offsetof NRadEngine::SUICanvasData::width");
static_assert(offsetof(::NRadEngine::SUICanvasData, height) == 20, "offsetof NRadEngine::SUICanvasData::height");
static_assert(offsetof(::NRadEngine::SUICanvasData, rmode) == 24, "offsetof NRadEngine::SUICanvasData::rmode");
static_assert(offsetof(::NRadEngine::SUICanvasData, bmode) == 28, "offsetof NRadEngine::SUICanvasData::bmode");
static_assert(offsetof(::NRadEngine::SUICanvasData, cmode) == 32, "offsetof NRadEngine::SUICanvasData::cmode");
static_assert(offsetof(::NRadEngine::SUICanvasData, texturecount) == 36, "offsetof NRadEngine::SUICanvasData::texturecount");
static_assert(offsetof(::NRadEngine::SUICanvasData, vcount) == 40, "offsetof NRadEngine::SUICanvasData::vcount");
static_assert(offsetof(::NRadEngine::SUICanvasData, icount) == 44, "offsetof NRadEngine::SUICanvasData::icount");
static_assert(offsetof(::NRadEngine::SUICanvasData, tint) == 48, "offsetof NRadEngine::SUICanvasData::tint");
static_assert(offsetof(::NRadEngine::SUICanvasData, pivot) == 64, "offsetof NRadEngine::SUICanvasData::pivot");
static_assert(offsetof(::NRadEngine::SUICanvasData, primitives) == 72, "offsetof NRadEngine::SUICanvasData::primitives");
static_assert(offsetof(::NRadEngine::SUICanvasData, spriteuvs) == 128, "offsetof NRadEngine::SUICanvasData::spriteuvs");
static_assert(offsetof(::NRadEngine::SUICanvasData, strings) == 192, "offsetof NRadEngine::SUICanvasData::strings");
static_assert(offsetof(::NRadEngine::SUICanvasData, fullpathelements) == 312, "offsetof NRadEngine::SUICanvasData::fullpathelements");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SUICanvasData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(ures);
    RAD_INSPECT(vres);
    RAD_INSPECT(width);
    RAD_INSPECT(height);
    RAD_INSPECT(rmode);
    RAD_INSPECT(bmode);
    RAD_INSPECT(cmode);
    RAD_INSPECT(texturecount);
    RAD_INSPECT(vcount);
    RAD_INSPECT(icount);
    RAD_INSPECT(tint);
    RAD_INSPECT(pivot);
    RAD_INSPECT_TABLE(primitives, "primitives");
    RAD_INSPECT(spriteuvs);
    RAD_INSPECT(strings);
    RAD_INSPECT(fullpathelements);
    return 0;
}
}

namespace NRadEngine {
inline void SUI2Primitive::RecomputeConstraints(CQuad parent)
{
    CQuad anchorquad(parent.l.x + anchor.l.x * parent.Width(), parent.l.y + anchor.l.y * parent.Height(),
                     parent.l.x + anchor.h.x * parent.Width(), parent.l.x + anchor.h.y * parent.Height());
    anchoroffset = quad - anchorquad;
}
}

#include "engine/libs/error/cerrmsg.h"
namespace NRadEngine {
template <class I> int SUI2Primitive::Inspect(I &inspector) {
    RAD_INSPECT(name);
    RAD_INSPECT(type);
    RAD_INSPECT(disabled);
    RAD_INSPECT(quad);
    RAD_INSPECT(anchor);
    RAD_INSPECT(anchoroffset);
    RAD_INSPECT(pivot);
    RAD_INSPECT(parentid);
    RAD_INSPECT(id);
    RAD_INSPECT(childcount);
    RAD_INSPECT(interactive);
    RAD_INSPECT(zdepth);
    RAD_INSPECT(pad);
    switch (type) {
    case 1:
        RAD_INSPECT_AS(data.text.color, "color");
        RAD_INSPECT_AS(data.text.stylename, "font");
        RAD_INSPECT_AS(data.text.index, "index");
        RAD_INSPECT_AS(data.text.maxlen, "maxlen");
        RAD_INSPECT_AS(data.text.wordwrap, "wordwrap");
        RAD_INSPECT_AS(data.text.align, "align");
        RAD_INSPECT(data.text.pad_);
        break;
    case 2:
        RAD_INSPECT_AS(data.panel.color, "color");
        RAD_INSPECT(data.panel.pad_);
        break;
    case 3:
        RAD_INSPECT_AS(data.sprite.color, "color");
        RAD_INSPECT_AS(data.sprite.texturename, "spritesheet");
        RAD_INSPECT_AS(data.sprite.uvs, "uvs");
        RAD_INSPECT(data.sprite.pad_);
        break;
    case 4:
        RAD_INSPECT_AS(data.mask.texturename, "texturename");
        RAD_INSPECT_AS(data.mask.uvs, "uvs");
        RAD_INSPECT_AS(data.mask.index, "index");
        RAD_INSPECT(data.mask.pad_);
        break;
    case 5:
        RAD_INSPECT_AS(data.endmask.index, "index");
        RAD_INSPECT(data.endmask.pad_);
        break;
    case 6:
        RAD_INSPECT_AS(data.renderpool.type, "type");
        RAD_INSPECT(data.renderpool.pad_);
        break;
    case 7:
        RAD_INSPECT_AS(data.childcanvas.assetname, "assetname");
        RAD_INSPECT_AS(data.childcanvas.childid, "childid");
        RAD_INSPECT(data.childcanvas.pad_);
        break;
    default:
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\ui2/data/suicanvasdata.h", 197,
                                          RAD_SYM("RAD:DATA ERROR"), "UI2: Unknown type %u", type);
    }
    return 0;
}
}
