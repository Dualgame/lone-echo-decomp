#include "components/ccanvasuics.h"
#include "gs/cgengineresources.h"
#include "components/cmodelcs.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/gs/cgengineresources.h"
#include "containers/ccompactpool.h"
#include "ui2/cuicanvasinstance.h"
#include "components/ctransformcs.h"
#include "game/cncagame.h"
#include "gs/cgrenderer.h"
#include "numerics/c33matrix.h"
#include "numerics/c44matrix.h"
#include "numerics/c4vector.h"
#include "numerics/cquaternion.h"
#include "scene/ccanvas.h"
#include "ui2/data/suicanvasdata.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/ui2/cui2.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/game/cgamesavestream.h"

namespace NRadEngine {
int SCanvasUICI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle comp) {
    s.Copy(scalemin);
    s.Copy(scalemax);
    s.Copy(pixels);
    s.Copy(scale);
    CStream *stream = s.Stream();
    if (s.Saving())
        RAD_RETURN_ON_ERROR(canvas->WriteToStream(*stream));
    else
        RAD_RETURN_ON_ERROR(canvas->ReadFromStream(*stream));
    return 0;
}
}

namespace NRadEngine {
int CCanvasUICS::InitCanvasUICI(SCanvasUICI &ci, const SCanvasUICD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle,
                                unsigned __int64 dataidx, void *context)
{
    ci.data = &cd;
    ci.scalemin = cd.scalemin;
    ci.scalemax = cd.scalemax;
    ci.pixels = cd.pixels;
    ci.textureoverride = 0;
    CTransformCS *transformcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    ci.htransform.Set(transformcs->GetMT(), transformcs->Component(compid.actor, cd.transform));
    ci.scale = ci.data->scalemin;
    ci.canvas = RAD_NEW_IN_(*mspace, CUICanvasInstance);
    RAD_CHECK_RETURN(ci.canvas->LoadAndInit(cd.uiasset, 0));
    if (ci.canvas->Texture() && cd.texture != kEmptySymbol) {
        CModelCS *modelcs = gamespace->GetST()->FindComponentSystem<CModelCS>();
        if (modelcs) {
            SCompactPoolHandle hmodel = modelcs->Component(compid.actor, cd.model);
            ci.hmodel.Set(modelcs->GetMT(), hmodel);
            ci.textureoverride = 1;
            ClearOverrideTexture(ci);
        }
    }
    CUI2 *ui2 = GameSpaceMT()->GetST()->UI2();
    if (ui2) {
        ui2->AddInstance(ci.canvas);
        ci.canvas->SetFontCache(ui2->FontCache());
    }
    ci.canvas->Enable(0);
    RAD_CHECK_RETURN(ci.canvas->LoadAndInitChildCanvases(*mspace, ui2));
    ci.isinteractive = ci.canvas->IsInteractive();
    return 0;
}
}

namespace NRadEngine {
int CCanvasUICS::SaveLoadInternal(CGameSaveStream &s) {
    RAD_RETURN_ON_ERROR(SaveLoadComponentInstances(s, components));
    return 0;
}
}

namespace NRadEngine {
int CCanvasUICS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}

namespace NRadEngine {
void CCanvasUICS::OnComponentRecycled(SCompactPoolHandle hcomp)
{
    SCanvasUICI &ci = components.Get(hcomp);
    ci.htransform.IncrementGeneration();
    ci.hmodel.IncrementGeneration();
    if (ci.canvas)
        ci.canvas->ClearOverrideTextures(1);
}
}

namespace NRadEngine {
void CCanvasUICS::OverrideTexture(SCanvasUICI &ci)
{
    if (ci.textureoverride)
        return;
    if (!ci.canvas->Texture() || ci.data->texture == kEmptySymbol)
        return;
    if (!ci.hmodel.Valid())
        return;
    CModelCS::MT *modelcs = gamespace->FindComponentSystemMT<CModelCS>();
    if (!modelcs)
        return;
    modelcs->DeferredOverrideTexture(ci.hmodel.Component(), ci.data->texture, ci.canvas->Texture());
    ci.textureoverride = 1;
}
}

