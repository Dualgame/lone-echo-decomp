#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
namespace NRadEngine {
namespace NRadGame {
int SR14InteractOutputCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle) {
    s.Copy(currentoutput);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
inline int CR14InteractOutputCS::InitInteractOutputCI(SR14InteractOutputCI &ci, const SR14InteractOutputCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.currentoutput = 0.0f;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14InteractOutputCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14InteractOutputCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine { namespace NRadGame {
CR14InteractOutputCS::CR14InteractOutputCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), components()
{
}
}}

namespace NRadEngine { namespace NRadGame {
CR14InteractOutputCS::~CR14InteractOutputCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14InteractOutputCS::Initialize() {
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    RAD_CHECK_RETURN(InitializeComponentsFromData(datatable, components, &CR14InteractOutputCS::InitInteractOutputCI, 0));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14InteractOutputCS::Shutdown() {
    for (unsigned short i = 0; i < components.numenabled; ++i) {
    }
    components.Shutdown();
    datatable = 0;
    return CComponentSystem::Shutdown();
}
}}
