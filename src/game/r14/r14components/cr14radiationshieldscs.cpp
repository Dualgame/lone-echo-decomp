#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "game/cgamesavestream.h"
#include "engine/libs/error/cerrordb.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/csoundcs.h"
#include "essentials/csymbol64.h"
#include "components/ctransformcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/containers/csimplekeytable.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/threading/cthreaddata.h"
#include "game/r14/r14components/cr14radiationcs.h"
#include "engine/libs/simulation/cclock.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/vr/cvr.h"

namespace NRadEngine { extern const float kMaxShieldUnits; }

namespace NRadEngine {
int NRadGame::SR14RadiationShieldsCI::SaveLoad(CGameSaveStream& stream, CComponentSystem&, SCompactPoolHandle)
{
    stream.Copy(sus);
    stream.Copy(lastdamagetype);
    stream.Copy(invulnerablecount);
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
int CR14RadiationShieldsCS::InitShieldCI(SR14RadiationShieldsCI& ci, const SR14RadiationShieldsCD::SProperties& cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void* context)
{
    ci.dataidx = dataidx;
    ci.sus = kMaxShieldUnits;
    ci.gypsthisupdate = 0;
    ci.lastdamagetype = ER14DamageType(2);
    ci.hcomp = comphandle;
    CComponentHandle<CR14PlayerNavCS> hplayer;
    hplayer.Find(gamespace, cd.lookup.actornodeid, kEmptySymbol);
    ci.player = hplayer.Valid();
    ci.transform.Find(gamespace, compid.actor, kEmptySymbol);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14RadiationShieldsCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, cis); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14RadiationShieldsCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, cis, compid); }
}}

namespace NRadEngine { namespace NRadGame {
CR14RadiationShieldsCS::CR14RadiationShieldsCS(const CComponentSystemInit &init) : CComponentSystem(init), cis(), datatable(nullptr), hsound() {}
}}

