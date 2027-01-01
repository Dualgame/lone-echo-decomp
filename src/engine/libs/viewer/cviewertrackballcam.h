#pragma once

#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/viewer/cviewercamera.h"
#include <stddef.h>
namespace NRadEngine { class CBox; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine {
class CViewerTrackballCam : public ::NRadEngine::CViewerCamera {
public:
    ::NRadEngine::C3Vector target;
    ::NRadEngine::CQuaternion orientation;
    float displacement;
    ::NRadEngine::CRange disprange;
    ::NRadEngine::C2Vector deltar;
    ::NRadEngine::C2Vector deltap;
    ::NRadEngine::C2Vector deltaz;
protected:
    void UpdateRotation();
    void UpdatePosition();
    void UpdateDisplacement();
    void UpdateTransform();
public:
    CViewerTrackballCam(unsigned int);
    virtual void Update(unsigned int);
    void Reset();
    virtual void Focus(const ::NRadEngine::CBox &);
    ::NRadEngine::CTransfQ Get() const;
    void Set(const ::NRadEngine::CTransfQ &);
    ::NRadEngine::CTransfQ GetRad() const;
    void SetRad(const ::NRadEngine::CTransfQ &);
    void Rotate(const ::NRadEngine::C2Vector &);
    void Pan(const ::NRadEngine::C2Vector &);
    void Zoom(const ::NRadEngine::C2Vector &);
    void SetDisplacementRange(float, float);
    static ::NRadEngine::CQuaternion QuatRadToMaya(::NRadEngine::CQuaternion);
    static ::NRadEngine::CQuaternion QuatMayaToRad(::NRadEngine::CQuaternion);
};
}
static_assert(sizeof(::NRadEngine::CViewerTrackballCam) == 224, "sizeof NRadEngine::CViewerTrackballCam");
static_assert(offsetof(::NRadEngine::CViewerTrackballCam, target) == 160, "offsetof NRadEngine::CViewerTrackballCam::target");
static_assert(offsetof(::NRadEngine::CViewerTrackballCam, orientation) == 172, "offsetof NRadEngine::CViewerTrackballCam::orientation");
static_assert(offsetof(::NRadEngine::CViewerTrackballCam, displacement) == 188, "offsetof NRadEngine::CViewerTrackballCam::displacement");
static_assert(offsetof(::NRadEngine::CViewerTrackballCam, disprange) == 192, "offsetof NRadEngine::CViewerTrackballCam::disprange");
static_assert(offsetof(::NRadEngine::CViewerTrackballCam, deltar) == 200, "offsetof NRadEngine::CViewerTrackballCam::deltar");
static_assert(offsetof(::NRadEngine::CViewerTrackballCam, deltap) == 208, "offsetof NRadEngine::CViewerTrackballCam::deltap");
static_assert(offsetof(::NRadEngine::CViewerTrackballCam, deltaz) == 216, "offsetof NRadEngine::CViewerTrackballCam::deltaz");
