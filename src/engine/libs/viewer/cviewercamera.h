#pragma once

#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class CGDisplay; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine {
class CViewerCamera {
public:
    ::NRadEngine::CGDisplay * display;
    ::NRadEngine::C44Matrix proj;
    ::NRadEngine::CTransfQS transform;
    float nearp;
    float farp;
    float fovy;
    float aratio;
    float speed;
    float rotationalspeed;
    unsigned int viewportidx;
    unsigned int enableinput;
    CViewerCamera(unsigned int viewport)
        : display(0), proj(false), transform(C3Vector(0.f), CQuaternion(), C3Vector(1.f)),
          nearp(1.f), farp(1000.f), fovy(0.942477822f), aratio(4.f/3.f),
          speed(0.05f), rotationalspeed(0.03f), viewportidx(viewport), enableinput(1) {
        proj.Perspective(fovy, aratio, nearp, farp);
        transform.SetT(C3Vector(0.f,0.f,-50.f));
    }
    virtual ~CViewerCamera() {}
    void CalculateViewMatrix(::NRadEngine::C44Matrix &) const;
    void CalculateViewProjMatrix(::NRadEngine::C44Matrix &) const;
    void SetProjection(float, float, float, float);
    void SetAspectRatio(float);
    void SetFOV(float);
    virtual void Update(unsigned int);
    virtual void Focus(const ::NRadEngine::CBox &);
    void SetPos(const ::NRadEngine::C3Vector &);
    void SetRot(const ::NRadEngine::CQuaternion &);
    void SetSpeed(float);
    void SetRotationalSpeed(float);
    void SetFovy(float);
    void SetFarPlane(float);
    void SetNearPlane(float n) { nearp = n; proj.Perspective(fovy, aratio, nearp, farp); }
    void SetDisplay(::NRadEngine::CGDisplay *);
    void SetEnableInput(unsigned int);
    ::NRadEngine::C3Vector Pos() const;
    ::NRadEngine::CQuaternion Rot() const;
    float Speed() const;
    float RotationalSpeed() const;
    float NearPlane() const;
    float FarPlane() const;
    float FovY() const;
    float AspectRatio() const;
    ::NRadEngine::CGDisplay * Display() const;
    const ::NRadEngine::C44Matrix & ProjectionMatrix() const;
    ::NRadEngine::C44Matrix & ProjectionMatrix();
    ::NRadEngine::CTransfQS & Transform();
    const ::NRadEngine::CTransfQS & Transform() const;
};
}
static_assert(sizeof(::NRadEngine::CViewerCamera) == 160, "sizeof NRadEngine::CViewerCamera");
static_assert(offsetof(::NRadEngine::CViewerCamera, display) == 8, "offsetof NRadEngine::CViewerCamera::display");
static_assert(offsetof(::NRadEngine::CViewerCamera, proj) == 16, "offsetof NRadEngine::CViewerCamera::proj");
static_assert(offsetof(::NRadEngine::CViewerCamera, transform) == 80, "offsetof NRadEngine::CViewerCamera::transform");
static_assert(offsetof(::NRadEngine::CViewerCamera, nearp) == 128, "offsetof NRadEngine::CViewerCamera::nearp");
static_assert(offsetof(::NRadEngine::CViewerCamera, farp) == 132, "offsetof NRadEngine::CViewerCamera::farp");
static_assert(offsetof(::NRadEngine::CViewerCamera, fovy) == 136, "offsetof NRadEngine::CViewerCamera::fovy");
static_assert(offsetof(::NRadEngine::CViewerCamera, aratio) == 140, "offsetof NRadEngine::CViewerCamera::aratio");
static_assert(offsetof(::NRadEngine::CViewerCamera, speed) == 144, "offsetof NRadEngine::CViewerCamera::speed");
static_assert(offsetof(::NRadEngine::CViewerCamera, rotationalspeed) == 148, "offsetof NRadEngine::CViewerCamera::rotationalspeed");
static_assert(offsetof(::NRadEngine::CViewerCamera, viewportidx) == 152, "offsetof NRadEngine::CViewerCamera::viewportidx");
static_assert(offsetof(::NRadEngine::CViewerCamera, enableinput) == 156, "offsetof NRadEngine::CViewerCamera::enableinput");

namespace NRadEngine {
inline void CViewerCamera::SetFovy(float f) { fovy = f; proj.Perspective(fovy, aratio, nearp, farp); }
inline void CViewerCamera::SetAspectRatio(float a) { aratio = a; proj.Perspective(fovy, aratio, nearp, farp); }
inline void CViewerCamera::SetFarPlane(float f) { farp = f; proj.Perspective(fovy, aratio, nearp, farp); }
}

namespace NRadEngine {
inline C3Vector CViewerCamera::Pos() const { return transform.T(); }
inline CQuaternion CViewerCamera::Rot() const { return transform.R(); }
}

inline const ::NRadEngine::CTransfQS & NRadEngine::CViewerCamera::Transform() const { return transform; }
inline const ::NRadEngine::C44Matrix & NRadEngine::CViewerCamera::ProjectionMatrix() const { return proj; }
inline ::NRadEngine::CTransfQS & NRadEngine::CViewerCamera::Transform() { return transform; }
inline ::NRadEngine::C44Matrix & NRadEngine::CViewerCamera::ProjectionMatrix() { return proj; }

namespace NRadEngine {
inline void CViewerCamera::Focus(const ::NRadEngine::CBox &) {}
inline void CViewerCamera::Update(unsigned int) {}
}

namespace NRadEngine {
}

inline ::NRadEngine::CGDisplay * NRadEngine::CViewerCamera::Display() const { return display; }
inline float NRadEngine::CViewerCamera::FarPlane() const { return farp; }
inline float NRadEngine::CViewerCamera::FovY() const { return fovy; }
inline float NRadEngine::CViewerCamera::NearPlane() const { return nearp; }
inline void NRadEngine::CViewerCamera::SetDisplay(::NRadEngine::CGDisplay *a0) { display = a0; }
inline void NRadEngine::CViewerCamera::SetPos(const ::NRadEngine::C3Vector &a0) { transform.SetT(a0); }
inline void NRadEngine::CViewerCamera::SetRot(const ::NRadEngine::CQuaternion &a0) { transform.SetQ(a0); }

namespace NRadEngine {
}
