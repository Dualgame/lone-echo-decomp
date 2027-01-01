#pragma once

#include "engine/libs/nodesui/cnodeui.h"
#include "engine/libs/gs/cgsprite.h"
#include <stddef.h>
namespace NRadEngine { struct SRenderContext; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class CGSprite; }
namespace NRadEngine { class CQuad; }
namespace NRadEngine { class CImVector; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { struct STextSpec; }
namespace NRadEngine {
class CSpriteUI : public ::NRadEngine::CNodeUI {
public:
    ::NRadEngine::CGSprite sprite;
    virtual void Render(const ::NRadEngine::SRenderContext &);
    virtual void UpdateCurrentSize();
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CNodeUI::StaticIsA(category, identity); }
    virtual unsigned int IsA(CSymbol64 cat, CSymbol64 id) const { return StaticIsA(cat, id); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(CSymbol64 &a0, CSymbol64 &a1, unsigned __int64 a2) const { StaticParentInfo(a0, a1, a2); }
    static const ::NRadEngine::CPresenceTaggedInit &DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CSpriteUI(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CSpriteUI();
    const ::NRadEngine::CGSprite & Sprite() const;
    ::NRadEngine::CGSprite & Sprite();
    void Reset();
    ::NRadEngine::CQuad QuadPositions(unsigned __int64, unsigned __int64);
    ::NRadEngine::CQuad QuadUVs(unsigned __int64, unsigned __int64);
    ::NRadEngine::CImVector QuadVertexColor(unsigned __int64, unsigned __int64, unsigned __int64);
    unsigned __int64 AddQuadPrimitive(::NRadEngine::CSymbol64, unsigned __int64);
    void RemovePrimitive(unsigned __int64);
    void SetQuadFromMaterial(unsigned __int64, unsigned __int64, const ::NRadEngine::C2Vector &, const ::NRadEngine::CImVector &);
    void SetQuad(unsigned __int64, unsigned __int64, const ::NRadEngine::CQuad &, const ::NRadEngine::CQuad &, ::NRadEngine::CImVector);
    void SetQuadPosition(unsigned __int64, unsigned __int64, const ::NRadEngine::CQuad &);
    void SetQuadUVs(unsigned __int64, unsigned __int64, const ::NRadEngine::CQuad &);
    void SetQuadColor(unsigned __int64, unsigned __int64, const ::NRadEngine::CImVector &);
    void SetQuadVertexColor(unsigned __int64, unsigned __int64, unsigned int, const ::NRadEngine::CImVector &);
    unsigned __int64 AddTextPrimitive(const char *, const ::NRadEngine::STextSpec &, ::NRadEngine::CQuad *);
};
}
static_assert(sizeof(::NRadEngine::CSpriteUI) == 456, "sizeof NRadEngine::CSpriteUI");
static_assert(offsetof(::NRadEngine::CSpriteUI, sprite) == 192, "offsetof NRadEngine::CSpriteUI::sprite");

namespace NRadEngine {
inline CSpriteUI::CSpriteUI(const CPresenceTaggedInit &init) : CNodeUI(init) {}
inline void CSpriteUI::SetQuad(unsigned __int64 index, unsigned __int64 quad, const CQuad &positions, const CQuad &uvs, CImVector color) { sprite.SetQuad(index, quad, positions, uvs, color); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CSpriteUI::Category_() { return ::NRadEngine::CNodeUI::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CSpriteUI::Identity_() { return RAD_SYM("CSpriteUI"); }
inline void NRadEngine::CSpriteUI::RemovePrimitive(unsigned __int64 a0) { sprite.RemovePrimitive(a0); }
inline void NRadEngine::CSpriteUI::Reset() { sprite.Reset(); }
inline void NRadEngine::CSpriteUI::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CNodeUI::Category_(); a1 = ::NRadEngine::CNodeUI::Identity_(); } else ::NRadEngine::CNodeUI::StaticParentInfo(a0, a1, a2 - 1); }
