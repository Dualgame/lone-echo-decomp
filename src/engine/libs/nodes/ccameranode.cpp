#include "nodes/ccameranode.h"
#include "engine/libs/gs/data/sgirradiancevolumedata.h"
#include "numerics/c3vector.h"
#include "numerics/cquaternion.h"
#include "numerics/ctransf.h"
#include "vr/cvr.h"
#include "nodes/cnode3d.h"
#include "scene/c3dscenegraph.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/gs/cgdisplay.h"
#include "engine/libs/gs/cgrenderer.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/numerics/cmath.h"

namespace NRadEngine {
void CCameraNode::ComputeViewProj(C44Matrix &view, C44Matrix &proj, unsigned __int64 vpidx) {
    CTransfQ transf = FullWorldTransform();
    C44Matrix viewmat(true);
    transf.ToMatrixInverse(viewmat);
    float fovh_ = FieldOfView();
    float nearp_ = NearPlane();
    float farp_ = FarPlane();
    C2Vector skew_ = Skew();
    float aspect = CGRenderConfig::ViewportAspectRatio(vpidx, CGlobal<CGDisplay>::Instance()->Size());
    float vfov = properties.flags.True(1) ? fovh_ : (float)(2.0 * CMath::ArcTan(CMath::Tan(fovh_ * 0.5) * 9.0 / 16.0));
    float tanfov = CMath::Tan(vfov * 0.5f);
    const float right = nearp_ * tanfov * aspect;
    const float top = nearp_ * tanfov;
    float hoffset = -CMath::Tan(skew_.x) * nearp_;
    float voffset = CMath::Tan(skew_.y) * nearp_;
    C44Matrix projmat;
    projmat.Perspective(-right + hoffset, right + hoffset, -top + voffset, top + voffset, nearp_, farp_);
    view = viewmat;
    proj = projmat;
}
}

namespace NRadEngine {
void CCameraNode::Apply(unsigned __int64 viewidx) {
    CGlobal<CGDisplay> display(0);
    if (!display->Width() || !display->Height())
        return;
    const float nearp = NearPlane();
    const float farp = FarPlane();
    C44Matrix view;
    C44Matrix proj;
    ComputeViewProj(view, proj, viewidx);
    CGlobal<CGRenderer>(0)->SetViewProj(viewidx, view, proj, nearp, farp);
}
}

namespace NRadEngine {
CTransfQ CCameraNode::FullLocalTransform() const {
    CTransfQ localtransf(C3Vector(0.0f), CQuaternion(), 1.0f);
    if (properties.flags.True(2)) {
        localtransf.SetT(CVR::Position());
        localtransf.SetR(CVR::Orientation());
    }
    CTransfQ vrtransf(C3Vector(0.0f), CQuaternion(), 1.0f);
    vrtransf.SetT(scenegraph->ctrs[nodeidx].T());
    vrtransf.SetR(scenegraph->ctrs[nodeidx].R());
    CTransfQ result(localtransf);
    result.Append(vrtransf);
    return result;
}
}

namespace NRadEngine {
CTransfQ CCameraNode::FullWorldTransform() const {
    CTransfQ result = FullLocalTransform();
    if (parent && !properties.scene) {
        const CNode3D *node = static_cast<const CNode3D *>(parent);
        CTransfQ parenttransf(C3Vector(0.0f), CQuaternion(), 1.0f);
        parenttransf.SetT(node->scenegraph->ctrs[node->nodeidx].T());
        parenttransf.SetR(node->scenegraph->ctrs[node->nodeidx].R());
        result.Append(parenttransf);
    }
    return result;
}
}

namespace NRadEngine {
CCameraNode::CCameraNode(const CPresenceTaggedInit &init) : CNode3D(init)
{
}
}
