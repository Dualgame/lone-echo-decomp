#include "game/r14/r14components/cr14smoothattachercs.h"
#include "numerics/c3vector.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/cinstancemodelcs.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine { namespace NRadGame {
int SR14SmoothAttacherCI::SaveLoad(CGameSaveStream& s, CComponentSystem& cs, SCompactPoolHandle) {
    s.Copy(specifiedoffset);
    s.Copy(currentoffset);
    s.Copy(countervelocity);
    s.Copy(physicsoffset);
    s.Copy(parentvel);
    s.Copy(parentvelocityprev);
    s.Copy(staticoffset);
    s.Copy(recomputedsmoothingcoeff);
    s.Copy(parentinitialized);
    CncaGame& game = *cs.GameSpaceMT()->GetST()->Game();
    hparentphys.SaveLoad(s, game);
    hparenttf.SaveLoad(s, game);
    return 0;
}
}}

namespace NRadEngine {
int NRadGame::CR14SmoothAttacherCS::InitSmoothAttacherCI(NRadGame::SR14SmoothAttacherCI &ci, const NRadGame::SR14SmoothAttacherCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = dataidx;
    CSymbol64 nodeid = (*datatable)[dataidx].lookup.actornodeid;
    ci.htf.Find(gamespace, nodeid, cd.transform);
    if (!ci.htf.Valid())
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unable to find transform '%s' for CR14SmoothAttacherCS '%s'", cd.transform.String(), nodeid.String()); } while (0);
    if (cd.parent.Valid() && cd.parent.NodeID() != kEmptySymbol) {
        int erval = SetParent(ci, cd.parent.NodeID(), cd.parentphys, cd.parenttf, 1);
        if (erval != 0)
            return erval;
    }
    ci.specifiedoffset = cd.offset;
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
void CR14SmoothAttacherCS::ComputeParentPosition(SR14SmoothAttacherCI& ci) {
    const SR14SmoothAttacherCD::SProperties& data = (*datatable)[ci.dataidx];
    CTransformCS::MT* xfcs = ci.hparenttf.ComponentSystem<CTransformCS>();
    CTransfQ parentxf = xfcs->ComputeLocalToWorldTransfQ(ci.hparenttf.Component());
    if (data.offsetspace == 2 && ci.hparentphys.Valid()) {
        CPhysicsCS::MT* physcs = ci.hparentphys.ComponentSystem<CPhysicsCS>();
        if (physcs->Enabled(ci.hparentphys.Component())) {
            COBB obb(ci.parentbox, parentxf);
            CBox aabb;
            obb.ComputeAABB(&aabb);
            float height = (aabb.t - aabb.b).y * 0.5f;
            ci.physicsoffset = C3Vector(0.0f, height, 0.0f);
        }
    }
    switch (data.offsetspace) {
    case 0:
        ci.parentposition = ci.staticoffset * parentxf;
        break;
    case 1:
        ci.parentposition = ci.staticoffset + parentxf.T();
        break;
    case 2:
        ci.parentposition = ci.staticoffset + ci.physicsoffset + parentxf.T();
        break;
    default:
        do {} while (0);
        break;
    }
}
}}

namespace NRadEngine {
void NRadGame::CR14SmoothAttacherCS::ComputePosition(NRadGame::SR14SmoothAttacherCI &ci) {
    ci.parentpositionprev = ci.parentposition;
    ci.parentvelocityprev = ci.parentvel;
    ComputeParentPosition(ci);
    ci.parentvel = ci.parentposition - ci.parentpositionprev;
    ci.countervelocity += ci.parentvelocityprev - ci.parentvel;
    ci.countervelocity = StepToTarget(ci.countervelocity, C3Vector::zero, ci.countervelocity.Mag() * ci.recomputedsmoothingcoeff);
    ci.currentoffset = StepToTarget(ci.currentoffset, C3Vector::zero, ci.currentoffset.Mag() * ci.recomputedsmoothingcoeff) + ci.countervelocity;
}
}

namespace NRadEngine { namespace NRadGame {
void CR14SmoothAttacherCS::ComputeStaticOffset(SR14SmoothAttacherCI& ci) {
    const SR14SmoothAttacherCD::SProperties& data = (*datatable)[ci.dataidx];
    unsigned int usephys = 0;
    if (data.offsetspace == 2) {
        CPhysicsCS::MT* physcs = ci.hparentphys.ComponentSystem<CPhysicsCS>();
        SCompactPoolHandle phys = ci.hparentphys.Component();
        usephys = ci.hparentphys.Valid() && physcs->Enabled(phys);
    }
    switch (data.offsettype) {
    case 0:
        ci.staticoffset = ci.specifiedoffset;
        break;
    case 2:
        ci.staticoffset = C3Vector::zero;
        break;
    case 1: {
        CTransformCS::MT* xfcs = ci.htf.ComponentSystem<CTransformCS>();
        SCompactPoolHandle xfhandle = ci.htf.Component();
        CTransformCS::MT* parentcs = ci.hparenttf.ComponentSystem<CTransformCS>();
        SCompactPoolHandle parenthandle = ci.hparenttf.Component();
        CTransfQ xf = xfcs->ComputeLocalToWorldTransfQ(xfhandle);
        CTransfQ parentxf = parentcs->ComputeLocalToWorldTransfQ(parenthandle);
        if (usephys)
            {
            C3Vector localpos = xf.T() * parentxf.Inverse();
            ci.staticoffset = localpos - C3Vector(0.0f, ci.parentbox.Height() * 0.5f, 0.0f);
        }
        else
            ci.staticoffset = xf.T() - parentxf.T();
        break;
    }
    default:
        do {} while (0);
        break;
    }
}
}}

