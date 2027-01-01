#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14menucontrollermodelcs.h"
#include "components/ccomponentsystem.h"
#include "input/cinputdevice.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/input/cinputdevice.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/vr/cvr.h"

namespace NRadEngine { namespace NRadGame {
int CR14MenuControllerModelCS::InitMenuControllerModelCI(SR14MenuControllerModelCI &ci, const SR14MenuControllerModelCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = dataidx;
    ci.hself = comphandle;
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {

CR14MenuControllerModelCS::CR14MenuControllerModelCS(const CComponentSystemInit & init)
    : CComponentSystem(init)
    , activehand(eRightHandActive)
    , pad_(0)
    , input(&CGlobal<CInputDeviceSet>::Instance()->gamepads[0])
    , datatable(nullptr)
    , components()
{
}

}
}

namespace NRadEngine { namespace NRadGame {
CR14MenuControllerModelCS::~CR14MenuControllerModelCS() {}
}}

namespace NRadEngine {
void NRadEngine::NRadGame::CR14MenuControllerModelCS::BindInput()
{
    input.SetDevice(&CGlobal<CInputDeviceSet>::Instance()->gamepads[0], 0);
    input.actions.RemoveAll();

    unsigned __int64 mcidx = input.AddDevice(&CGlobal<CInputDeviceSet>::Instance()->motioncontrollers[0]);

    input.Bind(0, 0x18, 0);
    input.Bind(0, 0, mcidx);
    input.Bind(0, 0x19, 0);
    input.Bind(0, 1, mcidx);
    input.Bind(0, 0xb, mcidx);
    input.Bind(0, 0xd, mcidx);
    input.Bind(1, 0x1a, 0);
    input.Bind(1, 2, mcidx);
    input.Bind(1, 0x1b, 0);
    input.Bind(1, 3, mcidx);
    input.Bind(1, 0xa, mcidx);
    input.Bind(1, 0xc, mcidx);
}
}

namespace NRadEngine { namespace NRadGame {
int CR14MenuControllerModelCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14MenuControllerModelCS::InitMenuControllerModelCI, 0));
    BindInput();
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14MenuControllerModelCS::Update()
{
    UpdateLaserPointerActiveHand();
    CTransformCS::MT *tcs = gamespace->FindComponentSystemMT<CTransformCS>();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14MenuControllerModelCI ci = components.entries[i];
        SR14MenuControllerModelCD::SProperties cd = (*datatable)[ci.dataidx];
        SCompactPoolHandle hxf = tcs->Component(ComponentOwner(ci.hself), kEmptySymbol);
        switch (cd.type) {
        case SR14MenuControllerModelCD::SProperties::eRightHand:
            tcs->DeferredSetLocalTransform(hxf, CTransfQ(CVR::RightHandPos(1), CVR::RightHandOrientation(1)));
            break;
        case SR14MenuControllerModelCD::SProperties::eLeftHand:
            tcs->DeferredSetLocalTransform(hxf, CTransfQ(CVR::LeftHandPos(1), CVR::LeftHandOrientation(1)));
            break;
        case SR14MenuControllerModelCD::SProperties::eLaserPointer: {
            CTransfQ handxf = activehand == eRightHandActive ? CTransfQ(CVR::RightHandPos(1), CVR::RightHandOrientation(1)) : CTransfQ(CVR::LeftHandPos(1), CVR::LeftHandOrientation(1));
            tcs->DeferredSetLocalTransform(hxf, handxf);
            break;
        }
        default:
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Invalid type of menu controller model."); } while (0);
            break;
        }
    }
}
}
}

namespace NRadEngine {
void NRadEngine::NRadGame::CR14MenuControllerModelCS::UpdateLaserPointerActiveHand()
{
    input.Refresh(1000);

    if (activehand == eRightHandActive)
    {
        if (input.Pressed(eLeftHandActive))
        {
            activehand = eLeftHandActive;
            return;
        }
    }

    if (activehand == eLeftHandActive)
    {
        if (input.Pressed(eRightHandActive))
        {
            activehand = eRightHandActive;
        }
    }
}
}

namespace NRadEngine { namespace NRadGame {
int CR14MenuControllerModelCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}