namespace NRadEngine {
void CCanvasUICS::ClearOverrideTexture(SCanvasUICI &ci)
{
    if (ci.textureoverride)
    {
        if (ci.hmodel.Valid())
        {
            CModelCS *modelcs = static_cast<CModelCS *>(gamespace->FindComponentSystem(RAD_SYM("ncaModel")));
            if (modelcs)
            {
                CModelCS::MT *mt = static_cast<CModelCS::MT *>(modelcs);
                mt->DeferredOverrideTexture(ci.hmodel.Component(), ci.data->texture,
                                            &CGlobal<CGEngineResources, 0>::Instance()->default2dtexture.texture);
                ci.textureoverride = 0;
            }
        }
    }
}
}

namespace NRadEngine {
CCanvasUICS::CCanvasUICS(const CComponentSystemInit &init) : CComponentSystem(init) , datatable(nullptr) {
}
}

namespace NRadEngine {
CCanvasUICS::~CCanvasUICS() {}
}

namespace NRadEngine {
int CCanvasUICS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CCanvasUICS::InitCanvasUICI, 0));
    return 0;
}
}

namespace NRadEngine {
int CCanvasUICS::Shutdown() {
    CUI2 *ui2 = gamespace->GetST()->UI2();
    for (unsigned short i = 0; i < components.numitems; ++i) {
        if (ui2) {
            ui2->RemoveInstance(components.entries[i].canvas);
        }
        components.entries[i].canvas->UnloadAndShutdownChildren(*mspace, ui2);
    }
    for (unsigned short i = 0; i < components.numitems; ++i) {
        RAD_CHECK_RETURN(components.entries[i].canvas->UnloadAndShutdown());
    }
    for (unsigned short i = 0; i < components.numitems; ++i) {
        RAD_DELETE_IN_(*mspace, components.entries[i].canvas);
    }
    components.Shutdown();
    datatable = 0;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CCanvasUICS::OnComponentEnabled(SCompactPoolHandle h) {
    auto &ci = components.Get(h);
    if (ci.canvas) {
        if (ci.hmodel.Valid()) {
            auto *models = GameSpaceMT()->FindComponentSystemMT<CModelCS>();
            if (models) ci.canvas->SetVisible(models->Visibility(ci.hmodel.Component()));
        }
        ci.canvas->Enable(1);
    }
}
}

namespace NRadEngine {
void CCanvasUICS::OnComponentDisabled(SCompactPoolHandle h) {
    auto &ci = components.Get(h);
    if (ci.canvas) {
        if (ci.hmodel.Valid()) {
            auto *models = GameSpaceMT()->FindComponentSystemMT<CModelCS>();
            if (models) ci.canvas->SetVisible(0);
        }
        ci.canvas->Enable(0);
        ClearOverrideTexture(ci);
    }
}
}

namespace NRadEngine {
void CCanvasUICS::Update()
{
    CTransformCS::MT *tcs = gamespace->FindComponentSystemMT<CTransformCS>();
    CModelCS::MT *mcs = gamespace->FindComponentSystemMT<CModelCS>();
    RAD_ASSERT(tcs != nullptr);
    const CTransfQ camxf = gamespace->GameMT()->CameraTransform();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SCanvasUICI &ci = components.entries[i];
        SCompactPoolHandle hcomp = components.HandleFromCompactIndex(i);
        CTransfQ trans = tcs->ComputeLocalToWorldTransfQ(ci.htransform.Component());
        const C3Vector delta = ci.pointer.projpointer - ci.pointer.prevprojpointer;
        ci.pointer.prevprojpointer = ci.pointer.projpointer;
        const float x = C3Vector::Dot(trans.R().TimesUnitX(), delta);
        const float y = C3Vector::Dot(trans.R().TimesUnitY(), delta);
        const float width = (float)ResolutionWidth(hcomp);
        const float height = (float)ResolutionHeight(hcomp);
        const float aspect = width / height;
        ci.pointer.deltacanvas.x = x * width * (1.0f / ci.scale);
        ci.pointer.deltacanvas.y = y * height * aspect * (1.0f / ci.scale);
        ci.pointer.prevclosestprimidx = ci.pointer.closestprimidx;
        ci.pointer.prevclosestcanvas = ci.pointer.closestcanvas;
        ci.pointer.closestprimidx = 0xffffffffffffffff;
        ci.pointer.closestcanvas = nullptr;
        ci.pointer.flags.SetTo(4, 0);
        ci.pointer.flags.SetTo(0x10, 0);
        ci.pointer.flags.SetTo(0x40, 0);
        ci.pointer.flags.SetTo(0x20, 0);
        ci.pointer.flags.SetTo(0x80, 0);
        if (ci.pointer.flags.True(1)) {
            if (ci.pointer.flags.False(0x100)) {
                EmitOnStartHovering(hcomp);
                ci.pointer.flags.SetTo(0x20, 1);
            }
            ci.pointer.flags.SetTo(0x100, 1);
            ci.pointer.flags.SetTo(0x40, 1);
            ci.canvas->FindIntersectingElement(ci.pointer.projpointer, ci.pointer.closestprimidx, ci.pointer.closestcanvas);
        } else {
            if (ci.pointer.flags.True(0x100)) {
                EmitOnExitHovering(hcomp);
                ci.pointer.flags.SetTo(0x80, 1);
            }
            ci.pointer.flags.SetTo(0x100, 0);
        }
        const unsigned int ptrchanged = ci.pointer.prevclosestcanvas != ci.pointer.closestcanvas || ci.pointer.prevclosestprimidx != ci.pointer.closestprimidx;
        const unsigned int ptrreleased = ci.pointer.prevclosestprimidx != 0xffffffffffffffff && ptrchanged;
        const unsigned int ptrgrabbed = ci.pointer.closestprimidx != 0xffffffffffffffff && ptrchanged;
        if (ptrreleased) {
            ci.pointer.flags.SetTo(0x10, 1);
            EmitOnReleased(hcomp);
        } else if (ptrgrabbed) {
            ci.pointer.flags.SetTo(4, 1);
            EmitOnPressed(hcomp);
        }
        if (ci.hmodel.Valid() && mcs) {
            const unsigned int visibility = mcs->Visibility(ci.hmodel.Component());
            ci.canvas->SetVisible(visibility);
            if (ci.canvas->TextureAllocated())
                OverrideTexture(ci);
            else
                ClearOverrideTexture(ci);
        }
        if (ci.canvas->RenderMode() == SUICanvasData::eFlat3D || ci.canvas->RenderMode() == SUICanvasData::eFlatTexture3D) {
            trans.SetS(ci.scalemin);
            const CTransfQ transform = tcs->ComputeLocalToWorldTransfQ(ci.htransform.Component());
            unsigned int visible = 1;
            if (ci.canvas->BillboardMode() == SUICanvasData::eAxisY) {
                C3Vector cx(0.0f), cy(0.0f), cz(0.0f);
                cz = (camxf.T() - transform.T()).Normalized();
                cy = C3Vector::unity;
                cx = cz.Cross(cy).Normalized();
                cz = cy.Cross(cx).Normalized();
                CQuaternion qrot;
                qrot.FromRotationMatrix(C33Matrix(-cx, cy, cz));
                trans.SetR(qrot);
            } else if (ci.canvas->CullingMode() == SUICanvasData::eCullBack) {
                const C3Vector cz = transform.R().LeftMultUnitZ();
                const C3Vector zi = (transform.T() - camxf.T()).Normalized();
                visible = cz.Dot(zi) < 0.0f;
            } else if (ci.canvas->CullingMode() == SUICanvasData::eCullFront) {
                const C3Vector cz = transform.R().LeftMultUnitZ();
                const C3Vector zi = (transform.T() - camxf.T()).Normalized();
                visible = cz.Dot(zi) > 0.0f;
            }
            ci.canvas->SetVisible(visible && gamespace->Visible());
            if (!visible)
                continue;
            CGlobal<CGRenderer> renderer(0);
            if (CMath::FuzzyCmpNE(ci.scalemin, ci.scalemax, 4.76837158e-07f) && CGlobal<CGRenderer>::Valid()) {
                const C3Vector zi(0.0f, 0.0f, (camxf.T() - transform.T()).Mag());
                const C3Vector xi(1.0f, 0.0f, 0.0f);
                C4Vector a = C4Vector(zi, 1.0f) * renderer->GetProj(0, eRenderViewMono);
                C4Vector b = C4Vector(zi + xi, 1.0f) * renderer->GetProj(0, eRenderViewMono);
                a.x *= 0.5f / a.w;
                a.y *= 0.5f / a.w;
                a.z /= a.w;
                a.w = 1.0f;
                a.x += 0.5f;
                a.y += 0.5f;
                b.x *= 0.5f / b.w;
                b.y *= 0.5f / b.w;
                b.z /= b.w;
                b.w = 1.0f;
                b.x += 0.5f;
                b.y += 0.5f;
                float scale = (a.To3D() - b.To3D()).Mag();
                scale = ci.pixels / ((float)CCanvas::Current_().DisplaySize().x * scale);
                scale = CMath::Clamp<float>(scale, ci.scalemin, ci.scalemax);
                trans.SetS(scale);
                ci.scale = scale;
            }
            ci.canvas->SetTransform(trans);
        }
    }
}
}

