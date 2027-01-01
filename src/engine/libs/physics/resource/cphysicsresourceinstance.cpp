#include "engine/libs/physics/cphscript.h"
#include <stddef.h>
#include "physics/cphscript.h"
#include "physics/cphbody.h"
#include "physics/cphcompound.h"
#include "physics/cphforcefield.h"
#include "physics/cphpinconstraint.h"
#include "physics/cphregionevent.h"
#include "physics/cphskeleton.h"
#include "physics/resource/cphysicsresourceinstance.h"
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { class CPhysicsResourceInstance; }
namespace NRadEngine {
struct SPhSetupBodyTaskSpawn {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CPhysicsResourceInstance * phin;
    unsigned __int64 from;
    unsigned __int64 count;
    void SetupAsync(unsigned __int64);
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhSetupBodyTaskSpawn) == 32, "sizeof NRadEngine::SPhSetupBodyTaskSpawn");
static_assert(offsetof(::NRadEngine::SPhSetupBodyTaskSpawn, zone) == 0, "offsetof NRadEngine::SPhSetupBodyTaskSpawn::zone");
static_assert(offsetof(::NRadEngine::SPhSetupBodyTaskSpawn, phin) == 8, "offsetof NRadEngine::SPhSetupBodyTaskSpawn::phin");
static_assert(offsetof(::NRadEngine::SPhSetupBodyTaskSpawn, from) == 16, "offsetof NRadEngine::SPhSetupBodyTaskSpawn::from");
static_assert(offsetof(::NRadEngine::SPhSetupBodyTaskSpawn, count) == 24, "offsetof NRadEngine::SPhSetupBodyTaskSpawn::count");
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/physics/cphatmosphere.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/data/cphdata.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/physics/resource/cphysicsresource.h"
#include "engine/libs/physics/cphid.h"
#include <limits>
#include "essentials/cmemorycontext.h"
#include "multicore/cconsumertask.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {
CConsumerTask<CPhDeferredDelete> CPhysicsResourceInstance::deferredtask;
}

namespace NRadEngine {
void CPhysicsResourceInstance::SetLocallyActive(unsigned int active, unsigned int skipcloth, unsigned int updategrids, unsigned __int64 *context)
{
    for (unsigned __int64 i = 0, numfields = fields.Used(); i < numfields; ++i) {
        CPhForceField *field = fields[i].ResolveForceField();
        if (field)
            field->CPhItem::SetLocallyActive(active);
    }
    for (unsigned __int64 i = 0, numevents = events.Used(); i < numevents; ++i) {
        CPhRegionEvent *event = events[i].ResolveRegionEvent();
        if (event)
            event->CPhItem::SetLocallyActive(active);
    }
    for (unsigned __int64 i = 0, numscripts = scripts.Used(); i < numscripts; ++i) {
        CPhScript *script = scripts[i].ResolveScript();
        if (script)
            script->CPhItem::SetLocallyActive(active);
    }
    for (unsigned __int64 i = 0, numskel = skeletons.Used(); i < numskel; ++i) {
        CPhSkeleton *skel = skeletons[i].ResolveSkeleton();
        if (skel)
            skel->CPhItem::SetLocallyActive(active);
    }
    for (unsigned __int64 i = 0, numpins = pins.Used(); i < numpins; ++i) {
        CPhPinConstraint *pin = pins[i].ResolvePinConstraint();
        if (pin)
            pin->CPhItem::SetLocallyActive(active);
    }
    for (unsigned __int64 i = 0, numcomps = compounds.Used(); i < numcomps; ++i) {
        CPhCompound *comp = compounds[i].ResolveCompound();
        if (comp)
            comp->CPhItem::SetLocallyActive(active);
    }
    for (unsigned __int64 i = 0, numbodies = bodies.Used(); i < numbodies; ++i) {
        CPhBody *body = bodies[i].ResolveBody();
        if (body) {
            unsigned int iscloth = !body->HitDetectionBody() && (body->EarlyFailure() || body->SoftEffect());
            if (!skipcloth || !iscloth) {
                body->SetLocallyActive(active, updategrids);
                if (context)
                    body->SetIntContext(*context);
            }
        }
    }
}
}

