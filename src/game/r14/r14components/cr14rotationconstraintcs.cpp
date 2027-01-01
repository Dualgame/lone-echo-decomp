#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14components/cr14rotationconstraintcs.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include "essentials/cmemorycontext.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
static const CSymbol64 kCR14RotationConstraintCSError = RAD_SYM("CR14RotationConstraintCS Error: ");
}

namespace NRadEngine { namespace NRadGame {
CR14RotationConstraintCS::CR14RotationConstraintCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}}

namespace NRadEngine { namespace NRadGame {
CR14RotationConstraintCS::~CR14RotationConstraintCS() {}
}}

#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14components/cr14orientationconstraintcs.h"
#include "game/r14/r14components/cr14positionconstraintcs.h"
namespace NRadEngine { namespace NRadGame {
int CR14RotationConstraintCS::InitR14RotationConstraintCI(SR14RotationConstraintCI &comp, const SR14RotationConstraintCD::SProperties &data, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    comp.dataidx = dataidx;
    SActor actor(data.lookup.actorid);
    comp.poscon.Find(GameSpaceMT(), actor, compid.componentname);
    comp.oricon.Find(GameSpaceMT(), actor, compid.componentname);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
int CR14RotationConstraintCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    if (!datatable)
        return 0;
    components.Initialize(datatable->Used(), *mspace);
    return InitializeComponentsFromData(datatable, components, &CR14RotationConstraintCS::InitR14RotationConstraintCI, 0);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14RotationConstraintCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}
