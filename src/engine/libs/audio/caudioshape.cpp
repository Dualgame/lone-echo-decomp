#include "audio/caudioshape.h"
#include "essentials/cmemorycontext.h"
#include "nodes/cnode3d.h"
#include "presence/cpresencetagged.h"
#include "numerics/c3vector.h"
#include "numerics/cobb.h"
#include "numerics/intersections.h"
#include "numerics/c44matrix.h"
#include "runtime/data/csplinedata.h"
#include "runtime/data/cshapelist.h"
#include "audio/data/caudioshapedata.h"
#include "runtime/data/csimpleshapes.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"

#include "audio/csoundplayer.h"
#include "audio/csoundemitter.h"
#include "engine/libs/audio/csoundlistener.h"
#include "engine/cengine.h"
#include "essentials/cglobal.h"
#include "scene/cnode.h"

#include "error/cerrmsg.h"
#include "error/errormacros.h"
#include "logging/writelog.h"
#include "numerics/c34matrix.h"
#include "numerics/c4vector.h"

const NRadEngine::CTransformData *NRadEngine::SAudioShapeSetupInfo::FindConnectedTransform(const CConnection &conn) const
{
    RAD_ASSERT(conn.Type() == eConnectionTransform);
    return shapes.Transform(conn.NodeID());
}

namespace NRadEngine {
const CSplineData *SAudioShapeSetupInfo::FindConnectedSpline(const CConnection &conn) const
{
    RAD_ASSERT(conn.Type() == 6);
    return shapes.Spline(conn.NodeID());
}
}

namespace NRadEngine {
CAudioShape::CAudioShape(const CPresenceTaggedInit &init)
    : CNode3D(init)
    , emitters(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
{
}
}

namespace NRadEngine {
CAudioShape::~CAudioShape()
{
    for (unsigned __int64 i = 0; i < emitters.Used(); ++i)
        emitters[i].emitterhandle->emitter->MarkForDeath();
}
}

namespace NRadEngine {
void CAudioShape::Setup(SAudioShapeSetupInfo &setupinfo)
{
    LinkToParent(&setupinfo.parent);
    shapedata = &setupinfo.data;
}
}

namespace NRadEngine {
SUpdateIdx CAudioShape::AddToUpdateList() { return UpdateLists().AddNode(this); }
}

namespace NRadEngine {
void CAudioShape::OnSimulationBefore(float elapsed) { UpdateEmitters(); }
}

namespace NRadEngine {
void CAudioShape::UpdateEmitters()
{
    const unsigned int shapespace = NeedsEarPositionInShapeSpace();
    C34Matrix worldinv;
    if (shapespace)
        ComputeWorldToLocal(worldinv);
    C4Vector earpos(0.0f);
    for (unsigned __int64 i = 0; i < emitters.Used(); ++i) {
        C34Matrix listenerworld;
        emitters[i].listener->ComputeLocalToWorld(listenerworld);
        earpos = C4Vector(listenerworld.Row3());
        if (shapespace)
            earpos = earpos * worldinv;
        C3Vector newnodepos = CalcNodePositionForEar(earpos.To3D(), 0.0f, 0.001f);
        emitters[i].emitterhandle->emitter->SetT(newnodepos);
    }
}
}

namespace NRadEngine {
C3Vector CAudioShape::CalcNodePositionForEar(const C3Vector &, float, float) { return C3Vector(0.0f, 0.0f, 0.0f); }
}

namespace NRadEngine {
void CAudioShape::AddListener(const CSoundListener *sndlistener)
{
    CListenerNodePair newpair;
    newpair.listener = sndlistener;
    CSoundPlayer *soundplayer = CGlobal<CEngine, 0>::Instance()->SoundSystem();
    newpair.emitterhandle = soundplayer->CreateEmitter();
    newpair.emitterhandle->emitter->Initialize("Audio shape", 0, 1);
    newpair.emitterhandle->emitter->LinkToParent(this);
    emitters.Grow(newpair);
}
}

namespace NRadEngine {
void CAudioShape::RemoveListener(const CSoundListener *listener)
{
    for (unsigned __int64 i = 0; i < emitters.Used(); i++) {
        if (emitters[i].listener == listener) {
            emitters[i].emitterhandle->emitter->MarkForDeath();
            emitters.Remove(i, 1);
        }
    }
}
}

namespace NRadEngine {
void CCurveAudioShape::Setup(SAudioShapeSetupInfo &setupinfo)
{
    CAudioShape::Setup(setupinfo);
    if (setupinfo.data.shapeconnectionid.Valid()) {
        splinedata = setupinfo.FindConnectedSpline(setupinfo.data.shapeconnectionid);
        splinedata->SetupNurbsCurve(spline);
        int err = splinedata->ValidateNurbsCurve(spline);
        if (err) {
            if (CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/caudioshape.cpp", 232, RAD_SYM("RAD:CODE ERROR"),
                                           "AudioShape Connection: %s has an invalid nurbs curve", setupinfo.data.shapeconnectionid.NodeID().String()) != 0)
                ProxyHandleError(CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/audio/caudioshape.cpp", 232, RAD_SYM("RAD:CODE ERROR"),
                                                            "AudioShape Connection: %s has an invalid nurbs curve", setupinfo.data.shapeconnectionid.NodeID().String()));
        }
        if (err != 0)
            ProxyHandleError(err);
        C44Matrix leveltoshapemat(setupinfo.trans);
        shapetolevel = leveltoshapemat.Inverse();
    }
}
}

