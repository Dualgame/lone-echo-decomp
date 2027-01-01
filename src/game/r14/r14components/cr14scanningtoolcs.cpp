#include "game/r14/r14components/cr14scanningtoolcs.h"
#include "game/r14/r14components/cr14toolabilitymanagercs.h"
#include "components/cmodelcs.h"
#include "numerics/ctransf.h"
#include "game/r14/r14utils/cr14scanrenderer.h"
#include "game/cgamesavestream.h"
#include "game/r14/r14components/cr14toolabilitycs.h"
#include "components/scomponentid.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/components/csimplefullbodycs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/gs/cgmaterial.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/simulation/cbvhtree.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include <stddef.h>
#include "engine/libs/nodes/cmodel.h"
#include "engine/libs/nodes/canimationfeature.h"
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitScanningToolCI {
public:
    ::NRadEngine::CModelCS * mcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitScanningToolCI) == 8, "sizeof NRadEngine::NRadGame::SInitScanningToolCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitScanningToolCI, mcs) == 0, "offsetof NRadEngine::NRadGame::SInitScanningToolCI::mcs");

#include "game/r14/r14components/cr14scanningtoolcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "game/r14/r14components/cr14rumblecs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "engine/libs/game/cgamespaceselect.h"
#include "engine/libs/resource/cresourcetable.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/gs/cgmaterialfx.h"
#include "engine/libs/gs/data/cgmaterialfxdata.h"
#include "game/r14/r14components/cr14creepybiocs.h"
#include "game/r14/r14components/cr14pointscancs.h"
#include "game/r14/r14components/cr14pointscanoverridecs.h"
#include "game/r14/r14components/cr14radiationcs.h"
#include "game/r14/r14resources/cr14pointscanresource.h"
#include "game/r14/r14components/cr14spaceballcs.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/runtime/data/csimpleshapes.h"
#include "engine/libs/essentials/cglobal.h"
#include "game/r14/r14game/cr14game.h"

namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kActive = RAD_SYM("Active");
static const CSymbol64 kDormant = RAD_SYM("Dormant");
static const CSymbol64 kExplodedActive = RAD_SYM("ExplodedActive");
static const CSymbol64 kExplodedDormant = RAD_SYM("ExplodedDormant");
static const CSymbol64 kScanStarted = RAD_SYM("ScanStarted");
static const CSymbol64 kActorScanned = RAD_SYM("Scanned");
static const CSymbol64 kCreepMatFX = RAD_SYM("mfx_hazard_base");
static const CSymbol64 kCreepActive = RAD_SYM("test_vr_scan_data_creep_active");
static const CSymbol64 kCreepAggressive = RAD_SYM("test_vr_scan_data_creep_aggressive");
static const CSymbol64 kCreepDormant = RAD_SYM("test_vr_scan_data_creep_dormant");
static const CSymbol64 kActiveCreepScanned = RAD_SYM("ActiveCreepScanned");
static const CSymbol64 kAggressiveCreepScanned = RAD_SYM("AggressiveCreepScanned");
static const CSymbol64 kDormantCreepScanned = RAD_SYM("DormantCreepScanned");
}}