namespace NRadEngine {
void SPhSetupBodyTaskSpawn::SetupAsync(unsigned __int64 i) {
    CPhBody &body = zone->Bodies()[phin->bodies[i].Id()];
    const SPhBodyPackage &pack = phin->PhysicsData().Bodies()[i];
    const SPhBodyData *data = &pack.data;
    SPhBodyInstData inst = pack.inst;
    inst.transform.Append(phin->toworld);
    body.SetupAsync(data, inst, phin->flags.True(1));
    body.SetContext(phin->context);
    body.SetIntContext(phin->icontext);
}
}

namespace NRadEngine {
void SPhSetupBodyTaskSpawn::Main() {
    CAllocatorSelect s_(zone->Allocator());
    for (unsigned __int64 i = from, to = from + count; i < to; ++i)
        SetupAsync(i);
}
}

namespace NRadEngine {
void CPhysicsResourceInstance::SetupBodies() {
    CPhZone *z = zone.ResolveZone();
    RAD_ASSERT(z);
    const CPhData &data = PhysicsData();
    usedbodies = data.Bodies().Used();
    bodies.Reset(usedbodies, usedbodies);
    z->MTLock();
    for (unsigned __int64 i = 0; i < usedbodies; ++i) {
        const CPhId bodyid = z->CreateBody();
        CPhBody &body = z->Body(bodyid);
        body.SetupBeforeSync(&data.Bodies()[i].data);
        bodies[i] = body.Target();
    }
    z->MTUnlock();
    const unsigned __int64 threadsafe = z->Allocator()->ThreadSafe();
    z->Allocator()->SetThreadSafe(1);
    SPhSetupBodyTaskSpawn task = {z, this, 0, 4};
    const unsigned __int64 tasks = usedbodies / task.count;
    const unsigned __int64 leftover = usedbodies - tasks * task.count;
    for (unsigned __int64 i = 0; i < tasks; ++i) {
        task.from = i * task.count;
        PhRunTask(task, &z->othgroup, "ph|resinst|setup_bodies", eTaskPriorityNormal);
    }
    if (leftover) {
        task.from = tasks * task.count;
        task.count = leftover;
        task.Main();
    }
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&z->othgroup, eTaskGroupSyncGroupOnly, "[CPhysicsResourceInstance::SetupBodies]");
    z->Allocator()->SetThreadSafe((unsigned int)threadsafe);
    for (unsigned __int64 i = 0; i < usedbodies; ++i) {
        CPhBody &body = z->Bodies()[bodies[i].Id()];
        body.SetupAfterSync(0);
    }
}
}

namespace NRadEngine {
void CPhysicsResourceInstance::SetupEvents() {
    CPhZone *z = zone.ResolveZone();
    RAD_ASSERT(z);
    const CPhData &data = PhysicsData();
    namedevents.Prepare();
    const unsigned __int64 numevents = data.Events().Used();
    for (unsigned __int64 i = 0; i < numevents; ++i) {
        const SPhEventData &eventdata = data.Events()[i];
        const CPhId eventid = z->CreateRegionEvent();
        CPhRegionEvent &event = z->RegionEvent(eventid);
        events.Grow(event.Target());
        event.SetName(eventdata.name);
        event.SetEventSymbol(eventdata.eventid);
        event.SetEventData(eventdata.propidx);
        event.EventType() = eventdata.eventtypeflags;
        event.SetContext(context);
        for (unsigned int idx = 0; idx < eventdata.numshapes; ++idx) {
            const unsigned int shapeidx = idx + eventdata.firstshapeidx;
            const SPhEventShapeData &shapedata = data.EventShapes()[shapeidx];
            if (shapedata.shape == 1)
                event.AddSphere(CSphere(shapedata.position, shapedata.scale.x), 0);
            else if (shapedata.shape == 0)
                event.AddBox(COBB(shapedata.position, shapedata.orientation, shapedata.scale), 0);
            else
                RAD_ASSERT(false);
        }
        event.SetPosition(toworld.T(), 0);
        event.SetOrientation(toworld.R(), 1);
        if (eventdata.name != kEmptySymbol) {
            RAD_ASSERT(namedevents.FindKey(eventdata.name) == (NRadEngine::unint(-1)));
            namedevents.InsertSorted(eventdata.name, event.Target());
        }
    }
}
}

