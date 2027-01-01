#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "ui2/cuicanvasinstance.h"
#include "essentials/csymbol64.h"
#include "ui2/resource/cuicanvasresource.h"
#include "ui2/data/suicanvasdata.h"
#include "essentials/cmemorycontext.h"
#include "essentials/callocator.h"
#include "gs/cgtexture.h"
#include "essentials/cmemory.h"
#include <float.h>
#include "ui2/cui2.h"
#include "essentials/cglobal.h"
#include "essentials/cstream.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgrenderer.h"
#include "gs/cguirenderer.h"
#include "gs/guitypes.h"
#include "numerics/cimvector.h"
#include "font/cfont2.h"
#include "font/cfont2resource.h"
#include "gs/cgrendertargetallocator.h"
#include "gs/cgs.h"
#include "gs/gstypes.h"
#include "numerics/cmath.h"
#include "os/csysstring.h"
#include "logging/writelog.h"
#include "error/errormacros.h"
#include "resource/cresourceloader.h"

namespace NRadEngine {
unsigned int CUICanvasInstance::AddTexture(CSymbol64 name)
{
    if (name == kEmptySymbol)
        return 0;

    CGTexture *texture = new (CMemoryContext::System().Alloc(sizeof(CGTexture))) CGTexture();
    if (OutputError(texture->LoadAndInit(name, 0), NWriteLog::eError)) {
        CAllocator *previous = &CMemoryContext::Current();
        CMemoryContext::SetCurrent(&CMemoryContext::Current());
        CMemoryContext::Current().Free(CMemory::Destruct(texture));
        CMemoryContext::SetCurrent(previous);
        return 0;
    }
    textures.Grow(texture);
    return 1;
}
}

namespace NRadEngine {
CGTexture *CUICanvasInstance::Texture(CSymbol64 name) {
    unsigned __int64 count = textures.iused;
    for (unsigned __int64 i = 0; i < count; i++)
        if (textures[i]->resource->name == name)
            return textures[i];
    return 0;
}
}
namespace NRadEngine {

extern const unsigned __int64 kUIRenderTargetCaching;
}

namespace NRadEngine {
const NRadEngine::SUI2Primitive *NRadEngine::CUICanvasInstance::FindElement(NRadEngine::CSymbol64 elementname, const NRadEngine::CUICanvasInstance **canvas, unsigned __int64 *idx) const
{
    for (unsigned __int64 i = 0; i < primitives.Used(); ++i) {
        SUI2Primitive &prim = primitives[i];
        if (prim.name == elementname) {
            if (canvas)
                *canvas = this;
            if (idx)
                *idx = i;
            return &prim;
        }
    }

    const SUICanvasData &data = *static_cast<const CUICanvasResource *>(resource)->data;
    unsigned __int64 index = (unsigned __int64)-1;
    if (data.fullpathelements.FindKey(elementname, index)) {
        CPair<CSymbol64, CSymbol64> symbolpair = data.fullpathelements.GetValue(index);

        const CUICanvasInstance *childcanvasinst = nullptr;
        for (CUICanvasInstance *child : childcanvases) {
            if (child->parentelementname == symbolpair.first) {
                childcanvasinst = child;
                break;
            }
        }
        if (!childcanvasinst)
            return nullptr;
        if (canvas)
            *canvas = childcanvasinst;
        return childcanvasinst->FindElement(symbolpair.second, canvas, idx);
    }
    return nullptr;
}
}

namespace NRadEngine {
void CUICanvasInstance::AllocateRenderTargetCache()
{
    RAD_ASSERT(textureallocated == false);
    SGRTAllocator gpualloc(CMemoryContext::Gpu());
    const SUICanvasData &data = Resource()->Data();
    RAD_ASSERT(data.rmode == SUICanvasData::eTexture3D || data.rmode == SUICanvasData::eFlatTexture3D);
    unsigned int mipmaps = CMath::IsPowerOf2(data.ures) && CMath::IsPowerOf2(data.vres);
    RAD_CHECK_NOBREAK(rendertarget.Initialize(eR8G8B8A8eSRGB, data.ures, data.vres, 1, 1, RAD_SYM("UI Render Target"), 0, mipmaps, eMSAANone, eEQAASamplesDefault, 0, gpualloc, gpualloc));
    textureallocated = 1;
}
}

namespace NRadEngine {
void CUICanvasInstance::UpdateRenderTargetCache()
{
    if (!CGS::Initialized())
        return;

    const SUICanvasData &data = Resource()->Data();
    if (data.rmode != SUICanvasData::eTexture3D)
        return;

    if (!kUIRenderTargetCaching) {
        if (!textureallocated) {
            AllocateRenderTargetCache();
            changed = 2;
        }
        return;
    }

    if (visible && enabled && !textureallocated) {
        AllocateRenderTargetCache();
        changed = 2;
    } else if ((!visible || !enabled) && textureallocated) {
        RAD_CHECK_NOBREAK(rendertarget.Destroy());
        textureallocated = 0;
    }
}
}

namespace NRadEngine {
void CUICanvasInstance::ComputeBufferSizes() {
    const SUICanvasData &data = Resource()->Data();
    vcount = data.vcount;
    icount = data.icount;
    for (CUICanvasInstance *child : childcanvases) {
        child->ComputeBufferSizes();
        vcount += child->vcount;
        icount += child->icount;
    }
}
}

