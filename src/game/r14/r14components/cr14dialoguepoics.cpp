#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14dialoguepoics.h"
#include "containers/ccompactpool.h"
#include "essentials/csymbol64.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/numerics/intersections.h"
#include "engine/libs/threading/cthreaddata.h"
#include "game/cncagame.h"
#include "game/cncagamespace.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include <float.h>
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine {
extern const unsigned __int64 kR14MaxPOIReports;
namespace NRadGame {
int CR14DialoguePOICS::InitDialoguePOICI(SR14DialoguePOICI &ci, const SR14DialoguePOICD::SProperties &props, SComponentID compid, SCompactPoolHandle, unsigned __int64, void *)
{
    ci.data = const_cast<SR14DialoguePOICD::SProperties *>(&props);
    ci.htcs.Find(GameSpaceMT(), compid.actor, kEmptySymbol);
    ci.reports.Reserve(kR14MaxPOIReports);
    const unsigned __int64 numreports = CMath::Min(props.reports.Used(), kR14MaxPOIReports);
    for (unsigned __int64 i = 0; i < numreports; ++i)
        ci.reports.Grow(props.reports[i]);
    ci.idtext = props.idtext;
    ci.viewdot = 0.0f;
    ci.SetVisible(0);
    ci.SetNear(0);
    if (!ci.htcs.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14dialoguepoics.cpp", 82, RAD_SYM("RAD:CODE ERROR"), "CTransformCS not found in game space during CR14DialoguePOICS::Initialize");
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
const SR14DialoguePOICI *CR14DialoguePOICS::ActivePOI()
{
    if (!activepoi.Valid())
        return 0;
    const CR14DialoguePOICS *cs = activepoi.ComponentSystem<CR14DialoguePOICS>()->UnsafeGetST();
    return &cs->components.Get(activepoi.Component());
}
}
}

namespace NRadEngine {
namespace NRadGame {
CComponentHandle<CR14DialoguePOICS> CR14DialoguePOICS::activepoi(0, kEmptySymbol, kEmptySymbol);

void CR14DialoguePOICS::SetActivePOI(CR14DialoguePOICS *poics, SR14DialoguePOICI *poici)
{
    if (activelocked)
        return;
    CComponentHandle<CR14DialoguePOICS> prevpoi = activepoi;
    if (poici) {
        RAD_ASSERT(poics);
        activepoi = CComponentHandle<CR14DialoguePOICS>(poics->GameSpaceMT(), poici->data->lookup.actornodeid, poici->data->lookup.name);
    } else {
        activepoi = CComponentHandle<CR14DialoguePOICS>();
    }
    if (prevpoi != activepoi) {
        if (prevpoi.Valid())
            prevpoi.ComponentSystem<CR14DialoguePOICS>()->EmitDeactivated(prevpoi.Component());
        if (activepoi.Valid())
            activepoi.ComponentSystem<CR14DialoguePOICS>()->EmitActivated(activepoi.Component());
    }
}
}
}

namespace NRadEngine { namespace NRadGame {

void CR14DialoguePOICS::OnComponentDisabled(::NRadEngine::SCompactPoolHandle hcomp)
{
    if (Active(hcomp)) {
        activelocked = 0;
        SetActivePOI(nullptr, nullptr);
    }

    ::NRadEngine::NRadGame::SR14DialoguePOICI & comp = components.Get(hcomp);
    ::NRadEngine::NRadGame::SR14DialoguePOICI & ci = components.Get(hcomp);

    unsigned int wasvisible = ci.flags.True(1);
    ci.flags.SetTo(1, 0);
    if (wasvisible) {
        EmitOnInvisible(hcomp);
    }

    comp.flags.SetTo(2, 0);
    comp.viewdot = 0.0f;
}

}}

namespace NRadEngine { namespace NRadGame {
void CR14DialoguePOICS::OnComponentRecycled(SCompactPoolHandle hcomp) { components.Get(hcomp).htcs.comp.generation += 1; }
}}

namespace NRadEngine { namespace NRadGame {
CR14DialoguePOICS::CR14DialoguePOICS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), components()
{
}
}}

namespace NRadEngine { namespace NRadGame {
CR14DialoguePOICS::~CR14DialoguePOICS() {}
}}

namespace NRadEngine { namespace NRadGame {
const char *CR14DialoguePOICS::Text(SCompactPoolHandle hcomp) const { return components.Get(hcomp).idtext.Ascii(); }
}}

namespace NRadEngine { namespace NRadGame {
const char *CR14DialoguePOICS::UnfinishedReport(SCompactPoolHandle hcomp, unsigned __int64 idx) const {
    const SR14DialoguePOICI &comp = components.Get(hcomp);
    if (idx < comp.unfinishedindices.Used())
        return comp.reports[comp.unfinishedindices[idx]].text.Ascii();
    return "";
}
}}

namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14DialoguePOICS::UnfinishedReportID(SCompactPoolHandle hcomp, unsigned __int64 idx) const {
    const SR14DialoguePOICI &comp = components.Get(hcomp);
    return idx < comp.unfinishedindices.Used() ? comp.reports[comp.unfinishedindices[idx]].name : kEmptySymbol;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned __int64 CR14DialoguePOICS::NumUnfinishedReports(SCompactPoolHandle hcomp) const { return components.Get(hcomp).unfinishedindices.Used(); }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14DialoguePOICS::HasUnfinishedReports(SCompactPoolHandle hcomp) const { return components.Get(hcomp).unfinishedindices.Used() > 0; }
}}

