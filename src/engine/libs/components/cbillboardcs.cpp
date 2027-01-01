#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "components/cbillboardcs.h"
#include "numerics/c3vector.h"
#include "components/ccomponentsystem.h"
#include "numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace  {
struct SInitBillboardCI {
public:
    ::NRadEngine::CTransformCS * tcs;
};
}}
static_assert(sizeof(::NRadEngine::SInitBillboardCI) == 8, "sizeof NRadEngine::SInitBillboardCI");
static_assert(offsetof(::NRadEngine::SInitBillboardCI, tcs) == 0, "offsetof NRadEngine::SInitBillboardCI::tcs");
#include "engine/libs/error/errormacros.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/nodes/ccameranode.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/game/cncagamespace.h"

#include "engine/libs/components/cbillboardcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/error/cerrmsg.h"
#include "numerics/c33matrix.h"
#include "containers/cmemblock.h"
#include "engine/libs/physics/cphid.h"
namespace NRadEngine {
int SBillboardCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle) {
    s.Copy(flags);
    return 0;
}
}

namespace NRadEngine {
int CBillboardCS::InitBillboardCI(SBillboardCI &ci, const SBillboardCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    const SInitBillboardCI &init = *static_cast<const SInitBillboardCI *>(context);
    ci.dataidx = dataidx;
    ci.flags = cd.flags;
    ci.htransf = init.tcs->Component(compid.actor, cd.transformname);
    if (!init.tcs->IsComponentValid(ci.htransf))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cbillboardcs.cpp", 0x38, RAD_SYM("RAD:DATA ERROR"), "Billboard component failed to access transform component on actor '%s'", gamespace->ActorName(compid.actor).String());
    return 0;
}
}

namespace NRadEngine {
void CBillboardCS::OnComponentRecycled(SCompactPoolHandle h) {
    SBillboardCI &ci = components.Get(h);
    ci.htransf.generation++;
}
}

namespace NRadEngine {
int CBillboardCS::SaveLoadInternal(CGameSaveStream &s) {
    RAD_RETURN_ON_ERROR(SaveLoadComponentInstances(s, components));
    return 0;
}
}

namespace NRadEngine {
int CBillboardCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}