namespace NRadEngine {
void CPhysicsResourceInstance::SetupScripts() {
    CPhZone *z = zone.ResolveZone();
    RAD_ASSERT(z);
    const CPhData &data = PhysicsData();
    const unsigned __int64 numscripts = data.Scripts().Used();
    for (unsigned __int64 idx = 0; idx < numscripts; ++idx) {
        const SPhScriptData &sd = data.Scripts()[idx];
        CPhScript &script = z->Script(z->CreateScript());
        scripts.Grow(script.Target());
        script.SetNodeId(sd.nodeid);
        script.SetName(sd.name);
        script.SetAtmosphereEnabled(sd.flags.True(0x1));
        script.SetSpawnEnabled(sd.flags.True(0x4));
        script.SetSpawnHidden(sd.flags.True(0x8));
        script.SetKillHidden(sd.flags.True(0x10));
        script.SetKillOnlyIfAsleep(sd.flags.True(0x20));
        script.SetSpawnRandomOrient(sd.flags.True(0x40));
        script.SetSpawnSequentialAssets(sd.flags.True(0x80));
        script.SetAtmospherePriority(sd.atmpri);
        for (unsigned __int64 i = sd.atmfirstvol, to = sd.atmfirstvol + sd.atmvolcount; i != to; ++i) {
            const SPhEventShapeData &shape = data.EventShapes()[i];
            if (shape.shape == 1)
                script.AddSphere(CSphere(shape.position, shape.scale.x), 0);
            else if (shape.shape == 0)
                script.AddBox(COBB(shape.position, shape.orientation, shape.scale), 0);
            else
                RAD_ASSERT(false);
        }
        CPhAtmosphere &atm = script.Atmosphere();
        atm.SetDensity(sd.airdensity);
        atm.SetTurbulence(sd.airturb);
        atm.SetMagnitude(sd.windspeed);
        atm.SetDirection(sd.winddir.Normalized());
        atm.SetDeviationXZ(sd.windhdev);
        atm.SetDeviationXY(sd.windvdev);
        atm.SetStrength(sd.windstr);
        atm.SetAgitation(sd.windagt);
        atm.SetWaterLevel(sd.flags.True(0x2) ? sd.waterlevel : -std::numeric_limits<float>::infinity());
        atm.SetWaterDensity(sd.waterdensity);
        atm.SetWaterTurbulence(sd.waterturb);
        atm.BeginSimulation();
        script.SetShakerEffect(sd.shactv);
        script.SetShakerRange(sd.shrng);
        script.ShakerStrength() = sd.shstr;
        script.ShakerSetAgitation(sd.shagitate);
        script.BeginShakerSimulation();
        for (unsigned __int64 i = sd.firstasset, to = sd.firstasset + sd.assetcount; i != to; ++i)
            script.AddSpawnableAsset(data.Assets()[i]);
        for (unsigned __int64 i = sd.firstspawnvol, to = sd.firstspawnvol + sd.spawnvolcount; i != to; ++i) {
            const SPhEventShapeData &shape = data.EventShapes()[i];
            if (shape.shape == 1)
                script.AddSpawnSphere(CSphere(shape.position, shape.scale.x), 0);
            else if (shape.shape == 0)
                script.AddSpawnBox(COBB(shape.position, shape.orientation, shape.scale), 0);
            else
                RAD_ASSERT(false);
        }
        script.SetSpawnRate(sd.spawnrate);
        script.SetSpawnMaxAlive(sd.maxalive);
        script.SpawnLife() = sd.duration;
        script.SpawnVelocityX() = CRange(sd.velmin.x, sd.velmax.x);
        script.SpawnVelocityY() = CRange(sd.velmin.y, sd.velmax.y);
        script.SpawnVelocityZ() = CRange(sd.velmin.z, sd.velmax.z);
        script.SpawnAngularX() = CRange(sd.angmin.x, sd.angmax.x);
        script.SpawnAngularY() = CRange(sd.angmin.y, sd.angmax.y);
        script.SpawnAngularZ() = CRange(sd.angmin.z, sd.angmax.z);
        if (sd.atmevent != -1)
            script.SetAtmosphereEvent(events[sd.atmevent]);
        if (sd.shevent != -1)
            script.SetShakerEvent(events[sd.shevent]);
        if (sd.spawnevent != -1)
            script.SetSpawnEvent(events[sd.spawnevent]);
        script.SetPosition(toworld.T(), 0);
        script.SetOrientation(toworld.R(), 1);
    }
}
}