namespace NRadEngine { namespace NRadGame {
float CR14DialoguePOICS::ViewDot(SCompactPoolHandle hcomp) const { return components.Get(hcomp).viewdot; }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14DialoguePOICS::Visible(SCompactPoolHandle hcomp) const {
    const SR14DialoguePOICI &comp = components.Get(hcomp);
    return comp.Visible() && comp.data->MaskVisible();
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14DialoguePOICS::Near(SCompactPoolHandle hcomp) const {
    const SR14DialoguePOICI &comp = components.Get(hcomp);
    return comp.Near() && comp.data->MaskNear();
}
}}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14DialoguePOICS::Active(SCompactPoolHandle component) const
{
    if (!activepoi.Valid())
        return 0;
    if (activepoi.ComponentSystem<CR14DialoguePOICS>() == GetMT() && activepoi.Component() == component)
        return 1;
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14DialoguePOICS::SetText(SCompactPoolHandle h, const char *text) {
    components.Get(h).idtext = text;
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14DialoguePOICS::RemoveAllReports(SCompactPoolHandle h) {
    SR14DialoguePOICI &ci = components.Get(h);
    ci.reports.RemoveAll();
    ci.unfinishedindices.RemoveAll();
}
}
}

namespace NRadEngine { namespace NRadGame {

void CR14DialoguePOICS::RemoveReport(::NRadEngine::SCompactPoolHandle hcomp, ::NRadEngine::CSymbol64 scenename)
{
    ::NRadEngine::NRadGame::SR14DialoguePOICI & comp = components.Get(hcomp);
    unsigned __int64 iused = comp.reports.Used();
    for (unsigned __int64 i = 0; i < iused; i++) {
        if (comp.reports[i].name == scenename) {
            comp.reports.Remove(i, 1);
            return;
        }
    }
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Couldn't remove report %s, it was not present in the report list.", scenename.String()); } while (0);
}

}}

namespace NRadEngine { namespace NRadGame {

void CR14DialoguePOICS::RenameReport(::NRadEngine::SCompactPoolHandle hcomp, ::NRadEngine::CSymbol64 scenename, const char * name)
{
    ::NRadEngine::NRadGame::SR14DialoguePOICI & comp = components.Get(hcomp);
    for (unsigned __int64 i = 0, iused = comp.reports.Used(); i < iused; ++i) {
        if (comp.reports[i].name == scenename) {
            comp.reports[i].text = name;
            return;
        }
    }
    do { ::NRadEngine::NWriteLog::WriteLog(::NRadEngine::NWriteLog::eError, 0, "Couldn't rename report %s, it was not present in the report list.", scenename.String()); } while (0);
}

}}

namespace NRadEngine { namespace NRadGame {

void CR14DialoguePOICS::AddReport(::NRadEngine::SCompactPoolHandle hcomp, ::NRadEngine::CSymbol64 scenename, const char * name)
{
    ::NRadEngine::NRadGame::SR14DialoguePOICI & comp = components.Get(hcomp);
    if (comp.reports.Used() >= comp.reports.Allocated()) {
        do { ::NRadEngine::NWriteLog::WriteLog(::NRadEngine::NWriteLog::eError, 0, "Couldn't add report %s, %s because the report table is already full", scenename.String(), name); } while (0);
        return;
    }

    comp.reports.Grow();
    comp.reports.GetLast().name = scenename;
    comp.reports.GetLast().text = name;
}

}}

namespace NRadEngine { namespace NRadGame {
int CR14DialoguePOICS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14DialoguePOICS::InitDialoguePOICI, 0));
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14DialoguePOICS::RemoveReferences()
{
    if (activepoi.Valid() && activepoi.ComponentSystem<CR14DialoguePOICS>() == this)
        SetActivePOI(0, 0);
    return CComponentSystem::RemoveReferences();
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14DialoguePOICS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
extern const float kMaxCursorRange;
extern const float kR14DialogueVisibleCosAngle;
extern const float kR14DialogueNearCosAngle;
}
namespace NRadEngine { namespace NRadGame {

void CR14DialoguePOICS::Update()
{
    CDialogueSceneCS::MT *scenecs = nullptr;
    CncaGameSpace::MT *cgs = gamespace;
    while (cgs && !scenecs) {
        scenecs = cgs->FindComponentSystemMT<CDialogueSceneCS>();
        cgs = cgs->ParentMT();
    }

    CComponentHandle<CR14PlayerNavCS> playernavcomphandle(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    CR14PlayerNavCS::MT *playernavcs = playernavcomphandle.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayernavpool = playernavcomphandle.Component();

    CR14DialoguePOICS *bestcs = nullptr;
    const SR14DialoguePOICI *bestpoi = nullptr;

    CTransfQ cameratransform = gamespace->GameMT()->PreviousCameraTransform();

    float minimdistsq = FLT_MAX;
    float cursordistsq = FLT_MAX;
    if (playernavcs) {
        C3Vector cursor = playernavcs->CursorPos(hplayernavpool);
        cursordistsq = (cursor - cameratransform.T()).SquaredMag();
    }

    CRay ray(cameratransform.T(), cameratransform.R().LeftMultUnitZ());

    if (cursordistsq >= kMaxCursorRange - FLT_EPSILON) {
        cursordistsq = FLT_MAX;
    }

    CMemParmsT<unsigned __int64> mparms(gamespace->GameMT()->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<CR14DialoguePOICS *> dpoicss(mparms);
    GlobalGetST(dpoicss);

    for (unsigned __int64 g = 0, num = dpoicss.Used(); g < num; ++g) {
        CR14DialoguePOICS *poics = dpoicss[g];
        if (!poics) {
            continue;
        }

        for (unsigned short i = 0; i < poics->components.numenabled; ++i) {
            SCompactPoolHandle hpool = poics->components.HandleFromCompactIndex(i);
            SR14DialoguePOICI &comp = poics->components.entries[i];

            if (scenecs) {
                comp.unfinishedindices.RemoveAll();
                for (unsigned __int64 reportidx = 0; reportidx < comp.reports.Used(); ++reportidx) {
                    CSymbol64 reportid = comp.reports[reportidx].name;
                    if (!scenecs->HasSceneFinished(reportid) && !scenecs->IsSceneActive(reportid)) {
                        comp.unfinishedindices.Grow(reportidx);
                    }
                }
            }

            const CTransformCS::MT *tcs = comp.htcs.ComponentSystem<CTransformCS>();
            SCompactPoolHandle hcomp = comp.htcs.Component();
            CTransfQ transform = tcs->ComputeWorldToLocalTransfQ(hcomp);

            unsigned int visible = 0;
            comp.SetNear(0);

            CRay lray = ray.Transform(transform);

            float sqmag = FLT_MAX;
            float dot = -1.0f;

            if (comp.data->inboxes.Used() > 0 || comp.data->inspheres.Used() > 0) {
                unsigned int inside = 0;
                for (COBB &box : comp.data->inboxes) {
                    inside = inside || box.Intersects(lray.origin);
                }
                for (CSphere &sphere : comp.data->inspheres) {
                    inside = inside || sphere.Intersects(lray.origin);
                }
                if ((!inside && comp.data->volumerequirement == RAD_SYM("Inside")) ||
                    (inside && comp.data->volumerequirement == RAD_SYM("Outside"))) {
                    comp.viewdot = 0.0f;
                    poics->SetVisible(hpool, 0);
                    comp.SetNear(0);
                    continue;
                }
            }

            unsigned int intersects = 0;
            for (CSphere &sphere : comp.data->spheres) {
                float near;
                C3Vector norm(false);
                C3Vector dir = (sphere.c - lray.origin).Normalized();
                dot = CMath::Max<float>(dot, dir.Dot(lray.dir));
                if (IntersectsSphereRay(sphere, lray, near, norm)) {
                    near /= transform.S();
                    float nearsq = near * near;
                    if (nearsq < comp.data->minrangesq) {
                        continue;
                    }
                    if (nearsq > comp.data->maxrangesq) {
                        continue;
                    }
                    if (sphere.Intersects(lray.origin)) {
                        continue;
                    }
                    if (nearsq < sqmag) {
                        sqmag = nearsq;
                    }
                    intersects = 1;
                }
            }
            for (COBB &box : comp.data->boxes) {
                float near;
                C3Vector norm(false);
                C3Vector dir = (box.Center() - lray.origin).Normalized();
                dot = CMath::Max<float>(dot, dir.Dot(lray.dir));
                if (IntersectsOBBRay(box, lray, near, norm)) {
                    near /= transform.S();
                    float nearsq = near * near;
                    if (nearsq < comp.data->minrangesq) {
                        continue;
                    }
                    if (nearsq > comp.data->maxrangesq) {
                        continue;
                    }
                    if (box.Intersects(lray.origin)) {
                        continue;
                    }
                    if (nearsq < sqmag) {
                        sqmag = nearsq;
                    }
                    intersects = 1;
                }
            }

            if (sqmag > cursordistsq && comp.data->RequireLOS()) {
                intersects = 0;
            }

            if (!intersects) {
                for (COBB &box : comp.data->boxes) {
                    C3Vector pt = box.ClosestSurfacePointTo(lray.origin);
                    float nearsq = (pt - lray.origin).Mag();
                    nearsq /= transform.S();
                    nearsq *= nearsq;
                    if (nearsq < comp.data->minrangesq) {
                        continue;
                    }
                    if (nearsq > comp.data->farrangesq) {
                        continue;
                    }
                    if (box.Intersects(lray.origin)) {
                        continue;
                    }
                    visible = 1;
                    break;
                }
                for (CSphere &sphere : comp.data->spheres) {
                    C3Vector pt = sphere.c;
                    float nearsq = (pt - lray.origin).Mag();
                    nearsq /= transform.S();
                    nearsq *= nearsq;
                    if (nearsq < comp.data->minrangesq) {
                        continue;
                    }
                    if (nearsq > comp.data->farrangesq) {
                        continue;
                    }
                    if (sphere.Intersects(lray.origin)) {
                        continue;
                    }
                    visible = 1;
                    break;
                }
                for (COBB &box : comp.data->boxes) {
                    C3Vector pt = box.ClosestSurfacePointTo(lray.origin);
                    float nearsq = (pt - lray.origin).Mag();
                    nearsq /= transform.S();
                    nearsq *= nearsq;
                    if (nearsq < comp.data->minrangesq) {
                        continue;
                    }
                    if (nearsq > comp.data->maxrangesq) {
                        continue;
                    }
                    if (box.Intersects(lray.origin)) {
                        continue;
                    }
                    comp.SetNear(1);
                    break;
                }
                for (CSphere &sphere : comp.data->spheres) {
                    C3Vector pt = sphere.c;
                    float nearsq = (pt - lray.origin).Mag();
                    nearsq /= transform.S();
                    nearsq *= nearsq;
                    if (nearsq < comp.data->minrangesq) {
                        continue;
                    }
                    if (nearsq > comp.data->maxrangesq) {
                        continue;
                    }
                    if (sphere.Intersects(lray.origin)) {
                        continue;
                    }
                    comp.SetNear(1);
                    break;
                }
            }

            visible = visible && dot > kR14DialogueVisibleCosAngle;
            if (visible && comp.data->VisibleLOS() && comp.data->MaskVisible()) {
                C3Vector wpos = tcs->ComputeLocalToWorldTransfQ(hcomp).T();
                if (poics->GameSpaceMT()->StaticRaycastOccluded(ray.origin, wpos)) {
                    visible = 0;
                }
            }

            comp.viewdot = dot;
            poics->SetVisible(hpool, intersects || visible);
            comp.SetNear(intersects || (comp.Near() && dot > kR14DialogueNearCosAngle));

            if (!intersects) {
                continue;
            }
            if (sqmag > minimdistsq) {
                continue;
            }

            minimdistsq = sqmag;
            bestpoi = &comp;
            bestcs = poics;
        }
    }

    SetActivePOI(bestcs, const_cast<SR14DialoguePOICI *>(bestpoi));
}

}}

namespace NRadEngine {
unsigned NRadGame::CR14DialoguePOICS::HasActivePOI() { return activepoi.Valid(); }
}

namespace NRadEngine { namespace NRadGame {
void CR14DialoguePOICS::LockActivePOI() { activelocked = 1; }
void CR14DialoguePOICS::UnlockActivePOI() { activelocked = 0; }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14DialoguePOICS::activelocked;
}}

namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14DialoguePOICS::ActivePOIActorID() {
    const SR14DialoguePOICI *comp = ActivePOI();
    return comp->data->lookup.actornodeid;
}
}}

namespace NRadEngine { namespace NRadGame {
const CFixedStringT<128> &CR14DialoguePOICS::ActivePOIText() {
    const SR14DialoguePOICI *comp = ActivePOI();
    return comp->idtext;
}
}}

namespace NRadEngine { namespace NRadGame {
const CTable<SR14DialogueReport> &CR14DialoguePOICS::ActiveReports() {
    const SR14DialoguePOICI *comp = ActivePOI();
    return comp->reports;
}
}}
