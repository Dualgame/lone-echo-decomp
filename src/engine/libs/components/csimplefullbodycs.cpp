#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/physics/cphbody.h"
#include <stddef.h>
#include "components/csimplefullbodycs.h"
#include "components/ccomponentsystem.h"
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace  {
struct SInitSimpleFullBodyCI {
public:
    ::NRadEngine::CTransformCS * transformcs;
    ::NRadEngine::CPhBody bodytemplate;
};
}}
static_assert(sizeof(::NRadEngine::SInitSimpleFullBodyCI) == 4280, "sizeof NRadEngine::SInitSimpleFullBodyCI");
static_assert(offsetof(::NRadEngine::SInitSimpleFullBodyCI, transformcs) == 0, "offsetof NRadEngine::SInitSimpleFullBodyCI::transformcs");
static_assert(offsetof(::NRadEngine::SInitSimpleFullBodyCI, bodytemplate) == 8, "offsetof NRadEngine::SInitSimpleFullBodyCI::bodytemplate");

#include "engine/libs/components/csimplefullbodycs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/nodes/cphysicsnode.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/gs/data/cgshape.h"
#include "engine/libs/numerics/cplane.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/physics/cphgeo.h"
namespace NRadEngine {
int SSimpleFullBodyCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp) {
    if (s.Version() > 0)
        RAD_RETURN_ON_ERROR(static_cast<CSimpleFullBodyCS &>(cs).SaveLoadCI(s, hcomp));
    return 0;
}
}

namespace NRadEngine {
int CSimpleFullBodyCS::InitSimpleFullBodyCI(SSimpleFullBodyCI &ci, const SSimpleFullBodyCD::SProperties &cd, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *context)
{
    SInitSimpleFullBodyCI *init = static_cast<SInitSimpleFullBodyCI *>(context);
    ci.dataidx = dataidx;
    SCompactPoolHandle htransform = init->transformcs->Component(compid.actor, kEmptySymbol);
    if (!init->transformcs->IsComponentValid(htransform))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/csimplefullbodycs.cpp", 61, RAD_SYM("RAD:DATA ERROR"), "SimpleFullBody requires Transform");
    ci.node = init->transformcs->Node(htransform);
    GenerateBody(hcomp);
    SetBodyContexts(hcomp);
    CPhBody *body = ci.bodytgt.ResolveBody();
    RAD_ASSERT(body);
    CTransfQ transf = init->transformcs->ComputeLocalToWorldTransfQ(htransform);
    body->SetPosImmediate(transf.T(), 1, 1, 1);
    body->SetOrientImmediate(transf.R(), 1, 1, 1);
    if (GameSpaceMT()->ActorTransferable(compid.actor)) {
        body->BodyData().bodytype.Set(0x8000000);
        body->SetVisibleToEvents(1);
    }
    ci.node->SetBody(ci.bodytgt);
    if (!components.Enabled(hcomp))
        ci.bodytgt.ResolveBody()->SetLocallyActive(0, 1);
    return 0;
}
}

namespace NRadEngine {
int CSimpleFullBodyCS::SaveLoadInternal(CGameSaveStream &s)
{
    CncaGame *game = gamespace->GetST()->Game();
    C3Vector worldoffset = game->WorldOffset();
    s.Copy(worldoffset);
    savedeltaworld = game->WorldOffset() - worldoffset;
    if (s.Version() == 0) {
        for (unsigned short i = 0; i < components.numitems; ++i) {
            SCompactPoolHandle hcomp = components.HandleFromCompactIndex(i);
            RAD_RETURN_ON_ERROR(SaveLoadCI(s, hcomp));
        }
    }
    return SaveLoadComponentInstances(s, components);
}
}