namespace NRadEngine {
const char *TranslateText(const char *);
unsigned int TranslateText(const char *, const char *&);
void CUICanvasInstance::RenderPrimitives(const CGUIRenderer &renderer, SGUIRenderContext &context)
{
    if (combinedtint.w <= FLT_EPSILON)
        return;

    float canvaswidth = (float)Resource()->Data().width;
    float canvasheight = (float)Resource()->Data().height;
    CQuad anchor(0.0f);
    for (unsigned __int64 primidx = 0, primused = primitives.Used(); primidx < primused; ++primidx) {
        const SUI2Primitive &prim = primitives[primidx];
        if (prim.disabled.True(eAllDisableFlags, 0))
            continue;

        if (prim.parentid == 0xffffffff) {
            anchor.l.x = prim.anchor.l.x * canvaswidth;
            anchor.l.y = prim.anchor.l.y * canvasheight;
            anchor.h.x = prim.anchor.h.x * canvaswidth;
            anchor.h.y = prim.anchor.h.y * canvasheight;
        } else {
            RAD_ASSERT(prim.parentid < renderprims.Used());
            CQuad parentquad = renderprims[prim.parentid];
            anchor.l.x = prim.anchor.l.x * parentquad.Width() + parentquad.l.x;
            anchor.l.y = prim.anchor.l.y * parentquad.Height() + parentquad.l.y;
            anchor.h.x = prim.anchor.h.x * parentquad.Width() + parentquad.l.x;
            anchor.h.y = prim.anchor.h.y * parentquad.Height() + parentquad.l.y;
        }
        CQuad renderquad = anchor + prim.anchoroffset;
        renderprims[primidx] = renderquad;

        switch (prim.type) {
        case 1: {
            const CFont2 *font = fontcache->Font(prim.data.text.stylename);
            if (!font) {
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Failed to find the font %s to render the text of %s", prim.data.text.stylename.String(),
                                    strings[prim.data.text.index]); } while (0);
                continue;
            }
            if (prim.data.text.color.w <= FLT_EPSILON)
                continue;
            const char *text = strings[prim.data.text.index];
            const char *translatedtext = nullptr;
            TranslateText(text, translatedtext);
            renderer.DrawText(context, font, renderquad, translatedtext, CImVector(prim.data.text.color * combinedtint), prim.data.text.align, prim.data.text.wordwrap);
            break;
        }
        case 3: {
            if (prim.data.sprite.color.w <= FLT_EPSILON)
                continue;
            const CGTexture *texture = overridetextures[primidx] ? overridetextures[primidx] : Texture(prim.data.sprite.texturename);
            if (!texture)
                renderer.DrawRect(context, renderquad, CImVector(prim.data.sprite.color * combinedtint));
            else
                renderer.DrawImage(context, texture->Texture(), renderquad, prim.data.sprite.uvs, CImVector(prim.data.sprite.color * combinedtint));
            break;
        }
        case 2:
            if (prim.data.panel.color.w <= FLT_EPSILON)
                continue;
            renderer.DrawRect(context, renderquad, CImVector(prim.data.panel.color * combinedtint));
            break;
        case 4: {
            CGTexture *texture = Texture(prim.data.mask.texturename);
            if (!texture)
                renderer.SetMaskRect(context, prim.data.mask.index, renderquad);
            else
                renderer.SetMask(context, prim.data.mask.index, renderquad, texture->Texture());
            break;
        }
        case 5:
            renderer.ResetMask(context, prim.data.endmask.index);
            break;
        case 6:
            renderer.SetRenderPool(context, (EUIRenderPool)prim.data.renderpool.type);
            break;
        case 7: {
            unsigned __int64 cidx = prim.data.childcanvas.childid;
            if (cidx >= childcanvases.Used())
                continue;
            CUICanvasInstance *child = childcanvases[cidx];
            RAD_ASSERT(child != nullptr);
            if (!child)
                continue;
            renderquad.h.x = renderquad.l.x + (float)child->ResolutionWidth();
            renderquad.h.y = renderquad.l.y + (float)child->ResolutionHeight();

            CQuad pclip[4];
            const unsigned __int64 numcorners = 4;
            for (unsigned __int64 i = 0; i < numcorners; ++i)
                pclip[i] = context.drawdata.maskrects[i];
            CQuad cclip(0.0f);
            cclip.l.x = CMath::Max(renderquad.l.x, pclip[0].l.x);
            cclip.l.y = CMath::Max(renderquad.l.y, pclip[0].l.y);
            cclip.h.x = CMath::Min(renderquad.h.x, pclip[0].h.x);
            cclip.h.y = CMath::Min(renderquad.h.y, pclip[0].h.y);
            cclip.Offset(-renderquad.l.x, -renderquad.l.y);
            if (!(cclip.h.x >= cclip.l.x) || !(cclip.h.y >= cclip.l.y))
                continue;
            cclip.l.x = CMath::Max(cclip.l.x, 0.0f);
            cclip.l.y = CMath::Max(cclip.l.y, 0.0f);
            cclip.h.x = CMath::Min(cclip.h.x, (float)child->ResolutionWidth());
            cclip.h.y = CMath::Min(cclip.h.y, (float)child->ResolutionHeight());
            if (!(cclip.h.x >= cclip.l.x) || !(cclip.h.y >= cclip.l.y))
                continue;

            C44Matrix prevt(context.drawdata.world);
            C44Matrix currt(prevt);
            currt.Row3AsVec3() += currt.Row0AsVec3() * renderquad.l.x;
            currt.Row3AsVec3() += currt.Row1AsVec3() * renderquad.l.y;
            renderer.SetWorldTransform(context, currt);

            context.drawdata.maskrects[0] = cclip;
            const unsigned int numpoints = 4;
            for (unsigned int i = 1; i < numpoints; ++i) {
                CQuad clip = pclip[i];
                clip.l.x -= renderquad.l.x;
                clip.l.y -= renderquad.l.y;
                clip.h.x -= renderquad.l.x;
                clip.h.y -= renderquad.l.y;
                context.drawdata.maskrects[i] = clip;
            }
            childcanvases[cidx]->RenderPrimitives(renderer, context);

            renderer.SetWorldTransform(context, prevt);
            const unsigned __int64 numrects = 4;
            for (unsigned __int64 i = 0; i < numrects; ++i)
                context.drawdata.maskrects[i] = pclip[i];
            break;
        }
        }
    }
}
}
namespace NRadEngine {

SUI2Primitive *CUICanvasInstance::FindElement(CSymbol64 elementname, CUICanvasInstance **canvas, unsigned __int64 *idx)
{
    const CUICanvasInstance *canvasinst = nullptr;
    const SUI2Primitive *prim = static_cast<const CUICanvasInstance *>(this)->FindElement(elementname, &canvasinst, idx);
    if (canvas)
        *canvas = const_cast<CUICanvasInstance *>(canvasinst);
    return const_cast<SUI2Primitive *>(prim);
}
}