namespace NRadEngine {
C3Vector CCurveAudioShape::CalcNodePositionForEar(const C3Vector &earpos, float guess, float errorcutoff)
{
    C3Vector levelear = earpos * shapetolevel;
    C3Vector closest(0.0f);
    if (spline.IsValid())
        spline.Closest(closest, levelear, 0.0f, 0.001f);
    else
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Trying to sample invalid audio spline"); } while (0);
    closest = closest * shapetolevel.Inverse();
    return closest;
}
}

namespace NRadEngine {
void CLinearAudioShape::Setup(SAudioShapeSetupInfo &setupinfo)
{
    CAudioShape::Setup(setupinfo);
    if (setupinfo.data.shapeconnectionid.Valid()) {
        splinedata = setupinfo.FindConnectedSpline(setupinfo.data.shapeconnectionid);
        unsigned __int64 numpoints = splinedata->ControlPointsCount();
        C44Matrix leveltoshapemat(setupinfo.trans);
        C4Vector start(splinedata->ControlPoints()[0].value * leveltoshapemat);
        C4Vector end(splinedata->ControlPoints()[numpoints - 1].value * leveltoshapemat);
        SetSegment(start.To3D(), end.To3D());
    }
}
}

namespace NRadEngine {
C3Vector CLinearAudioShape::CalcNodePositionForEar(const C3Vector &earpos, float guess, float err)
{
    return ClosestPointLineSegmentToPoint(segment, earpos);
}
}

namespace NRadEngine {
void CLinearAudioShape::SetSegment(const C3Vector &start, const C3Vector &end)
{
    segment.origin = start;
    segment.dir = end - start;
}
}

namespace NRadEngine {
void CBoxAudioShape::Setup(SAudioShapeSetupInfo &setupinfo)
{
    LinkToParent(&setupinfo.parent);
    shapedata = &setupinfo.data;
    unsigned char connectiontype = static_cast<unsigned char>(setupinfo.data.shapeconnectionid.value >> 24);
    if (connectiontype != 0xff) {
        const CShapeList &shapes = setupinfo.shapes;
        boxdata = shapes.Box(shapes.IndexOfName(setupinfo.data.shapeconnectionid.nodeid));
        C44Matrix leveltoshapemat(setupinfo.trans);
        center = boxdata->box.center * leveltoshapemat;
        ori = setupinfo.trans.R() * boxdata->box.ori;
        halfdims = boxdata->box.halfdims * setupinfo.trans.S();
    }
}
}

namespace NRadEngine {
C3Vector CBoxAudioShape::CalcNodePositionForEar(const C3Vector &earpos, float guess, float errorcutoff)
{
    COBB obb(center, ori, halfdims);
    return ClosestPointInOBBToPoint(obb, earpos);
}
}

namespace NRadEngine {
void CSphereAudioShape::Setup(SAudioShapeSetupInfo &setupinfo)
{
    LinkToParent(&setupinfo.parent);
    shapedata = &setupinfo.data;
    unsigned char connectiontype = static_cast<unsigned char>(setupinfo.data.shapeconnectionid.value >> 24);
    if (connectiontype != 0xff) {
        const CShapeList &shapes = setupinfo.shapes;
        spheredata = shapes.Sphere(shapes.IndexOfName(setupinfo.data.shapeconnectionid.nodeid));
        C44Matrix leveltoshapemat(setupinfo.trans);
        C3Vector spherecenter = spheredata->sphere.c;
        spherecenter = spherecenter * leveltoshapemat;
        const C3Vector &center = spherecenter;
        float spherescale = setupinfo.trans.S() * spheredata->sphere.r;
        sphere.c = center;
        sphere.r = spherescale;
    }
}
}

namespace NRadEngine {
C3Vector CSphereAudioShape::CalcNodePositionForEar(const C3Vector &earpos, float guess, float errorcutoff) {
    C3Vector dir = earpos - sphere.c;
    if (dir.SquaredMag() > sphere.r * sphere.r)
        return dir.Normalized() * sphere.r + sphere.c;
    return dir + sphere.c;
}
}
