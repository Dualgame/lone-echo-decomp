#pragma once

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/resource/cassetid.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAssetID; }
namespace NRadEngine { struct SGMaterialFXAsset; }
namespace NRadEngine {
struct SGMaterialFXAsset {
public:
    ::NRadEngine::CSymbol64 category;
    ::NRadEngine::CAssetID assetid;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SGMaterialFXAsset) == 24, "sizeof NRadEngine::SGMaterialFXAsset");
static_assert(offsetof(::NRadEngine::SGMaterialFXAsset, category) == 0, "offsetof NRadEngine::SGMaterialFXAsset::category");
static_assert(offsetof(::NRadEngine::SGMaterialFXAsset, assetid) == 8, "offsetof NRadEngine::SGMaterialFXAsset::assetid");
namespace NRadEngine {
class CGMaterialFXData {
public:
    struct SFootprintGroup;
    struct SSoundGroup;
    struct SDamageGroup;
    struct SDestructionGroup;
    struct SCollisionEffect {
    public:
        ::NRadEngine::CSymbol64 against;
        unsigned int impact;
        unsigned int contact;
        ::NRadEngine::CRange scrape;
        ::NRadEngine::CRange roll;
        ::NRadEngine::CRange pressure;
        SCollisionEffect();
        template <class T0> int Inspect(T0 &);
    };
    struct SPhysicsEffect {
    public:
        float particlethreshold;
        float soundthreshold;
        unsigned int firstpart;
        unsigned int partcount;
        unsigned int firstsound;
        unsigned int soundcount;
        SPhysicsEffect();
        template <class T0> int Inspect(T0 &);
    };
    struct SScorchEffect {
    public:
        ::NRadEngine::CSymbol64 scorchmapid;
        ::NRadEngine::CSoundSymbol sound;
        unsigned int texturearraysize;
        unsigned int firstpart;
        unsigned int partcount;
        SScorchEffect();
        template <class T0> int Inspect(T0 &);
    };
    struct SDamageEffect {
    public:
        ::NRadEngine::CSymbol64 heightmapid;
        ::NRadEngine::CSymbol64 layerblendmapid;
        ::NRadEngine::CSoundSymbol sound;
        unsigned int texturearraysize;
        unsigned int firstpart;
        unsigned int partcount;
        SDamageEffect();
        template <class T0> int Inspect(T0 &);
    };
    struct SSound {
    public:
        ::NRadEngine::CSoundSymbol key;
        ::NRadEngine::CSoundSymbol value;
        unsigned int firstattr;
        unsigned int attrcount;
        float perceptionscale;
        ::NRadEngine::SPad<4> pad0_;
        SSound();
        template <class T0> int Inspect(T0 &);
    };
    struct SSoundAttr {
    public:
        ::NRadEngine::CSoundSymbol name;
        float value;
        SSoundAttr();
        template <class T0> int Inspect(T0 &);
    };
    static const unsigned __int64 kDataVersion;
    struct SDestructionGroup {
    public:
        unsigned int breakconnection;
        unsigned int destroycompound;
        SDestructionGroup();
    template <class T0> int Inspect(T0 &);
    };
    struct SDamageGroup {
    public:
        unsigned int bullethit;
        unsigned int bulletexit;
        unsigned int shotgunhit;
        unsigned int shotgunexit;
        unsigned int largescorch;
        unsigned int smallscorch;
        unsigned int thermitecloudscorch;
        unsigned int triplebarrelscorch;
        SDamageGroup();
    template <class T0> int Inspect(T0 &);
    };
    struct SSoundGroup {
    public:
        unsigned int footstep;
        unsigned int grenadeplant;
        unsigned int explosion;
        unsigned int bullet;
        unsigned int bulletexit;
        ::NRadEngine::SPad<4> pad_;
        SSoundGroup();
    template <class T0> int Inspect(T0 &);
    };
    struct SFootprintGroup {
    public:
        ::NRadEngine::CSymbol64 footprinttype;
        SFootprintGroup();
    template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> inheritance;
    ::NRadEngine::CTable<::NRadEngine::CGMaterialFXData::SSoundAttr> soundattrs;
    ::NRadEngine::CTable<::NRadEngine::CGMaterialFXData::SSound> sounds;
    ::NRadEngine::CTable<::NRadEngine::CAssetID> particles;
    ::NRadEngine::CTable<::NRadEngine::CGMaterialFXData::SDamageEffect> damage;
    ::NRadEngine::CTable<::NRadEngine::CGMaterialFXData::SScorchEffect> scorch;
    ::NRadEngine::CTable<::NRadEngine::CGMaterialFXData::SPhysicsEffect> physics;
    ::NRadEngine::CSymbol64 ballisticscategory;
    ::NRadEngine::CTable<::NRadEngine::CGMaterialFXData::SCollisionEffect> effcollision;
    ::NRadEngine::CGMaterialFXData::SDestructionGroup effdestruction;
    ::NRadEngine::CGMaterialFXData::SDamageGroup effdamage;
    ::NRadEngine::CGMaterialFXData::SSoundGroup effsound;
    ::NRadEngine::CGMaterialFXData::SFootprintGroup efffootprint;
    ::NRadEngine::CTable<::NRadEngine::SGMaterialFXAsset> assets;
    const ::NRadEngine::CGMaterialFXData::SDamageEffect & GetDamageEffect(unsigned int) const;
    const ::NRadEngine::CGMaterialFXData::SScorchEffect & GetScorchEffect(unsigned int) const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CGMaterialFXData) == 584, "sizeof NRadEngine::CGMaterialFXData");
static_assert(offsetof(::NRadEngine::CGMaterialFXData, inheritance) == 0, "offsetof NRadEngine::CGMaterialFXData::inheritance");
static_assert(offsetof(::NRadEngine::CGMaterialFXData, soundattrs) == 56, "offsetof NRadEngine::CGMaterialFXData::soundattrs");
static_assert(offsetof(::NRadEngine::CGMaterialFXData, sounds) == 112, "offsetof NRadEngine::CGMaterialFXData::sounds");
static_assert(offsetof(::NRadEngine::CGMaterialFXData, particles) == 168, "offsetof NRadEngine::CGMaterialFXData::particles");
static_assert(offsetof(::NRadEngine::CGMaterialFXData, damage) == 224, "offsetof NRadEngine::CGMaterialFXData::damage");
static_assert(offsetof(::NRadEngine::CGMaterialFXData, scorch) == 280, "offsetof NRadEngine::CGMaterialFXData::scorch");
static_assert(offsetof(::NRadEngine::CGMaterialFXData, physics) == 336, "offsetof NRadEngine::CGMaterialFXData::physics");
static_assert(offsetof(::NRadEngine::CGMaterialFXData, ballisticscategory) == 392, "offsetof NRadEngine::CGMaterialFXData::ballisticscategory");
static_assert(offsetof(::NRadEngine::CGMaterialFXData, effcollision) == 400, "offsetof NRadEngine::CGMaterialFXData::effcollision");
static_assert(offsetof(::NRadEngine::CGMaterialFXData, effdestruction) == 456, "offsetof NRadEngine::CGMaterialFXData::effdestruction");
static_assert(offsetof(::NRadEngine::CGMaterialFXData, effdamage) == 464, "offsetof NRadEngine::CGMaterialFXData::effdamage");
static_assert(offsetof(::NRadEngine::CGMaterialFXData, effsound) == 496, "offsetof NRadEngine::CGMaterialFXData::effsound");
static_assert(offsetof(::NRadEngine::CGMaterialFXData, efffootprint) == 520, "offsetof NRadEngine::CGMaterialFXData::efffootprint");
static_assert(offsetof(::NRadEngine::CGMaterialFXData, assets) == 528, "offsetof NRadEngine::CGMaterialFXData::assets");
static_assert(sizeof(::NRadEngine::CGMaterialFXData::SFootprintGroup) == 8, "sizeof NRadEngine::CGMaterialFXData::SFootprintGroup");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SFootprintGroup, footprinttype) == 0, "offsetof NRadEngine::CGMaterialFXData::SFootprintGroup::footprinttype");
static_assert(sizeof(::NRadEngine::CGMaterialFXData::SSoundGroup) == 24, "sizeof NRadEngine::CGMaterialFXData::SSoundGroup");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SSoundGroup, footstep) == 0, "offsetof NRadEngine::CGMaterialFXData::SSoundGroup::footstep");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SSoundGroup, grenadeplant) == 4, "offsetof NRadEngine::CGMaterialFXData::SSoundGroup::grenadeplant");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SSoundGroup, explosion) == 8, "offsetof NRadEngine::CGMaterialFXData::SSoundGroup::explosion");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SSoundGroup, bullet) == 12, "offsetof NRadEngine::CGMaterialFXData::SSoundGroup::bullet");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SSoundGroup, bulletexit) == 16, "offsetof NRadEngine::CGMaterialFXData::SSoundGroup::bulletexit");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SSoundGroup, pad_) == 20, "offsetof NRadEngine::CGMaterialFXData::SSoundGroup::pad_");
static_assert(sizeof(::NRadEngine::CGMaterialFXData::SDamageGroup) == 32, "sizeof NRadEngine::CGMaterialFXData::SDamageGroup");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SDamageGroup, bullethit) == 0, "offsetof NRadEngine::CGMaterialFXData::SDamageGroup::bullethit");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SDamageGroup, bulletexit) == 4, "offsetof NRadEngine::CGMaterialFXData::SDamageGroup::bulletexit");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SDamageGroup, shotgunhit) == 8, "offsetof NRadEngine::CGMaterialFXData::SDamageGroup::shotgunhit");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SDamageGroup, shotgunexit) == 12, "offsetof NRadEngine::CGMaterialFXData::SDamageGroup::shotgunexit");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SDamageGroup, largescorch) == 16, "offsetof NRadEngine::CGMaterialFXData::SDamageGroup::largescorch");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SDamageGroup, smallscorch) == 20, "offsetof NRadEngine::CGMaterialFXData::SDamageGroup::smallscorch");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SDamageGroup, thermitecloudscorch) == 24, "offsetof NRadEngine::CGMaterialFXData::SDamageGroup::thermitecloudscorch");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SDamageGroup, triplebarrelscorch) == 28, "offsetof NRadEngine::CGMaterialFXData::SDamageGroup::triplebarrelscorch");
static_assert(sizeof(::NRadEngine::CGMaterialFXData::SDestructionGroup) == 8, "sizeof NRadEngine::CGMaterialFXData::SDestructionGroup");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SDestructionGroup, breakconnection) == 0, "offsetof NRadEngine::CGMaterialFXData::SDestructionGroup::breakconnection");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SDestructionGroup, destroycompound) == 4, "offsetof NRadEngine::CGMaterialFXData::SDestructionGroup::destroycompound");
static_assert(sizeof(::NRadEngine::CGMaterialFXData::SSoundAttr) == 8, "sizeof NRadEngine::CGMaterialFXData::SSoundAttr");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SSoundAttr, name) == 0, "offsetof NRadEngine::CGMaterialFXData::SSoundAttr::name");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SSoundAttr, value) == 4, "offsetof NRadEngine::CGMaterialFXData::SSoundAttr::value");
static_assert(sizeof(::NRadEngine::CGMaterialFXData::SSound) == 24, "sizeof NRadEngine::CGMaterialFXData::SSound");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SSound, key) == 0, "offsetof NRadEngine::CGMaterialFXData::SSound::key");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SSound, value) == 4, "offsetof NRadEngine::CGMaterialFXData::SSound::value");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SSound, firstattr) == 8, "offsetof NRadEngine::CGMaterialFXData::SSound::firstattr");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SSound, attrcount) == 12, "offsetof NRadEngine::CGMaterialFXData::SSound::attrcount");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SSound, perceptionscale) == 16, "offsetof NRadEngine::CGMaterialFXData::SSound::perceptionscale");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SSound, pad0_) == 20, "offsetof NRadEngine::CGMaterialFXData::SSound::pad0_");
static_assert(sizeof(::NRadEngine::CGMaterialFXData::SDamageEffect) == 32, "sizeof NRadEngine::CGMaterialFXData::SDamageEffect");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SDamageEffect, heightmapid) == 0, "offsetof NRadEngine::CGMaterialFXData::SDamageEffect::heightmapid");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SDamageEffect, layerblendmapid) == 8, "offsetof NRadEngine::CGMaterialFXData::SDamageEffect::layerblendmapid");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SDamageEffect, sound) == 16, "offsetof NRadEngine::CGMaterialFXData::SDamageEffect::sound");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SDamageEffect, texturearraysize) == 20, "offsetof NRadEngine::CGMaterialFXData::SDamageEffect::texturearraysize");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SDamageEffect, firstpart) == 24, "offsetof NRadEngine::CGMaterialFXData::SDamageEffect::firstpart");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SDamageEffect, partcount) == 28, "offsetof NRadEngine::CGMaterialFXData::SDamageEffect::partcount");
static_assert(sizeof(::NRadEngine::CGMaterialFXData::SScorchEffect) == 24, "sizeof NRadEngine::CGMaterialFXData::SScorchEffect");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SScorchEffect, scorchmapid) == 0, "offsetof NRadEngine::CGMaterialFXData::SScorchEffect::scorchmapid");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SScorchEffect, sound) == 8, "offsetof NRadEngine::CGMaterialFXData::SScorchEffect::sound");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SScorchEffect, texturearraysize) == 12, "offsetof NRadEngine::CGMaterialFXData::SScorchEffect::texturearraysize");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SScorchEffect, firstpart) == 16, "offsetof NRadEngine::CGMaterialFXData::SScorchEffect::firstpart");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SScorchEffect, partcount) == 20, "offsetof NRadEngine::CGMaterialFXData::SScorchEffect::partcount");
static_assert(sizeof(::NRadEngine::CGMaterialFXData::SPhysicsEffect) == 24, "sizeof NRadEngine::CGMaterialFXData::SPhysicsEffect");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SPhysicsEffect, particlethreshold) == 0, "offsetof NRadEngine::CGMaterialFXData::SPhysicsEffect::particlethreshold");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SPhysicsEffect, soundthreshold) == 4, "offsetof NRadEngine::CGMaterialFXData::SPhysicsEffect::soundthreshold");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SPhysicsEffect, firstpart) == 8, "offsetof NRadEngine::CGMaterialFXData::SPhysicsEffect::firstpart");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SPhysicsEffect, partcount) == 12, "offsetof NRadEngine::CGMaterialFXData::SPhysicsEffect::partcount");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SPhysicsEffect, firstsound) == 16, "offsetof NRadEngine::CGMaterialFXData::SPhysicsEffect::firstsound");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SPhysicsEffect, soundcount) == 20, "offsetof NRadEngine::CGMaterialFXData::SPhysicsEffect::soundcount");
static_assert(sizeof(::NRadEngine::CGMaterialFXData::SCollisionEffect) == 40, "sizeof NRadEngine::CGMaterialFXData::SCollisionEffect");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SCollisionEffect, against) == 0, "offsetof NRadEngine::CGMaterialFXData::SCollisionEffect::against");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SCollisionEffect, impact) == 8, "offsetof NRadEngine::CGMaterialFXData::SCollisionEffect::impact");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SCollisionEffect, contact) == 12, "offsetof NRadEngine::CGMaterialFXData::SCollisionEffect::contact");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SCollisionEffect, scrape) == 16, "offsetof NRadEngine::CGMaterialFXData::SCollisionEffect::scrape");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SCollisionEffect, roll) == 24, "offsetof NRadEngine::CGMaterialFXData::SCollisionEffect::roll");
static_assert(offsetof(::NRadEngine::CGMaterialFXData::SCollisionEffect, pressure) == 32, "offsetof NRadEngine::CGMaterialFXData::SCollisionEffect::pressure");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SGMaterialFXAsset::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(category);
    RAD_INSPECT(assetid);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CGMaterialFXData::SFootprintGroup::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(footprinttype);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CGMaterialFXData::SSoundGroup::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(footstep);
    RAD_INSPECT(grenadeplant);
    RAD_INSPECT(explosion);
    RAD_INSPECT(bullet);
    RAD_INSPECT(bulletexit);
    RAD_INSPECT(pad_);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CGMaterialFXData::SDamageGroup::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(bullethit);
    RAD_INSPECT(bulletexit);
    RAD_INSPECT(shotgunhit);
    RAD_INSPECT(shotgunexit);
    RAD_INSPECT(largescorch);
    RAD_INSPECT(smallscorch);
    RAD_INSPECT(thermitecloudscorch);
    RAD_INSPECT(triplebarrelscorch);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CGMaterialFXData::SDestructionGroup::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(breakconnection);
    RAD_INSPECT(destroycompound);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CGMaterialFXData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT_TABLE(inheritance, "inheritance");
    RAD_INSPECT_TABLE(soundattrs, "soundattrs");
    RAD_INSPECT_TABLE(sounds, "sounds");
    RAD_INSPECT_TABLE(particles, "particles");
    RAD_INSPECT_TABLE(damage, "damage");
    RAD_INSPECT_TABLE(scorch, "scorch");
    RAD_INSPECT_TABLE(physics, "physics");
    RAD_INSPECT(ballisticscategory);
    RAD_INSPECT_TABLE(effcollision, "effcollision");
    RAD_INSPECT(effdestruction);
    RAD_INSPECT(effdamage);
    RAD_INSPECT(effsound);
    RAD_INSPECT(efffootprint);
    RAD_INSPECT_TABLE(assets, "assets");
    return 0;
}
}
namespace NRadEngine {
template <class I> int CGMaterialFXData::SSoundAttr::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(value);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CGMaterialFXData::SSound::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(key);
    RAD_INSPECT(value);
    RAD_INSPECT(firstattr);
    RAD_INSPECT(attrcount);
    RAD_INSPECT(perceptionscale);
    RAD_INSPECT(pad0_);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CGMaterialFXData::SDamageEffect::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(heightmapid);
    RAD_INSPECT(layerblendmapid);
    RAD_INSPECT(sound);
    RAD_INSPECT(texturearraysize);
    RAD_INSPECT(firstpart);
    RAD_INSPECT(partcount);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CGMaterialFXData::SScorchEffect::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(scorchmapid);
    RAD_INSPECT(sound);
    RAD_INSPECT(texturearraysize);
    RAD_INSPECT(firstpart);
    RAD_INSPECT(partcount);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CGMaterialFXData::SPhysicsEffect::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(particlethreshold);
    RAD_INSPECT(soundthreshold);
    RAD_INSPECT(firstpart);
    RAD_INSPECT(partcount);
    RAD_INSPECT(firstsound);
    RAD_INSPECT(soundcount);
    return 0;
}
}
namespace NRadEngine {
template <class I> int CGMaterialFXData::SCollisionEffect::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(against);
    RAD_INSPECT(impact);
    RAD_INSPECT(contact);
    RAD_INSPECT(scrape);
    RAD_INSPECT(roll);
    RAD_INSPECT(pressure);
    return 0;
}
}