namespace NRadEngine {
void CCanvasUICS::SetText(SCompactPoolHandle component, CSymbol64 element, const char *text) {
    if (!text)
        return;
    components.Get(component).canvas->SetText(element, text);
}
}

namespace NRadEngine {
void CCanvasUICS::AppendText(SCompactPoolHandle hcomp, CSymbol64 element, const char *text) {
    if (text != nullptr) components.Get(hcomp).canvas->AppendText(element, text);
}
}

namespace NRadEngine {
void CCanvasUICS::SetAlpha(SCompactPoolHandle hcomp, CSymbol64 element, float alpha) { components.Get(hcomp).canvas->SetAlpha(element, alpha); }
}

namespace NRadEngine {
void CCanvasUICS::SetColor(SCompactPoolHandle hcomp, CSymbol64 element, C3Vector color) { components.Get(hcomp).canvas->SetColor(element, color); }
}

namespace NRadEngine {
void CCanvasUICS::SetElementPosition(SCompactPoolHandle hcomp, CSymbol64 element, C2Vector pos, EUICoordinateSpace space) { components.Get(hcomp).canvas->SetElementPosition(element, pos, space); }
}

namespace NRadEngine {
void CCanvasUICS::SetElementSize(SCompactPoolHandle hcomp, CSymbol64 element, C2Vector size, EUICoordinateSpace space) { components.Get(hcomp).canvas->SetElementSize(element, size, space); }
}