namespace NRadEngine {
int CSimpleFullBodyCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid)
{
    SCompactPoolHandle hcomp = Component(compid);
    SSimpleFullBodyCI &ci = components.Get(hcomp);
    CPhBody &oldbody = zone->Body(ci.bodytgt.Id());
    C3Vector vel = oldbody.Velocity();
    C3Vector angvel = oldbody.AngularVelocity();
    C3Vector pos = oldbody.PosImmediate();
    CQuaternion ori = oldbody.OrientImmediate();
    C3Vector goalpos = oldbody.PosGoal();
    CQuaternion goalori = oldbody.OrientGoal();
    unsigned int active = oldbody.LocallyActive();
    s.Copy(vel);
    s.Copy(angvel);
    s.Copy(pos);
    s.Copy(ori);
    s.Copy(goalpos);
    s.Copy(goalori);
    s.Copy(active);
    CncaGame *game = gamespace->GetST()->Game();
    C3Vector worldoffset = game->WorldOffset();
    s.Copy(worldoffset);
    if (s.Loading()) {
        C3Vector deltaworld = game->WorldOffset() - worldoffset;
        pos += deltaworld;
        goalpos += deltaworld;
        ci.node->ClearBody();
        zone->DeleteBody(ci.bodytgt.Id());
        GenerateBody(hcomp);
        CPhBody &body = zone->Body(ci.bodytgt.Id());
        ci.node->SetBody(ci.bodytgt);
        body.SetPosImmediate(pos, 1, 1, 0);
        body.SetOrientImmediate(ori, 1, 1, 0);
        body.SetPosGoal(goalpos);
        body.SetOrientGoal(goalori);
        body.SetVelocity(vel, 0);
        body.SetAngularVelocity(angvel);
        body.SetLocallyActive(active, 1);
        ci.node->PullTransformFromPhysics();
    }
    return SaveLoadComponentInstance(s, components, compid);
}
}

namespace NRadEngine {
void CSimpleFullBodyCS::OnComponentEnabled(SCompactPoolHandle hcomp)
{
    CPhBody *body = BodyTarget(hcomp).ResolveBody();
    if (body) {
        body->SetLocallyActive(1, 1);
        SetBodyContexts(hcomp);
        components.Get(hcomp).node->SetDirty();
    }
}
}

namespace NRadEngine {
void CSimpleFullBodyCS::OnComponentDisabled(SCompactPoolHandle hcomp)
{
    CPhBody *body = BodyTarget(hcomp).ResolveBody();
    if (body) {
        body->SetLocallyActive(0, 1);
        ClearBodyContexts(hcomp);
    }
}
}

namespace NRadEngine {
void CSimpleFullBodyCS::OnComponentRecycled(SCompactPoolHandle hcomp) { SetBodyContexts(hcomp); }
}

namespace NRadEngine {
void CSimpleFullBodyCS::SetBodyContexts(SCompactPoolHandle h)
{
    CPhBody *body = BodyTarget(h).ResolveBody();
    if (body) {
        body->SetContext(GetMT());
        body->SetIntContext(h.AsUint32());
    }
}
}

namespace NRadEngine {
void CSimpleFullBodyCS::ClearBodyContexts(SCompactPoolHandle h)
{
    CPhBody *body = BodyTarget(h).ResolveBody();
    if (body) {
        body->SetContext(0);
        body->SetIntContext(0xffffffffffffffff);
    }
}
}