namespace NRadEngine {
int NRadGame::CR14SmoothAttacherCS::SetParent(NRadGame::SR14SmoothAttacherCI &ci, CSymbol64 parent, CSymbol64 parentphys, CSymbol64 parenttf, unsigned int computeoffset) {
    const NRadGame::SR14SmoothAttacherCD::SProperties &cd = (*datatable)[ci.dataidx];
    if (cd.offsetspace == 2)
        ci.hparentphys.Find(gamespace, parent, parentphys);
    ci.hparenttf.Find(gamespace, parent, parenttf);
    if (!ci.hparenttf.Valid())
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Can't find parent transform '%s' / '%s' for CR14SmoothAttacherCS '%s'", parent.String(), parenttf.String(), cd.lookup.actornodeid.String()); } while (0);
    if (!ci.hparenttf.Valid())
        return 0;
    CTransformCS::MT *transforms = ci.htf.ComponentSystem<CTransformCS>();
    SCompactPoolHandle tfhandle = ci.htf.Component();
    transforms->DeferredAttachToTransform(tfhandle, ci.hparenttf, (EAttachOffsetType)1, CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f), 1);
    CComponentHandle<CModelCS> hmodel;
    CComponentHandle<CInstanceModelCS> hinstance;
    hmodel.Find(ci.hparenttf, kEmptySymbol);
    hinstance.Find(ci.hparenttf, kEmptySymbol);
    if (hmodel.Valid()) {
        CModelCS::MT *models = hmodel.ComponentSystem<CModelCS>();
        SCompactPoolHandle modelhandle = hmodel.Component();
        ci.parentbox = models->LocalAABB(modelhandle);
        RAD_ASSERT(ci.parentbox.NotInvalid());
    } else if (hinstance.Valid()) {
        CInstanceModelCS *models = hinstance.ComponentSystem<CInstanceModelCS>()->GetST();
        SCompactPoolHandle modelhandle = hinstance.Component();
        ci.parentbox = models->LoadedAssetLocalAABB(modelhandle);
        RAD_ASSERT(ci.parentbox.NotInvalid());
    }
    if (computeoffset)
        ComputeStaticOffset(ci);
    ci.parentinitialized = 0;
    return 0;
}
}

namespace NRadEngine {
int NRadGame::CR14SmoothAttacherCS::SaveLoadInternal(CGameSaveStream &s) {
    int erval = SaveLoadComponentInstances(s, components);
    if (erval != 0)
        return erval;
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        NRadGame::SR14SmoothAttacherCI &ci = components.entries[i];
        SaveLoadWorldPosition(s, ci.parentposition);
        SaveLoadWorldPosition(s, ci.parentpositionprev);
    }
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
int CR14SmoothAttacherCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine { namespace NRadGame {
CR14SmoothAttacherCS::CR14SmoothAttacherCS(const CComponentSystemInit& init)
    : CComponentSystem(init), datatable(0) {}
}}

namespace NRadEngine { namespace NRadGame {
CR14SmoothAttacherCS::~CR14SmoothAttacherCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14SmoothAttacherCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14SmoothAttacherCS::InitSmoothAttacherCI, 0));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14SmoothAttacherCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
void NRadGame::CR14SmoothAttacherCS::Update() {
    TaskedUpdate(static_cast<void (CComponentSystem::*)(unsigned, unsigned)>(&CR14SmoothAttacherCS::UpdateMT),
                 components.numenabled, 1, "SmoothAttacherCS");
}
}

namespace NRadEngine {
void NRadGame::CR14SmoothAttacherCS::UpdateMT(unsigned int start, unsigned int end) {
    for (unsigned int i = start; i < end; ++i) {
        NRadGame::SR14SmoothAttacherCI &ci = components.entries[i];
        const NRadGame::SR14SmoothAttacherCD::SProperties &cd = (*datatable)[ci.dataidx];
        if (!ci.hparenttf.Valid())
            continue;
        CTransformCS::MT *tfcs = ci.htf.ComponentSystem<CTransformCS>();
        SCompactPoolHandle htfpool = ci.htf.Component();
        CTransfQ worldtoparent = tfcs->ComputeWorldToParentTransfQ(htfpool);
        if (ci.parentinitialized == 0) {
            ci.parentinitialized = 1;
            ComputeStaticOffset(ci);
            ComputeParentPosition(ci);
            tfcs->DeferredSetLocalPosition(htfpool, ci.parentposition * worldtoparent);
            ci.recomputedsmoothingcoeff = CMath::ExpBlend(cd.smoothingcoefficient, 1.0f, 0.43f);
        }
        ComputePosition(ci);
        C3Vector position = (ci.parentposition + ci.currentoffset) * worldtoparent;
        tfcs->DeferredSetLocalPosition(htfpool, position);
        if (0) {
            C3Vector debugpos = tfcs->ComputeLocalToWorldTransfQ(htfpool).T();
        }
    }
}
}

namespace NRadEngine {
void NRadGame::CR14SmoothAttacherCS::SetParent(SCompactPoolHandle handle, CSymbol64 parent, CSymbol64 parentphys, CSymbol64 parenttf) {
    do {
        CSuppressErrorBreakSelect sbs_(1);
        int erval = SetParent(components.Get(handle), parent, parentphys, parenttf, 1);
        if (erval)
            do { ProxyHandleError(erval); } while (0);
    } while (0);
}
}

namespace NRadEngine { namespace NRadGame {
void CR14SmoothAttacherCS::Translate(const C3Vector &offset) {
    for (unsigned short entryidx = 0; entryidx < components.numenabled; entryidx++)
    {
        NRadGame::SR14SmoothAttacherCI &ci = components.entries[entryidx];
        ci.parentposition += offset;
        ci.parentpositionprev += offset;
    }
}
}}