namespace NRadEngine {
enum { eUseYaw = 2, eUsePitch = 4, eUseRoll = 8, eViewOriented = 16, eLocalSpace = 32 };

void CBillboardCS::UpdateBillboardMT(unsigned int start, unsigned int end)
{
    static const CQuaternion kRot180 = CQuaternion::QFromAngleAxis(3.14159274f, C3Vector::unity);
    for (unsigned int i = start; i < end; ++i)
    {
        const SBillboardCI &ci = components.entries[i];
        RAD_ASSERT(tcs->IsComponentValid(ci.htransf));
        const unsigned int useyaw = ci.flags.True(eUseYaw);
        const unsigned int usepitch = ci.flags.True(eUsePitch);
        const unsigned int useroll = ci.flags.True(eUseRoll);
        const unsigned int vieworiented = ci.flags.True(eViewOriented);
        const unsigned int localspace = ci.flags.True(eLocalSpace);
        if (!useyaw && !usepitch && !useroll)
        {
            tcs->DeferredSetLocalRotation(ci.htransf, CQuaternion());
            continue;
        }

        CTransfQ parentxf = tcs->ComputeParentToWorldTransfQ(ci.htransf);
        CQuaternion qrot = parentxf.R().Conjugate() * camxf.R() * kRot180;
        if (useyaw && usepitch && useroll)
        {
            tcs->GetST()->SetLocalRotation(ci.htransf, qrot);
            continue;
        }

        C3Vector lt;
        C3Vector up;
        C3Vector at;
        at = C3Vector::unitz * qrot;
        if (!vieworiented)
        {
            CTransfQ transform = tcs->LocalTransform(ci.htransf);
            transform.Append(parentxf);
            at = camxf.t - transform.t;
            const float mag = at.Mag();
            if (mag != 0.0f)
                at.Normalize();
            else
                at = camxf.R().LeftMultUnitZ();
        }

        if (usepitch && useyaw)
        {
            up = C3Vector::unity * qrot;
            up = camup.y < 0.0f ? -C3Vector::unity : C3Vector::unity;
            const float dot = up.Dot(at);
            if (CMath::FuzzyCmpEQ(CMath::Abs(dot), 1.0f, 4.76837158e-07f))
                continue;
            lt = up.Cross(at).Normalized();
            up = at.Cross(lt);
        }
        else if (useyaw)
        {
            up = C3Vector::unity;
            if (useroll || usepitch)
            {
                if (useroll)
                {
                    up = up * qrot;
                }
                else if (usepitch)
                {
                    up = up * qrot;
                    up = camup.y < 0.0f ? -C3Vector::unity : C3Vector::unity;
                }
                if (CMath::FuzzyCmpEQ(CMath::Abs(at.y), 1.0f, 4.76837158e-07f))
                {
                    at = C3Vector::unitz;
                }
                else
                {
                    at.y = 0.0f;
                    at.Normalize();
                }
                lt = up.Cross(at).Normalized();
                up = at.Cross(lt);
            }
            else
            {
                lt = up.Cross(at).Normalized();
                at = lt.Cross(up).Normalized();
            }
        }
        else if (usepitch)
        {
            lt = C3Vector::unitx;
            if (useroll)
                lt = lt * qrot;
            if (CMath::FuzzyCmpEQ(CMath::Abs(at.x), 1.0f, 4.76837158e-07f))
            {
                at = C3Vector::unitz;
            }
            else
            {
                at.x = 0.0f;
                at.Normalize();
            }
            up = at.Cross(lt).Normalized();
            lt = up.Cross(at);
        }
        else
        {
            at = C3Vector::unitz;
            up = C3Vector::unity * qrot;
            if (CMath::FuzzyCmpEQ(CMath::Abs(up.z), 1.0f, 4.76837158e-07f))
            {
                up = C3Vector::unity;
            }
            else
            {
                up.z = 0.0f;
                up.Normalize();
            }
            lt = up.Cross(at).Normalized();
            up = at.Cross(lt);
        }

        qrot.FromRotationMatrix(C33Matrix(lt, up, at));
        qrot.Normalize();
        if (localspace)
        {
            tcs->GetST()->SetLocalRotation(ci.htransf, qrot);
        }
        else
        {
            CQuaternion invparent = parentxf.R().Conjugate().Normalized();
            CQuaternion result = invparent * qrot;
            PH_VALIDATE(result);
            tcs->GetST()->SetLocalRotation(ci.htransf, result.Normalized());
        }
    }
}
}

namespace NRadEngine {
CBillboardCS::CBillboardCS(const CComponentSystemInit &init)
    : CComponentSystem(init),
      datatable(nullptr),
      components(),
      camxf(C3Vector(0.0f), CQuaternion(), 1.0f),
      camup(0.0f),
      pad_(0) {}
}

namespace NRadEngine {
CBillboardCS::~CBillboardCS() {}
}

namespace NRadEngine {
int CBillboardCS::Initialize() {
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    SInitBillboardCI compinit;
    compinit.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    RAD_CHECK_RETURN(InitializeComponentsFromData(datatable, components, &CBillboardCS::InitBillboardCI, &compinit));
    return 0;
}
}

namespace NRadEngine {
int CBillboardCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CBillboardCS::Update() {
    CGlobal<CEngine> engine(0);
    const CCameraNode *camnode = engine->CameraNode(0);
    if (camnode) {
        camxf = camnode->FullWorldTransform();
        camup = C3Vector::unity * camxf.R();
        tcs = gamespace->FindComponentSystemMT<CTransformCS>();
        TaskedUpdate(static_cast<void (CComponentSystem::*)(unsigned int, unsigned int)>(&CBillboardCS::UpdateBillboardMT),
                     components.numenabled, 10, "CBillboardCS");
    }
}
}
