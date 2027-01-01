#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c44matrix.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine {
enum EDamageType : int { eDamageBullet = 0, eDamageShotgun = 1, kNumDamageTypes = 2 };
}
namespace NRadEngine {
enum EScorchType : int { eScorchLarge = 0, eScorchSmall = 1, eScorchThermite = 2, eScorchTripleBarrel = 3, kNumScorchTypes = 4 };
}
namespace NRadEngine {
struct SDecalNodeProps {
public:
    unsigned int type;
    unsigned int subtype;
    float intensity;
    float focus;
    unsigned int shapeidx;
    ::NRadEngine::SPad<4> padding;
    ::NRadEngine::CSymbol64 heightmap;
    static const unsigned __int64 kDataVersion;
    SDecalNodeProps();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SDecalNodeProps) == 32, "sizeof NRadEngine::SDecalNodeProps");
static_assert(offsetof(::NRadEngine::SDecalNodeProps, type) == 0, "offsetof NRadEngine::SDecalNodeProps::type");
static_assert(offsetof(::NRadEngine::SDecalNodeProps, subtype) == 4, "offsetof NRadEngine::SDecalNodeProps::subtype");
static_assert(offsetof(::NRadEngine::SDecalNodeProps, intensity) == 8, "offsetof NRadEngine::SDecalNodeProps::intensity");
static_assert(offsetof(::NRadEngine::SDecalNodeProps, focus) == 12, "offsetof NRadEngine::SDecalNodeProps::focus");
static_assert(offsetof(::NRadEngine::SDecalNodeProps, shapeidx) == 16, "offsetof NRadEngine::SDecalNodeProps::shapeidx");
static_assert(offsetof(::NRadEngine::SDecalNodeProps, padding) == 20, "offsetof NRadEngine::SDecalNodeProps::padding");
static_assert(offsetof(::NRadEngine::SDecalNodeProps, heightmap) == 24, "offsetof NRadEngine::SDecalNodeProps::heightmap");
namespace NRadEngine {
struct SGSphericalDecal {
public:
    ::NRadEngine::C44Matrix transform;
    float power;
    float intensity;
    SGSphericalDecal();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGSphericalDecal) == 72, "sizeof NRadEngine::SGSphericalDecal");
static_assert(offsetof(::NRadEngine::SGSphericalDecal, transform) == 0, "offsetof NRadEngine::SGSphericalDecal::transform");
static_assert(offsetof(::NRadEngine::SGSphericalDecal, power) == 64, "offsetof NRadEngine::SGSphericalDecal::power");
static_assert(offsetof(::NRadEngine::SGSphericalDecal, intensity) == 68, "offsetof NRadEngine::SGSphericalDecal::intensity");
namespace NRadEngine {
struct SGDamageDecal {
public:
    ::NRadEngine::C44Matrix transform;
    ::NRadEngine::C44Matrix viewproj;
    const ::NRadEngine::SGTexture * heightmap;
    const ::NRadEngine::SGTexture * layerblendmap;
    unsigned int idx;
    float focus;
    float intensity;
    unsigned short viewportmask;
    ::NRadEngine::SPad<2> _pad;
    SGDamageDecal();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGDamageDecal) == 160, "sizeof NRadEngine::SGDamageDecal");