namespace NRadEngine {
void CCanvasUICS::SetElementPivot(SCompactPoolHandle hcomp, CSymbol64 element, C2Vector piv, EUICoordinateSpace space) { components.Get(hcomp).canvas->SetElementPivot(element, piv, space); }
}

namespace NRadEngine {
void CCanvasUICS::SetElementAnchor(SCompactPoolHandle hcomp, CSymbol64 element, C4Vector anchor, EUICoordinateSpace space) { components.Get(hcomp).canvas->SetElementAnchor(element, anchor, space); }
}

namespace NRadEngine {
void CCanvasUICS::SetPosition(SCompactPoolHandle hcomp, C3Vector position) { components.Get(hcomp).canvas->SetPosition(position); }
}

namespace NRadEngine {
void CCanvasUICS::SetCanvasScale(SCompactPoolHandle hcomp, float scalemin, float scalemax) {
    SCanvasUICI &ci = components.Get(hcomp);
    ci.scalemin = scalemin;
    ci.scalemax = scalemax;
}
}

namespace NRadEngine {
void CCanvasUICS::SetCanvasPixelSize(SCompactPoolHandle hcomp, float pixels) { components.Get(hcomp).pixels = pixels; }
}

namespace NRadEngine {
void CCanvasUICS::SetPointerPosition(SCompactPoolHandle hcomp, C3Vector pointerworldpos, C3Vector pointerprojpos) {
    SCanvasUICI &ci = components.Get(hcomp);
    ci.pointer.pointer = pointerworldpos;
    ci.pointer.projpointer = pointerprojpos;
}
}

namespace NRadEngine {
void CCanvasUICS::EnablePointer(SCompactPoolHandle hcomp, unsigned int enable) { components.Get(hcomp).pointer.flags.SetTo(1, enable); }
}