namespace NRadEngine {
void CPhysicsResourceInstance::InitializeAssetPools() {
    for (unsigned __int64 i = 0; i < scripts.Used(); ++i) {
        CPhScript *s = scripts[i].ResolveScript();
        if (s) {
            s->spawnercb = scriptcb;
            s->CreateAllAssets();
        }
    }
}
}

namespace NRadEngine {
void CPhysicsResourceInstance::ShutdownAssetPools()
{
    for (unsigned __int64 i = 0; i < scripts.Used(); i++) {
        CPhScript *script = scripts[i].ResolveScript();
        if (script)
            script->KillAllAssets();
    }
}
}

namespace NRadEngine {
void CPhysicsResourceInstance::SetupSkeletons() {
    CPhZone *z = zone.ResolveZone();
    RAD_ASSERT(z);
    const CPhData &data = PhysicsData();
    const unsigned __int64 numskeletons = data.Skeletons().Used();
    for (unsigned __int64 i = 0; i < numskeletons; ++i) {
        const SPhSkeletonData &skeldata = data.Skeletons()[i];
        const CPhId consid = z->CreateSkeleton();
        CPhSkeleton &skel = z->Skeleton(consid);
        skeletons.Grow(skel.Target());
        skel.Setup(skeldata, bodies, toworld);
        switch (skeldata.type) {
        case 2:
            plugs.Grow(skel.Target());
            skel.SetLocallyActive(0);
            break;
        case 3:
            sockets.Grow(skel.Target());
            skel.SetLocallyActive(0);
            break;
        }
    }
}
}

namespace NRadEngine {
void CPhysicsResourceInstance::SetupPinConstraints() {
    CPhZone *phzone = zone.ResolveZone();
    RAD_ASSERT(phzone);
    const CPhData &data = PhysicsData();
    for (unsigned __int64 i = 0; i < data.PinConstraints().Used(); ++i) {
        const SPhPinConstraintData &pindata = data.PinConstraints()[i];
        const CPhId pinid = phzone->CreatePinConstraint();
        CPhPinConstraint &pin = phzone->PinConstraints()[pinid];
        pins.Grow(pin.Target());
        pin.Setup(pindata, bodies, toworld);
    }
}
}

