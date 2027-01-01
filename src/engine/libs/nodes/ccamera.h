#pragma once

#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/presence/cpresencetagged.h"
#include <stddef.h>
namespace NRadEngine { class CCameraMan; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine {
class CCamera : public ::NRadEngine::CPresenceTagged {
public:
    ::NRadEngine::C3Vector position;
    ::NRadEngine::CQuaternion orientation;
    ::NRadEngine::C3Vector offset;
    float fov;
    float nearp;
    float farp;
    unsigned int scene;
    ::NRadEngine::C2Vector skew;
    ::NRadEngine::CCameraMan * cameraman;
    __int64 priority;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit();
    static ::NRadEngine::CSymbol64 CameraID();
    CCamera(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CCamera();
    virtual void Translate(const ::NRadEngine::C3Vector &);
    virtual unsigned int NeedsOffset() const;
    virtual void HeartbeatBefore();
    virtual void Heartbeat();
    virtual void HeartbeatMiddle();
    virtual void HeartbeatAfter();
    virtual void SetPosition(const ::NRadEngine::C3Vector &);
    virtual void SetOrientation(const ::NRadEngine::CQuaternion &);
    virtual void SetOffset(const ::NRadEngine::C3Vector &);
    virtual void SetFieldOfView(float);
    virtual void SetNearPlane(float);
    virtual void SetFarPlane(float);
    virtual void SetSkew(const ::NRadEngine::C2Vector &);
    virtual void SetPriority(__int64);
    virtual void SetCameraMan(::NRadEngine::CCameraMan *);
    virtual void SetSceneView(unsigned int);
    virtual ::NRadEngine::C3Vector Position() const;
    virtual ::NRadEngine::CQuaternion Orientation() const;
    virtual ::NRadEngine::C3Vector Offset() const;
    virtual float FieldOfView() const;
    virtual unsigned int SceneView() const;
    virtual float NearPlane() const;
    virtual float FarPlane() const;
    virtual ::NRadEngine::C2Vector Skew() const;
    virtual __int64 Priority() const;
    virtual ::NRadEngine::CCameraMan * CameraMan() const;
};
}
static_assert(sizeof(::NRadEngine::CCamera) == 144, "sizeof NRadEngine::CCamera");
static_assert(offsetof(::NRadEngine::CCamera, position) == 64, "offsetof NRadEngine::CCamera::position");
static_assert(offsetof(::NRadEngine::CCamera, orientation) == 76, "offsetof NRadEngine::CCamera::orientation");
static_assert(offsetof(::NRadEngine::CCamera, offset) == 92, "offsetof NRadEngine::CCamera::offset");
static_assert(offsetof(::NRadEngine::CCamera, fov) == 104, "offsetof NRadEngine::CCamera::fov");
static_assert(offsetof(::NRadEngine::CCamera, nearp) == 108, "offsetof NRadEngine::CCamera::nearp");
static_assert(offsetof(::NRadEngine::CCamera, farp) == 112, "offsetof NRadEngine::CCamera::farp");
static_assert(offsetof(::NRadEngine::CCamera, scene) == 116, "offsetof NRadEngine::CCamera::scene");
static_assert(offsetof(::NRadEngine::CCamera, skew) == 120, "offsetof NRadEngine::CCamera::skew");
static_assert(offsetof(::NRadEngine::CCamera, cameraman) == 128, "offsetof NRadEngine::CCamera::cameraman");
static_assert(offsetof(::NRadEngine::CCamera, priority) == 136, "offsetof NRadEngine::CCamera::priority");
