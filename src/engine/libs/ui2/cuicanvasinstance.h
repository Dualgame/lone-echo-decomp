#pragma once

#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/cstringtable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/gs/cgrendertexture.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/resource/cresourceinstance.h"
#include "engine/libs/ui2/data/suicanvasdata.h"
#include <stddef.h>
namespace NRadEngine { struct SUI2Primitive; }
namespace NRadEngine { class CGTexture; }
namespace NRadEngine { class CQuad; }
namespace NRadEngine { class CFontCache; }
namespace NRadEngine { class CUICanvasInstance; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { class CGUIRenderer; }
namespace NRadEngine { struct SGUIRenderContext; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CUI2; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CGRenderTarget; }
namespace NRadEngine { class CUICanvasResource; }
namespace NRadEngine { enum EUICoordinateSpace : int; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { union realuint32; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
enum EUIElementDisableCategory : unsigned int { eAllDisableFlags = 4294967295u };
}
namespace NRadEngine {
class CUICanvasInstance : public ::NRadEngine::CResourceInstance {
public:
    ::NRadEngine::CTransfQ world;
    ::NRadEngine::C44Matrix rendermat;
    ::NRadEngine::CGRenderTexture rendertarget;
    ::NRadEngine::realuint32 sortkey[4];
    ::NRadEngine::CTable<::NRadEngine::SUI2Primitive> primitives;
    ::NRadEngine::CTableXT<::NRadEngine::CGTexture const *> overridetextures;
    ::NRadEngine::CStringTable strings;
    ::NRadEngine::CTableXT<::NRadEngine::CGTexture *> textures;
    ::NRadEngine::CSimpleTable<::NRadEngine::CQuad> renderprims;
    ::NRadEngine::CFontCache * fontcache;
    unsigned int enabled;
    unsigned int visible;
    unsigned int textureallocated;
    int changed;
    unsigned int vcount;
    unsigned int icount;
    ::NRadEngine::C4Vector tint;
    ::NRadEngine::C4Vector combinedtint;
    ::NRadEngine::CUICanvasInstance * parentcanvas;
    ::NRadEngine::CSymbol64 parentelementname;
    ::NRadEngine::CSimpleTable<::NRadEngine::CUICanvasInstance *> childcanvases;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CPair<::NRadEngine::CSymbol64,::NRadEngine::CSymbol64> > fullpathelements;
protected:
    unsigned int AddTexture(::NRadEngine::CSymbol64);
    ::NRadEngine::CGTexture * Texture(::NRadEngine::CSymbol64);
public:
    const ::NRadEngine::SGTexture * Texture() const;
protected:
    const ::NRadEngine::CUICanvasInstance * FindCanvas(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::SUI2Primitive * FindElement(::NRadEngine::CSymbol64, const ::NRadEngine::CUICanvasInstance * *, unsigned __int64 *) const;
    ::NRadEngine::SUI2Primitive * FindElement(::NRadEngine::CSymbol64, ::NRadEngine::CUICanvasInstance * *, unsigned __int64 *);
    void AllocateRenderTargetCache();
    void UpdateRenderTargetCache();
    void ComputeBufferSizes();
    void RenderPrimitives(const ::NRadEngine::CGUIRenderer &, ::NRadEngine::SGUIRenderContext &);
public:
    CUICanvasInstance();
    virtual ~CUICanvasInstance();
    virtual int Load(::NRadEngine::CSymbol64, unsigned int);
    virtual int Unload(unsigned int);
    virtual int Initialize();
    virtual int Shutdown();
    int LoadAndInitChildCanvases(::NRadEngine::CAllocator &, ::NRadEngine::CUI2 *);
    void UnloadAndShutdownChildren(::NRadEngine::CAllocator &, ::NRadEngine::CUI2 *);
    int WriteToStream(::NRadEngine::CStream &);
    int ReadFromStream(::NRadEngine::CStream &);
    void Update();
    void Render();
    unsigned int FindIntersectingElement(::NRadEngine::C3Vector, unsigned __int64 &, ::NRadEngine::CUICanvasInstance * &);
    const ::NRadEngine::CGRenderTarget * RenderTarget() const;
    const ::NRadEngine::CUICanvasResource * Resource() const;
    ::NRadEngine::SUICanvasData::ERenderMode RenderMode() const;
    ::NRadEngine::SUICanvasData::EBillboardMode BillboardMode() const;
    ::NRadEngine::SUICanvasData::ECullingMode CullingMode() const;
    unsigned int IsInteractive() const;
    unsigned int TextureAllocated() const;
    unsigned int Visible() const;
    ::NRadEngine::CSymbol64 FullQualifiedName(unsigned __int64) const;
    ::NRadEngine::C3Vector Position() const;
    float Alpha() const;
    float CombinedAlpha() const;
    ::NRadEngine::C3Vector ElementPosition(::NRadEngine::CSymbol64, ::NRadEngine::EUICoordinateSpace) const;
    ::NRadEngine::C2Vector ElementSize(::NRadEngine::CSymbol64, ::NRadEngine::EUICoordinateSpace) const;
    ::NRadEngine::C2Vector ElementPreferredSize(::NRadEngine::CSymbol64, ::NRadEngine::EUICoordinateSpace) const;
    ::NRadEngine::C2Vector ElementPivot(::NRadEngine::CSymbol64, ::NRadEngine::EUICoordinateSpace) const;
    ::NRadEngine::C4Vector ElementAnchor(::NRadEngine::CSymbol64, ::NRadEngine::EUICoordinateSpace) const;
    ::NRadEngine::C2Vector Pivot(::NRadEngine::EUICoordinateSpace) const;
    unsigned __int64 ResolutionWidth() const;
    unsigned __int64 ResolutionHeight() const;
    ::NRadEngine::CSymbol64 ParentElementName() const;
    ::NRadEngine::CSymbol64 CanvasName() const;
    ::NRadEngine::realuint32 SortKey(unsigned __int64) const;
    const ::NRadEngine::CTable<::NRadEngine::SUI2Primitive> & Primitives() const;
    void SetFontCache(::NRadEngine::CFontCache *);
    void SetTransform(const ::NRadEngine::CTransfQ &);
    void SetText(::NRadEngine::CSymbol64, const char *);
    void AppendText(::NRadEngine::CSymbol64, const char *);
    void SetAlpha(::NRadEngine::CSymbol64, float);
    void SetColor(::NRadEngine::CSymbol64, const ::NRadEngine::C3Vector &);
    void SetElementPosition(::NRadEngine::CSymbol64, const ::NRadEngine::C2Vector &, ::NRadEngine::EUICoordinateSpace);
    void SetElementSize(::NRadEngine::CSymbol64, const ::NRadEngine::C2Vector &, ::NRadEngine::EUICoordinateSpace);
    void SetElementPivot(::NRadEngine::CSymbol64, const ::NRadEngine::C2Vector &, ::NRadEngine::EUICoordinateSpace);
    void SetElementAnchor(::NRadEngine::CSymbol64, const ::NRadEngine::C4Vector &, ::NRadEngine::EUICoordinateSpace);
    void SetPosition(const ::NRadEngine::C3Vector &);
    void Enable(unsigned int);
    void Enable(::NRadEngine::CSymbol64, unsigned int, unsigned int);
    void SetVisible(unsigned int);
    void SetParent(::NRadEngine::CUICanvasInstance *);
    void SetParentElementIndex(unsigned __int64);
    void SetParentElementName(::NRadEngine::CSymbol64);
    void SetChanged();
    void SetOverrideTexture(::NRadEngine::CSymbol64, const ::NRadEngine::CGTexture *);
    void ClearOverrideTextures(unsigned int);
    void SetSpriteUV(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CUICanvasInstance) == 1032, "sizeof NRadEngine::CUICanvasInstance");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, world) == 24, "offsetof NRadEngine::CUICanvasInstance::world");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, rendermat) == 56, "offsetof NRadEngine::CUICanvasInstance::rendermat");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, rendertarget) == 120, "offsetof NRadEngine::CUICanvasInstance::rendertarget");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, sortkey) == 520, "offsetof NRadEngine::CUICanvasInstance::sortkey");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, primitives) == 536, "offsetof NRadEngine::CUICanvasInstance::primitives");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, overridetextures) == 592, "offsetof NRadEngine::CUICanvasInstance::overridetextures");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, strings) == 648, "offsetof NRadEngine::CUICanvasInstance::strings");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, textures) == 768, "offsetof NRadEngine::CUICanvasInstance::textures");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, renderprims) == 824, "offsetof NRadEngine::CUICanvasInstance::renderprims");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, fontcache) == 856, "offsetof NRadEngine::CUICanvasInstance::fontcache");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, enabled) == 864, "offsetof NRadEngine::CUICanvasInstance::enabled");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, visible) == 868, "offsetof NRadEngine::CUICanvasInstance::visible");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, textureallocated) == 872, "offsetof NRadEngine::CUICanvasInstance::textureallocated");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, changed) == 876, "offsetof NRadEngine::CUICanvasInstance::changed");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, vcount) == 880, "offsetof NRadEngine::CUICanvasInstance::vcount");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, icount) == 884, "offsetof NRadEngine::CUICanvasInstance::icount");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, tint) == 888, "offsetof NRadEngine::CUICanvasInstance::tint");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, combinedtint) == 904, "offsetof NRadEngine::CUICanvasInstance::combinedtint");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, parentcanvas) == 920, "offsetof NRadEngine::CUICanvasInstance::parentcanvas");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, parentelementname) == 928, "offsetof NRadEngine::CUICanvasInstance::parentelementname");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, childcanvases) == 936, "offsetof NRadEngine::CUICanvasInstance::childcanvases");
