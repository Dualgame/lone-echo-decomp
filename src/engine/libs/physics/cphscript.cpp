#include "physics/cphscript.h"
#include "numerics/cmath.h"
#include "essentials/cmemory.h"
#include "numerics/c3vector.h"
#include "numerics/cirange.h"
#include "numerics/csphere.h"
#include "numerics/cobb.h"
#include "physics/cphbody.h"
#include "numerics/ctransf.h"
#include "numerics/c33matrix.h"
#include "physics/cphparticle.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CPhScript::type_ = RAD_SYM("physics|cphscript");
}
#include "physics/cphregionevent.h"
#include "physics/cphzone.h"
#include "physics/cphzonegrids.h"
#include "numerics/c34matrix.h"
#include "numerics/ckdop.h"
#include "numerics/crandom.h"
#include "threading/cthreaddata.h"
#include "threading/cthreadselect.h"
#include "resource/cassetcontext.h"
#include "engine/libs/numerics/cgeomath_impl.h"

namespace NRadEngine {
void SPhScriptAsset::SendSpawnAsset(CPhScript &script) {
    CAssetContextSelect select(script.context);
    opaque = 0;
    bodies = 0;
    flags = 0;
    SPhScriptEventRecord record = {this, SPhScriptEventRecord::eCreate};
    script.spawnercb(record);
}
}

namespace NRadEngine {
void SPhScriptAsset::SendKillAsset(CPhScript &script) {
    CAssetContextSelect select(script.context);
    SPhScriptEventRecord record = {this, SPhScriptEventRecord::eDestroy};
    script.spawnercb(record);
}
}

namespace NRadEngine {
void SPhScriptAsset::SendActivateAsset(CPhScript &script) {
    CAssetContextSelect select(script.context);
    SPhScriptEventRecord record = {this, SPhScriptEventRecord::eActivate};
    script.spawnercb(record);
}
}

namespace NRadEngine {
void SPhScriptAsset::SendDeactivateAsset(CPhScript &script) {
    CAssetContextSelect select(script.context);
    SPhScriptEventRecord record = {this, SPhScriptEventRecord::eDeactivate};
    script.spawnercb(record);
}
}

namespace NRadEngine {
static unsigned int EventActivation(const CPhTarget &event)
{
    CPhRegionEvent *region = event.ResolveRegionEvent();
    return !region || region->BodiesInEvent().Used() > 0;
}
}

namespace NRadEngine {
void CPhScript::RemoveBoundsRecord() {
    if (rbounds == 0xffff)
        return;
    ItemZone().Grids().BoundsScript().DeleteRecord(rbounds);
    rbounds = 0xffff;
}
}