namespace NRadEngine {
int CUICanvasInstance::Load(CSymbol64 assetid, unsigned int recursiveload)
{
    RAD_RETURN_ON_ERROR(LoadResource<CUICanvasResource>(assetid, nullptr));
    return CResourceInstance::Load(assetid, recursiveload);
}
}

namespace NRadEngine {
int CUICanvasInstance::Initialize()
{
    RAD_RETURN_ON_ERROR(CResourceInstance::Initialize());

    textureallocated = 0;
    parentcanvas = nullptr;

    const SUICanvasData &data = Resource()->Data();
    tint = data.tint;
    strings = data.strings;
    primitives = data.primitives;
    overridetextures.Setup(CMemParmsT<unsigned __int64>(primitives.Used(), 0, CMemoryContext::CurrentPtr()), 0);
    overridetextures.GrowAll();

    if (CGS::Initialized()) {
        if (data.rmode == SUICanvasData::eFlatTexture3D)
            AllocateRenderTargetCache();

        textures.Setup(CMemParmsT<unsigned __int64>(data.texturecount, 0, CMemoryContext::CurrentPtr()), 0);
        for (unsigned __int64 i = 0; i < primitives.Used(); ++i) {
            const SUI2Primitive &prim = primitives[i];
            switch (prim.type) {
            case 3:
                AddTexture(prim.data.sprite.texturename);
                break;
            case 4:
                AddTexture(prim.data.mask.texturename);
                break;
            }
        }
    }

    enabled = 1;
    visible = data.rmode != SUICanvasData::eTexture3D;
    changed = 2;
    vcount = 0;
    icount = 0;
    renderprims.Init(primitives.Used(), 0, CMemoryContext::CurrentPtr());
    renderprims.SetUsed(primitives.Used());
    UpdateRenderTargetCache();
    return 0;
}
}

namespace NRadEngine {
int CUICanvasInstance::Shutdown()
{
    enabled = 0;
    renderprims.Reset(0);
    RAD_RETURN_ON_ERROR(rendertarget.Destroy());
    for (CGTexture *texture : textures) {
        RAD_RETURN_ON_ERROR(texture->UnloadAndShutdown());
        RAD_DELETE_IN_(CMemoryContext::System(), texture);
    }
    overridetextures.RemoveAll();
    textures.RemoveAll();
    return CResourceInstance::Shutdown();
}
}

namespace NRadEngine {
int CUICanvasInstance::LoadAndInitChildCanvases(CAllocator &allocator, CUI2 *ui)
{
    unsigned __int64 childcanvascount = 0;
    for (const SUI2Primitive &prim : primitives) {
        if (prim.type == 7)
            ++childcanvascount;
    }

    if (childcanvascount != 0) {
        childcanvases.Init(childcanvascount, 0, CMemoryContext::CurrentPtr());
        childcanvases.SetUsed(childcanvascount);

        unsigned __int64 currchildidx = 0;
        for (unsigned __int64 primidx = 0, used = primitives.Used(); primidx < used; ++primidx) {
            SUI2Primitive &prim = primitives[primidx];
            if (prim.type == 7) {
                CUICanvasInstance *&child = childcanvases[currchildidx];
                child = RAD_NEW_IN_(allocator, CUICanvasInstance)();
                if (ui) {
                    ui->AddInstance(child);
                    child->SetFontCache(ui->FontCache());
                }
                RAD_RETURN_ON_ERROR(child->LoadAndInit(prim.data.childcanvas.assetname, 0));
                child->SetParent(this);
                child->SetParentElementName(prim.name);
                prim.data.childcanvas.childid = currchildidx++;
                RAD_RETURN_ON_ERROR(child->LoadAndInitChildCanvases(allocator, ui));
            }
        }
    }

    ComputeBufferSizes();
    return 0;
}
}

