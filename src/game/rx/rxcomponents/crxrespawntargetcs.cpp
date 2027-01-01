#include "game/rx/rxcomponents/crxrespawntargetcs.h"
#include "numerics/c3vector.h"
#include "components/ccomponentsystem.h"
#include "numerics/cquaternion.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/physics/cphzone_trianglequery.h"
#include "engine/libs/numerics/ckdop.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine { namespace NRadGame {
int CRxRespawnTargetCS::InitRespawnTargetCI(SRxRespawnTargetCI &ci, const SRxRespawnTargetCD::SProperties &cd, SComponentID, SCompactPoolHandle, unsigned __int64 dataidx, void *)
{
    ci.dataidx = dataidx;
    ci.htransform.Find(gamespace, cd.transform.actor.NodeID(), cd.transform.component);
    if (!ci.htransform.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/rx/rxcomponents/crxrespawntargetcs.cpp", 0x35, RAD_SYM("RAD:DATA ERROR"), "'%s' / '%s' has an invalid or no transform specified: '%s' / '%s'", cd.lookup.actornodeid.String(), cd.lookup.name.String(), cd.transform.actor.NodeID().String(), cd.transform.component.String());
    CTransformCS::MT *tfcs = ci.htransform.ComponentSystem<CTransformCS>();
    SCompactPoolHandle htfpool = ci.htransform.Component();
    CTransfQ tolevel = tfcs->ComputeLocalToLevelTransfQ(htfpool);
    ci.offset = tolevel.Inverse();
    ci.offset.Prepend(CTransfQ(cd.volume.Center(), cd.volume.Orientation(), 1.0f));
    CTransfQ toworld = tfcs->ComputeLocalToWorldTransfQ(htfpool);
    ci.volume = COBB(ci.offset.T(), ci.offset.R(), cd.volume.HalfDims());
    ci.volume = ci.volume.Transform(toworld);
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {

CRxRespawnTargetCS::CRxRespawnTargetCS(const CComponentSystemInit & init)
    : CComponentSystem(init)
    , datatable(nullptr)
    , components()
    , cameratrans(C3Vector(0.0f), CQuaternion(), 1.0f)
{
}

}
}

namespace NRadEngine { namespace NRadGame {
CRxRespawnTargetCS::~CRxRespawnTargetCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CRxRespawnTargetCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    return InitializeComponentsFromData(datatable, components, &CRxRespawnTargetCS::InitRespawnTargetCI, 0);
}
}
}

namespace NRadEngine { namespace NRadGame {
int CRxRespawnTargetCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numenabled; ++i) {
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
void CRxRespawnTargetCS::Update()
{
    float dt = GameSpaceClock()->TimeDelta();
    CPhZone *zone = gamespace->ResolveZone();
    for (unsigned __int64 i = 0, iused = components.numenabled; i < iused; ++i)
    {
        SRxRespawnTargetCI &ci = components.entries[i];
        const SRxRespawnTargetCD::SProperties &cd = (*datatable)[ci.dataidx];
        CTransformCS::MT *tfcs = ci.htransform.ComponentSystem<CTransformCS>();
        SCompactPoolHandle htfpool = ci.htransform.Component();
        CTransfQ tolevel = tfcs->ComputeLocalToLevelTransfQ(htfpool);
        CTransfQ toworld = tfcs->ComputeLocalToWorldTransfQ(htfpool);
        C3Vector topos = tolevel.T() - cameratrans.T();
        ci.distancetoplayer = topos.Mag();
        if (CMath::FuzzyCmpEQ(ci.distancetoplayer, 0.0f, 4.76837158e-07f))
            topos = C3Vector::zero;
        else
            topos /= ci.distancetoplayer;
        ci.volume = COBB(ci.offset.T(), ci.offset.R(), cd.volume.HalfDims());
        ci.volume = ci.volume.Transform(toworld);
        ci.available = 1;
        ci.target = CPhTarget();
        if (cd.OffScreenRequired())
        {
            if (topos.Dot(cameratrans.R().LeftMultUnitZ()) < 0.0f)
                ci.timeoffscreen += dt;
            else
                ci.timeoffscreen = 0.0f;
            ci.available &= ci.timeoffscreen >= cd.timeoffscreen;
        }
        if (ci.available && cd.DistanceRequired())
            ci.available &= ci.distancetoplayer > cd.distance;
        if (ci.available && cd.ConflictCheckRequired())
        {
            CKDop<3> dop(ci.volume);
            SRespawnBodyQuery query;
            zone->BodyQuery(dop, query, (CPhZone::EQueryGrids)6, CFlagsT<unsigned int, 1>(0), CFlagsT<unsigned int, 1>(0));
            if (query.bodyfound)
                ci.target = query.target;
            ci.available &= !query.bodyfound;
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CRxRespawnTargetCS::SetCameraTransform(CTransfQ camtrans) {
    cameratrans = CTransfQ::identity;
    gamespace->ComputeWorldToLevel(cameratrans);
    cameratrans.Prepend(camtrans);
}
}}
