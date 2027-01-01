#pragma once

#include "engine/libs/containers/clinkedlist.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cfrustumculler.h"
#include "engine/libs/nodes/ccameranode.h"
#include "engine/libs/nodes/cnode3d.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { class CCameraNode; }
namespace NRadEngine { class CCamera; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine {
class CCameraMan : public ::NRadEngine::CNode3D {
public:
    ::NRadEngine::CQuaternion orientation;
    ::NRadEngine::CCameraNode::SProperties camproperties;
    ::NRadEngine::CCameraNode * cameranode;
    ::NRadEngine::CLinkedList<::NRadEngine::CCamera> cameras;
    ::NRadEngine::C44Matrix viewproj;
    ::NRadEngine::SPad<8> _pad0;
    ::NRadEngine::CFrustumCuller frustum;
    ::NRadEngine::C3Vector position;
    ::NRadEngine::C3Vector prevposition;
    ::NRadEngine::SPad<8> _pad1;
protected:
    virtual void RefreshFromCamera(const ::NRadEngine::CCamera *);
    void UpdateViewMatrix();
    void RefreshCameraNode();
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit();
    CCameraMan(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CCameraMan();
    virtual void Initialize();
    virtual void HeartbeatBefore();
    virtual void Heartbeat();
    virtual void HeartbeatMiddle();
    virtual void HeartbeatAfter();
    virtual void Teleport(const ::NRadEngine::CTransfQ &);
    virtual void AddCamera(::NRadEngine::CCamera *);
    void SetCameraNode(::NRadEngine::CCameraNode *);
    virtual ::NRadEngine::CCamera * CurrentCamera();
    virtual const ::NRadEngine::C3Vector & Position() const;
    virtual const ::NRadEngine::C3Vector & PrevPosition() const;
    virtual const ::NRadEngine::CQuaternion & Orientation() const;
    virtual float FieldOfView() const;
    virtual float NearPlane() const;
    virtual float FarPlane() const;
    virtual ::NRadEngine::C2Vector Skew() const;
    ::NRadEngine::CCameraNode * CameraNode() const;
    const ::NRadEngine::C44Matrix & CurrentViewProj() const;
    unsigned int CheckFrustum(const ::NRadEngine::C3Vector &) const;
    unsigned int CheckFrustum(const ::NRadEngine::CSphere &) const;
    ::NRadEngine::C3Vector ProjectPoint(::NRadEngine::C3Vector);
};
}
static_assert(sizeof(::NRadEngine::CCameraMan) == 704, "sizeof NRadEngine::CCameraMan");
static_assert(offsetof(::NRadEngine::CCameraMan, orientation) == 152, "offsetof NRadEngine::CCameraMan::orientation");
static_assert(offsetof(::NRadEngine::CCameraMan, camproperties) == 168, "offsetof NRadEngine::CCameraMan::camproperties");
static_assert(offsetof(::NRadEngine::CCameraMan, cameranode) == 200, "offsetof NRadEngine::CCameraMan::cameranode");
static_assert(offsetof(::NRadEngine::CCameraMan, cameras) == 208, "offsetof NRadEngine::CCameraMan::cameras");
static_assert(offsetof(::NRadEngine::CCameraMan, viewproj) == 232, "offsetof NRadEngine::CCameraMan::viewproj");
static_assert(offsetof(::NRadEngine::CCameraMan, _pad0) == 296, "offsetof NRadEngine::CCameraMan::_pad0");
static_assert(offsetof(::NRadEngine::CCameraMan, frustum) == 304, "offsetof NRadEngine::CCameraMan::frustum");
static_assert(offsetof(::NRadEngine::CCameraMan, position) == 672, "offsetof NRadEngine::CCameraMan::position");
static_assert(offsetof(::NRadEngine::CCameraMan, prevposition) == 684, "offsetof NRadEngine::CCameraMan::prevposition");
static_assert(offsetof(::NRadEngine::CCameraMan, _pad1) == 696, "offsetof NRadEngine::CCameraMan::_pad1");