namespace NRadEngine {
void CUICanvasInstance::UnloadAndShutdownChildren(CAllocator &allocator, CUI2 *ui)
{
    for (CUICanvasInstance *c : childcanvases) {
        c->UnloadAndShutdownChildren(allocator, ui);
        if (ui)
            ui->RemoveInstance(c);
        OutputError(c->UnloadAndShutdown(), NWriteLog::eError);
        RAD_DELETE_IN_(allocator, c);
    }
    childcanvases.Reset(0);
}
}

namespace NRadEngine {
int CUICanvasInstance::WriteToStream(CStream &s)
{
    RAD_RETURN_ON_ERROR(s.Write(sizeof(world), (const char *)&world));

    unsigned __int64 primcount = primitives.Used();
    RAD_RETURN_ON_ERROR(s.Write(sizeof(primcount), (const char *)&primcount));
    RAD_RETURN_ON_ERROR(s.Write(primcount * sizeof(SUI2Primitive), (const char *)primitives.Get()));

    RAD_RETURN_ON_ERROR(SerializeToStream(strings, s, 0));

    RAD_RETURN_ON_ERROR(s.Write(sizeof(enabled), (const char *)&enabled));
    RAD_RETURN_ON_ERROR(s.Write(sizeof(visible), (const char *)&visible));
    RAD_RETURN_ON_ERROR(s.Write(sizeof(tint), (const char *)&tint));
    RAD_RETURN_ON_ERROR(s.Write(sizeof(combinedtint), (const char *)&combinedtint));

    unsigned __int64 numchildren = childcanvases.Used();
    RAD_RETURN_ON_ERROR(s.Write(sizeof(numchildren), (const char *)&numchildren));
    for (unsigned __int64 i = 0; i < numchildren; ++i)
        RAD_RETURN_ON_ERROR(childcanvases[i]->WriteToStream(s));
    return 0;
}
}

namespace NRadEngine {
int CUICanvasInstance::ReadFromStream(CStream &s)
{
    RAD_RETURN_ON_ERROR(s.Read(sizeof(world), (char *)&world, 1));

    unsigned __int64 primcount = 0;
    RAD_RETURN_ON_ERROR(s.Read(sizeof(primcount), (char *)&primcount, 1));
    primitives.SetUsed(primcount, 0);
    RAD_RETURN_ON_ERROR(s.Read(primcount * sizeof(SUI2Primitive), (char *)primitives.Get(), 1));

    RAD_RETURN_ON_ERROR(SerializeFromStream(strings, s, 0));

    RAD_RETURN_ON_ERROR(s.Read(sizeof(enabled), (char *)&enabled, 1));
    RAD_RETURN_ON_ERROR(s.Read(sizeof(visible), (char *)&visible, 1));
    RAD_RETURN_ON_ERROR(s.Read(sizeof(tint), (char *)&tint, 1));
    RAD_RETURN_ON_ERROR(s.Read(sizeof(combinedtint), (char *)&combinedtint, 1));

    unsigned __int64 numchildren = 0;
    RAD_RETURN_ON_ERROR(s.Read(sizeof(numchildren), (char *)&numchildren, 1));
    for (unsigned __int64 i = 0; i < numchildren && i < childcanvases.Used(); ++i)
        RAD_RETURN_ON_ERROR(childcanvases[i]->ReadFromStream(s));
    for (unsigned __int64 i = childcanvases.Used(); i < numchildren; ++i) {
        CUICanvasInstance dummy;
        RAD_RETURN_ON_ERROR(dummy.ReadFromStream(s));
    }

    changed = 2;
    return 0;
}
}

namespace NRadEngine {
void CUICanvasInstance::Update()
{
    C4Vector parenttint = C4Vector::one;
    if (parentcanvas)
        parenttint = parentcanvas->enabled && parentcanvas->visible ? parentcanvas->combinedtint : C4Vector::zero;
    combinedtint = enabled && visible ? parenttint * tint : C4Vector::zero;
}
}