namespace NRadEngine {
void CPhysicsResourceInstance::SetupCompounds() {
    CPhZone *phzone = zone.ResolveZone();
    RAD_ASSERT(phzone);
    phzone->MTLock();
    const CPhData &data = PhysicsData();
    for (unsigned __int64 i = 0; i < data.Compounds().Used(); ++i) {
        const CPhId compid = phzone->CreateCompound();
        compounds.Grow(phzone->Compounds()[compid].Target());
        const SPhCompoundData &compdata = data.Compounds()[i];
        CPhCompound &comp = *compounds[i].ResolveCompound();
        unsigned __int64 bcount = compdata.bodies.Used();
        const unsigned __int64 ccount = compdata.compounds.Used();
        unsigned __int64 proxidx = (unsigned __int64)-1;
        if (compdata.proxidx != -1) {
            proxidx = bcount;
            for (unsigned __int64 b = 0; b < bcount; ++b) {
                if (compdata.bodies[b] == compdata.proxidx) {
                    proxidx = b;
                    break;
                }
            }
        }
        if (proxidx == bcount)
            ++bcount;
        comp.BeginSetup(bcount + ccount);
        comp.SetName(compdata.name);
        comp.SetFx(compdata.fx);
        comp.SetShapeMatchingStrength(compdata.shapek);
        comp.SetCompoundResourceIndex(compdata.residx);
        comp.SetDetachAllPercent(compdata.detallp);
        comp.SetKillSelfWhenEmpty(compdata.flags.True(0x40));
        comp.SetKillControllerWhenDying(compdata.flags.True(0x80));
        comp.SetResetKillsDetached(compdata.flags.True(0x100));
        if (compdata.contidx != -1)
            comp.SetController(bodies[compdata.contidx]);
        if (proxidx != -1) {
            const CPhTarget targ = bodies[compdata.proxidx];
            comp.SetProxy(targ);
            CPhBody &body = *targ.ResolveBody();
            SPhAttachment attach;
            attach.item = body.Target();
            if (!body.BodyData().flags1.True(0x400000)) {
                attach.loadp = attach.sthresh = attach.slim = std::numeric_limits<float>::infinity();
            } else {
                attach.loadp = body.BodyData().compoundloadp;
                attach.sthresh = body.BodyData().compoundthreshold;
                attach.slim = body.BodyData().compoundlim;
            }
            attach.smin = body.BodyData().compoundmin;
            attach.opts.detacheffect = body.BodyData().flags1.True(0x800000);
            comp.Attach(proxidx, attach);
        }
    }
    for (unsigned __int64 i = 0; i < data.Compounds().Used(); ++i) {
        const SPhCompoundData &compdata = data.Compounds()[i];
        CPhCompound &comp = *compounds[i].ResolveCompound();
        const unsigned __int64 bcount = compdata.bodies.Used();
        const unsigned __int64 ccount = compdata.compounds.Used();
        SPhAttachment attach;
        for (unsigned __int64 b = 0; b < bcount; ++b) {
            if (b == comp.ProxyIndex())
                continue;
            const unsigned short idx = compdata.bodies[b];
            const CPhTarget targ = bodies[idx];
            CPhBody &body = *targ.ResolveBody();
            if (compdata.proxidx != -1 && idx == compdata.proxidx)
                comp.SetProxy(targ);
            attach.item = targ;
            if (compdata.proxidx != -1 || !body.BodyData().flags1.True(0x400000)) {
                attach.loadp = attach.sthresh = attach.slim = std::numeric_limits<float>::infinity();
            } else {
                attach.loadp = body.BodyData().compoundloadp;
                attach.sthresh = body.BodyData().compoundthreshold;
                attach.slim = body.BodyData().compoundlim;
            }
            attach.smin = body.BodyData().compoundmin;
            attach.opts.detacheffect = body.BodyData().flags1.True(0x800000);
            comp.Attach(b, attach);
        }
        for (unsigned __int64 c = 0; c < ccount; ++c) {
            CPhCompound &poun = *compounds[compdata.compounds[c]].ResolveCompound();
            const SPhCompoundData &poundata = data.Compounds()[compdata.compounds[c]];
            attach.item = poun.Target();
            if (compdata.proxidx != -1 || !poundata.flags.True(0x8)) {
                attach.loadp = attach.sthresh = attach.slim = std::numeric_limits<float>::infinity();
            } else {
                attach.loadp = poundata.loadp;
                attach.sthresh = poundata.threshold;
                attach.slim = poundata.strainlim;
            }
            attach.smin = poundata.strainmin;
            attach.opts.detacheffect = poundata.flags.True(0x10);
            comp.Attach(bcount + c, attach);
        }
        if (compdata.flags.True(0x1))
            comp.SetLocalMode(compdata.parts, compdata.ranges);
        comp.EndSetup();
    }
    for (unsigned __int64 i = 0; i < data.Compounds().Used(); ++i) {
        CPhCompound &comp = *compounds[i].ResolveCompound();
        const SPhCompoundData &compdata = data.Compounds()[i];
        comp.PrepareFirst();
        if (0.0f < compdata.connradius && compdata.proxidx == -1)
            comp.BeginAutoFracture(compdata.connradius);
        comp.SetConnectionBreakThreshold(compdata.connthreshold);
        comp.SetFractureAsEffect(compdata.flags.True(0x20));
        if (comp.IsRoot()) {
            if (compdata.flags.True(0x4) || comp.HasEffects())
                comp.SetEffectCompound(1);
            else if (compdata.flags.False(0x2))
                comp.SetDynamicMode(1);
            else
                comp.SetStaticMode(1);
        }
        comp.SetContext(context);
    }
    phzone->MTUnlock();
}
}