namespace NRadEngine { namespace NRadGame {
CR14RadiationShieldsCS::~CR14RadiationShieldsCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14RadiationShieldsCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    hsound.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hsound.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14radiationshieldscs.cpp", 116, RAD_SYM("RAD:DATA ERROR"), "Failed to find the player's sound component");
    return InitializeComponentsFromData(datatable, cis, &CR14RadiationShieldsCS::InitShieldCI, 0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RadiationShieldsCS::Update() {
    UpdateRadiationAtShields();
    UpdateModifySUs();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14RadiationShieldsCS::UpdateRadiationAtShields()
{
    const CncaGameSpace::MT *curgs = GameSpaceMT();
    unsigned __int64 maxregioncount = CR14RadiationCS::GlobalMaxRegionCount(curgs);
    CMemParmsT<unsigned __int64> mparms(maxregioncount, 0, CThreadData<CStackAllocator, 0>::Instance());
    CSimpleTable<unsigned int> regionaffectspointbuffer(mparms);
    CSimpleKeyTable<float, CSimpleTable, SActor> peractorgypsbuffer(mparms);
    CSimpleKeyTable<float, CSimpleTable, SActor> peractorgypsmultbuffer(mparms);
    CSimpleKeyTable<float, CSimpleTable, SActor> peractorgypscapbuffer(mparms);
    for (unsigned short i = 0; i < cis.numenabled; ++i) {
        SR14RadiationShieldsCI &ci = cis.entries[i];
        C3Vector pos(0.0f);
        if (ci.player) {
            CComponentHandle<CR14PlayerNavCS> hplayernav(GameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
            pos = hplayernav.ComponentSystem<CR14PlayerNavCS>()->FinalTransform(hplayernav.Component()).T();
        } else {
            CTransformCS::MT *transfcs = ci.transform.ComponentSystem<CTransformCS>();
            pos = transfcs->ComputeLocalToWorldTransfQ(ci.transform.Component()).T();
        }
        float gyps = CR14RadiationCS::GlobalGyPsAtPoint(curgs, pos, &regionaffectspointbuffer, &peractorgypsbuffer, &peractorgypsmultbuffer, &peractorgypscapbuffer);
        if (CMath::FuzzyCmpNE(ci.prevgyps, gyps, 4.76837158e-07f)) {
            if (CMath::FuzzyCmpEQ(ci.prevgyps, 0.0f, 4.76837158e-07f))
                EmitOnEnter(ci.hcomp);
            else if (CMath::FuzzyCmpEQ(gyps, 0.0f, 4.76837158e-07f))
                EmitOnExit(ci.hcomp);
        }
        SCompactPoolHandle cihandle = cis.HandleFromCompactIndex(i);
        IrradiateGyPs(cihandle, CMath::RealToInt32_Round(gyps));
        ci.prevgyps = gyps;
    }
}
}
}

namespace NRadEngine {
extern const float kMaxGyPsToRegenSUs;
extern const float kMinGyPsToDrainSUs;
extern const float kRadiationMaxGyPs;
extern const float kRadiationMinSURegenRate;
extern const float kRadiationMaxSUDrainRate;
namespace NRadGame {
static float kRadiationMaxSURegenRate = 0.0f;
void CR14RadiationShieldsCS::UpdateModifySUs()
{
    for (unsigned short i = 0; i < cis.numenabled; ++i) {
        SR14RadiationShieldsCI &ci = cis.entries[i];
        unsigned int invulnerable = 0;
        if (ci.player) {
            CComponentHandle<CR14PlayerNavCS> hplayernav(GameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
            unsigned int dying = hplayernav.Valid() && hplayernav.ComponentSystem<CR14PlayerNavCS>()->IsDying(hplayernav.Component());
            if (dying || ci.invulnerablecount > 0)
                invulnerable = 1;
        }
        CSoundCS::MT *soundcs = hsound.ComponentSystem<CSoundCS>();
        float gyps = CMath::Int32ToReal(ci.gypsthisupdate);
        float dt = GameSpaceClock()->TimeDelta();
        soundcs->DeferredSetGlobalParameter(RAD_SOUND_SYM("R14_Radiation_Geiger"), gyps);
        if (gyps <= kMaxGyPsToRegenSUs) {
            float regenratepct = 1.0f - gyps / kMaxGyPsToRegenSUs;
            float regenrange = kRadiationMaxSURegenRate - kRadiationMinSURegenRate;
            float regenrate = kRadiationMinSURegenRate + regenratepct * regenrange;
            IrradiateSUs(ci, regenrate * dt, gamespace->LevelName(), eDTRadiation);
        } else if (gyps < kMinGyPsToDrainSUs) {
        } else {
            float relativegyps = gyps - kMinGyPsToDrainSUs;
            float maxrelativegyps = kRadiationMaxGyPs - kMinGyPsToDrainSUs;
            float drainpct = relativegyps / maxrelativegyps;
            float drainrate = drainpct * kRadiationMaxSUDrainRate;
            if (!invulnerable)
                IrradiateSUs(ci, -drainrate * dt, gamespace->LevelName(), eDTRadiation);
        }
        ci.gypsthisupdate = 0;
        ci.sus = CMath::Clamp<float>(ci.sus, 0.0f, kMaxShieldUnits);
        float invshieldpct = 1.0f - ci.sus / kMaxShieldUnits;
        if (ci.player) {
            soundcs->DeferredSetGlobalParameter(RAD_SOUND_SYM("R14_Radiation_Shield"), invshieldpct);
            if (ci.sus <= 0.0f) {
                CComponentHandle<CR14PlayerNavCS> hplayernav(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
                CR14PlayerNavCS::MT *playernav = hplayernav.ComponentSystem<CR14PlayerNavCS>();
                SCompactPoolHandle hplayernavpool = hplayernav.Component();
                if (playernav && !playernav->IsDying(hplayernavpool))
                    playernav->DeferredKillPlayer(hplayernavpool, ci.lastdamagetype, eDLBody, ci.lastdamagegamespace);
            }
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14RadiationShieldsCS::IrradiateSUs(SR14RadiationShieldsCI &ci, float dsu, CSymbol64 damagegamespace, ER14DamageType damagetype)
{
    float &sus = ci.sus;
    if (dsu < 0.0f) {
        const SR14RadiationShieldsCD::SProperties &cd = (*datatable)[ci.dataidx];
        ci.lastdamagetype = damagetype;
        ci.lastdamagegamespace = damagegamespace;
        if (!ci.invulnerablecount) {
            switch (damagetype) {
            case eDTCyst:
                gamespace->SendComponentEventGlobal(cd.eventdamagedbycystblast, SActor((unsigned short)0xffff), kEmptySymbol);
                break;
            case eDTRadiation:
                gamespace->SendComponentEventGlobal(cd.eventdamagedbyradiation, SActor((unsigned short)0xffff), kEmptySymbol);
                break;
            case eDTScripting:
                gamespace->SendComponentEventGlobal(cd.eventdamagedbyscripting, SActor((unsigned short)0xffff), kEmptySymbol);
                break;
            case eDTSpore:
                gamespace->SendComponentEventGlobal(cd.eventdamagedbyspore, SActor((unsigned short)0xffff), kEmptySymbol);
                break;
            }
        }
    }
    sus += dsu;
    if (ci.player && sus == 0.0f)
        CVR::ResetHUDTransform();
}
}
}
namespace NRadEngine { namespace NRadGame {
void CR14RadiationShieldsCS::IrradiateSUs(SCompactPoolHandle h, float amount, CSymbol64 source, ER14DamageType type) {
    SR14RadiationShieldsCI &ci = cis.Get(h);
    IrradiateSUs(ci, amount, source, type);
}
}}

namespace NRadEngine {
namespace NRadGame {

void CR14RadiationShieldsCS::SetRadiationShields(SCompactPoolHandle h, float sus) { cis.Get(h).sus = sus; }
}
}

namespace NRadEngine { namespace NRadGame {
void CR14RadiationShieldsCS::ResetRadiationShields(SCompactPoolHandle h) {
    SR14RadiationShieldsCI &ci = cis.Get(h);
    if (ci.sus < kMaxShieldUnits) {
        ci.sus = kMaxShieldUnits;
        ci.lastdamagetype = static_cast<ER14DamageType>(2);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RadiationShieldsCS::ResetAllRadiationShields() {
    for (unsigned __int64 i = 0; i < cis.numenabled; ++i) {
        SR14RadiationShieldsCI &ci = cis.entries[i];
        if (ci.sus < kMaxShieldUnits) {
            ci.sus = kMaxShieldUnits;
            ci.lastdamagetype = (ER14DamageType)2;
        }
    }
}
} }

namespace NRadEngine { namespace NRadGame {
float CR14RadiationShieldsCS::RadiationShields(SCompactPoolHandle comp) const { return cis.Get(comp).sus; }
}}

namespace NRadEngine { namespace NRadGame {
float CR14RadiationShieldsCS::MaxRadiationShields() const { return kMaxShieldUnits; }
} }

namespace NRadEngine { namespace NRadGame {
void CR14RadiationShieldsCS::SetInvulnerable(SCompactPoolHandle h, unsigned int on) {
    SR14RadiationShieldsCI &ci = cis.Get(h);
    ci.invulnerablecount += on ? 1 : -1;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14RadiationShieldsCS::Invulnerable(SCompactPoolHandle hpool) const { return cis.Get(hpool).invulnerablecount > 0; }
}}

namespace NRadEngine { extern const float kRadiationMaxSURegenRateConfig; }
namespace NRadEngine { namespace NRadGame {
void CR14RadiationShieldsCS::InitializeTweaks() { kRadiationMaxSURegenRate = kRadiationMaxSURegenRateConfig; }
}}