namespace NRadEngine {
void CUICanvasInstance::Render()
{
    if (!enabled || !visible || parentcanvas)
        return;
    RAD_ASSERT(vcount != 0 && icount != 0);

    const SUICanvasData &data = Resource()->Data();
    if (combinedtint.w <= FLT_EPSILON && data.rmode != SUICanvasData::eFlatTexture3D && data.rmode != SUICanvasData::eTexture3D)
        return;
    if (data.rmode == SUICanvasData::eTexture3D && !textureallocated)
        return;

    if (data.rmode == SUICanvasData::eTexture3D && changed <= 0) {
        unsigned int anychanged = 0;
        for (CUICanvasInstance *c : childcanvases)
            anychanged = anychanged || c->changed > 0;
        if (!anychanged)
            return;
    }

    EUIRenderPool pool = eGeometryDepth;
    if (data.rmode == SUICanvasData::eOrthographic2D)
        pool = eOrthographic2D;

    for (unsigned __int64 vidx = 0, vpcount = CGRenderConfig::NumActiveViewports(); vidx < vpcount; ++vidx) {
        C3Vector sortpos = world.T();
        const C3Vector &viewpos = CGlobal<CGRenderer>::Instance()->GetViewInv(vidx, eRenderViewMono).Row3AsVec3();
        const C3Vector &viewdir = CGlobal<CGRenderer>::Instance()->GetViewInv(vidx, eRenderViewMono).Row2AsVec3();
        float n = C3Vector::Dot(sortpos - viewpos, viewdir);
        float f = 2.0f * CGlobal<CGRenderer>::Instance()->Viewport(vidx).farclip;
        sortkey[vidx].f = CMath::Saturate(n / f + 0.5f);
    }

    CGUIRenderer &renderer = CGlobal<CGRenderer>::Instance()->UI();
    SGUIRenderContext context = renderer.Begin(sortkey, pool, vcount, icount);

    if (data.rmode == SUICanvasData::eFlat3D) {
        world.ToMatrix(rendermat);
        rendermat.Scale(1.0f / (float)data.width);
        rendermat.Translate(C3Vector(-data.pivot.x * (float)data.width, data.pivot.y * (float)data.height, 0.0f));
        rendermat.Scale(1.0f, -1.0f, 1.0f);
    } else if (data.rmode == SUICanvasData::eFlatTexture3D || data.rmode == SUICanvasData::eTexture3D) {
        renderer.SetRenderPool(context, eRenderToTexture);
        renderer.SetRenderTarget(context, rendertarget.RenderTarget());
        rendermat.Ortho((float)data.width, 0.0f, (float)data.height, 0.0f, -1.0f, 1.0f);
    } else if (data.rmode == SUICanvasData::eOrthographic2D) {
        world.ToMatrix(rendermat);
    }

    renderer.SetWorldTransform(context, rendermat);
    CQuad clippingquad(0.0f, 0.0f, (float)data.width, (float)data.height);
    renderer.SetMaskRect(context, 0, clippingquad);
    RenderPrimitives(renderer, context);
    renderer.End(context);

    if ((data.rmode == SUICanvasData::eFlatTexture3D || data.rmode == SUICanvasData::eTexture3D) && context.dcount == 0)
        renderer.DrawRect(context, CQuad(0.0f), CImVector::kClear);

    if (data.rmode == SUICanvasData::eFlatTexture3D) {
        SGUIRenderContext c = renderer.Begin(sortkey, pool, 4, 6);
        C44Matrix w_;
        world.ToMatrix(w_);
        w_.Scale(1.0f / (float)data.width);
        w_.Translate(C3Vector(-data.pivot.x * (float)data.width, -(1.0f - data.pivot.y) * (float)data.height, 0.0f));
        renderer.SetWorldTransform(c, w_);
        renderer.SetMaskRect(c, 0, CQuad(0.0f, 0.0f, (float)data.width, (float)data.height));

        CQuad quad(0.0f);
        quad.l = C2Vector(0.0f, (float)data.height);
        quad.h = C2Vector((float)data.width, 0.0f);
        renderer.DrawImage(c, &rendertarget.Texture(), quad, CQuad(0.0f, 0.0f, 1.0f, 1.0f), CImVector::kWhite);
        renderer.End(c);
    }

    if ((data.rmode == SUICanvasData::eFlatTexture3D || data.rmode == SUICanvasData::eTexture3D) && rendertarget.AutogenMipmaps())
        renderer.UpdateMipMap(&rendertarget);

    if (changed > 0)
        --changed;
    for (CUICanvasInstance *c : childcanvases) {
        if (c->changed > 0)
            --c->changed;
    }
}
}