namespace NRadEngine {
void CSimpleFullBodyCS::GenerateBody(SCompactPoolHandle hcomp)
{
    RAD_ASSERT(zone);
    RAD_ASSERT(components.IsValidHandle(hcomp));
    SSimpleFullBodyCI &ci = components.Get(hcomp);
    CPhId bodyid = zone->CreateBody();
    CPhBody &body = zone->Body(bodyid);
    ci.bodytgt = body.Target();
    SSimpleFullBodyCD::SProperties &cd = (*datatable)[ci.dataidx];
    if (cd.type == 1)
        body.SetupBox(C3Vector(-cd.size * 0.5f, -cd.size * 0.5f, -cd.size * 0.5f), C3Vector(cd.size * 0.5f, cd.size * 0.5f, cd.size * 0.5f), kEmptySymbol, 1);
    else
        GenerateSphereBody(body, cd.size);
    body.SetContext(GetMT());
    body.SetIntContext(hcomp.AsUint32());
    body.BodyType() = CFlagsT<unsigned int, 1>(cd.bodytype);
    body.ColExclude() = CFlagsT<unsigned int, 1>(cd.bodymask);
    body.SetAirResistance(0.0f);
    body.SetDeviationDamping(0.0f);
    SPhBodyData &bodydata = body.BodyData();
    bodydata.flags0 = bodydata.flags1 = bodydata.flags2 = CFlagsT<unsigned int, 1>(0);
    bodydata.flags0.Set(0x80af000);
    bodydata.flags1.Set(0x6000000);
    if (cd.dynamic == 0) {
        body.SetBounciness(0.0f);
        body.SetPriority(10.0f);
        bodydata.flags0.Set(4);
    } else {
        body.SetSleepThreshold(0.1f);
        bodydata.lodnear = 10.0f;
        bodydata.lodfar = 4.0f;
        bodydata.visiblerange = 0.0f;
        bodydata.flags0.Set(0x10b30);
        bodydata.flags1.Set(0x1080010);
        bodydata.flags2.Set(0x18c);
    }
}
}

namespace NRadEngine {
void CSimpleFullBodyCS::GenerateSphereBody(CPhBody &body, float size)
{
    CAllocatorSelect memsel_(body.ItemZone().Allocator());
    body.Reset();
    CPhGeo &geo = body.Geo_();
    geo.PrepareDynamicFull();
    SPhGeoFull &geof = geo.Full();
    body.SetMass(size * size, 0);
    const unsigned short hdivs = 10;
    const unsigned short vdivs = 5;
    const unsigned int numverts = 32;
    const unsigned int numindices = 180;
    CTable<SPhVertex> verts(CMemParmsT<unsigned __int64>(0, numverts));
    unsigned short ibidx = 0;
    unsigned short v = 0;
    unsigned short idx = 0;
    for (unsigned short y = 0; y < vdivs; ++y) {
        const unsigned short xdivs = (y && y != vdivs - 1) ? hdivs : 1;
        for (unsigned short x = 0; x < xdivs; ++x) {
            verts.Grow();
            verts[v++].p = CGShape::MapPolarSphere(x, y, hdivs);
            verts[idx].i = idx;
            ++idx;
        }
    }
    float mindist = 1.0f;
    geof.triangles.Reset(numindices / 3);
    for (unsigned short i = 0; i < hdivs; ++i) {
        const unsigned short a = i + 1;
        const unsigned short b = (i + 1) % hdivs + 1;
        geof.triangles[ibidx++] = CPhTriangle(0, b, a);
        CPlane plane(verts[0].p, verts[a].p, verts[b].p);
        mindist = CMath::Min(CMath::Abs(plane.d), mindist);
    }
    for (unsigned short y = 1; y < vdivs - 2; ++y) {
        for (unsigned short x = 0; x < hdivs; ++x) {
            const unsigned short row = (y - 1) * hdivs + 1;
            const unsigned short a = row + x;
            const unsigned short b = row + (x + 1) % hdivs;
            const unsigned short c = a + hdivs;
            const unsigned short d = b + hdivs;
            geof.triangles[ibidx++] = CPhTriangle(d, c, a);
            CPlane plane(verts[d].p, verts[c].p, verts[a].p);
            mindist = CMath::Min(CMath::Abs(plane.d), mindist);
            geof.triangles[ibidx++] = CPhTriangle(a, b, d);
            plane = CPlane(verts[a].p, verts[b].p, verts[d].p);
            mindist = CMath::Min(CMath::Abs(plane.d), mindist);
        }
    }
    for (unsigned short i = 0; i < hdivs; ++i) {
        const unsigned short last = v - 1;
        const unsigned short row = last - hdivs;
        const unsigned short a = row + i;
        const unsigned short b = row + (i + 1) % hdivs;
        geof.triangles[ibidx++] = CPhTriangle(last, a, b);
        CPlane plane(verts[last].p, verts[a].p, verts[b].p);
        mindist = CMath::Min(CMath::Abs(plane.d), mindist);
    }
    const float scale = size / mindist;
    while (v > 0)
        verts[--v].p *= scale;
    geo.PrepareParticlesAndTriangles(verts);
    geo.PrepareEdges();
    geo.PrepareOthers();
    geo.SetFullMode();
    body.Setup(0, SPhBodyInstData(), 0);
}
}