namespace NRadEngine {
C3Vector operator*(const C3Vector &, const CTransfQS &);

unsigned int CPhScript::BodyInterferes(const CPhBody &body)
{
    unsigned __int64 used = gespheres.Used();
    for (unsigned __int64 i = 0; i < used; ++i)
    {
        CSphere s = gespheres[i];
        s.c = s.c * trs;
        if (body.Interferes(s))
            return 1;
    }
    used = geboxes.Used();
    for (unsigned __int64 i = 0; i < used; ++i)
    {
        CTransfQ t(trs.T(), trs.R(), 1.0f);
        if (body.Interferes(geboxes[i].Transform(t)))
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
void CPhScript::Translate_(const C3Vector &offset) { trs.SetT(trs.T() + offset); }
}

namespace NRadEngine {
void CPhScript::AgeAssets()
{
    const float elapseds = ItemZone().elapseds;
    for (unsigned __int64 i = 0; i < spawnpool.Used(); ++i) {
        SPhScriptAsset &asset = spawnpool[i];
        RAD_ASSERT(asset.bodies);
        asset.life = CMath::Max(0.0f, asset.life - elapseds);
        if (asset.flags.False(1)) {
            C3Vector com = AssetCOM(asset);
            SetAssetVelocity(asset, com, SpawnVelocity(), SpawnAngular());
            asset.flags.Set(1);
        }
    }
}
}

namespace NRadEngine {
unsigned int CPhScript::EligibleToDie(const SPhScriptAsset &asset) const {
    if (asset.life > 1.1920929e-07f)
        return 0;
    if (!opts.killhidden && !opts.killifasleep)
        return 1;
    const CTable<CPhTarget> &targets = *asset.bodies;
    for (unsigned __int64 i = 0; i < targets.Used(); ++i) {
        CPhBody *body = targets[i].ResolveBody();
        if (body) {
            if (opts.killifasleep) {
                if (body->PackedSphereEffect()) {
                    if (body->HasMotion())
                        return 0;
                } else if (!body->Asleep()) {
                    return 0;
                }
            }
            if (opts.killhidden && body->Visible())
                return 0;
        }
    }
    return 1;
}
}

namespace NRadEngine {
void CPhScript::KillEligibleAssets()
{
    unsigned __int64 used = spawnactv.Used();
    for (unsigned __int64 i = used; i-- > 0;)
    {
        unsigned __int64 &idx = spawnactv[i];
        SPhScriptAsset &asset = spawnpool[idx];
        if (EligibleToDie(asset))
        {
            asset.SendDeactivateAsset(*this);
            if (spawnfree.iused >= spawnfree.iallocated)
            {
                unsigned __int64 toexpand = CMath::Max(spawnfree.expand, spawnfree.iallocated);
                unsigned __int64 newsize = (spawnfree.iallocated + toexpand) * sizeof(unsigned __int64);
                if (newsize != spawnfree.size)
                {
                    void *actualmem = spawnfree.allocator->ReAlloc(spawnfree.size ? spawnfree.mem : 0, newsize);
                    spawnfree.mem = actualmem;
                    if (!newsize)
                        spawnfree.mem = (void *)-1;
                    else if (newsize > spawnfree.size)
                        CMemory::Fill((char *)spawnfree.mem + spawnfree.size, 0, newsize - spawnfree.size);
                    spawnfree.size = newsize;
                }
                spawnfree.iallocated += toexpand;
            }
            ++spawnfree.iused;
            spawnfree.SetEntry(spawnfree.iused - 1, &idx);
            idx = spawnactv[--used];
        }
    }
    spawnactv.SetUsed(used, 0);
}
}

namespace NRadEngine {
C3Vector CPhScript::SpawnLocation(COBB obb)
{
    obb = obb.Transform(CTransfQ(trs.T(), trs.Q(), 1.0f));
    CBox aabb;
    obb.ComputeAABB(&aabb);
    for (unsigned __int64 i = 0; i < 16; ++i) {
        C3Vector p = aabb.Value();
        if (obb.Intersects(p))
            return p;
    }
    return obb.Center();
}
}

namespace NRadEngine {
C3Vector CPhScript::SpawnLocation(CSphere s)
{
    s.c = s.c * trs;
    CBox aabb(s.c - C3Vector(s.r), s.c + C3Vector(s.r));
    for (unsigned __int64 i = 0; i < 16; ++i) {
        C3Vector p = aabb.Value();
        if (s.Intersects(p))
            return p;
    }
    return s.c;
}
}

namespace NRadEngine {
inline int CiRange::Value() const { return l + _rnd(h - l); }

C3Vector CPhScript::SpawnLocation()
{
    int volumes = (int)(spspheres.Used() + spboxes.Used());
    unsigned int vi = (unsigned int)CiRange(0, volumes).Value();
    return vi < spspheres.Used() ? SpawnLocation(spspheres[vi]) : SpawnLocation(spboxes[vi - spspheres.Used()]);
}
}

namespace NRadEngine {
C3Vector CPhScript::SpawnVelocity() { return C3Vector(spvelx.Value(), spvely.Value(), spvelz.Value()); }
}

namespace NRadEngine {
C3Vector CPhScript::SpawnAngular() { return C3Vector(spangx.Value(), spangy.Value(), spangz.Value()); }
}

namespace NRadEngine {
C3Vector CPhScript::AssetCOM(SPhScriptAsset &asset)
{
    RAD_ASSERT(asset.bodies);
    const CTable<CPhTarget> &bodies = *asset.bodies;
    C3Vector com(0.0f);
    float counter = 0.0f;
    for (unsigned __int64 i = 0; i < bodies.Used(); ++i) {
        CPhBody *body = bodies[i].ResolveBody();
        if (!body)
            continue;
        const float mass = body->DefMass();
        counter += mass;
        com += body->COMImmediate() * mass;
    }
    return counter > 1.1920929e-07f ? com * (1.0f / counter) : com;
}
}

namespace NRadEngine {
void CPhScript::SetAssetCOM(SPhScriptAsset &asset, const C3Vector &to)
{
    RAD_ASSERT(asset.bodies);
    C3Vector com = AssetCOM(asset);
    const CTable<CPhTarget> &bodies = *asset.bodies;
    for (unsigned __int64 i = 0; i < bodies.Used(); ++i) {
        CPhBody *body = bodies[i].ResolveBody();
        if (!body)
            continue;
        body->SetCOMImmediate(to + body->COMImmediate() - com, 1, 1, 0);
    }
}
}

namespace NRadEngine {
unsigned int CPhScript::TestAssetVisible(SPhScriptAsset &asset)
{
    RAD_ASSERT(asset.bodies);
    const CTable<CPhTarget> &bodies = *asset.bodies;
    ItemZone().ProcessVisibility(bodies);
    for (unsigned __int64 i = 0; i < bodies.Used(); ++i) {
        CPhBody *body = bodies[i].ResolveBody();
        if (!body)
            continue;
        if (body->AwakeIfVisible() ? body->LastAwakeIfVisibleResult() : body->LastWithinFrustumResult())
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
void CPhScript::SetAssetRandomOri(CPhBody &body, const C3Vector &com, const C33Matrix &ori)
{
    for (unsigned __int64 i = 0; i < body.particles.Count(); ++i) {
        CPhParticle &particle = body.particles[i];
        particle.p = com + (particle.p - com) * ori;
    }
}
}

namespace NRadEngine {
void CPhScript::SetAssetRandomOri(SPhScriptAsset &asset, const C3Vector &com)
{
    C33Matrix ori = CThreadData<CRandom, 0>::Instance()->C33Matrix_(6.28318548f);
    RAD_ASSERT(asset.bodies);
    const CTable<CPhTarget> &bodies = *asset.bodies;
    for (unsigned __int64 i = 0; i < bodies.Used(); ++i) {
        CPhBody *body = bodies[i].ResolveBody();
        if (!body)
            continue;
        SetAssetRandomOri(*body, com, ori);
    }
}
}

namespace NRadEngine {
void CPhScript::SetAssetVelocity(SPhScriptAsset &asset, const C3Vector &com, const C3Vector &linear, const C3Vector &angular)
{
    RAD_ASSERT(asset.bodies);
    const CTable<CPhTarget> &bodies = *asset.bodies;
    for (unsigned __int64 i = 0; i < bodies.Used(); ++i) {
        CPhBody *body = bodies[i].ResolveBody();
        if (!body)
            continue;
        body->SetAngularVelocity(angular, com, linear, 1.0f);
    }
}
}

namespace NRadEngine {
void CPhScript::SpawnAsset()
{
    RAD_ASSERT(CanSpawn());
    unsigned __int64 idx = (unsigned __int64)-1;
    if (SpawnSequentialAssets()) {
        idx = spawnfree[0];
        for (unsigned __int64 i = 1; i < spawnfree.Used(); ++i)
            spawnfree[i - 1] = spawnfree[i];
    } else {
        const int r = CiRange(0, (int)spawnfree.Used()).Value();
        idx = spawnfree[r];
        spawnfree[r] = spawnfree.GetLast();
    }
    spawnfree.SetUsed(spawnfree.Used() - 1, 0);
    spawnactv.Grow(idx);
    SPhScriptAsset &asset = spawnpool[idx];
    asset.SendActivateAsset(*this);
    C3Vector com = SpawnLocation();
    SetAssetCOM(asset, com);
    if (SpawnRandomOrient())
        SetAssetRandomOri(asset, com);
    if (SpawnHidden() && TestAssetVisible(asset)) {
        asset.SendDeactivateAsset(*this);
        spawnactv.RemoveLast();
        spawnfree.Grow(idx);
    } else {
        asset.life = splife.Value();
    }
}
}

namespace NRadEngine {
void CPhScript::SpawnNewAssets()
{
    if (!CanSpawn() || spawnactv.Used() == spmaxalive)
        return;
    tospawn += sprate * ItemZone().dynelapseds;
    const unsigned __int64 tospawn_ = (unsigned __int64)tospawn;
    tospawn -= (float)tospawn_;
    const unsigned __int64 maxtospawn = CMath::Min(tospawn_, spmaxalive - spawnactv.Used());
    for (unsigned __int64 spawned = 0; spawned < maxtospawn; ++spawned)
        SpawnAsset();
}
}

namespace NRadEngine {
unsigned int CPhScript::CanShake() const
{
    return shactv > 0.0f && (gespheres.Used() > 0 || geboxes.Used() > 0) && EventActivation(shaevt);
}
}

namespace NRadEngine {
void CPhScript::AdvanceShaker()
{
    shofs = C3Vector(0.0f);
    if (!CanShake())
        return;
    if (opts.hasgoalframe) {
        C34Matrix oldtosys;
        C34Matrix newtozon;
        shkframe.ToMatrix(oldtosys);
        shkframe = shkframegoal;
        shkframe.ToMatrixInverse(newtozon);
        shkframedelta = oldtosys * newtozon;
    }
    C3Vector oldpos = C3Vector(shkrx.Position(), shkry.Position(), shkrz.Position()) * shkrs.Position();
    shkrx.TimeUnit();
    shkry.TimeUnit();
    shkrz.TimeUnit();
    shkrs.TimeUnit();
    C3Vector newpos = C3Vector(shkrx.Position(), shkry.Position(), shkrz.Position()) * shkrs.Position();
    shofs = (newpos - oldpos) * shactv;
}
}

namespace NRadEngine {
void CPhScript::AdvanceSimulation() {
    if (opts.atmosenabled) {
        CPhRegionEvent *region = atmevt.ResolveRegionEvent();
        if (!region || region->inbs.Used() > 0)
            atmos.AdvanceSimulation();
    }
    AdvanceShaker();
    AgeAssets();
    KillEligibleAssets();
    if (opts.spawnerenabled && !self.TargetZone().SpawnersDisabled()) {
        CPhRegionEvent *region = spnevt.ResolveRegionEvent();
        if (!region || region->inbs.Used() > 0)
            SpawnNewAssets();
    }
}
}

namespace NRadEngine {
void CPhScript::UpdateBounds()
{
    CSparseGrid &grid = ItemZone().Grids().BoundsScript();
    if (rbounds == 0xffff)
        rbounds = grid.CreateRecord((unsigned short)(unsigned int)Id(), 0xffff, 0xffff);
    else
        grid.DeleteTokensOf(rbounds);
    unsigned __int64 count = gespheres.Used();
    for (unsigned __int64 i = 0; i < count; ++i) {
        CSphere s = gespheres[i];
        s.c += trs.T();
        grid.Voxelize<3>(CKDop<3>(s), s, s, rbounds);
    }
    count = geboxes.Used();
    for (unsigned __int64 i = 0; i < count; ++i) {
        COBB b = geboxes[i].Transform(CTransfQ(trs.T(), trs.Q(), 1.0f));
        grid.Voxelize<3>(CKDop<3>(b), rbounds);
    }
}
}

namespace NRadEngine {
static const CRange kVx(0.006f, 0.3f);
static const CRange kVy(0.006f, 0.3f);
static const CRange kVz(0.006f, 0.3f);
static const CRange kAx(0.0003f, 0.008f);
static const CRange kAy(0.0003f, 0.008f);
static const CRange kAz(0.0003f, 0.008f);
static const CRange kVst(0.005f, 0.4f);
static const CRange kAst(0.00005f, 0.001f);
void CPhScript::BeginShakerSimulation()
{
    CRange rx(-shrng.x, shrng.x);
    CRange ry(-shrng.y, shrng.y);
    CRange rz(-shrng.z, shrng.z);
    CRange vx = kVx * shagitate;
    CRange vy = kVy * shagitate;
    CRange vz = kVz * shagitate;
    CRange ax = kAx * shagitate;
    CRange ay = kAy * shagitate;
    CRange az = kAz * shagitate;
    CRange vst = kVst * shagitate;
    CRange ast = kAst * shagitate;
    shkrx = CUniMotion(0.0f, rx, rx, rx, vx, ax, CUniMotion::eDual, 1);
    shkry = CUniMotion(0.0f, ry, ry, ry, vy, ay, CUniMotion::eDual, 1);
    shkrz = CUniMotion(0.0f, rz, rz, rz, vz, az, CUniMotion::eDual, 1);
    shkrs = CUniMotion(shstr.Center(), shstr.l, 0.0f, shstr.h, vst, ast, CUniMotion::ePositive, 0);
    shofs = C3Vector(0.0f);
}
}

namespace NRadEngine {
void CPhScript::KillAllAssets()
{
    for (unsigned __int64 i = 0; i < spawnpool.Used(); ++i)
        spawnpool[i].SendKillAsset(*this);
    spawnpool.Reset();
}
}

namespace NRadEngine {
void CPhScript::CreateAllAssets()
{
    context = CAssetContext(CThreadSelect<CArchive, 1>::Instance(), CThreadSelect<CResourceTable, 1380275011>::Instance());
    const unsigned __int64 assettypes = spassets.Used();
    unsigned __int64 reserved = 0;
    unsigned __int64 maxpertype = 0;
    if (assettypes > 0) {
        maxpertype = (spmaxalive + assettypes - 1) / assettypes;
        reserved = maxpertype * assettypes;
    }
    spawnpool.Reset(reserved, 0);
    spawnfree.Reset(reserved, 0);
    spawnactv.Reset(0, reserved);
    unsigned __int64 f = 0;
    for (unsigned __int64 i = 0; i < maxpertype; ++i) {
        for (unsigned __int64 k = 0; k < assettypes; ++k) {
            SPhScriptAsset &asset = spawnpool[f];
            asset.asset = spassets[k];
            asset.SendSpawnAsset(*this);
            if (!asset.bodies) {
                RAD_ASSERT(!"Failed to reserve spawner assets");
                spawnpool.SetUsed(f, 0);
                spawnfree.SetUsed(f, 0);
                return;
            }
            spawnfree[f] = f;
            ++f;
        }
    }
}
}
