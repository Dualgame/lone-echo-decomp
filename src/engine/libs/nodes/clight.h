#pragma once

#include "engine/libs/gs/cglight.h"
#include "engine/libs/gs/cglightinstance.h"
#include "engine/libs/nodes/cnode3d.h"
#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { struct SUpdateIdx; }
namespace NRadEngine { struct SCullContext; }
namespace NRadEngine { struct SRenderContext; }
namespace NRadEngine { class CGLight; }
namespace NRadEngine { class CGLightInstance; }
namespace NRadEngine {
class CLight : public ::NRadEngine::CNode3D {
public:
    ::NRadEngine::CGLight light;
    ::NRadEngine::CGLightInstance lightinstance;
    ::NRadEngine::CAllocator * allocator;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CNode3D::StaticIsA(category, identity); }
    virtual unsigned int IsA(CSymbol64 cat, CSymbol64 id) const { return StaticIsA(cat, id); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit &DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CLight(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CLight();
    virtual ::NRadEngine::SUpdateIdx AddToUpdateList();
    void UpdateTransform(const ::NRadEngine::SCullContext &);
    void Render(const ::NRadEngine::SRenderContext &);
    void Initialize();
    void Shutdown();
    const ::NRadEngine::CGLight & Light() const;
    ::NRadEngine::CGLight & Light();
    const ::NRadEngine::CGLightInstance & LightInstance() const;
    ::NRadEngine::CGLightInstance & LightInstance();
};
}
static_assert(sizeof(::NRadEngine::CLight) == 912, "sizeof NRadEngine::CLight");
static_assert(offsetof(::NRadEngine::CLight, light) == 152, "offsetof NRadEngine::CLight::light");
static_assert(offsetof(::NRadEngine::CLight, lightinstance) == 512, "offsetof NRadEngine::CLight::lightinstance");
static_assert(offsetof(::NRadEngine::CLight, allocator) == 904, "offsetof NRadEngine::CLight::allocator");
namespace NRadEngine {
inline CGLightInstance & CLight::LightInstance() { return lightinstance; }
}

namespace NRadEngine {
inline void CLight::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CLight::Category_() { return ::NRadEngine::CNode3D::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CLight::Identity_() { return RAD_SYM("CLight"); }
inline ::NRadEngine::CGLight & NRadEngine::CLight::Light() { return light; }
inline void NRadEngine::CLight::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CNode3D::Category_(); a1 = ::NRadEngine::CNode3D::Identity_(); } else ::NRadEngine::CNode3D::StaticParentInfo(a0, a1, a2 - 1); }
