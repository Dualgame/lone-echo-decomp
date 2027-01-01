#include "game/r14/r14components/cr14debughelmetuics.h"
#include "components/ccomponentsystem.h"
#include "components/cmodelcs.h"
#include "essentials/csymbol64.h"
#include "game/cncagamespace.h"
#include "components/cactorlodcs.h"
#include "components/sactor.h"
#include "containers/ccompactpool.h"
#include "components/scomponentid.h"
#include "nodes/ccameranode.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kAttachJointName = RAD_SYM("EXP_C1_SynchHelmet1");
static const CSymbol64 kDefaultHelmetModel = RAD_SYM("camera_fps");
}}

#include <stddef.h>
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitHelmetCI {
public:
    ::NRadEngine::CModelCS * mcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitHelmetCI) == 8, "sizeof NRadEngine::NRadGame::SInitHelmetCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHelmetCI, mcs) == 0, "offsetof NRadEngine::NRadGame::SInitHelmetCI::mcs");
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine {
template <class T>
void FindCompSystemAndPoolHandle(T *&compsys, SCompactPoolHandle &comp, CncaGameSpace::MT *gamespace, SActor actor, CSymbol64 name);
template <class T>
void FindLocalComponentHandle(CLocalComponentHandle<T> &h, CncaGameSpace::MT *gamespace, SActor actor, CSymbol64 name) {
    FindCompSystemAndPoolHandle(h.compsys, h.comp, gamespace, actor, name);
}
}

namespace NRadEngine { namespace NRadGame {

int CR14DebugHelmetUICS::InitHelmetCI(SR14DebugHelmetUICI &ci, const SR14DebugHelmetUICD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    SCompactPoolHandle defaultmodel = (*static_cast<CModelCS **>(context))->Component(compid.actor, kEmptySymbol);
    unsigned int jointidx = (*static_cast<CModelCS **>(context))->JointIndex(defaultmodel, kAttachJointName);
    for (unsigned __int64 i = 0; i < cd.helmets.Count(); ++i) {
        SCompactPoolHandle mhandle = (*static_cast<CModelCS **>(context))->Component(compid.actor, cd.helmets[i]);
        (*static_cast<CModelCS **>(context))->SetVisible(mhandle, 0);
        (*static_cast<CModelCS **>(context))->SetUseVisibility(mhandle, 0);
        (*static_cast<CModelCS **>(context))->AttachModelToJoint(mhandle, defaultmodel, jointidx);
    }
    FindLocalComponentHandle(hmodel, gamespace, compid.actor, kDefaultHelmetModel);
    return 0;
}

}}

namespace NRadEngine {
namespace NRadGame {
void CR14DebugHelmetUICS::SetHelmetToActive(unsigned __int64 helmet, unsigned int visible)
{
    if (helmet == (unsigned __int64)-1) {
        if (hmodel.Valid())
            hmodel.compsys->DeferredSetVisible(hmodel.comp, visible);
    } else {
        CModelCS *modelcs = hmodel.compsys;
        if (modelcs) {
            const SR14DebugHelmetUICD::SProperties &cd = (*datatable)[0];
            SCompactPoolHandle hpool = modelcs->Component(cd.lookup.actorid, cd.helmets[helmet]);
            modelcs->DeferredSetVisible(hpool, visible);
        }
    }
}
}
}
namespace NRadEngine {
 extern const unsigned __int64 kActiveHelmetModelIdx;}

namespace NRadEngine { namespace NRadGame {
void CR14DebugHelmetUICS::SetHelmetToActive(unsigned __int64 activeidx) {
    if (activeidx == currentlyactive)
        return;
    if (kActiveHelmetModelIdx != (unsigned __int64)-1 && kActiveHelmetModelIdx >= (*datatable)[0].helmets.Used()) {
        RAD_ASSERT(false);
        activeidx = (unsigned __int64)-1;
    }
    SetHelmetToActive(currentlyactive, 0);
    SetHelmetToActive(activeidx, 1);
    currentlyactive = activeidx;
}
}}

namespace NRadEngine { namespace NRadGame {

CR14DebugHelmetUICS::CR14DebugHelmetUICS(const ::NRadEngine::CComponentSystemInit &init)
    : CComponentSystem(init), components(), hmodel(), currentlyactive(~0ULL) {}

}}

namespace NRadEngine { namespace NRadGame {
CR14DebugHelmetUICS::~CR14DebugHelmetUICS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14DebugHelmetUICS::Initialize() {
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    SInitHelmetCI compinit;
    compinit.mcs = gamespace->GetST()->FindComponentSystem<CModelCS>();
    if (!compinit.mcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14debughelmetuics.cpp", 0x88, RAD_SYM("RAD:DATA ERROR"), "Missing model component system for helmet");
    RAD_CHECK_RETURN(InitializeComponentsFromData(datatable, components, &CR14DebugHelmetUICS::InitHelmetCI, &compinit));
    SetHelmetToActive(kActiveHelmetModelIdx);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14DebugHelmetUICS::Shutdown() {
    components.Shutdown();
    return CComponentSystem::Shutdown();
}
}}
