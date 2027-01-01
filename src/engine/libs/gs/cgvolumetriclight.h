#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cglight.h"
#include "engine/libs/gs/cgscenesetsdata.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { struct SGVolumetricLightParams; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { class CGRenderCollector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CBox; }
namespace NRadEngine {
struct SGVolumetricLightParams {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::C4Vector position;
    ::NRadEngine::C4Vector primarycolor;
    ::NRadEngine::C4Vector forwarddir;
    ::NRadEngine::C4Vector rightdir;
    ::NRadEngine::C4Vector leftdir;
    ::NRadEngine::C3Vector verts[8];
    float slices;
    float attenfactor;
    float offsetstart;
    unsigned int voltype;
    ::NRadEngine::SGLightParams::SFadeParams fadeparams;
    ::NRadEngine::SSceneSetMask scenemask;
    SGVolumetricLightParams();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGVolumetricLightParams) == 272, "sizeof NRadEngine::SGVolumetricLightParams");
static_assert(offsetof(::NRadEngine::SGVolumetricLightParams, name) == 0, "offsetof NRadEngine::SGVolumetricLightParams::name");
static_assert(offsetof(::NRadEngine::SGVolumetricLightParams, position) == 8, "offsetof NRadEngine::SGVolumetricLightParams::position");
static_assert(offsetof(::NRadEngine::SGVolumetricLightParams, primarycolor) == 24, "offsetof NRadEngine::SGVolumetricLightParams::primarycolor");
static_assert(offsetof(::NRadEngine::SGVolumetricLightParams, forwarddir) == 40, "offsetof NRadEngine::SGVolumetricLightParams::forwarddir");
static_assert(offsetof(::NRadEngine::SGVolumetricLightParams, rightdir) == 56, "offsetof NRadEngine::SGVolumetricLightParams::rightdir");
static_assert(offsetof(::NRadEngine::SGVolumetricLightParams, leftdir) == 72, "offsetof NRadEngine::SGVolumetricLightParams::leftdir");
static_assert(offsetof(::NRadEngine::SGVolumetricLightParams, verts) == 88, "offsetof NRadEngine::SGVolumetricLightParams::verts");
static_assert(offsetof(::NRadEngine::SGVolumetricLightParams, slices) == 184, "offsetof NRadEngine::SGVolumetricLightParams::slices");
static_assert(offsetof(::NRadEngine::SGVolumetricLightParams, attenfactor) == 188, "offsetof NRadEngine::SGVolumetricLightParams::attenfactor");
static_assert(offsetof(::NRadEngine::SGVolumetricLightParams, offsetstart) == 192, "offsetof NRadEngine::SGVolumetricLightParams::offsetstart");
static_assert(offsetof(::NRadEngine::SGVolumetricLightParams, voltype) == 196, "offsetof NRadEngine::SGVolumetricLightParams::voltype");
static_assert(offsetof(::NRadEngine::SGVolumetricLightParams, fadeparams) == 200, "offsetof NRadEngine::SGVolumetricLightParams::fadeparams");
static_assert(offsetof(::NRadEngine::SGVolumetricLightParams, scenemask) == 232, "offsetof NRadEngine::SGVolumetricLightParams::scenemask");
namespace NRadEngine {
class CGVolumeHexahedronLight {
public:
    ::NRadEngine::CGDrawData pdraw;
    ::NRadEngine::CGDrawData pdrawbackface;
    ::NRadEngine::CGDrawData pdrawpartial;
    ::NRadEngine::SGVolumetricLightParams params;
    ::NRadEngine::C4Vector forwarddir;
    ::NRadEngine::C4Vector leftdir;
    ::NRadEngine::C4Vector rightdir;
    ::NRadEngine::C4Vector position;
    ::NRadEngine::C3Vector verts[8];
    CGVolumeHexahedronLight()
        : forwarddir(0.0f), leftdir(0.0f), rightdir(0.0f), position(0.0f)
    {
    }
    ~CGVolumeHexahedronLight() {}
    int Initialize(const ::NRadEngine::SGVolumetricLightParams &);
    int Shutdown();
    void Update(const ::NRadEngine::C44Matrix &);
    void Update(float);
    void Render(::NRadEngine::CGRenderer &, ::NRadEngine::CGRenderCollector &, unsigned int, unsigned int &);
    ::NRadEngine::C3Vector Position() const;
    ::NRadEngine::C3Vector Direction() const;
    ::NRadEngine::C3Vector PrimaryColor() const;
    const ::NRadEngine::SGLightParams::SFadeParams & FadeParams() const;
    ::NRadEngine::CBox BoundingBox() const;
    const ::NRadEngine::SGVolumetricLightParams & LightParams() const;
    ::NRadEngine::SGVolumetricLightParams & LightParams();
    void SetPrimaryColor(const ::NRadEngine::C3Vector &);
};
}
static_assert(sizeof(::NRadEngine::CGVolumeHexahedronLight) == 2376, "sizeof NRadEngine::CGVolumeHexahedronLight");
static_assert(offsetof(::NRadEngine::CGVolumeHexahedronLight, pdraw) == 0, "offsetof NRadEngine::CGVolumeHexahedronLight::pdraw");
static_assert(offsetof(::NRadEngine::CGVolumeHexahedronLight, pdrawbackface) == 648, "offsetof NRadEngine::CGVolumeHexahedronLight::pdrawbackface");
static_assert(offsetof(::NRadEngine::CGVolumeHexahedronLight, pdrawpartial) == 1296, "offsetof NRadEngine::CGVolumeHexahedronLight::pdrawpartial");
static_assert(offsetof(::NRadEngine::CGVolumeHexahedronLight, params) == 1944, "offsetof NRadEngine::CGVolumeHexahedronLight::params");
static_assert(offsetof(::NRadEngine::CGVolumeHexahedronLight, forwarddir) == 2216, "offsetof NRadEngine::CGVolumeHexahedronLight::forwarddir");
static_assert(offsetof(::NRadEngine::CGVolumeHexahedronLight, leftdir) == 2232, "offsetof NRadEngine::CGVolumeHexahedronLight::leftdir");
static_assert(offsetof(::NRadEngine::CGVolumeHexahedronLight, rightdir) == 2248, "offsetof NRadEngine::CGVolumeHexahedronLight::rightdir");
static_assert(offsetof(::NRadEngine::CGVolumeHexahedronLight, position) == 2264, "offsetof NRadEngine::CGVolumeHexahedronLight::position");
static_assert(offsetof(::NRadEngine::CGVolumeHexahedronLight, verts) == 2280, "offsetof NRadEngine::CGVolumeHexahedronLight::verts");

