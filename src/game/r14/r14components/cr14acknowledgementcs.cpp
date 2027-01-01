#include "game/r14/r14components/cr14acknowledgementcs.h"
#include "essentials/csymbol64.h"
#include "containers/ccompactpool.h"
#include "game/r14/r14components/data/sr14acknowledgementflags.h"
#include "engine/libs/animation/blenderutils.h"
#include "components/ccomponentsystem.h"
#include "engine/libs/components/ccharacteranimationcs.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/essentials/callocator.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine { namespace NRadGame {
int SR14AcknowledgementCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hpool) {
    s.Copy(acknowledgementflags);
    s.Copy(flagsblender->cur);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14AcknowledgementCS::InitAcknowledgementCI(SR14AcknowledgementCI &ci, const SR14AcknowledgementCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = dataidx;
    ci.hcharanim.Find(gamespace, compid.actor, kEmptySymbol);
    if (!ci.hcharanim.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14acknowledgementcs.cpp", 0x33, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize R14Acknowledgement because couldn't find the character animation component");
    ci.acknowledgementflags = 0;
    ci.flagsblender = RAD_NEW_IN_(*mspace, SSimpleBlender);
    ci.hcharanim.ComponentSystem<CAnimationCS>()->GetST()->RegisterBlender(ci.hcharanim.Component(), cd.acknowledgementflagsblender, &ci.flagsblender->blender);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14AcknowledgementCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14AcknowledgementCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {

CR14AcknowledgementCS::CR14AcknowledgementCS(const CComponentSystemInit & init)
    : CComponentSystem(init), datatable(nullptr), components() {}

}
}

namespace NRadEngine { namespace NRadGame {
CR14AcknowledgementCS::~CR14AcknowledgementCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14AcknowledgementCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14AcknowledgementCS::InitAcknowledgementCI, 0));
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14AcknowledgementCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14AcknowledgementCI &ci = components.entries[i];
        ci.hcharanim.compsys->UnregisterBlender(ci.hcharanim.Component(), (*datatable)[ci.dataidx].acknowledgementflagsblender);
        RAD_DELETE_IN_(*mspace, ci.flagsblender);
        ci.flagsblender = 0;
    }
    components.Shutdown();
    datatable = 0;
    return CComponentSystem::Shutdown();
}
}
}

namespace NRadEngine { namespace NRadGame {

void CR14AcknowledgementCS::SetAcknowledgementFlag(SCompactPoolHandle h, CSymbol64 flagname, unsigned int value)
{
    SR14AcknowledgementCI &ci = components.Get(h);
    unsigned int stateflag = SR14AcknowledgementFlags::GetFlagBitFromFlagName(flagname);
    if (stateflag == -1)
        return;
    if (value)
        ci.acknowledgementflags.Set(stateflag, 0);
    else
        ci.acknowledgementflags.Clear(stateflag, 0);
    ci.flagsblender->cur = *(float *)&ci.acknowledgementflags.Flags(0);
}

}}