namespace NRadEngine {
void CPhysicsResourceInstance::SetupFields() {
    CPhZone *phzone = zone.ResolveZone();
    RAD_ASSERT(phzone);
    const CPhData &data = PhysicsData();
    C44Matrix xform;
    toworld.Apply(xform);
    usedfields = data.Fields().Used();
    for (unsigned __int64 i = 0; i < usedfields; ++i) {
        const SPhForceFieldData &fdata = data.Fields()[i];
        const CPhId fid = phzone->CreateForceField();
        CPhForceField &field = phzone->ForceFields()[fid];
        fields.Grow(field.Target());
        field.Setup(fdata.data);
        field.SetName(fdata.name);
        field.SetEnabled(fdata.data.flags.True(0x200));
        field.SetApplyAsForceField(fdata.data.flags.True(0x400));
        field.SetRejectionField(fdata.data.flags.True(0x10));
        field.SetResolveAsCollision(fdata.data.flags.True(0x800));
        CPhSkeleton *skelp = nullptr;
        for (unsigned __int64 k = 0; k < skeletons.Used(); ++k) {
            const SPhSkeletonData &skeldata = data.Skeletons()[k];
            if (skeldata.type == 1) {
                skelp = skeletons[k].ResolveSkeleton();
                break;
            }
        }
        unsigned int skelowned = 0;
        if (fdata.owneridxfrom != -1) {
            if (fdata.data.flags.True(0x1000)) {
                if (skelp) {
                    field.SetOwnerFrom(skelp->Target());
                    field.SetJointIndexFrom(fdata.owneridxfrom);
                    skelowned = 1;
                }
            } else {
                const CPhTarget owner = bodies[fdata.owneridxfrom];
                field.SetExcludedBody(owner);
                field.SetOwnerFrom(owner);
            }
        }
        if (fdata.owneridxto != -1) {
            if (fdata.data.flags.True(0x2000)) {
                if (skelp) {
                    field.SetOwnerTo(skelp->Target());
                    field.SetJointIndexTo(fdata.owneridxto);
                    skelowned = 1;
                }
            } else {
                const CPhTarget owner = bodies[fdata.owneridxto];
                field.SetExcludedBody(owner);
                field.SetOwnerTo(owner);
            }
        }
        if (skelowned) {
            skelp->SetPotentialField();
            skelp->AddField(field.Target());
        }
        field.SetLocalFrom(fdata.localfrom);
        field.SetLocalTo(fdata.localto);
        field.Data().from.c *= xform;
        field.Data().to.c *= xform;
        field.Data().from.r *= toworld.S();
        field.Data().to.r *= toworld.S();
        field.StartFrame();
    }
}
}

namespace NRadEngine {
int CPhysicsResourceInstance::Load(CSymbol64 assetid, unsigned int recursiveload) {
    RAD_RETURN_ON_ERROR(LoadResource<CPhysicsResource>(assetid, nullptr));
    return CResourceInstance::Load(assetid, recursiveload);
}
}

namespace NRadEngine {
int CPhysicsResourceInstance::Unload(unsigned int unloadflags) { return CResourceInstance::Unload(unloadflags); }
}