static_assert(offsetof(::NRadEngine::SGDamageDecal, transform) == 0, "offsetof NRadEngine::SGDamageDecal::transform");
static_assert(offsetof(::NRadEngine::SGDamageDecal, viewproj) == 64, "offsetof NRadEngine::SGDamageDecal::viewproj");
static_assert(offsetof(::NRadEngine::SGDamageDecal, heightmap) == 128, "offsetof NRadEngine::SGDamageDecal::heightmap");
static_assert(offsetof(::NRadEngine::SGDamageDecal, layerblendmap) == 136, "offsetof NRadEngine::SGDamageDecal::layerblendmap");
static_assert(offsetof(::NRadEngine::SGDamageDecal, idx) == 144, "offsetof NRadEngine::SGDamageDecal::idx");
static_assert(offsetof(::NRadEngine::SGDamageDecal, focus) == 148, "offsetof NRadEngine::SGDamageDecal::focus");
static_assert(offsetof(::NRadEngine::SGDamageDecal, intensity) == 152, "offsetof NRadEngine::SGDamageDecal::intensity");
static_assert(offsetof(::NRadEngine::SGDamageDecal, viewportmask) == 156, "offsetof NRadEngine::SGDamageDecal::viewportmask");
static_assert(offsetof(::NRadEngine::SGDamageDecal, _pad) == 158, "offsetof NRadEngine::SGDamageDecal::_pad");
namespace NRadEngine {
struct SGBloodDecal {
public:
    ::NRadEngine::C44Matrix transform;
    ::NRadEngine::C44Matrix viewproj;
    const ::NRadEngine::SGTexture * heightmap;
    unsigned int idx;
    float intensity;
    unsigned short viewportmask;
    ::NRadEngine::SPad<6> _pad;
    SGBloodDecal();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGBloodDecal) == 152, "sizeof NRadEngine::SGBloodDecal");
static_assert(offsetof(::NRadEngine::SGBloodDecal, transform) == 0, "offsetof NRadEngine::SGBloodDecal::transform");
static_assert(offsetof(::NRadEngine::SGBloodDecal, viewproj) == 64, "offsetof NRadEngine::SGBloodDecal::viewproj");
static_assert(offsetof(::NRadEngine::SGBloodDecal, heightmap) == 128, "offsetof NRadEngine::SGBloodDecal::heightmap");
static_assert(offsetof(::NRadEngine::SGBloodDecal, idx) == 136, "offsetof NRadEngine::SGBloodDecal::idx");
static_assert(offsetof(::NRadEngine::SGBloodDecal, intensity) == 140, "offsetof NRadEngine::SGBloodDecal::intensity");
static_assert(offsetof(::NRadEngine::SGBloodDecal, viewportmask) == 144, "offsetof NRadEngine::SGBloodDecal::viewportmask");
static_assert(offsetof(::NRadEngine::SGBloodDecal, _pad) == 146, "offsetof NRadEngine::SGBloodDecal::_pad");
namespace NRadEngine {
struct SGScorchDecal {
public:
    ::NRadEngine::C44Matrix transform;
    ::NRadEngine::C44Matrix viewproj;
    const ::NRadEngine::SGTexture * scorchmap;
    unsigned int idx;
    float intensity;
    unsigned short viewportmask;
    ::NRadEngine::SPad<6> _pad;
    SGScorchDecal();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGScorchDecal) == 152, "sizeof NRadEngine::SGScorchDecal");
static_assert(offsetof(::NRadEngine::SGScorchDecal, transform) == 0, "offsetof NRadEngine::SGScorchDecal::transform");
static_assert(offsetof(::NRadEngine::SGScorchDecal, viewproj) == 64, "offsetof NRadEngine::SGScorchDecal::viewproj");
static_assert(offsetof(::NRadEngine::SGScorchDecal, scorchmap) == 128, "offsetof NRadEngine::SGScorchDecal::scorchmap");
static_assert(offsetof(::NRadEngine::SGScorchDecal, idx) == 136, "offsetof NRadEngine::SGScorchDecal::idx");
static_assert(offsetof(::NRadEngine::SGScorchDecal, intensity) == 140, "offsetof NRadEngine::SGScorchDecal::intensity");
static_assert(offsetof(::NRadEngine::SGScorchDecal, viewportmask) == 144, "offsetof NRadEngine::SGScorchDecal::viewportmask");
static_assert(offsetof(::NRadEngine::SGScorchDecal, _pad) == 146, "offsetof NRadEngine::SGScorchDecal::_pad");
namespace NRadEngine {
struct SGEmissiveDecal {
public:
    ::NRadEngine::C44Matrix transform;
    ::NRadEngine::C44Matrix viewproj;
    const ::NRadEngine::SGTexture * emissivemap;
    float intensity;
    float alphascale;
    unsigned short viewportmask;
    ::NRadEngine::SPad<6> _pad;
    SGEmissiveDecal();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGEmissiveDecal) == 152, "sizeof NRadEngine::SGEmissiveDecal");
