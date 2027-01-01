#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "game/r14/r14components/cr14linearconstrainttouchinteractcs.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include "game/r14/r14components/cr14linearpositionconstraintcs.h"
#include "game/r14/r14components/cr14orientationconstraintcs.h"
#include "essentials/csymbol64.h"
#include "game/cncagamespace.h"
#include "components/cactorlodcs.h"
#include "components/sactor.h"
#include "containers/ccompactpool.h"
#include "components/scomponentid.h"
#include "nodes/ccameranode.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine { namespace NRadGame {
CR14LinearConstraintTouchInteractCS::CR14LinearConstraintTouchInteractCS(const CComponentSystemInit& init)
    : CComponentSystem(init), datatable(0) {}
}}

namespace NRadEngine { namespace NRadGame {
CR14LinearConstraintTouchInteractCS::~CR14LinearConstraintTouchInteractCS() {}
}}

namespace NRadEngine {
template <class C>
void FindCompSystemAndPoolHandle(C *&cs, SCompactPoolHandle &h, CncaGameSpace::MT *gs, SActor actor, CSymbol64 name);
}
namespace NRadEngine {
namespace NRadGame {
int CR14LinearConstraintTouchInteractCS::InitR14LinearConstraintTouchInteractCI(SR14LinearConstraintTouchInteractCI &comp, const SR14LinearConstraintTouchInteractCD::SProperties &data, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *context) {
    SActor actor(data.lookup.actorid);
    CLocalComponentHandle<CR14LinearPositionConstraintCS> &lincon = comp.lincon;
    FindCompSystemAndPoolHandle(lincon.compsys, lincon.comp, gamespace, actor, compid.componentname);
    CLocalComponentHandle<CR14OrientationConstraintCS> &oricon = comp.oricon;
    FindCompSystemAndPoolHandle(oricon.compsys, oricon.comp, gamespace, actor, compid.componentname);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14LinearConstraintTouchInteractCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    if (!datatable)
        return 0;
    components.Initialize(datatable->Used(), *mspace);
    return InitializeComponentsFromData(datatable, components, &CR14LinearConstraintTouchInteractCS::InitR14LinearConstraintTouchInteractCI, 0);
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14LinearConstraintTouchInteractCS::Finalize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Finalize());
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14LinearConstraintTouchInteractCS::Shutdown() {
    for (unsigned short i = 0; i < components.numenabled; ++i) {
    }
    components.Shutdown();
    datatable = 0;
    return CComponentSystem::Shutdown();
}
}}