inline ::NRadEngine::C3Vector NRadEngine::CGVolumeHexahedronLight::PrimaryColor() const { return ::NRadEngine::C3Vector(params.primarycolor.x, params.primarycolor.y, params.primarycolor.z); }

namespace NRadEngine {
inline void CGVolumeHexahedronLight::SetPrimaryColor(const C3Vector &color)
{
    params.primarycolor.x = color.x;
    params.primarycolor.y = color.y;
    params.primarycolor.z = color.z;
}
inline SGVolumetricLightParams &CGVolumeHexahedronLight::LightParams() { return params; }
inline const SGVolumetricLightParams &CGVolumeHexahedronLight::LightParams() const { return params; }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SGVolumetricLightParams::SGVolumetricLightParams() : name(::NRadEngine::CSymbol64((__int64)-1)), position(0.0f), primarycolor(0.0f), forwarddir(0.0f), rightdir(0.0f), leftdir(0.0f), slices(4.0f) {}

namespace NRadEngine {
}

#include "engine/libs/io/serialize.h"
namespace NRadEngine {
inline int SGVolumetricLightParams::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, position, RAD_SYM("position")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, primarycolor, RAD_SYM("primarycolor")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, forwarddir, RAD_SYM("forwarddir")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, rightdir, RAD_SYM("rightdir")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, leftdir, RAD_SYM("leftdir")));
    RAD_RETURN_ON_ERROR(SerializeItemArray(serializer, 8, verts, RAD_SYM("verts")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, slices, RAD_SYM("slices")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, attenfactor, RAD_SYM("attenfactor")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, offsetstart, RAD_SYM("offsetstart")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, voltype, RAD_SYM("voltype")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, fadeparams, RAD_SYM("fadeparams")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, scenemask, RAD_SYM("scenemask")));
    return 0;
}
}