namespace NRadEngine {
CSimpleFullBodyCS::CSimpleFullBodyCS(const CComponentSystemInit &init)
    : CComponentSystem(init)
    , datatable(nullptr)
    , components()
    , savedeltaworld(0.0f)
    , pad_(0)
{
    saveversion = 1;
}
}

namespace NRadEngine {
CSimpleFullBodyCS::~CSimpleFullBodyCS()
{
}
}

namespace NRadEngine {
int CSimpleFullBodyCS::Initialize()
{
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    CGlobal<CEngine> engine(0);
    zone = engine->RootNode3D()->Zone().ResolveZone();
    RAD_ASSERT(zone);
    SInitSimpleFullBodyCI init;
    init.transformcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    if (!init.transformcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/csimplefullbodycs.cpp", 436, RAD_SYM("RAD:CODE ERROR"), "CTransformCS not found in game space during CSimpleFullBodyCS::Initialize");
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CSimpleFullBodyCS::InitSimpleFullBodyCI, &init));
    return 0;
}
}

namespace NRadEngine {
int CSimpleFullBodyCS::Finalize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Finalize());
    return 0;
}
}

namespace NRadEngine {
int CSimpleFullBodyCS::Shutdown()
{
    CGlobal<CEngine> engine(0);
    CPhZone *zone = engine->RootNode3D()->Zone().ResolveZone();
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SSimpleFullBodyCI &ci = components.entries[i];
        if (ci.bodytgt.ResolveBody())
            zone->DeleteBody(ci.bodytgt.Id());
        ClearBodyContexts(components.HandleFromCompactIndex(i));
        ci.bodytgt.Reset();
    }
    components.Shutdown();
    datatable = nullptr;
    zone = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
int CSimpleFullBodyCS::SaveLoadCI(CGameSaveStream &s, SCompactPoolHandle hcomp)
{
    SSimpleFullBodyCI &ci = components.Get(hcomp);
    CPhBody &oldbody = zone->Body(ci.bodytgt.Id());
    C3Vector vel = oldbody.Velocity();
    C3Vector angvel = oldbody.AngularVelocity();
    C3Vector pos = oldbody.PosImmediate();
    CQuaternion ori = oldbody.OrientImmediate();
    C3Vector goalpos = oldbody.PosGoal();
    CQuaternion goalori = oldbody.OrientGoal();
    unsigned int active = oldbody.LocallyActive();
    s.Copy(vel);
    s.Copy(angvel);
    s.Copy(pos);
    s.Copy(ori);
    s.Copy(goalpos);
    s.Copy(goalori);
    s.Copy(active);
    if (s.Loading()) {
        pos += savedeltaworld;
        goalpos += savedeltaworld;
        ci.node->ClearBody();
        zone->DeleteBody(ci.bodytgt.Id());
        GenerateBody(hcomp);
        CPhBody &body = zone->Body(ci.bodytgt.Id());
        ci.node->SetBody(ci.bodytgt);
        body.SetPosImmediate(pos, 1, 1, 0);
        body.SetOrientImmediate(ori, 1, 1, 0);
        body.SetPosGoal(goalpos);
        body.SetOrientGoal(goalori);
        body.SetVelocity(vel, 0);
        body.SetAngularVelocity(angvel);
        body.SetLocallyActive(active, 1);
        ci.node->PullTransformFromPhysics();
    }
    return 0;
}
}

