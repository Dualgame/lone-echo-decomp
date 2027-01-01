#include "game/rx/rxcomponents/crxhealthcs.h"
#include <stddef.h>
namespace NRadEngine { class CSoundCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitHealthCI {
public:
    ::NRadEngine::CSoundCS * scs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitHealthCI) == 8, "sizeof NRadEngine::NRadGame::SInitHealthCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitHealthCI, scs) == 0, "offsetof NRadEngine::NRadGame::SInitHealthCI::scs");
#include "engine/libs/components/csoundcs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
int SRxHealthCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp) {
    s.Copy(deathevent);
    s.Copy(health);
    s.Copy(maxhealth);
    s.Copy(minhealth);
    s.Copy(flags);
    s.Copy(lastdamagetype);
    s.Copy(invulnerablerefcount);
    s.CopyTable(healthmodcallbacks);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CRxHealthCS::InitHealthCI(SRxHealthCI &ci, const SRxHealthCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    const SInitHealthCI &compinit = *static_cast<const SInitHealthCI *>(context);
    ci.minhealth = 0.0f;
    ci.health = cd.maxhealth;
    ci.maxhealth = ci.health;
    ci.deathevent = kEmptySymbol;
    ci.lastdamagetype = kEmptySymbol;
    ci.invulnerablerefcount = 0;
    ci.dataidx = uint32_(dataidx);
    ci.invulnerablerefcount = cd.startinvulnerable ? 1 : 0;
    ci.flags = 0;
    ci.flags.SetTo(2, cd.startneverdie);
    if (compinit.scs) {
        ci.sound = compinit.scs->Component(compid.actor, kEmptySymbol);
        SetSoundSwitch(ci, 1);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CRxHealthCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CRxHealthCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine { namespace NRadGame {
CRxHealthCS::CRxHealthCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {
}
}}

namespace NRadEngine { namespace NRadGame {
CRxHealthCS::~CRxHealthCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CRxHealthCS::Initialize() {
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    CSoundCS *sound = gamespace->GetST()->FindComponentSystem<CSoundCS>();
    return InitializeComponentsFromData<CRxHealthCS, SRxHealthCD::SProperties, SRxHealthCI>(datatable, components, &CRxHealthCS::InitHealthCI, &sound);
}
}}

namespace NRadEngine { namespace NRadGame {
int CRxHealthCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
void CRxHealthCS::Heal(SCompactPoolHandle h, float amt) {
    if (components.Get(h).flags.True(1)) return;
    SRxHealthCI &c = components.Get(h);
    float v = c.health + amt; v = v < 0.f ? 0.f : v; v = v > c.maxhealth ? c.maxhealth : v;
    c.health = v;
    if (components.Get(h).flags.True(8)) c.health = CMath::Max(c.minhealth, v);
}
}}