namespace NRadEngine { namespace NRadGame {
void CR14ScanningToolPointScanState::ResetScanState()
{
    CR14ScanningToolCS *stcs = handle.ComponentSystem<CR14ScanningToolCS>();
    SR14ScanningToolCI &ci = stcs->scanningcis.Get(handle.Component());
    ci.scantimer = 0.0f;
    ci.SetPreviouslyScanning(0);
    ci.SetScanPressed(0);
    ci.scannedmat = nullptr;
    ci.staticgs = kEmptySymbol;
    ci.dynactor.Invalidate();
    ci.hitbody = CPhId(0xffffffff);
    ci.hitpt = CPhSamplePoint();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ScanningToolPointScanState::ScanTargetChanged()
{
    CR14ScanningToolCS *stcs = handle.ComponentSystem<CR14ScanningToolCS>();
    SR14ScanningToolCI &ci = stcs->scanningcis.Get(handle.Component());
    if (ci.Scanned())
        return;
    ResetScanState();
    ci.SetScanPressed(1);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ScanningToolPointScanState::DisplayScanInfo(const C3Vector &poc, CncaGameSpace::MT *gs)
{
    CR14ScanningToolCS *stcs = handle.ComponentSystem<CR14ScanningToolCS>();
    SR14ScanningToolCI &ci = stcs->scanningcis.Get(handle.Component());
    const unsigned int validactor = ci.dynactor.Valid();
    const CGMaterialFXData *fxdata = nullptr;
    ci.lastlabel = "Unknown";
    ci.lastdescription = "This material is unknown";
    if (validactor) {
        gs = stcs->gamespace->GameMT()->GameSpaceMT(ci.dynactor.gamespace);
        CSymbol64 compname = GetPointScanComponentName(ci.dynactor, gs);
        CComponentHandle<CR14PointScanCS> objhandle(gs, ci.dynactor, compname);
        if (!objhandle.Valid()) {
            const CPhBody *b = stcs->gamespace->ResolveBody(ci.hitbody);
            const CGMaterialFX *matfx = CPhysicsCS::MaterialFXFromBody(b, &ci.hitpt);
            if (matfx) {
                fxdata = &matfx->Data();
                compname = matfx->AssetID();
            }
        } else {
            CR14PointScanCS::MT *pscs = objhandle.ComponentSystem<CR14PointScanCS>();
            SCompactPoolHandle hpspool = objhandle.Component();
            pscs->EmitPointScanCompleted(hpspool);
            CSymbol64 resourcename = pscs->ResourceName(hpspool);
            if (resourcename != kEmptySymbol) {
                OutputError(stcs->LoadPointScanResource(ci, resourcename, gs), NWriteLog::eError);
                if (ci.pointscanresource.LoadedAndInitialized()) {
                    const SR14PointScanData &psdata = ci.pointscanresource->Data();
                    OutputError(stcs->SetThumbnail(ci, psdata.thumbnailmodel, psdata.thumbnailanimset, psdata.thumbnailanim), NWriteLog::eError);
                    ci.lastlabel = psdata.label;
                    ci.lastdescription = psdata.description;
                }
            } else {
                CSymbol64 animset;
                CSymbol64 anim;
                CSymbol64 model;
                pscs->ThumbnailAnim(hpspool, animset, anim);
                model = pscs->ThumbnailModel(hpspool);
                OutputError(stcs->SetThumbnail(ci, model, animset, anim), NWriteLog::eError);
                ci.lastlabel = pscs->Title(hpspool);
                ci.lastdescription = pscs->Description(hpspool);
            }
        }
        gs->SendComponentEventGlobal(kActorScanned, ci.dynactor.actor, compname);
    } else {
        CSymbol64 resourcename = CR14PointScanOverrideCS::OverrideNameGlobal(poc, gs);
        if (resourcename != kEmptySymbol) {
            OutputError(stcs->LoadPointScanResource(ci, resourcename, gs), NWriteLog::eError);
        } else if (ci.scannedmat) {
            const CSymbol64 assetid = fxdata ? kEmptySymbol : ci.scannedmat->AssetID();
            if (assetid == kCreepMatFX) {
                CR14CreepyBioCS::MT *creepcs = gs->FindComponentSystemMT<CR14CreepyBioCS>();
                if (creepcs) {
                    CTransfQ worldtolevel(C3Vector(0.0f), CQuaternion());
                    gs->ComputeWorldToLevel(worldtolevel);
                    const C3Vector levelpoc = poc * worldtolevel;
                    const unsigned int state = creepcs->QueryCreepStates(levelpoc);
                    CSymbol64 creepeventname = kEmptySymbol;
                    switch (state) {
                    case 2:
                        resourcename = kCreepActive;
                        creepeventname = kActiveCreepScanned;
                        break;
                    case 3:
                        resourcename = kCreepAggressive;
                        creepeventname = kAggressiveCreepScanned;
                        break;
                    default:
                        resourcename = kCreepDormant;
                        creepeventname = kDormantCreepScanned;
                        break;
                    }
                    stcs->gamespace->SendComponentEventGlobal(creepeventname, SActor(), kEmptySymbol);
                }
            }
            if (!fxdata)
                fxdata = &ci.scannedmat->Data();
            if (!ci.pointscanresource.LoadedAndInitialized())
                OutputError(stcs->LoadPointScanResource(ci, *fxdata, resourcename, gs), NWriteLog::eError);
            CSymbol64 scannedevent = CSymbol64::Append(assetid, "_scanned", 1);
            stcs->gamespace->SendComponentEventGlobal(scannedevent, SActor(), kEmptySymbol);
        }
        if (ci.pointscanresource.LoadedAndInitialized()) {
            const SR14PointScanData &psdata = ci.pointscanresource->Data();
            OutputError(stcs->SetThumbnail(ci, psdata.thumbnailmodel, psdata.thumbnailanimset, psdata.thumbnailanim), NWriteLog::eError);
            ci.lastlabel = psdata.label;
            ci.lastdescription = psdata.description;
        }
    }
    ci.lastradiation = CR14RadiationCS::GlobalGyPsAtPoint(stcs->GameSpaceMT(), poc, nullptr, nullptr, nullptr, nullptr);
    stcs->scanrenderer->EnableRendering(0);
    CModelCS::MT *mcs = ci.displaymodellt.ComponentSystem<CModelCS>();
    if (ci.activearm == 0)
        mcs->DeferredSetVisible(ci.displaymodellt.Component(), 1);
    else
        mcs->DeferredSetVisible(ci.displaymodelrt.Component(), 1);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ScanningToolPointScanState::ClearScanInfo()
{
    CR14ScanningToolCS *stcs = handle.ComponentSystem<CR14ScanningToolCS>();
    SR14ScanningToolCI &ci = stcs->scanningcis.Get(handle.Component());
    stcs->HideThumbnail(ci);
    CModelCS::MT *mcs = ci.displaymodellt.ComponentSystem<CModelCS>();
    if (ci.activearm == 0)
        mcs->DeferredSetVisible(ci.displaymodellt.Component(), 0);
    else
        mcs->DeferredSetVisible(ci.displaymodelrt.Component(), 0);
}
}}

namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14ScanningToolPointScanState::GetPointScanComponentName(SActorGUID &actor, CncaGameSpace::MT *gs) const
{
    CComponentHandle<CR14SpaceballCS> handle(gs, actor, kEmptySymbol);
    if (handle.Valid()) {
        CR14SpaceballCS::MT *sbcs = handle.ComponentSystem<CR14SpaceballCS>();
        const unsigned int active = sbcs->Energized(handle.Component());
        const unsigned int alive = sbcs->Alive(handle.Component());
        if (active) {
            if (alive)
                return kActive;
            else
                return kExplodedActive;
        } else {
            if (alive)
                return kDormant;
            else
                return kExplodedDormant;
        }
    } else {
        CR14PointScanCS::MT *pscs = gs->FindComponentSystemMT<CR14PointScanCS>();
        if (pscs) {
            SComponentID compid;
            if (pscs->FirstActorComponent(actor.actor, compid)) {
                do {
                    SCompactPoolHandle h = pscs->Component(compid.actor, compid.componentname);
                    if (pscs->Enabled(h))
                        return compid.componentname;
                } while (pscs->NextActorComponent(compid));
            }
        }
    }
    return kEmptySymbol;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ScanningToolPointScanState::Enter() {
    NRadGame::CR14ScanningToolCS *stcs = handle.compsys;
    SCompactPoolHandle hpool = handle.Component();
    NRadGame::SR14ScanningToolCI &ci = stcs->scanningcis.Get(hpool);
    ci.flags = CFlagsT<unsigned int, 1>(0);
    ci.SetToolActive(1);
    ci.scantimer = 0.0f;
    stcs->EmitScannerEquipped(hpool);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ScanningToolPointScanState::Exit()
{
    ResetScanState();
    ClearScanInfo();
    CR14ScanningToolCS *stcs = handle.ComponentSystem<CR14ScanningToolCS>();
    SCompactPoolHandle hpool = handle.Component();
    SR14ScanningToolCI &ci = stcs->scanningcis.Get(handle.Component());
    OutputError(stcs->HideDisplay(ci), NWriteLog::eError);
    ci.flags = CFlagsT<unsigned int, 1>(0);
    ci.scantimer = 0.0f;
    ci.scannedmat = nullptr;
    ci.staticgs = kEmptySymbol;
    ci.dynactor.Invalidate();
    ci.hitbody = CPhId(0xffffffff);
    ci.hitpt = CPhSamplePoint();
    if (ci.shakeid.Ready())
        ci.rumble.ComponentSystem<CR14RumbleCS>()->DeferredRemoveShake(ci.rumble.Component(), ci.shakeid.Get());
    stcs->scanrenderer->EnableRendering(0);
    stcs->EmitScannerUnequipped(hpool);
    CR14ToolAbilityResourceState::Exit();
}
}}
namespace NRadEngine {
extern const unsigned __int64 kEnableScanningLogMaterial;
namespace NRadGame {
void CR14ScanningToolPointScanState::Update(float dt)
{
    CR14ScanningToolCS *stcs = handle.ComponentSystem<CR14ScanningToolCS>();
    SCompactPoolHandle hpool = handle.Component();
    SR14ScanningToolCI &ci = stcs->scanningcis.Get(hpool);
    CR14RumbleCS::MT *rcs = ci.rumble.ComponentSystem<CR14RumbleCS>();
    CInputCS::MT *inputcs = ci.input.ComponentSystem<CInputCS>();
    const unsigned __int64 inputuser = (unsigned __int64)stcs;
    SComponentID compid = stcs->cis.Owner(handle.Component());
    CncaGameSpace::MT *stcsgamespace = stcs->GameSpaceMT();

    if (ci.TriggerCapture()) {
        ci.SetTriggerCapture(0);
        stcs->scanrenderer->TriggerCapture();
        stcs->scanrenderer->EnableRendering(1);
        ClearScanInfo();
    }

    const CTransfQS &trans = stcs->ScannerTransform(ci);
    const C3Vector &pos = trans.T();
    const C3Vector &fwd = trans.R().LeftMultUnitZ().Normalized();
    const SR14ScanningToolCD::SRuntimePointScanData &psd = stcs->data->pointscandatatable[ci.dataidx];
    CR14PlayerNavCS::MT *playernavcs = ci.hplayer.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayernav = ci.hplayer.Component();
    const unsigned int left = ci.activearm == 0;
    const unsigned __int64 scaninput = left ? ci.inputs.scanleft : ci.inputs.scan;
    const unsigned int scan = playernavcs->FeatureEnabled(hplayernav, eR14PCFAll) && inputcs->Digital(ci.input.Component(), inputuser, scaninput, 0) > 0;
    unsigned int resumescan = 0;
    if (scan && ci.AngleFailed()) {
        if (fwd.Dot(initfwd) >= psd.resumescandottol)
            resumescan = 1;
        else
            initfwd = fwd;
    }

    const unsigned int pressed = inputcs->Pressed(ci.input.Component(), inputuser, scaninput, 0);
    if (resumescan || pressed) {
        if (pressed)
            stcs->EmitScanStarted(hpool);
        ci.SetScanPressed(1);
        initfwd = fwd;
        ci.SetScanned(0);
        ci.SetAngleFailed(0);
        ci.lastactornodeid = kEmptySymbol;
        ci.lastactorgamespace = kEmptySymbol;
        ci.targetoffset = C3Vector::zero;
        ClearScanInfo();
        stcsgamespace->SendComponentEventGlobal(RAD_SYM("ScanStarted"), compid.actor, compid.componentname);
        SR14RumbleData sdata;
        if (left)
            sdata.lefttouchmotor.amplitude = stcs->data->shakeamptable[ci.dataidx];
        else
            sdata.righttouchmotor.amplitude = stcs->data->shakeamptable[ci.dataidx];
        ci.shakeid = rcs->DeferredShake(ci.rumble.Component(), sdata);
    } else if ((fwd.Dot(initfwd) < psd.scandottol && !ci.Scanned()) || inputcs->Released(ci.input.Component(), inputuser, scaninput, 0)) {
        if (fwd.Dot(initfwd) < psd.scandottol) {
            ci.SetAngleFailed(1);
        } else {
            ci.SetAngleFailed(0);
            stcsgamespace->SendComponentEvent(RAD_SYM("ScanReleased"), compid.actor, compid.componentname);
        }
        ResetScanState();
        initfwd = fwd;
        if (ci.shakeid.Ready())
            rcs->DeferredRemoveShake(ci.rumble.Component(), ci.shakeid.Get());
    }

    float distance = psd.scandistance;
    SBVHHit hit;
    hit.t = 1.0f;
    CRay ray(pos, fwd * distance);
    CncaGameSpace::MT *gs = nullptr;
    const CGMaterialFX *fx = nullptr;
    const CGMaterial *mat = nullptr;
    unsigned int intersected = stcs->GameSpaceMT()->StaticRaycast(ray, hit, gs);
    if (intersected && hit.t <= 1.0f) {
        distance = hit.t * ray.dir.Mag();
        fx = gs->GetMaterialFX(hit);
        mat = gs->GetMaterial(hit);
    } else {
        hit.t = 1.0f;
        intersected = 0;
    }

    unsigned int validdynamic = 0;
    SPhQueryCollisionRequest req(ray.origin, ray.At(hit.t));
    req.opts.statcomp = 0;
    req.opts.effects = 1;
    req.bodytype.Set(0x80000100);
    if (stcs->gamespace->QueryCollision(req, CPhId(0xffffffff))) {
        const CPhBody *body = stcs->gamespace->ResolveBody(req.hit);
        if (body && body->Context() && body->Context()->IsType<CPhysicsCS>()) {
            SActorGUID actor = CPhysicsCS::ActorFromBody(body);
            if (actor.Valid()) {
                if (actor != ci.dynactor) {
                    ScanTargetChanged();
                    ci.dynactor = actor;
                    ci.hitbody = req.hit;
                    ci.hitpt = req.hpt;
                    return;
                }
                validdynamic = 1;
            }
        } else if (body && body->Context() && body->Context()->IsType<CSimpleFullBodyCS>()) {
            SActorGUID actor = CSimpleFullBodyCS::ActorFromBody(body);
            if (actor.Valid()) {
                if (actor != ci.dynactor) {
                    ScanTargetChanged();
                    ci.dynactor = actor;
                    ci.hitbody = req.hit;
                    ci.hitpt = req.hpt;
                    return;
                }
                validdynamic = 1;
            }
        }
        if (validdynamic) {
            ci.scannedmat = nullptr;
            ci.staticgs = kEmptySymbol;
            distance = (req.poc - ray.origin).Mag();
        }
    }

    ci.hitpos = trans.T() + fwd * distance;
    if (!validdynamic) {
        if (ci.scannedmat != fx && ci.scannedmat) {
            ScanTargetChanged();
            return;
        } else if (!intersected) {
            ResetScanState();
            return;
        } else {
            if (ci.dynactor.Valid()) {
                ScanTargetChanged();
                return;
            }
            ci.scannedmat = fx;
            ci.staticgs = gs->LevelName();
        }
    }

    if (ci.ScanPressed() && scan) {
        ci.scantimer = CMath::Min(ci.scantimer + dt, psd.scantime);
        if (psd.scantime <= ci.scantimer && !ci.Scanned()) {
            ci.SetScanned(1);
            if (ci.dynactor.Valid()) {
                gs = stcs->gamespace->GameMT()->GameSpaceMT(ci.dynactor.gamespace);
                ci.lastactornodeid = gs->ActorNodeID(ci.dynactor.actor);
                ci.lastactorgamespace = ci.dynactor.gamespace;
                CComponentHandle<CTransformCS> htf;
                htf.Find(gs, ci.dynactor, kEmptySymbol);
                if (htf.Valid()) {
                    CTransformCS::MT *tfcs = htf.ComponentSystem<CTransformCS>();
                    SCompactPoolHandle htfpool = htf.Component();
                    ci.targetoffset = ci.hitpos * tfcs->ComputeWorldToLocalTransfQ(htfpool);
                }
            }
            C3Vector scanpos = ci.dynactor.Valid() ? req.poc : ray.At(hit.t);
            DisplayScanInfo(scanpos, gs);
            if (ci.shakeid.Ready())
                rcs->DeferredRemoveShake(ci.rumble.Component(), ci.shakeid.Get());
            stcs->EmitScanCompleted(hpool);
            if (kEnableScanningLogMaterial) {
                if (mat)
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Scanned material AssetID: %s", mat->AssetID().String()); } while (0);
                else
                    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Scanned material has no AssetID"); } while (0);
            }
        }
        if (!ci.PreviouslyScanning())
            OutputError(stcs->HideDisplay(ci), NWriteLog::eError);
        ci.SetPreviouslyScanning(1);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ScanningToolPointScanState::UpdateShutdownState(::NRadEngine::NRadGame::SToolResourceSet newtargetresources) {
    sm->SwitchToState(RAD_SYM("CR14ScanningToolInactiveState"));
}
}}
namespace NRadEngine {
namespace NRadGame {
int SR14ScanningToolCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle) {
    s.Copy(flags);
    s.Copy(activearm);
    s.Copy(lastradiation);
    if (s.Loading() && ToolActive())
        flags = CFlagsT<unsigned int, 1>(1);
    return 0;
}
}
}

namespace NRadEngine {
class CEngine;
extern const unsigned __int64 kEnableScanningDisplays;
namespace NRadGame {
int CR14ScanningToolCS::InitScannerCI(SR14ScanningToolCI &ci, const SR14ScanningToolCD::SResource &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    const SncaComponentData::SLookupData &lookup = cd.lookuptable[dataidx];
    SInitScanningToolCI *init = (SInitScanningToolCI *)context;
    CGlobal<CEngine> engine(nullptr);
    CModelLoadOptions options;
    options.SetHasPhysics(0);

    ci.dataidx = dataidx;
    ci.scannedmat = nullptr;
    ci.staticgs = kEmptySymbol;
    ci.flags = CFlagsT<unsigned int, 1>(0);
    ci.scantimer = 0.0f;
    ci.activethumbnailidx = 0xffffffffffffffff;
    ci.activearm = 0xffffffff;
    ci.shakeid.Set((unsigned __int64)-1);
    ci.hitbody = CPhId(0xffffffff);
    ci.lastradiation = 0.0f;

    ci.input.Find(gamespace, compid.actor, kEmptySymbol);
    ci.rumble.Find(gamespace, compid.actor, kEmptySymbol);
    ci.hplayer.Find(gamespace, compid.actor, kEmptySymbol);
    if (!ci.input.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14scanningtoolcs.cpp", 0x2b4, RAD_SYM("RAD:DATA ERROR"), "Invalid input component on actor %s!", gamespace->ActorName(lookup.actorid).String());
    if (!ci.hplayer.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14scanningtoolcs.cpp", 0x2b8, RAD_SYM("RAD:DATA ERROR"), "Invalid PlayerNav component on actor %s!", gamespace->ActorName(lookup.actorid).String());

    const CTableXT<SInputActionData> &inputs = cd.inputtable[dataidx];
    ci.input.ComponentSystem<CInputCS>()->GetST()->BindInputs(ci.input.Component(), (unsigned __int64)this, inputs, 0);
    ci.inputs.scan = inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("Scan")));
    ci.inputs.scanleft = inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("ScanLeft")));

    const CTable<CAssetName> &thumbnailassets = cd.thumbnailassettable[dataidx];
    CTable<CModel *> &thumbnails = Thumbnails(dataidx);
    const unsigned __int64 nt = thumbnailassets.Used();
    thumbnails.Setup(CMemParmsT<unsigned __int64>(nt, 0, mspace));
    thumbnails.SetUsed(nt, 0);
    for (unsigned __int64 i = 0; i < nt; ++i) {
        thumbnails[i] = RAD_NEW(CModel)(0, CModel::DefaultInit());
        RAD_RETURN_ON_ERROR(thumbnails[i]->Load(thumbnailassets[i], options));
        thumbnails[i]->SetVisible(0);
        ci.hplayer.ComponentSystem<CR14PlayerNavCS>()->DeferredAttachToArmJoint(ci.hplayer.Component(), thumbnails[i], cd.leftarmtable[dataidx].modeljoint, 1);
    }

    SCompactPoolHandle parentmodel = init->mcs->Component(compid.actor, kEmptySymbol);
    const SR14ScanningToolCD::SArmJointData &leftarm = cd.leftarmtable[dataidx];
    SCompactPoolHandle hpool = init->mcs->Component(compid.actor, leftarm.screenmodelcomp);
    ci.displaymodellt.Set(init->mcs->GetMT(), hpool);
    SCompactPoolHandle modelattach = init->mcs->Component(compid.actor, leftarm.screenmodelattach);
    unsigned int joint = init->mcs->JointIndex(modelattach, leftarm.screenjoint);
    init->mcs->AttachModelToJoint(hpool, modelattach, joint);
    if (kEnableScanningDisplays)
        init->mcs->SetVisible(hpool, 1);
    else
        init->mcs->SetVisible(hpool, 0);
    CQuaternion screenrot;
    screenrot.FromEulerAngles(leftarm.screenrotation.x, leftarm.screenrotation.y, leftarm.screenrotation.z);
    init->mcs->SetOffsetPosition(hpool, leftarm.screentranslation);
    init->mcs->SetOffsetRotation(hpool, screenrot);

    hpool = init->mcs->Component(compid.actor, leftarm.toolmodelcomp);
    joint = init->mcs->JointIndex(parentmodel, leftarm.tooljoint);
    init->mcs->AttachModelToJoint(hpool, parentmodel, joint);
    ci.toolmodellt.Set(init->mcs->GetMT(), hpool);
    unsigned __int64 refidx = init->mcs->RefPointIndex(hpool, leftarm.toolrefpoint);
    if (refidx == (unsigned __int64)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14scanningtoolcs.cpp", 0x2fc, RAD_SYM("RAD:DATA ERROR"), "Could not find refpoint %s on actor %s in model comp %s", leftarm.toolrefpoint.String(), gamespace->ActorDisplayName(compid.actor), leftarm.toolmodelcomp.String());
    ci.toolreflt = init->mcs->RefPoint(hpool, refidx)->trans;

    const SR14ScanningToolCD::SArmJointData &rightarm = cd.rightarmtable[dataidx];
    hpool = init->mcs->Component(compid.actor, rightarm.screenmodelcomp);
    ci.displaymodelrt.Set(init->mcs->GetMT(), hpool);
    modelattach = init->mcs->Component(compid.actor, rightarm.screenmodelattach);
    joint = init->mcs->JointIndex(modelattach, rightarm.screenjoint);
    init->mcs->AttachModelToJoint(hpool, modelattach, joint);
    if (kEnableScanningDisplays)
        init->mcs->SetVisible(hpool, 1);
    else
        init->mcs->SetVisible(hpool, 0);
    screenrot.FromEulerAngles(rightarm.screenrotation.x, rightarm.screenrotation.y, rightarm.screenrotation.z);
    init->mcs->SetOffsetPosition(hpool, rightarm.screentranslation);
    init->mcs->SetOffsetRotation(hpool, screenrot);

    hpool = init->mcs->Component(compid.actor, rightarm.toolmodelcomp);
    joint = init->mcs->JointIndex(parentmodel, rightarm.tooljoint);
    init->mcs->AttachModelToJoint(hpool, parentmodel, joint);
    ci.toolmodelrt.Set(init->mcs->GetMT(), hpool);
    refidx = init->mcs->RefPointIndex(hpool, rightarm.toolrefpoint);
    if (refidx == (unsigned __int64)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14scanningtoolcs.cpp", 0x326, RAD_SYM("RAD:DATA ERROR"), "Could not find refpoint %s on actor %s in model comp %s", rightarm.toolrefpoint.String(), gamespace->ActorDisplayName(compid.actor), rightarm.toolmodelcomp.String());
    ci.toolrefrt = init->mcs->RefPoint(hpool, refidx)->trans;

    ci.pointscanstate.resources.Set(eToolResourceRightArm);
    ci.pointscanstate.handle.Set(GetMT(), comphandle);
    ci.pointscanstate.initfwd = C3Vector::zero;
    RAD_RETURN_ON_ERROR(InitializeToolData(comphandle, eScanningTool, CR14ScanningToolInactiveState::ID(), &ci.inactivestate, CR14ScanningToolPointScanState::ID(), &ci.pointscanstate));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ScanningToolCS::HideThumbnail(SR14ScanningToolCI &ci)
{
    if (ci.activethumbnailidx != 0xffffffffffffffff) {
        CTable<CModel *> &thumbnails = Thumbnails(ci.dataidx);
        CModel *&thumbnail = thumbnails[ci.activethumbnailidx];
        thumbnail->SetVisible(0);
        if (thumbnail->Animation())
            thumbnail->Animation()->Controller().KillAnimationRoot();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ScanningToolCS::SetThumbnail(SR14ScanningToolCI &ci, CSymbol64 model, CSymbol64 animset, CSymbol64 anim)
{
    CGameSpaceSelect as_(gamespace);
    CDefaultResourceTableSelect dfts_;

    HideThumbnail(ci);
    ci.activethumbnailidx = 0xffffffffffffffff;
    if (model == kEmptySymbol)
        return 0;

    const CTable<CAssetName> &assets = data->thumbnailassettable[ci.dataidx];
    unsigned __int64 idx = assets.BinarySearch(model);
    if (idx == 0xffffffffffffffff)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14scanningtoolcs.cpp", 0x357, RAD_SYM("RAD:DATA ERROR"), "Could not find thumbnail %s in scanning tool data. Did you add it?", model.String());

    ci.activethumbnailidx = idx;
    CTable<CModel *> &thumbnails = Thumbnails(ci.dataidx);
    CModel *&newthumbnail = thumbnails[ci.activethumbnailidx];
    newthumbnail->SetVisible(1);
    if (newthumbnail->Animation()) {
        RAD_CHECK_RETURN(newthumbnail->Animation()->PlayAnim(anim, animset));
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ScanningToolCS::LoadPointScanResource(SR14ScanningToolCI &ci, const CGMaterialFXData &fxdata, CSymbol64 name, CncaGameSpace::MT *gs)
{
    if (!ci.pointscanresource.LoadedAndInitialized()) {
        const unsigned __int64 n = fxdata.assets.Used();
        unsigned __int64 idx = 0;
        for (; idx < n; ++idx) {
            const SGMaterialFXAsset &asset = fxdata.assets[idx];
            if (asset.category == RAD_SYM("r14pointscan") && (name == kEmptySymbol || name == asset.assetid.Name()))
                break;
        }
        if (idx < n) {
            CGameSpaceSelect as_(gs);
            CDefaultResourceTableSelect dfts_;
            const CSymbol64 assetname = fxdata.assets[idx].assetid.Name();
            RAD_CHECK(ci.pointscanresource.LoadAndInit(assetname, 0));
        }
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ScanningToolCS::LoadPointScanResource(SR14ScanningToolCI &ci, CSymbol64 name, CncaGameSpace::MT *gs)
{
    if (!ci.pointscanresource.LoadedAndInitialized()) {
        CGameSpaceSelect as_(gs);
        CDefaultResourceTableSelect dfts_;
        RAD_CHECK_RETURN(ci.pointscanresource.LoadAndInit(name, 0));
    }
    return 0;
}

int CR14ScanningToolCS::UnloadPointScanResource(SR14ScanningToolCI &ci)
{
    if (ci.pointscanresource.LoadedAndInitialized()) {
        RAD_CHECK_RETURN(ci.pointscanresource.UnloadAndShutdown());
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ScanningToolCS::HideDisplay(SR14ScanningToolCI &ci)
{
    HideThumbnail(ci);
    CModelCS::MT *mcs = ci.displaymodellt.ComponentSystem<CModelCS>();
    mcs->DeferredSetVisible(ci.displaymodellt.Component(), 0);
    mcs->DeferredSetVisible(ci.displaymodelrt.Component(), 0);
    RAD_CHECK_RETURN(UnloadPointScanResource(ci));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQS CR14ScanningToolCS::ScannerTransform(const SR14ScanningToolCI &ci) const
{
    CTransfQS trans(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f));
    if (CGlobal<CR14Game>(nullptr)->UseTouchControls()) {
        const CModelCS::MT *mcs = ci.toolmodellt.ComponentSystem<CModelCS>();
        if (ci.activearm == 0) {
            trans = CTransfQS(mcs->ComputeLocalToWorldTransfQ(ci.toolmodellt.Component()));
            trans.Prepend(CTransfQS(ci.toolreflt));
        } else {
            trans = CTransfQS(mcs->ComputeLocalToWorldTransfQ(ci.toolmodelrt.Component()));
            trans.Prepend(CTransfQS(ci.toolrefrt));
        }
    } else {
        trans = ci.hplayer.ComponentSystem<CR14PlayerNavCS>()->FinalTransform(ci.hplayer.Component());
    }
    return trans;
}
}}

namespace NRadEngine { namespace NRadGame {
float CR14ScanningToolCS::ScanPercent(const SR14ScanningToolCI &ci) const { return ci.scantimer / data->pointscandatatable[ci.dataidx].scantime; }
}}

namespace NRadEngine { namespace NRadGame {
int CR14ScanningToolCS::SaveLoadInternal(CGameSaveStream &s) {
    RAD_RETURN_ON_ERROR(CR14ToolAbilityCS::SaveLoadInternal(s));
    RAD_RETURN_ON_ERROR(SaveLoadComponentInstances(s, scanningcis));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ScanningToolCS::SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &s, ::NRadEngine::SComponentID compid) {
    int erval = CR14ToolAbilityCS::SaveLoadComponentInternal(s, compid);
    if (erval == 0)
        erval = SaveLoadComponentInstance<SR14ScanningToolCI>(s, scanningcis, compid);
    return erval;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ScanningToolCS::OnComponentDisabled(SCompactPoolHandle hcomp) {
    CComponentSystem::OnComponentDisabled(hcomp);
    SR14ScanningToolCI &ci = scanningcis.Get(hcomp);
    if (ci.shakeid.Ready())
        ci.rumble.ComponentSystem<CR14RumbleCS>()->DeferredRemoveShake(ci.rumble.Component(), ci.shakeid.data);
}
}}

namespace NRadEngine { namespace NRadGame {
CTable<CModel *> &CR14ScanningToolCS::Thumbnails(unsigned __int64 idx) const
{
    RAD_ASSERT(idx < cithumbnails.Used());
    return cithumbnails[idx];
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ScanningToolCS::Initialize()
{
    RAD_CHECK_RETURN(CR14ToolAbilityCS::Initialize());
    scanrenderer = CGlobal<CR14Game>(nullptr)->ScanRenderer();
    if (!scanrenderer)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14scanningtoolcs.cpp", 0x3f3, RAD_SYM("RAD:DATA ERROR"),
                                          "Failed to intialize the scanning tool because couldn't find the scan rendering system on the game");
    SInitScanningToolCI init;
    init.mcs = gamespace->GetST()->FindComponentSystem<CModelCS>();
    cithumbnails.Setup(CMemParmsT<unsigned __int64>(cis.numitems, 0, CMemoryContext::CurrentPtr()), 0);
    cithumbnails.GrowAll();
    RAD_CHECK_RETURN(InitializeBufferFromData(data, cis, scanningcis, &CR14ScanningToolCS::InitScannerCI, &init));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ScanningToolCS::OnLevelUnload(CSymbol64 levelname)
{
    for (unsigned __int64 i = 0; i < cis.numenabled; ++i) {
        SR14ScanningToolCI &ci = scanningcis.entries[i];
        if (ci.staticgs == levelname || ci.dynactor.gamespace == levelname)
            OutputError(HideDisplay(ci), NWriteLog::eError);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ScanningToolCS::OnArchiveUnload(CArchiveResource &)
{
    for (unsigned __int64 i = 0; i < cis.numenabled; ++i) {
        SR14ScanningToolCI &ci = scanningcis.entries[i];
        OutputError(HideDisplay(ci), NWriteLog::eError);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14ScanningToolCS::Active(SCompactPoolHandle h) const
{
    SR14ToolAbilityCI &ci = cis.Get(h);
    return ci.sm.cur == ci.sm.FindState(CR14ScanningToolPointScanState::ID()) ? 1 : 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ScanningToolCS::Shutdown()
{
    for (unsigned __int64 i = 0; i < cis.numitems; ++i) {
        SR14ScanningToolCI &ci = scanningcis.entries[i];
        CTable<CModel *> &thumbnails = Thumbnails(ci.dataidx);
        for (unsigned __int64 j = 0; j < thumbnails.Used(); ++j) {
            if (thumbnails[j]->Loaded()) {
                if (thumbnails[j]->Animation())
                    thumbnails[j]->Animation()->Controller().KillAnimationRoot();
                RAD_CHECK_RETURN(thumbnails[j]->Unload());
            }
            RAD_DELETE(thumbnails[j]);
        }
        if (ci.pointscanresource.LoadedAndInitialized()) {
            RAD_CHECK_RETURN(ci.pointscanresource.UnloadAndShutdown());
        }
    }
    scanningcis.Shutdown();
    data = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ScanningToolCS::UpdateAfter() {
    if (!scanrenderer || !scanrenderer->RenderingEnabled() || !cis.numenabled)
        return;

    SR14ScanningToolCI &ci = scanningcis.entries[0];
    CLocalComponentHandle<CModelCS> &h = ci.activearm == 0 ? ci.displaymodellt : ci.displaymodelrt;
    CModelCS::MT *mcs = h.ComponentSystem<CModelCS>();
    CTransfQ trans = mcs->ComputeLocalToWorldTransfQ(h.Component());
    CTransfQ local = mcs->TransfQ(h.Component());
    trans.Prepend(local.Inverse());
    trans.S() = 0.05f;
    scanrenderer->RenderingTransform() = trans;
}
}}