namespace NRadEngine {
void CSimpleFullBodyCS::SetLocalVelocity(SCompactPoolHandle hcomp, C3Vector vel) {
    components.Get(hcomp).node->SetVelocity(vel);
}
}

namespace NRadEngine {
void CSimpleFullBodyCS::SetLocalAngularVelocity(SCompactPoolHandle hcomp, C3Vector angvel) {
    components.Get(hcomp).node->SetAngularVelocity(angvel);
}
}

namespace NRadEngine {
CComponentHandle<CSimpleFullBodyCS> CSimpleFullBodyCS::ComponentFromBody(const CPhBody *body)
{
    CComponentHandle<CSimpleFullBodyCS> phandle;
    if (body && body->Context() && body->Context()->IsType<CSimpleFullBodyCS>())
        phandle.Set(prcast_<CSimpleFullBodyCS>(body->Context())->GetMT(), SCompactPoolHandle((unsigned int)body->IntContext()));
    return phandle;
}

SActorGUID CSimpleFullBodyCS::ActorFromBody(const CPhBody *body)
{
    CComponentHandle<CSimpleFullBodyCS> phandle = ComponentFromBody(body);
    if (phandle.Valid()) {
        CSimpleFullBodyCS::MT *simplebodycs = phandle.ComponentSystem<CSimpleFullBodyCS>();
        return SActorGUID(simplebodycs->GameSpaceMT()->LevelName(), simplebodycs->ComponentOwner(phandle.Component()));
    }
    return SActorGUID();
}
}

namespace NRadEngine {
CSphere CSimpleFullBodyCS::BoundingSphere(SCompactPoolHandle hcomp) const {
    const CPhBody *body = components.Get(hcomp).bodytgt.ResolveBody();
    if (body)
        return body->BoundingSphere();
    return CSphere(C3Vector::zero, 0.0f);
}
}

namespace NRadEngine {
const CPhTarget &CSimpleFullBodyCS::BodyTarget(SCompactPoolHandle h) const { RAD_ASSERT(components.IsValidHandle(hcomp)); return components.Get(h).bodytgt; }
}

namespace NRadEngine {
void CSimpleFullBodyCS::Teleport(SCompactPoolHandle hcomp, const CTransfQ &levelxf)
{
    SSimpleFullBodyCI &ci = components.Get(hcomp);
    CTransfQ leveltoparent(C3Vector(0.0f), CQuaternion(), 1.0f);
    gamespace->ComputeLevelToParent(leveltoparent, *ci.node);
    CTransfQ localxf = CTransfQ::Combine(levelxf, leveltoparent);
    CPhBody *b = ci.node->Body().ResolveBody();
    if (b && b->DynamicMode()) {
        C3Vector savedpos = b->PosImmediate();
        b->SetOrientImmediate(CNode3D::ComputeParentToWorldTransfQ(ci.node).R() * localxf.R(), 1, 1, 1);
        b->SetPosImmediate(savedpos, 1, 1, 1);
        const unsigned __int64 particleidx = b->ParticleIndex();
        C3Vector worldt = localxf.T() * CNode3D::ComputeParentToWorldTransform(ci.node);
        if (particleidx == (unsigned __int64)-1) {
            b->SetPosImmediate(worldt, 1, 1, 1);
            b->SetPosGoal(b->PosImmediate());
        } else {
            b->SetParticleImmediate(worldt, particleidx, 1, 1, 1);
            b->SetParticleGoal(b->ParticleImmediate(particleidx), particleidx);
        }
    }
    ci.node->SetQ(localxf.R());
    ci.node->SetT(localxf.T());
}
}
