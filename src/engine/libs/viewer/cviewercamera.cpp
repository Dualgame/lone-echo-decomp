#include "engine/libs/viewer/cviewercamera.h"
#include "engine/libs/numerics/srbftypes.h"
namespace NRadEngine {
void CViewerCamera::SetProjection(float fov, float aspect, float nearclip, float farclip) {
    proj.Perspective(fov, aspect, nearclip, farclip);
    nearp = nearclip;
    farp = farclip;
    fovy = fov;
    aratio = aspect;
}
}