namespace NRadEngine {
int CPhysicsResourceInstance::Initialize() {
    const int err = CResourceInstance::Initialize();
    if (err)
        return err;
    {
        CAllocatorSelect select(zone.ResolveZone()->Allocator());
        SetupBodies();
        SetupEvents();
        SetupScripts();
        SetupSkeletons();
        SetupPinConstraints();
        SetupCompounds();
        SetupFields();
    }
    InitializeAssetPools();
    flags.Clear(2);
    SetLocallyActive(0, 0, 0, 0);
    return 0;
}
}

namespace NRadEngine {
int CPhysicsResourceInstance::Shutdown() {
    ShutdownAssetPools();
    CPhZone *z = zone.ResolveZone();
    if (z) {
        z->MTLock();
        {
            CAllocatorSelect s_(z->Allocator());
            for (unsigned __int64 i = 0; i < usedfields; ++i) {
                CPhForceField *field = fields[i].ResolveForceField();
                if (field) {
                    if (!AddDeferredDelete(z, field->Id(), ePhDefField))
                        z->DeleteForceField(field->Id());
                }
            }
            const unsigned __int64 numevents = events.Used();
            for (unsigned __int64 i = 0; i < numevents; ++i) {
                CPhRegionEvent *event = events[i].ResolveRegionEvent();
                if (event) {
                    if (!AddDeferredDelete(z, event->Id(), ePhDefEvent))
                        z->DeleteRegionEvent(event->Id());
                }
            }
            const unsigned __int64 numscripts = scripts.Used();
            for (unsigned __int64 i = 0; i < numscripts; ++i) {
                CPhScript *script = scripts[i].ResolveScript();
                if (script) {
                    if (!AddDeferredDelete(z, script->Id(), ePhDefScript))
                        z->DeleteScript(script->Id());
                }
            }
            const unsigned __int64 numskel = skeletons.Used();
            for (unsigned __int64 i = 0; i < numskel; ++i) {
                CPhSkeleton *skel = skeletons[i].ResolveSkeleton();
                if (skel) {
                    if (!AddDeferredDelete(z, skel->Id(), ePhDefSkeleton))
                        z->DeleteSkeleton(skel->Id());
                }
            }
            const unsigned __int64 numpins = pins.Used();
            for (unsigned __int64 i = 0; i < numpins; ++i) {
                CPhPinConstraint *pin = pins[i].ResolvePinConstraint();
                if (pin) {
                    if (!AddDeferredDelete(z, pin->Id(), ePhDefPin))
                        z->DeletePinConstraint(pin->Id());
                }
            }
            const unsigned __int64 numcomps = compounds.Used();
            for (unsigned __int64 i = 0; i < numcomps; ++i) {
                CPhCompound *comp = compounds[i].ResolveCompound();
                if (comp) {
                    if (!AddDeferredDelete(z, comp->Id(), ePhDefCompound))
                        z->DeleteCompound(comp->Id());
                }
            }
            for (unsigned __int64 i = 0; i < usedbodies; ++i) {
                CPhBody *body = bodies[i].ResolveBody();
                if (body) {
                    if (!AddDeferredDelete(z, body->Id(), ePhDefBody))
                        z->DeleteBody(body->Id());
                }
            }
            z->MTUnlock();
        }
    }
    fields.RemoveAll();
    events.RemoveAll();
    skeletons.RemoveAll();
    plugs.RemoveAll();
    sockets.RemoveAll();
    pins.RemoveAll();
    compounds.RemoveAll();
    bodies.RemoveAll();
    namedevents.RemoveAllKeys();
    return CResourceInstance::Shutdown();
}
}

namespace NRadEngine {
void CPhysicsResourceInstance::Activate(unsigned int recursive, unsigned int deferred) {
    if (flags.True(2))
        return;
    flags.SetTo(2, 1);
    SetLocallyActive(1, recursive, deferred, 0);
}
}

namespace NRadEngine {
void CPhysicsResourceInstance::Deactivate(unsigned int recursive, unsigned int deferred) {
    if (flags.False(2))
        return;
    flags.SetTo(2, 0);
    SetLocallyActive(0, recursive, deferred, 0);
}
}