static_assert(offsetof(::NRadEngine::SGEmissiveDecal, transform) == 0, "offsetof NRadEngine::SGEmissiveDecal::transform");
static_assert(offsetof(::NRadEngine::SGEmissiveDecal, viewproj) == 64, "offsetof NRadEngine::SGEmissiveDecal::viewproj");
static_assert(offsetof(::NRadEngine::SGEmissiveDecal, emissivemap) == 128, "offsetof NRadEngine::SGEmissiveDecal::emissivemap");
static_assert(offsetof(::NRadEngine::SGEmissiveDecal, intensity) == 136, "offsetof NRadEngine::SGEmissiveDecal::intensity");
static_assert(offsetof(::NRadEngine::SGEmissiveDecal, alphascale) == 140, "offsetof NRadEngine::SGEmissiveDecal::alphascale");
static_assert(offsetof(::NRadEngine::SGEmissiveDecal, viewportmask) == 144, "offsetof NRadEngine::SGEmissiveDecal::viewportmask");
static_assert(offsetof(::NRadEngine::SGEmissiveDecal, _pad) == 146, "offsetof NRadEngine::SGEmissiveDecal::_pad");

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SGBloodDecal::SGBloodDecal() : heightmap(nullptr), idx(0), intensity(1.0f), viewportmask(0) {}
inline NRadEngine::SGDamageDecal::SGDamageDecal() : heightmap(nullptr), layerblendmap(nullptr), idx(0), focus(1.0f), intensity(1.0f), viewportmask(0) {}
inline NRadEngine::SGEmissiveDecal::SGEmissiveDecal() : emissivemap(nullptr), intensity(1.0f), viewportmask(0) {}
inline NRadEngine::SGScorchDecal::SGScorchDecal() : scorchmap(nullptr), idx(0), intensity(1.0f), viewportmask(0) {}

#include "engine/libs/io/serialize.h"
namespace NRadEngine {
inline int SGDamageDecal::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, transform, RAD_SYM("transform")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, viewproj, RAD_SYM("viewproj")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, reinterpret_cast<unsigned __int64 &>(heightmap), RAD_SYM("recast_<uint64&>(heightmap)")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, reinterpret_cast<unsigned __int64 &>(layerblendmap), RAD_SYM("recast_<uint64&>(layerblendmap)")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, idx, RAD_SYM("idx")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, focus, RAD_SYM("focus")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, intensity, RAD_SYM("intensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, viewportmask, RAD_SYM("viewportmask")));
    RAD_RETURN_ON_ERROR(SerializePad(serializer, _pad, "_pad", __FILE__, __LINE__));
    return 0;
}

inline int SGBloodDecal::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, transform, RAD_SYM("transform")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, viewproj, RAD_SYM("viewproj")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, reinterpret_cast<unsigned __int64 &>(heightmap), RAD_SYM("recast_<uint64&>(heightmap)")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, idx, RAD_SYM("idx")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, intensity, RAD_SYM("intensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, viewportmask, RAD_SYM("viewportmask")));
    RAD_RETURN_ON_ERROR(SerializePad(serializer, _pad, "_pad", __FILE__, __LINE__));
    return 0;
}

inline int SGScorchDecal::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, transform, RAD_SYM("transform")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, viewproj, RAD_SYM("viewproj")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, reinterpret_cast<unsigned __int64 &>(scorchmap), RAD_SYM("recast_<uint64&>(scorchmap)")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, idx, RAD_SYM("idx")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, intensity, RAD_SYM("intensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, viewportmask, RAD_SYM("viewportmask")));
    RAD_RETURN_ON_ERROR(SerializePad(serializer, _pad, "_pad", __FILE__, __LINE__));
    return 0;
}
}