namespace NRadEngine {
unsigned int CUICanvasInstance::FindIntersectingElement(C3Vector projpointer, unsigned __int64 &elemidx, CUICanvasInstance *&canvas)
{
    unsigned __int64 primcount = primitives.Used();
    unsigned __int64 currchild = childcanvases.Used() - 1;
    for (unsigned __int64 primidx = primcount - 1; primidx < primcount; --primidx) {
        const SUI2Primitive &prim = primitives[primidx];
        CQuad renderprim = renderprims[primidx];
        if (!prim.interactive && prim.type != 7)
            continue;

        C3Vector l = C3Vector(renderprim.l.x, renderprim.l.y, 0.0f) * rendermat;
        C3Vector h = C3Vector(renderprim.h.x, renderprim.h.y, 0.0f) * rendermat;
        C3Vector center = (l + h) * 0.5f;
        C3Vector xaxis = world.R().TimesUnitX();
        C3Vector yaxis = world.R().TimesUnitY();
        float halfwidth = CMath::Abs(C3Vector::Dot(xaxis, l - center));
        float halfheight = CMath::Abs(C3Vector::Dot(yaxis, l - center));
        float distx = CMath::Abs(C3Vector::Dot(xaxis, projpointer - center));
        float disty = CMath::Abs(C3Vector::Dot(yaxis, projpointer - center));
        if (!(distx > halfwidth) && !(disty > halfheight)) {
            if (prim.type == 7) {
                CUICanvasInstance *child = childcanvases[currchild];
                if (child->FindIntersectingElement(projpointer, elemidx, canvas))
                    return 1;
            }
            if (prim.interactive) {
                elemidx = primidx;
                canvas = this;
                return 1;
            }
        }
        if (prim.type == 7)
            --currchild;
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CUICanvasInstance::IsInteractive() const {
    unsigned __int64 primcount = primitives.Used();
    for (unsigned __int64 primidx = 0; primidx < primcount; ++primidx)
    {
        if (primitives[primidx].interactive)
            return 1;
    }
    unsigned __int64 used = childcanvases.Used();
    for (unsigned __int64 childidx = 0; childidx < used; ++childidx)
    {
        if (childcanvases[childidx]->IsInteractive())
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
CSymbol64 CUICanvasInstance::FullQualifiedName(unsigned __int64 primidx) const {
    CSymbol64 partialname = primitives[primidx].name;
    for (unsigned __int64 fidx = 0, fcount = fullpathelements.Used(); fidx < fcount; ++fidx) {
        if (fullpathelements.GetValue(fidx).second == partialname) return fullpathelements.GetKeyID(fidx);
    }
    return kEmptySymbol;
}
}

namespace NRadEngine {
C3Vector CUICanvasInstance::ElementPosition(CSymbol64 elementname, EUICoordinateSpace space) const {
    const SUI2Primitive *prim = FindElement(elementname, nullptr, nullptr);
    if (!prim) return C3Vector::zero;
    const C2Vector pos = prim->quad.l + C2Vector(prim->pivot.x * prim->quad.Width(), prim->pivot.y * prim->quad.Height());
    return C3Vector(pos.x, pos.y, 0.0f);
}
}

namespace NRadEngine {
C2Vector CUICanvasInstance::ElementSize(CSymbol64 elementname, EUICoordinateSpace space) const {
    const SUI2Primitive *prim = FindElement(elementname, nullptr, nullptr);
    if (!prim) return C2Vector::zero;
    return C2Vector(prim->quad.Width(), prim->quad.Height());
}
}

namespace NRadEngine {
C2Vector CUICanvasInstance::ElementPreferredSize(CSymbol64 elementname, EUICoordinateSpace space) const
{
    const CUICanvasInstance *inst = nullptr;
    const SUI2Primitive *prim = FindElement(elementname, &inst, nullptr);
    if (!prim)
        return C2Vector::zero;
    if (prim->type == 1) {
        if (!fontcache)
            return C2Vector::zero;
        const CFont2 *font = fontcache->Font(prim->data.text.stylename);
        if (!font)
            return C2Vector::zero;
        const CFont2Resource *fontresource = font->Resource();
        float x = 0.0f;
        float y = fontresource->DisplayInfo().lineheight;
        const unsigned char *scan = (const unsigned char *)inst->strings[prim->data.text.index];
        while (*scan) {
            for (; *scan && *scan != '\n'; ++scan) {
                const SFontCharInfo *ch = fontresource->CharInfo(*scan);
                if (!ch)
                    continue;
                if (*scan == ' ') {
                    const unsigned char *wordend = scan;
                    ++wordend;
                    while (*wordend != ' ' && *wordend && *wordend != '\n')
                        ++wordend;
                    const CFont2Resource::STextInfo textinfo = fontresource->TextInfo(scan, wordend, 0);
                    if (x + (textinfo.dimensions.x - ch->advancex) > prim->quad.h.x - prim->quad.l.x) {
                        x = 0.0f;
                        y += fontresource->DisplayInfo().lineheight;
                    }
                }
                x += ch->advancex;
            }
            if (*scan == '\n') {
                ++scan;
                x = 0.0f;
                if (scan[1])
                    y += fontresource->DisplayInfo().lineheight;
            }
        }
        return C2Vector(prim->quad.h.x - prim->quad.l.x, y);
    }
    return C2Vector(prim->quad.h.x - prim->quad.l.x, prim->quad.h.y - prim->quad.l.y);
}
}

namespace NRadEngine {
C2Vector CUICanvasInstance::ElementPivot(CSymbol64 elementname, EUICoordinateSpace space) const {
    const SUI2Primitive *prim = FindElement(elementname, nullptr, nullptr);
    if (!prim) return C3Vector::zero;
    return prim->pivot;
}
}

namespace NRadEngine {
C4Vector CUICanvasInstance::ElementAnchor(CSymbol64 elementname, EUICoordinateSpace space) const {
    const SUI2Primitive *prim = FindElement(elementname, nullptr, nullptr);
    if (!prim) return C4Vector::zero;
    return C4Vector(prim->anchor.l.x, prim->anchor.l.y, prim->anchor.h.x, prim->anchor.h.y);
}
}
namespace NRadEngine {

unsigned __int64 CUICanvasInstance::ResolutionWidth() const
{
    const SUICanvasData &data = Resource()->Data();
    return data.width;
}
}

namespace NRadEngine {

unsigned __int64 CUICanvasInstance::ResolutionHeight() const
{
    const SUICanvasData &data = Resource()->Data();
    return data.height;
}
}

namespace NRadEngine {
CSymbol64 CUICanvasInstance::CanvasName() const { return Resource()->Data().name; }
}

namespace NRadEngine {
void CUICanvasInstance::SetFontCache(CFontCache *fontcache_) {
    fontcache = fontcache_;
    for (CUICanvasInstance *canvas : childcanvases)
        canvas->SetFontCache(fontcache_);
}
}

namespace NRadEngine {
void CUICanvasInstance::SetText(CSymbol64 elementname, const char *text)
{
    CUICanvasInstance *inst = nullptr;
    SUI2Primitive *prim = FindElement(elementname, &inst, nullptr);
    if (!prim || prim->type != 1)
        return;
    unsigned __int64 len = CSysString::RAD_CSYSSTRING_SIZE(text, prim->data.text.maxlen) + 1;
    len = CMath::Min<unsigned __int64>(prim->data.text.maxlen, len);
    char *mem = inst->strings.GetEntry(prim->data.text.index);
    CSysString::Copy(mem, text, len);
    changed = 2;
}
}

namespace NRadEngine {
void CUICanvasInstance::AppendText(CSymbol64 elementname, const char *text)
{
    CUICanvasInstance *inst = nullptr;
    SUI2Primitive *prim = FindElement(elementname, &inst, nullptr);
    if (!prim)
        return;
    if (prim->type != 1)
        return;
    RAD_ASSERT(inst != nullptr);

    char *mem = inst->strings.GetEntry(prim->data.text.index);
    CSysString::Append(mem, text, prim->data.text.maxlen);
    changed = 2;
}
}

namespace NRadEngine {
void CUICanvasInstance::SetAlpha(CSymbol64 elementname, float value)
{
    changed = 2;
    if (elementname == RAD_SYM("canvas")) {
        tint.w = value;
        return;
    }

    CUICanvasInstance *canvas = nullptr;
    SUI2Primitive *prim = FindElement(elementname, &canvas, nullptr);
    if (!prim)
        return;

    switch (prim->type) {
    case 1:
        prim->data.text.color.w = value;
        break;
    case 2:
        prim->data.panel.color.w = value;
        break;
    case 3:
        prim->data.sprite.color.w = value;
        break;
    case 7:
        canvas->childcanvases[prim->data.childcanvas.childid]->SetAlpha(RAD_SYM("canvas"), value);
        break;
    }
}
}

namespace NRadEngine {
void CUICanvasInstance::SetColor(CSymbol64 elementname, const C3Vector &color) {
    changed = 2;
    if (elementname == RAD_SYM("canvas")) {
        tint.x = color.x;
        tint.y = color.y;
        tint.z = color.z;
        return;
    }
    CUICanvasInstance *canvas = 0;
    SUI2Primitive *prim = FindElement(elementname, &canvas, 0);
    if (!prim)
        return;
    switch (prim->type) {
    case 1:
        prim->data.text.color = C4Vector(color.x, color.y, color.z, prim->data.text.color.w);
        break;
    case 2:
        prim->data.panel.color = C4Vector(color.x, color.y, color.z, prim->data.panel.color.w);
        break;
    case 3:
        prim->data.sprite.color = C4Vector(color.x, color.y, color.z, prim->data.sprite.color.w);
        break;
    case 7:
        canvas->childcanvases[prim->data.childcanvas.childid]->SetColor(RAD_SYM("canvas"), color);
        break;
    }
}
}

namespace NRadEngine {
void CUICanvasInstance::SetElementPosition(CSymbol64 elementname, const C2Vector &p, EUICoordinateSpace space)
{
    CUICanvasInstance *canvas = nullptr;
    SUI2Primitive *prim = FindElement(elementname, &canvas, nullptr);
    if (!prim)
        return;

    changed = 2;
    RAD_ASSERT(canvas != nullptr);
    float canvaswidth = (float)canvas->ResolutionWidth();
    float canvasheight = (float)canvas->ResolutionHeight();
    C2Vector coord = p;
    RAD_ASSERT(space != eWorldSpace);
    if (space == eUVSpace) {
        coord.x *= canvaswidth;
        coord.x *= canvasheight;
    }

    C2Vector canvassize(canvaswidth, canvasheight);
    C2Vector pivot = prim->quad.l + C2Vector(prim->pivot.x * prim->quad.Width(), prim->pivot.y * prim->quad.Height());
    C2Vector l = prim->quad.l - pivot;
    C2Vector h = prim->quad.h - pivot;
    prim->quad.l = coord + l;
    prim->quad.h = coord + h;

    if (prim->parentid == (unsigned int)-1) {
        prim->RecomputeConstraints(CQuad(C2Vector::zero, canvassize));
    } else {
        RAD_ASSERT(prim->parentid < renderprims.Used());
        CQuad parentquad = renderprims[prim->parentid];
        prim->RecomputeConstraints(parentquad);
    }
}
}

namespace NRadEngine {
void CUICanvasInstance::SetElementSize(CSymbol64 elementname, const C2Vector &s, EUICoordinateSpace space)
{
    SUI2Primitive *prim = FindElement(elementname, nullptr, nullptr);
    if (!prim)
        return;

    changed = 2;
    float canvaswidth = (float)Resource()->Data().width;
    float canvasheight = (float)Resource()->Data().height;
    C2Vector canvassize(canvaswidth, canvasheight);
    C2Vector scale = s;
    if (space == eUVSpace) {
        scale.x *= canvaswidth;
        scale.y *= canvasheight;
    }
    if (!(scale.x >= 0.0f && scale.y >= 0.0f))
        return;

    C2Vector pivot = prim->quad.l + C2Vector(prim->pivot.x * prim->quad.Width(), prim->pivot.y * prim->quad.Height());
    CQuad newquad(C2Vector(0.0f), scale);
    C2Vector newpivot(prim->pivot.x * newquad.Width(), prim->pivot.y * newquad.Height());
    newquad.Offset(pivot - newpivot);
    prim->quad = newquad;

    if (prim->parentid == (unsigned int)-1) {
        prim->RecomputeConstraints(CQuad(C2Vector::zero, canvassize));
    } else {
        RAD_ASSERT(prim->parentid < renderprims.Used());
        CQuad parentquad = renderprims[prim->parentid];
        prim->RecomputeConstraints(parentquad);
    }
}
}

namespace NRadEngine {
void CUICanvasInstance::SetTransform(const CTransfQ &t) {
    changed = 2;
    world = t;
    for (CUICanvasInstance *child : childcanvases)
        child->SetTransform(t);
}
}

namespace NRadEngine {
void CUICanvasInstance::SetElementPivot(CSymbol64 elementname, const C2Vector &p, EUICoordinateSpace space) {
    SUI2Primitive *prim = FindElement(elementname, nullptr, nullptr);
    if (prim) {
        changed = 2;
        prim->pivot = p;
    }
}
}

namespace NRadEngine {
void CUICanvasInstance::SetElementAnchor(CSymbol64 elementname, const C4Vector &q, EUICoordinateSpace space)
{
    SUI2Primitive *prim = FindElement(elementname, nullptr, nullptr);
    if (!prim)
        return;

    changed = 2;
    prim->anchor = CQuad(q.x, q.y, q.z, q.w);

    float canvaswidth = (float)Resource()->Data().width;
    float canvasheight = (float)Resource()->Data().height;
    if (prim->parentid == (unsigned int)-1) {
        prim->RecomputeConstraints(CQuad(C2Vector::zero, C2Vector(canvaswidth, canvasheight)));
    } else {
        RAD_ASSERT(prim->parentid < renderprims.Used());
        CQuad parentquad = renderprims[prim->parentid];
        prim->RecomputeConstraints(parentquad);
    }
}
}

namespace NRadEngine {
void CUICanvasInstance::SetChanged()
{
    changed = 2;
}
}

namespace NRadEngine {
void CUICanvasInstance::SetOverrideTexture(CSymbol64 elementname, const CGTexture *texture)
{
    changed = 2;
    CUICanvasInstance *canvas = nullptr;
    unsigned __int64 idx = (unsigned __int64)-1;
    SUI2Primitive *prim = FindElement(elementname, &canvas, &idx);
    if (prim) {
        if (canvas != this)
            canvas->SetOverrideTexture(elementname, texture);
        else if (prim->type == 3)
            overridetextures[idx] = texture;
    }
}
}

namespace NRadEngine {
void CUICanvasInstance::ClearOverrideTextures(unsigned int clearchildren) {
    changed = 2;
    for (unsigned __int64 i = 0; i < overridetextures.Used(); i++)
        overridetextures[i] = 0;
    if (clearchildren)
    {
        for (unsigned __int64 i = 0; i < childcanvases.Used(); i++)
            childcanvases[i]->ClearOverrideTextures(clearchildren);
    }
}
}

namespace NRadEngine {
void NRadEngine::CUICanvasInstance::SetSpriteUV(NRadEngine::CSymbol64 elementname, NRadEngine::CSymbol64 sprite)
{
    changed = 2;

    CUICanvasInstance *canvasinst = nullptr;
    unsigned __int64 idx = (unsigned __int64)-1;
    SUI2Primitive *prim = FindElement(elementname, &canvasinst, &idx);
    if (prim) {
        const SUICanvasData &data = canvasinst->Resource()->Data();
        if (prim->type == 3) {
            idx = data.spriteuvs.FindKey(sprite);
            if (idx != (unsigned __int64)-1)
                prim->data.sprite.uvs = data.spriteuvs[idx].Value();
        }
    }
}
}

namespace NRadEngine {
void CUICanvasInstance::Enable(unsigned int enable) {
    enabled = enable;
    changed = 2;
    UpdateRenderTargetCache();
}
}
namespace NRadEngine {
void CUICanvasInstance::Enable(CSymbol64 elementname, unsigned int enable, unsigned int disabledflags) {
    SUI2Primitive *prim = FindElement(elementname, nullptr, nullptr);
    if (prim) {
        changed = 2;
        if (enable) prim->disabled.Clear(disabledflags);
        else prim->disabled.Set(disabledflags);
    }
}
}

namespace NRadEngine {
void CUICanvasInstance::SetVisible(unsigned int v)
{
    visible = v;
    for (CUICanvasInstance *canvas : childcanvases)
        canvas->SetVisible(v);
    UpdateRenderTargetCache();
}
}