static_assert(offsetof(::NRadEngine::CUICanvasInstance, fullpathelements) == 968, "offsetof NRadEngine::CUICanvasInstance::fullpathelements");

namespace NRadEngine {
inline CUICanvasInstance::CUICanvasInstance()
    : world()
    , rendermat()
    , rendertarget()
    , primitives(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    , overridetextures(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    , strings()
    , textures(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    , renderprims()
    , fontcache(0)
    , visible(1)
    , tint(0.0f)
    , combinedtint(0.0f)
    , parentelementname((__int64)-1)
    , childcanvases()
    , fullpathelements(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
{
}
}

#include "engine/libs/presence/cpresence.h"
#include "engine/libs/ui2/resource/cuicanvasresource.h"
namespace NRadEngine {
inline const CUICanvasResource *CUICanvasInstance::Resource() const { return prcast_<CUICanvasResource>(resource); }
inline void CUICanvasInstance::SetParent(CUICanvasInstance *parent)
{
    changed = 2;
    parentcanvas = parent;
}
inline void CUICanvasInstance::SetParentElementName(CSymbol64 name) { parentelementname = name; }
}

#include "engine/libs/ui2/data/suicanvasdata.h"
#include "engine/libs/ui2/resource/cuicanvasresource.h"
namespace NRadEngine {
inline const SGTexture *CUICanvasInstance::Texture() const {
    if (Resource()->Data().rmode == SUICanvasData::eTexture3D)
        return &rendertarget.Texture();
    return 0;
}
}

#include "engine/libs/ui2/data/suicanvasdata.h"
#include "engine/libs/ui2/resource/cuicanvasresource.h"
namespace NRadEngine {
inline SUICanvasData::ERenderMode CUICanvasInstance::RenderMode() const { return (SUICanvasData::ERenderMode)Resource()->Data().rmode; }
inline SUICanvasData::EBillboardMode CUICanvasInstance::BillboardMode() const { return (SUICanvasData::EBillboardMode)Resource()->Data().bmode; }
inline SUICanvasData::ECullingMode CUICanvasInstance::CullingMode() const { return (SUICanvasData::ECullingMode)Resource()->Data().cmode; }
inline unsigned int CUICanvasInstance::TextureAllocated() const { return textureallocated; }
}

namespace NRadEngine {
inline CUICanvasInstance::~CUICanvasInstance() {}
}

namespace NRadEngine {
inline int CUICanvasInstance::Unload(unsigned int unloadflags) { return CResourceInstance::Unload(unloadflags); }
}

namespace NRadEngine {
inline C3Vector CUICanvasInstance::Position() const { return world.T(); }
inline void CUICanvasInstance::SetPosition(const C3Vector &position) { world.t = position; }
}