namespace NRadEngine {
void CCanvasUICS::SetSpriteUV(SCompactPoolHandle hcomp, CSymbol64 element, CSymbol64 tgtsprite) { components.Get(hcomp).canvas->SetSpriteUV(element, tgtsprite); }
}

namespace NRadEngine {
void CCanvasUICS::ShowUIElement(SCompactPoolHandle hcomp, CSymbol64 element, unsigned int show) { components.Get(hcomp).canvas->Enable(element, show, 0xffffffff); }
}

namespace NRadEngine {
void CCanvasUICS::SetOverrideTexture(SCompactPoolHandle component, CSymbol64 name, const CGTexture *texture) {
    SCanvasUICI &ci = components.Get(component);
    if (ci.canvas)
        ci.canvas->SetOverrideTexture(name, texture);
}
}

namespace NRadEngine {
void CCanvasUICS::SetAllAsChanged()
{
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SCanvasUICI &ci = components.entries[i];
        if (ci.canvas)
            ci.canvas->SetChanged();
    }
}
}

namespace NRadEngine {
float CCanvasUICS::Scale(SCompactPoolHandle hcomp) const { return components.Get(hcomp).scale; }
}

namespace NRadEngine {
unsigned __int64 CCanvasUICS::ResolutionWidth(SCompactPoolHandle component) const { const SCanvasUICI &ci = components.Get(component); return ci.canvas->ResolutionWidth(); }
}

namespace NRadEngine {
unsigned __int64 CCanvasUICS::ResolutionHeight(SCompactPoolHandle component) const { const SCanvasUICI &ci = components.Get(component); return ci.canvas->ResolutionHeight(); }
}

namespace NRadEngine {
C2Vector CCanvasUICS::CanvasWorldSize(SCompactPoolHandle hcomp) const {
    const SCanvasUICI &ci = components.Get(hcomp);
    CTransformCS::MT *tcs = gamespace->FindComponentSystemMT<CTransformCS>();
    RAD_ASSERT(tcs != nullptr);
    const float s = tcs->ComputeLocalToWorldTransfQ(ci.htransform.Component()).S() * ci.scale;
    C2Vector size(s, s);
    const float w = (float)ci.canvas->ResolutionWidth();
    const float h = (float)ci.canvas->ResolutionHeight();
    size.y *= h / w;
    return size;
}
}

namespace NRadEngine {
CSymbol64 CCanvasUICS::CanvasName(SCompactPoolHandle hcomp) const { return components.Get(hcomp).canvas->CanvasName(); }
}

namespace NRadEngine {
unsigned short CCanvasUICS::NumEnabledComponents() const { return components.numenabled; }
}

namespace NRadEngine {
SCompactPoolHandle CCanvasUICS::HandleFromIndex(unsigned short index) const { return components.HandleFromCompactIndex(index); }
}

namespace NRadEngine {
CTransfQ CCanvasUICS::Transform(SCompactPoolHandle hcomp) const {
    const SCanvasUICI &ci = components.Get(hcomp);
    CTransformCS::MT *tcs = gamespace->FindComponentSystemMT<CTransformCS>();
    RAD_ASSERT(tcs != nullptr);
    return tcs->ComputeLocalToWorldTransfQ(ci.htransform.Component());
}
}

namespace NRadEngine {
C3Vector CCanvasUICS::Position(SCompactPoolHandle hcomp) const { return components.Get(hcomp).canvas->Position(); }
}

namespace NRadEngine {
unsigned int CCanvasUICS::PointerInRangeOfCanvas(SCompactPoolHandle hcomp) const { return components.Get(hcomp).pointer.flags.True(1); }
}

namespace NRadEngine {
unsigned int CCanvasUICS::PointerInRangeOfElement(SCompactPoolHandle hcomp) const {
    const SCanvasUICI &ci = components.Get(hcomp);
    return ci.pointer.flags.True(1) && ci.pointer.flags.True(2);
}
}

namespace NRadEngine {
unsigned int CCanvasUICS::OnPressed(SCompactPoolHandle hcomp) const { return components.Get(hcomp).pointer.flags.True(4); }
}

namespace NRadEngine {
unsigned int CCanvasUICS::OnReleased(SCompactPoolHandle hcomp) const { return components.Get(hcomp).pointer.flags.True(0x10); }
}

