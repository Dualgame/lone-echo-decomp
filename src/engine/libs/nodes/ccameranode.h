#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/nodes/cnode3d.h"
#include "engine/libs/numerics/c2vector.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
class CCameraNode : public ::NRadEngine::CNode3D {
public:
    struct SProperties;
    struct SProperties {
    public:
        float fov;
        float nearp;
        float farp;
        ::NRadEngine::C2Vector skew;
        unsigned int scene;
        ::NRadEngine::CFlagsT<unsigned int,1> flags;
        unsigned int padding;
        SProperties();
    };
    ::NRadEngine::CCameraNode::SProperties properties;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CNode3D::StaticIsA(category, identity); }
    virtual unsigned int IsA(CSymbol64 cat, CSymbol64 id) const { return StaticIsA(cat, id); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit &DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CCameraNode(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CCameraNode();
    void ComputeViewProj(::NRadEngine::C44Matrix &, ::NRadEngine::C44Matrix &, unsigned __int64);
    void Apply(unsigned __int64);
    float FieldOfView() const;
    float NearPlane() const;
    float FarPlane() const;
    ::NRadEngine::C2Vector Skew() const;
    ::NRadEngine::CTransfQ FullLocalTransform() const;
    ::NRadEngine::CTransfQ FullWorldTransform() const;
    void SetFieldOfView(float);
    void SetNearPlane(float);
    void SetFarPlane(float);
    void SetSkew(const ::NRadEngine::C2Vector &);
    void SetUseVerticalFOV(unsigned int);
    void SetVRCamera(unsigned int);
    void SetProperties(const ::NRadEngine::CCameraNode::SProperties &);
};
}
static_assert(sizeof(::NRadEngine::CCameraNode) == 184, "sizeof NRadEngine::CCameraNode");
static_assert(offsetof(::NRadEngine::CCameraNode, properties) == 152, "offsetof NRadEngine::CCameraNode::properties");
static_assert(sizeof(::NRadEngine::CCameraNode::SProperties) == 32, "sizeof NRadEngine::CCameraNode::SProperties");
static_assert(offsetof(::NRadEngine::CCameraNode::SProperties, fov) == 0, "offsetof NRadEngine::CCameraNode::SProperties::fov");
static_assert(offsetof(::NRadEngine::CCameraNode::SProperties, nearp) == 4, "offsetof NRadEngine::CCameraNode::SProperties::nearp");
static_assert(offsetof(::NRadEngine::CCameraNode::SProperties, farp) == 8, "offsetof NRadEngine::CCameraNode::SProperties::farp");
static_assert(offsetof(::NRadEngine::CCameraNode::SProperties, skew) == 12, "offsetof NRadEngine::CCameraNode::SProperties::skew");
static_assert(offsetof(::NRadEngine::CCameraNode::SProperties, scene) == 20, "offsetof NRadEngine::CCameraNode::SProperties::scene");
static_assert(offsetof(::NRadEngine::CCameraNode::SProperties, flags) == 24, "offsetof NRadEngine::CCameraNode::SProperties::flags");
static_assert(offsetof(::NRadEngine::CCameraNode::SProperties, padding) == 28, "offsetof NRadEngine::CCameraNode::SProperties::padding");

namespace NRadEngine {
inline void CCameraNode::SetVRCamera(unsigned int on) { properties.flags.SetTo(2, on); }
inline void CCameraNode::SetFieldOfView(float fov) { properties.fov = fov; }
inline void CCameraNode::SetNearPlane(float nearp) { properties.nearp = nearp; }
inline void CCameraNode::SetFarPlane(float farp) { properties.farp = farp; }
}

inline float NRadEngine::CCameraNode::NearPlane() const { return properties.nearp; }

#include "engine/libs/numerics/c2vector.h"
namespace NRadEngine {
inline float CCameraNode::FieldOfView() const { return properties.fov; }
inline float CCameraNode::FarPlane() const { return properties.farp; }
inline C2Vector CCameraNode::Skew() const { return properties.skew; }
}

#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {
inline CCameraNode::SProperties::SProperties()
    : fov((float)(2.0 * CMath::ArcTan(CMath::Tan(0.52359877559829882) * 16.0 / 9.0))), nearp(1.0f), farp(1000.0f), skew(0.0f), scene(0), flags(0), padding(0)
{
}
}

namespace NRadEngine {
inline CCameraNode::~CCameraNode() {}
}

namespace NRadEngine {
inline void CCameraNode::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CCameraNode::Category_() { return ::NRadEngine::CNode3D::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CCameraNode::Identity_() { return RAD_SYM("CCameraNode"); }
inline void NRadEngine::CCameraNode::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CNode3D::Category_(); a1 = ::NRadEngine::CNode3D::Identity_(); } else ::NRadEngine::CNode3D::StaticParentInfo(a0, a1, a2 - 1); }
