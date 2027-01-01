#include "game/r14/r14game/cr14collisionfxhandler.h"
#include "gs/cgmaterialfx.h"
#include "gs/data/cgmaterialfxdata.h"
#include "essentials/csymbol64.h"
#include "engine/libs/gs/cgmaterialfx.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/audio/csound.h"
#include "engine/libs/audio/csoundemitter.h"
#include "engine/libs/audio/csoundplayer.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/nodes/cphysicsnode.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphcontact.h"
#include "engine/libs/physics/phevents.h"
#include "engine/libs/resource/cassetid.h"
#include "engine/libs/physics/cphsystem.h"
#include "engine/libs/events/ceventdb_impl.h"

namespace NRadEngine {
namespace NRadGame {

unsigned __int64 CR14CollisionFXHandler::CollisionEffectIndex(const CGMaterialFX *fx0, const CGMaterialFX *fx1)
{
    if (!fx0)
        return (unsigned __int64)-1;
    const CGMaterialFXData &data0 = fx0->Data();
    const CTable<CGMaterialFXData::SCollisionEffect> &coll = data0.effcollision;
    if (coll.Used() == 0)
        return (unsigned __int64)-1;
    if (!fx1)
        return (unsigned __int64)-1;
    const CTable<CSymbol64> &types = fx1->Data().inheritance;
    const unsigned __int64 used = types.Used();
    for (unsigned __int64 i = 0; i < used; ++i) {
        const unsigned __int64 cused = coll.Used();
        for (unsigned __int64 k = 0; k < cused; ++k) {
            if (types[i] == coll[k].against)
                return k;
        }
    }
    return (unsigned __int64)-1;
}

}
}
namespace NRadEngine {
namespace NRadGame {
unsigned int CR14CollisionFXHandler::CollisionEffect(const CPhTarget &contact, unsigned __int64 bodyidx, CPhBody *&b0, CPhBody *&b1,
                                                     const CGMaterialFXData *&fx, const CGMaterialFXData::SCollisionEffect *&coll)
{
    b0 = 0;
    b1 = 0;
    fx = 0;
    coll = 0;
    CPhContact *c = contact.ResolveContact();
    if (!c)
        return 0;
    const unsigned __int64 idx[2] = { bodyidx, (unsigned __int64)(bodyidx == 0 ? 1 : 0) };
    b0 = c->Body(idx[0]).ResolveBody();
    b1 = c->Body(idx[1]).ResolveBody();
    if (!b0 || !b1)
        return 0;
    const CGMaterialFX *mfx = CPhysicsCS::MaterialFXFromBody(b0, &c->SamplePoint(idx[0]));
    if (mfx)
        fx = &mfx->Data();
    const CGMaterialFX *mfx_ = CPhysicsCS::MaterialFXFromBody(b1, &c->SamplePoint(idx[1]));
    const unsigned __int64 collidx = CollisionEffectIndex(mfx, mfx_);
    if (collidx == (unsigned __int64)-1)
        return 0;
    RAD_ASSERT(fx != 0);
    coll = &fx->effcollision[collidx];
    return 1;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14CollisionFXHandler::PlayPhysEffect(const CPhBody *b, const CGMaterialFXData &d, unsigned int eff, const C3Vector &pos, CSoundSymbol eventname, const SPhCollisionEventRecord *rec)
{
    CncaGameSpace::MT *gs = nullptr;
    CPhContact *c = rec ? rec->contact.ResolveContact() : nullptr;
    CQuaternion ori;
    if (b->Context()->IsType<CLevel>()) {
        gs = game->GameSpaceMT(prcast_<CLevel>(b->Context())->AssetID());
    } else if (b->Context()->IsType<CPhysicsCS>()) {
        const SActorGUID actor = CPhysicsCS::ActorFromBody(b);
        gs = game->GameSpaceMT(actor.gamespace);
    } else {
        return;
    }
    if (c) {
        const C3Vector nrm = c->Normal(rec->bodyidx);
        if (C3Vector::Dot(C3Vector::unity, nrm) > -0.999999523f) {
            const CQuaternion rot(C3Vector::unity, nrm);
            ori = rot;
        }
    }
    const CGMaterialFXData::SPhysicsEffect &physeff = d.physics[eff];
    if (!c || c->ImpactSpeed() >= physeff.particlethreshold) {
        const CTransfQS trans(pos, ori, C3Vector(1.0f));
        for (unsigned __int64 i = physeff.firstpart; i < physeff.firstpart + physeff.partcount; ++i)
            gs->DeferredCreateParticleEffect(d.particles[i].Name(), trans);
    }
    if (c && c->ImpactSpeed() >= physeff.soundthreshold) {
        CSoundPlayer *soundplayer = CGlobal<CEngine>::Instance()->SoundSystem();
        CSoundEmitter *emitter = nullptr;
        if (physeff.soundcount > 0) {
            SEmitterHandle *emitterhandle = soundplayer->CreateEmitter();
            do {
            } while (0);
            emitter = emitterhandle->emitter;
            emitter->Initialize("physicseffect", 0, 1);
            emitter->SetT(pos);
            emitter->SetQ(CQuaternion());
            emitter->LinkToParent(CGlobal<CEngine>::Instance()->RootNode3D());
            emitter->SetUnmanaged(1);
            const float speed = c->ImpactSpeed();
            emitter->SetParameter(RAD_SOUND_SYM("R14_Physics_Impact_Intensity"), speed, 0.0f);
        }
        for (unsigned __int64 sidx = physeff.firstsound; sidx < physeff.firstsound + physeff.soundcount; ++sidx) {
            const CGMaterialFXData::SSound &sound = d.sounds[sidx];
            do {
            } while (0);
            emitter->SetSwitch(sound.key, sound.value);
            for (unsigned __int64 i = sound.firstattr; i < sound.attrcount; ++i)
                emitter->SetParameter(d.soundattrs[i].name, d.soundattrs[i].value, 0.0f);
            SSoundHandle *handle = emitter->CreateSound(eventname, 1);
            handle->sound->Play(0.0f, 1, 0, 0);
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14CollisionFXHandler::HandleCollisionFX(const SPhCollisionEventRecord &rec, CSymbol64 colltype)
{
    CPhContact *c = rec.contact.ResolveContact();
    if (!c)
        return 0;
    CPhBody *b0;
    CPhBody *b1;
    const CGMaterialFXData *fx = 0;
    const CGMaterialFXData::SCollisionEffect *coll = 0;
    if (!CollisionEffect(rec.contact, rec.bodyidx, b0, b1, fx, coll))
        return 0;
    if (colltype == RAD_SYM("impact"))
        PlayPhysEffect(b0, *fx, coll->impact, c->PointOfCollision(), RAD_SOUND_SYM("Play_Physics_Impact"), &rec);
    else if (colltype == RAD_SYM("contact"))
        PlayPhysEffect(b0, *fx, coll->contact, c->PointOfCollision(), RAD_SOUND_SYM("Play_Physics_Contact"), &rec);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14CollisionFXHandler::PhysicsBodyContactCB(const SPhCollisionEventRecord &rec) { return HandleCollisionFX(rec, RAD_SYM("contact")); }
unsigned int CR14CollisionFXHandler::PhysicsBodyImpactCB(const SPhCollisionEventRecord &rec) { return HandleCollisionFX(rec, RAD_SYM("impact")); }
}}

namespace NRadEngine { namespace NRadGame {
CR14CollisionFXHandler::CR14CollisionFXHandler(CncaGame *g)
    : game(g),
      cbcont(static_cast<unsigned __int64>(-1)),
      cbcoll(static_cast<unsigned __int64>(-1)) {
    cbcont = CGlobal<CPhSystem>(0)->EventDB().RegisterListener<SPhCollisionEventRecord>(RAD_SYM("contact"), CCallback<const SPhCollisionEventRecord &, unsigned int>::Create<CR14CollisionFXHandler, &CR14CollisionFXHandler::PhysicsBodyContactCB>(this));
    cbcoll = CGlobal<CPhSystem>(0)->EventDB().RegisterListener<SPhCollisionEventRecord>(RAD_SYM("collision"), CCallback<const SPhCollisionEventRecord &, unsigned int>::Create<CR14CollisionFXHandler, &CR14CollisionFXHandler::PhysicsBodyImpactCB>(this));
}
}}

namespace NRadEngine { namespace NRadGame {
CR14CollisionFXHandler::~CR14CollisionFXHandler() {
    if (cbcont != (unsigned __int64)-1) {
        CGlobal<CPhSystem>::Instance()->EventDB().UnregisterListener<SPhCollisionEventRecord>(cbcont);
        cbcont = (unsigned __int64)-1;
    }
    if (cbcoll != (unsigned __int64)-1) {
        CGlobal<CPhSystem>::Instance()->EventDB().UnregisterListener<SPhCollisionEventRecord>(cbcoll);
        cbcoll = (unsigned __int64)-1;
    }
}
}}