namespace NRadEngine {
unsigned int CCanvasUICS::OnStartHovering(SCompactPoolHandle hcomp) const { return components.Get(hcomp).pointer.flags.True(0x20); }
}

namespace NRadEngine {
unsigned int CCanvasUICS::Hovering(SCompactPoolHandle hcomp) const { return components.Get(hcomp).pointer.flags.True(0x40); }
}

namespace NRadEngine {
unsigned int CCanvasUICS::OnExitHover(SCompactPoolHandle hcomp) const { return components.Get(hcomp).pointer.flags.True(0x80); }
}

namespace NRadEngine {
float CCanvasUICS::PointerDistance(SCompactPoolHandle hcomp) const {
    const SCanvasUICI &ci = components.Get(hcomp);
    return (ci.pointer.pointer - ci.pointer.projpointer).Mag();
}
}

namespace NRadEngine {
C2Vector CCanvasUICS::PointerDelta(SCompactPoolHandle hcomp) const { return components.Get(hcomp).pointer.deltacanvas; }
}

namespace NRadEngine {
C2Vector CCanvasUICS::PointerSpeed(SCompactPoolHandle hcomp) const {
    const float dt = GameSpaceClock()->TimeDelta();
    if (dt == 0.0f) return C2Vector::zero;
    return components.Get(hcomp).pointer.deltacanvas / dt;
}
}

namespace NRadEngine {
C3Vector CCanvasUICS::PointerPosition(SCompactPoolHandle hcomp) const { return components.Get(hcomp).pointer.pointer; }
}

namespace NRadEngine {
C2Vector CCanvasUICS::PointerProjectedPositionCanvas(SCompactPoolHandle hcomp) const {
    const SCanvasUICI &ci = components.Get(hcomp);
    return C2Vector(ci.pointer.projpointer.x, ci.pointer.projpointer.y);
}
}

namespace NRadEngine {
C3Vector CCanvasUICS::PointerProjectedPositionWorld(SCompactPoolHandle hcomp) const { return components.Get(hcomp).pointer.projpointer; }
}

namespace NRadEngine {
CSymbol64 CCanvasUICS::ClosestElementNameSymbol(SCompactPoolHandle hcomp) const {
    const SCanvasUICI &ci = components.Get(hcomp);
    if (ci.pointer.closestprimidx == 0xffffffffffffffff) return RAD_SYM("None");
    CUICanvasInstance *canvas = ci.pointer.closestcanvas != nullptr ? ci.pointer.closestcanvas : ci.canvas;
    return canvas->FullQualifiedName(ci.pointer.closestprimidx);
}
}

namespace NRadEngine {
const char *CCanvasUICS::ClosestElementNameString(SCompactPoolHandle hcomp) const { return "None"; }
}

namespace NRadEngine {
C3Vector CCanvasUICS::ElementPosition(SCompactPoolHandle hcomp, CSymbol64 element, EUICoordinateSpace space) const { return components.Get(hcomp).canvas->ElementPosition(element, space); }
}

namespace NRadEngine {
C2Vector CCanvasUICS::ElementSize(SCompactPoolHandle hcomp, CSymbol64 element, EUICoordinateSpace space) const { return components.Get(hcomp).canvas->ElementSize(element, space); }
}

namespace NRadEngine {
C2Vector CCanvasUICS::ElementPreferredSize(SCompactPoolHandle hcomp, CSymbol64 element, EUICoordinateSpace space) const { return components.Get(hcomp).canvas->ElementPreferredSize(element, space); }
}

namespace NRadEngine {
C2Vector CCanvasUICS::ElementPivot(SCompactPoolHandle hcomp, CSymbol64 element, EUICoordinateSpace space) const { return components.Get(hcomp).canvas->ElementPivot(element, (EUICoordinateSpace)0); }
}

namespace NRadEngine {
C4Vector CCanvasUICS::ElementAnchor(SCompactPoolHandle hcomp, CSymbol64 element, EUICoordinateSpace space) const { return components.Get(hcomp).canvas->ElementAnchor(element, (EUICoordinateSpace)0); }
}

namespace NRadEngine {
unsigned int CCanvasUICS::IsInteractive(SCompactPoolHandle hcomp) const { return components.Get(hcomp).isinteractive; }
}
