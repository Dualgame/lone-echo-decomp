#include "physics/cphcompound.h"
#include <math.h>
#include <float.h>
#include "containers/csimpletable.h"
#include "archive/carchive.h"
#include "containers/cstackallocator.h"
#include "error/errormacros.h"
#include "numerics/c33matrix.h"
#include "numerics/c34matrix.h"
#include "numerics/cgeomath.h"
#include "numerics/cgeomath_impl.h"
#include "numerics/cmath.h"
#include "physics/cphbody.h"
#include "physics/cphzone.h"
#include "gs/cgmaterialfxresource.h"
#include "physics/phevents.h"
#include "threading/cthreaddata.h"
#include "threading/cthreadselect.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CPhCompound::type_ = RAD_SYM("physics|cphcompound");
}
#include "engine/libs/containers/cmemblock.h"

namespace NRadEngine {
void CPhCompound::SupportMap(unsigned __int64 index, const C3Vector &axis, C3Vector &support) const
{
    SPhAttachment &att = attach[index];
    if (att.Detached())
        return;
    if (att.item.Type() == CPhBody::Type_()) {
        CPhBody *body = att.item.ResolveBody();
        if (body && body->Active()) {
            C3Vector sp = body->SupportMap(axis);
            if (C3Vector::Dot(axis, sp) > C3Vector::Dot(axis, support))
                support = sp;
        }
    } else if (att.item.Type() == Type_()) {
        CPhCompound *comp = att.item.ResolveCompound();
        if (comp)
            for (unsigned __int64 i = 0; i < comp->attach.Used(); ++i)
                comp->SupportMap(i, axis, support);
    }
}
}

namespace NRadEngine {
void CPhCompound::GeoCOM(unsigned __int64 index, float priority, C3Vector &com, float &counter)
{
    SPhAttachment &att = attach[index];
    if (att.Detached())
        return;
    if (att.item.Type() == CPhBody::Type_()) {
        CPhBody *body = att.item.ResolveBody();
        if (body && body->Active()) {
            const float bodypri = body->StaticMode() ? INFINITY : body->Priority();
            if (bodypri == priority) {
                const float mass = body->DefMass();
                counter += mass;
                com += body->Geo().CenterOfMass() * mass;
            }
        }
    } else if (att.item.Type() == Type_()) {
        CPhCompound *comp = att.item.ResolveCompound();
        if (comp && comp->Priority() == priority) {
            const float mass = comp->Mass(priority);
            counter += mass;
            com += comp->GeoCOM(priority) * mass;
        }
    }
}
}

namespace NRadEngine {
C3Vector CPhCompound::GeoCOM(float priority)
{
    C3Vector com(0.0f);
    float mass = 0.0f;
    CPhBody *prox = proxy.ResolveBody();
    if (prox)
        return prox->Geo().CenterOfMass();
    for (unsigned __int64 i = 0; i < attach.Used(); ++i)
        GeoCOM(i, priority, com, mass);
    const float imass = 1.0f / mass;
    return mass > FLT_EPSILON ? com * imass : com;
}
}

namespace NRadEngine {
void CPhCompound::CacheGeoOffset(unsigned __int64 index, const C3Vector &geocom) {
    SPhAttachment &att = attach[index];
    if (att.Detached())
        return;
    if (att.item.Type() == CPhBody::Type_()) {
        CPhBody *body = att.item.ResolveBody();
        if (body) {
            att.geooff_ = body->Geo().CenterOfMass() - geocom;
            att.devacc_ = att.devcnt_ = 0.0f;
        }
    } else if (att.item.Type() == Type_()) {
        CPhCompound *comp = att.item.ResolveCompound();
        if (comp)
            comp->CacheGeoOffset(geocom);
    }
}
}

namespace NRadEngine {
void CPhCompound::CacheGeoOffset(const C3Vector &geocom) {
    RAD_ASSERT(SettingUp());
    if (proxy.ResolveBody())
        return;
    for (unsigned __int64 i = 0; i < attach.Used(); ++i)
        CacheGeoOffset(i, geocom);
}
}

namespace NRadEngine {
void CPhCompound::InertiaTensor(unsigned __int64 index, float priority, const C3Vector &com, C33Matrix &it)
{
    SPhAttachment &att = attach[index];
    if (att.Detached())
        return;
    if (att.item.Type() == CPhBody::Type_()) {
        CPhBody *body = att.item.ResolveBody();
        if (body && body->Active() && body->Priority() == priority) {
            C33Matrix tensor = body->InertiaTensor() * body->DefMass();
            CGeoMath::OffsetInertiaTensor(tensor, body->COMImmediate() - com, body->DefMass());
            it += tensor;
        }
    } else if (att.item.Type() == Type_()) {
        CPhCompound *comp = att.item.ResolveCompound();
        if (comp && comp->Priority() == priority)
            comp->InertiaTensor(priority, com, it);
    }
}
}

namespace NRadEngine {
void CPhCompound::InertiaTensor(float mass, const C3Vector &center, C33Matrix &inertia) {
    for (unsigned __int64 i = 0; i < attach.Used(); ++i)
        InertiaTensor(i, mass, center, inertia);
}
}
namespace NRadEngine {
void CPhCompound::PrepareOrientation(unsigned __int64 index, float priority, const C3Vector &com, C34Matrix &oepm)
{
    SPhAttachment &att = attach[index];
    if (att.Detached())
        return;
    if (att.item.Type() == CPhBody::Type_()) {
        CPhBody *body = att.item.ResolveBody();
        if (body && body->Active() && (body->Priority() == priority || (body->StaticMode() && priority == INFINITY))) {
            const float mass = body->DefMass();
            CGeoMath::PrepareOrientation(oepm, com, body->PRange(), body->OffRange(), att.geooff_, mass, CGeoMath::SCluster(), 0);
        }
    } else if (att.item.Type() == Type_()) {
        CPhCompound *comp = att.item.ResolveCompound();
        if (comp && comp->Priority() == priority)
            comp->PrepareOrientation(priority, com, oepm);
    }
}
}

namespace NRadEngine {

void CPhCompound::PrepareOrientation(float priority, const C3Vector &com, C34Matrix &oepm)
{
    for (unsigned __int64 i = 0; i < attach.Used(); ++i)
        PrepareOrientation(i, priority, com, oepm);
}
}

namespace NRadEngine {
void CPhCompound::BeginSubstep(float inviter, unsigned __int64 index) {
    SPhAttachment &att = attach[index];
    if (att.Detached())
        return;
    if (att.item.Type() == CPhBody::Type_()) {
        CPhBody *body = att.item.ResolveBody();
        if (body && body->Active())
            body->BeginSubstep(inviter);
    } else if (att.item.Type() == Type_()) {
        CPhCompound *comp = att.item.ResolveCompound();
        comp->BeginSubstep(inviter);
    }
}
}

namespace NRadEngine {
void CPhCompound::BeginSubstep(float inviter) {
    CPhBody *body = proxy.ResolveBody();
    if (body) {
        if (body->Active())
            body->BeginSubstep(inviter);
        return;
    }
    for (unsigned __int64 i = 0; i < attach.Used(); ++i)
        BeginSubstep(inviter, i);
}
}

namespace NRadEngine {
void CPhCompound::ApplyShapeMatching(CPhBody &body, SPhAttachment &att, const C3Vector &com, const C33Matrix &ori, float k, float inviter)
{
    RAD_ASSERT(body.Active() && body.DynamicMode());
    RAD_ASSERT(!body.Asleep() && body.Compound());
    RAD_ASSERT(!body.EarlyFailure());
    const CStreamTable<C3Vector> &poffsetp = body.Geo().ParticleOffsets();
    for (unsigned __int64 i = 0; i < body.particles.Used(); ++i) {
        CPhParticle &p = body.particles[i];
        C3Vector np = com + (poffsetp[i] + att.geooff_) * ori;
        if (!HasSphereEffects())
            np = CMath::Lerp(k, p.p, np);
        p.p = np;
    }
    body.RestrictPinnedParticles(inviter);
    if (body.PackedSphereEffect()) {
        body.orient.FromRotationMatrix(ori);
        body.comp = com + att.geooff_ * ori;
        body.compartp = body.comp;
        body.EffectSphereEnterCollisionState();
    }
}
}

namespace NRadEngine {
void CPhCompound::ApplyShapeMatching(unsigned __int64 i, const C3Vector &c, const C33Matrix &r, float a, float b) {
    SPhAttachment &at = attach[i];
    if (at.strain_ != -1.0f) {
        if (at.item.Type() == CPhBody::Type_()) {
            CPhBody *body = at.item.ResolveBody();
            if (body && body->Active()) ApplyShapeMatching(*body, at, c, r, a, b);
        } else if (at.item.Type() == type_) {
            CPhCompound *comp = at.item.ResolveCompound();
            if (comp) comp->ApplyShapeMatching(c, r, a, b);
        }
    }
}
}

namespace NRadEngine {
void CPhCompound::ApplyShapeMatching(const C3Vector &com, const C33Matrix &ori, float k, float inviter)
{
    CPhBody *prox = proxy.ResolveBody();
    if (prox) {
        ApplyShapeMatching(*prox, attach[proxidx], com, ori, k, inviter);
    } else {
        for (unsigned __int64 i = 0; i < attach.Used(); ++i)
            ApplyShapeMatching(i, com, ori, k, inviter);
    }
}
}

namespace NRadEngine {
void CPhCompound::ApplyImpulse(const C3Vector &at, const C3Vector &im, unsigned __int64 index, float imass, const C3Vector &com, const C33Matrix &iit) {
    SPhAttachment &att = attach[index];
    if (att.Detached())
        return;
    if (att.item.Type() == CPhBody::Type_()) {
        CPhBody *body = att.item.ResolveBody();
        if (body && body->Active())
            body->ApplyRigidImpulse_(at, im, imass, com, iit);
    } else if (att.item.Type() == CPhCompound::Type_()) {
        CPhCompound *comp = att.item.ResolveCompound();
        if (comp && comp->Active())
            comp->ApplyImpulse(at, im, imass, com, iit);
    }
}
}

namespace NRadEngine {
void CPhCompound::ApplyImpulse(const C3Vector &p, const C3Vector &imp, float s, const C3Vector &o, const C33Matrix &m) {
    for (unsigned __int64 i = 0; i < attach.Used(); ++i) ApplyImpulse(p, imp, i, s, o, m);
}
}

namespace NRadEngine {
static float Strain_(float deviation, float thresh, float min, float elapseds)
{
    const float strain = deviation / (elapseds * thresh);
    return strain < min ? 0.0f : elapseds * (strain - min) / (1.0f - min);
}
}

namespace NRadEngine {
void CPhCompound::AccumulateAttachmentDeviations()
{
    for (unsigned __int64 attidx = 0; attidx < attach.Used(); ++attidx) {
        SPhAttachment &att = attach[attidx];
        if (att.Detached())
            continue;
        att.devacc_ = 0.0f;
        att.devcnt_ = 0.0f;
        if (att.item.Type() == CPhBody::Type_()) {
            CPhBody *b = att.item.ResolveBody();
            if (b && b->Active() && b->AutomaticStrain()) {
                const unsigned __int64 used = b->NumParticles();
                const float pmass = b->DefMass() / (float)used;
                for (unsigned __int64 i = 0; i < used; ++i)
                    att.devacc_ += (b->predvelvects[i] - b->pvelvects[i]).Mag() * 0.5f * pmass;
                att.devcnt_ += b->DefMass();
            }
        } else if (att.item.Type() == Type_()) {
            CPhCompound *comp = att.item.ResolveCompound();
            if (comp)
                comp->AccumulateDeviation(att);
        }
    }
}
}

namespace NRadEngine {
void CPhCompound::AccumulateDeviation(SPhAttachment &dst) {
    AccumulateAttachmentDeviations();
    for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
        SPhAttachment &a = attach[i];
        if (a.strain_ != -1.0f) {
            dst.devcnt_ += a.devcnt_;
            dst.devacc_ += a.devacc_;
        }
    }
}
}

namespace NRadEngine {
unsigned int CPhCompound::BreakConnections()
{
    unsigned int broken = 0;
    const unsigned int tag = ItemZone().RTag_();
    for (unsigned __int64 i = 0; i < conns.Used(); ++i) {
        SPhAttConn &conn = conns[i];
        if (conn.Broken())
            continue;
        RAD_ASSERT(conn.rtag_ != tag);
        const SPhAttachment &att0 = attach[conn.a0];
        const SPhAttachment &att1 = attach[conn.a1];
        CPhBody *body0 = att0.item.Type() == CPhBody::Type_() ? att0.item.ResolveBody() : 0;
        CPhBody *body1 = att1.item.Type() == CPhBody::Type_() ? att1.item.ResolveBody() : 0;
        CPhCompound *comp0 = att0.item.Type() == Type_() ? att0.item.ResolveCompound() : 0;
        CPhCompound *comp1 = att1.item.Type() == Type_() ? att1.item.ResolveCompound() : 0;
        const unsigned int target0 = body0 || comp0;
        const unsigned int target1 = body1 || comp1;
        if (att0.Detached() || att1.Detached()) {
            conn.Break(tag);
            broken = 1;
        } else {
            const float accstr = att0.strain_ / att0.slim + att1.strain_ / att1.slim;
            if (!target0 || !target1 || accstr >= ConnectionBreakThreshold()) {
                conn.Break(tag);
                broken = 1;
            }
        }
        if (target0 && target1 && conn.Broken()) {
            C3Vector com0 = body0 ? body0->COMImmediate() : comp0->COMImmediate();
            C3Vector com1 = body1 ? body1->COMImmediate() : comp1->COMImmediate();
            C3Vector axis = com1 - com0;
            const float l = axis.Mag();
            if (l > 1.1920929e-07f)
                axis.Normalize();
            else
                axis = C3Vector(0.0f, 1.0f, 0.0f);
            C3Vector sep0 = body0 ? body0->SupportMap(axis) : comp0->SupportMap(axis);
            C3Vector sep1 = body1 ? body1->SupportMap(-axis) : comp1->SupportMap(-axis);
            C3Vector sloc = sep0 + (sep1 - sep0) * 0.5f;
            SPhCompoundEventRecord::SendConnectionBroken(Target(), att0.item, att1.item, sloc);
        }
    }
    return broken;
}
}

namespace NRadEngine {
void CPhCompound::PrepareConnectivityGraph(CSimpleTable<unsigned short> &gcount)
{
    CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
    CSimpleTable<unsigned short> tcount;
    tcount.AllocTemp(*alloc, attach.Used());

    for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
        SPhAttachment &att = attach[i];
        if (!att.Detached()) {
            att.group_ = (unsigned short)tcount.Used();
            tcount.Grow(1);
        }
    }

    unsigned int swapped = 0;
    do {
        swapped = 0;
        for (unsigned __int64 i = 0; i < conns.Used(); ++i) {
            const SPhAttConn &conn = conns[i];
            if (conn.Broken())
                continue;
            SPhAttachment &att0 = attach[conn.a0];
            SPhAttachment &att1 = attach[conn.a1];
            if (att0.group_ < att1.group_) {
                tcount[att0.group_] += 1;
                tcount[att1.group_] -= 1;
                att1.group_ = att0.group_;
                swapped = 1;
            } else if (att0.group_ > att1.group_) {
                tcount[att1.group_] += 1;
                tcount[att0.group_] -= 1;
                att0.group_ = att1.group_;
                swapped = 1;
            }
        }
    } while (swapped);

    for (unsigned __int64 i = 0; i < tcount.Used(); ++i) {
        if (tcount[i] > 0) {
            const unsigned short group = (unsigned short)gcount.Used();
            for (unsigned __int64 j = 0; j < attach.Used(); ++j) {
                SPhAttachment &att = attach[j];
                if (att.group_ == i)
                    att.group_ = group;
            }
            gcount.Grow(tcount[i]);
        }
    }
    tcount.FreeTemp(*alloc);
}
}

namespace NRadEngine {
void CPhCompound::SpawnCompound(const CSimpleTable<unsigned short> &igroup, unsigned short group) {
    RAD_ASSERT(igroup.Used() > 1);
    RAD_ASSERT(LocalMode() == false);
    CPhZone &zone = ItemZone();
    zone.NextRTag();
    CPhCompound &comp = zone.Compound(zone.CreateCompound());
    comp.BeginSetup(igroup.Used());
    comp.SetName(Name());
    if (fx.Initialized() && fx.Loaded()) {
        CArchive *archive = CThreadSelect<CArchive, 1>::Instance();
        if (fx.Resource() && fx.Resource()->Archive())
            archive = fx.Resource()->Archive();
        CArchiveSelect sel(archive);
        comp.SetFx(fx.AssetID());
    }
    comp.SetContext(Context());
    comp.SetKillSelfWhenEmpty(KillSelfWhenEmpty());
    comp.SetResetKillsDetached(ResetKillsDetached());
    comp.SetFractureAsEffect(FractureAsEffect());
    comp.SetShapeMatchingStrength(ShapeMatchingStrength());
    SPhAttachment to;
    for (unsigned __int64 i = 0; i < igroup.Used(); ++i) {
        SPhAttachment &from = attach[igroup[i]];
        RAD_ASSERT(!from.Detached() && from.group_ == group);
        to = from;
        from.rtag_ = zone.RTag_();
        from.i_ = (unsigned short)i;
        Detach(igroup[i], 1);
        comp.Attach(i, to);
    }
    comp.EndSetup();
    comp.PrepareFirst();
    unsigned __int64 used = conns.Used();
    unsigned __int64 i = used;
    RAD_ASSERT(comp.conns.Used() == 0);
    comp.SetConnectionBreakThreshold(ConnectionBreakThreshold());
    while (i--) {
        SPhAttConn &conn = conns[i];
        if (conn.Broken())
            continue;
        SPhAttachment &att0 = attach[conn.a0];
        SPhAttachment &att1 = attach[conn.a1];
        if (att0.rtag_ != zone.RTag_() || att1.rtag_ != zone.RTag_())
            continue;
        RAD_ASSERT(att0.Detached() && att1.Detached());
        RAD_ASSERT(att0.group_ == group && att1.group_ == group);
        comp.conns.Grow(SPhAttConn(att0.i_, att1.i_));
        --used;
        const SPhAttConn last = conns[used];
        conns[i] = last;
    }
    conns.SetUsed(used);
    RAD_ASSERT(comp.IsRoot() && comp.LocalMode() == false);
    if (FractureAsEffect() || EffectCompound())
        comp.SetEffectCompound(1);
    else
        comp.SetDynamicMode(1);
    comp.ValidateCompoundPlacement(*this);
    SPhCompoundEventRecord::Send(SPhCompoundEventRecord::EEvent(2), Target(), comp.Target(), 0.0f, 0.0f, 0.0f);
}
}

namespace NRadEngine {
void CPhCompound::ProcessConnectedGroup(unsigned short group, unsigned short count)
{
    CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
    CSimpleTable<unsigned short> igroup;
    igroup.AllocTemp(*alloc, count);

    unsigned int candetach = 1;
    for (unsigned __int64 i = 0; candetach && i < attach.Used(); ++i) {
        SPhAttachment &att = attach[i];
        if (att.Detached())
            continue;
        if (att.group_ == group) {
            if (att.sthresh == INFINITY)
                candetach = 0;
            igroup.Grow((unsigned short)i);
        }
    }

    if (candetach) {
        if (count > 1) {
            SpawnCompound(igroup, group);
        } else {
            SPhAttachment &att = attach[igroup[0]];
            if (att.item.Type() == CPhBody::Type_())
                DetachBodyAt(igroup[0], 1);
            else if (att.item.Type() == Type_())
                DetachCompoundAt(igroup[0], 1);
        }
    }
    igroup.FreeTemp(*alloc);
}
}

namespace NRadEngine {
void CPhCompound::ProcessConnections()
{
    if (!conns.Used() || !attach.Used())
        return;
    if (!BreakConnections())
        return;
    CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
    CSimpleTable<unsigned short> gcount;
    gcount.AllocTemp(*alloc, attach.Used());
    PrepareConnectivityGraph(gcount);
    if (gcount.Used() > 1) {
        for (unsigned __int64 i = 0; i < gcount.Used(); ++i)
            ProcessConnectedGroup((unsigned short)i, gcount[i]);
    }
    gcount.FreeTemp(*alloc);
}
}

namespace NRadEngine {

void CPhCompound::ProcessGlobalStrain(float elapseds, unsigned int accumulate)
{
    if (accumulate)
        AccumulateAttachmentDeviations();

    for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
        SPhAttachment &att = attach[i];
        if (att.Detached())
            continue;
        if (att.devcnt_ > 0.0f) {
            const float prev = att.strain_;
            att.strain_ += Strain_(att.devacc_ / att.devcnt_, att.sthresh, att.smin, elapseds);
            if (prev < att.strain_)
                SPhCompoundEventRecord::Send(SPhCompoundEventRecord::eStrain, Target(), att.item, att.strain_ - prev, att.strain_, att.slim);
        }
    }

    float highestload = -INFINITY;
    for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
        const SPhAttachment &att = attach[i];
        if (att.Detached() || att.strain_ < att.slim)
            continue;
        if (highestload < att.loadp)
            highestload = att.loadp;
    }

    for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
        const SPhAttachment &att = attach[i];
        if (att.Detached() || (att.strain_ < att.slim && highestload <= att.loadp))
            continue;
        if (att.item.Type() == CPhBody::Type_())
            DetachBodyAt(i, 1);
        else if (att.item.Type() == Type_())
            DetachCompoundAt(i, 1);
    }
}
}

namespace NRadEngine {
void CPhCompound::ProcessLocalStrain(float elapseds)
{
    CPhZone &zone = ItemZone();
    zone.NextRTag();

    for (unsigned __int64 i = 0; i < pconstr.Used(); ++i) {
        SPhPartRangeAddtl &addtl = paddtls[i];
        if (addtl.Detached())
            continue;
        const float prev = addtl.strain_;
        if (addtl.devcnt_ > 0.0f)
            addtl.strain_ += Strain_(addtl.devacc_ / addtl.devcnt_, addtl.sthresh_, addtl.smin_, elapseds);
        if (addtl.strain_ < addtl.slim_) {
            const SPhCompoundData::SPartRange &range = pconstr[i];
            for (unsigned __int64 j = 0; j < range.count; ++j) {
                const SPhCompoundData::SPartRef &ref = pcdefin[range.start + j];
                SPhAttachment &att = attach[ref.body];
                att.rtag_ = zone.RTag_();
                if (prev < addtl.strain_)
                    SPhCompoundEventRecord::Send(SPhCompoundEventRecord::eStrain, Target(), att.item, addtl.strain_ - prev, addtl.strain_, addtl.slim_);
            }
        } else {
            addtl.SetDetached();
        }
    }

    float highestload = -INFINITY;
    for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
        const SPhAttachment &att = attach[i];
        if (att.Detached() || att.rtag_ == zone.RTag_())
            continue;
        if (highestload < att.loadp)
            highestload = att.loadp;
    }

    for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
        const SPhAttachment &att = attach[i];
        if (att.Detached() || (att.rtag_ == zone.RTag_() && highestload <= att.loadp))
            continue;
        if (att.item.Type() == CPhBody::Type_())
            DetachBodyAt(i, 1);
        else if (att.item.Type() == Type_())
            DetachCompoundAt(i, 1);
    }
}
}

namespace NRadEngine {

void CPhCompound::DeferredEvaluation()
{
    opts.mustevaluate = 0;
    C3Vector com = COMImmediate();
    if (conns.Used())
        ProcessConnections();
    if (StaticMode()) {
        for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
            SPhAttachment &att = attach[i];
            if (att.Detached())
                continue;
            if (att.item.Type() == CPhBody::Type_())
                FailDetachBodyAt(i);
            else if (att.item.Type() == Type_())
                FailDetachCompoundAt(i);
        }
    }
    if (CurrentAttachPercent() < DetachAllPercent() || (proxidx != (unsigned __int64)-1 && attach[proxidx].Detached()))
        DetachAll(com, 1);
}
}

namespace NRadEngine {
void CPhCompound::DeferredFinalization()
{
    if (KillSelfWhenEmpty() && !HasValidAttachments()) {
        if (KillControllerWhenDying()) {
            CPhBody *controller = Controller().ResolveBody();
            if (controller)
                ItemZone().DeleteBody(controller->Id());
        }
        ItemZone().DeleteCompound(Id());
    }
}
}

namespace NRadEngine {
void CPhCompound::PrepareParticleSkinning(unsigned __int64 locmodeidx, C34Matrix &mat)
{
    C34Matrix xform(0.0f);
    const SPhCompoundData::SPartRange &range = pconstr[locmodeidx];
    const SPhPartRangeAddtl &addtl = paddtls[locmodeidx];
    if (addtl.Detached())
        return;
    const float invcount = 1.0f / (float)range.count;
    for (unsigned __int64 j = 0; j < range.count; ++j) {
        const SPhCompoundData::SPartRef &ref = pcdefin[range.start + j];
        SPhAttachment &att = attach[ref.body];
        if (att.Detached())
            return;
        CPhBody *b = att.item.ResolveBody();
        if (!b || !b->Active())
            return;
        b->PrepareParticleSkinning(ref.part, xform);
    }
    xform.Row3() *= invcount;
    mat = range.qqinv * xform;
}
}

namespace NRadEngine {
void CPhCompound::Detach(unsigned __int64 index, unsigned int onlybasic)
{
    SPhAttachment &att = attach[index];
    if (att.Detached())
        return;
    att.SetDetached();
    opts.mustevaluate = 1;
    if (att.item.Type() == CPhBody::Type_()) {
        CPhBody *body = att.item.ResolveBody();
        if (body) {
            if (body->Controller() == body->compound)
                body->SetController(CPhTarget());
            body->compound.Reset();
            body->compoundi = 0xffff;
            if (!onlybasic) {
                if (EffectCompound() || att.opts.detacheffect)
                    body->SetEffectBody();
                else if (att.opts.detachstatic)
                    body->SetStaticMode();
                else
                    body->SetDynamicMode();
            }
        }
    } else if (att.item.Type() == Type_()) {
        CPhCompound *comp = att.item.ResolveCompound();
        if (comp) {
            if (comp->Controller() == comp->compound)
                comp->SetController(CPhTarget());
            comp->compound.Reset();
            comp->compoundi = 0xffff;
            if (!onlybasic) {
                if (EffectCompound() || att.opts.detacheffect)
                    comp->SetEffectCompound(1);
                else if (att.opts.detachstatic)
                    comp->SetStaticMode(1);
                else
                    comp->SetDynamicMode(1);
                comp->WakeUp();
            }
        }
    }
}
}

namespace NRadEngine {
void CPhCompound::ValidateBodyPlacement(unsigned __int64 index, CPhBody &against) {
    SPhAttachment &att = attach[index];
    if (att.Detached())
        return;
    if (att.item.Type() == CPhBody::Type_()) {
        CPhBody *body = att.item.ResolveBody();
        if (body && body->Id() != against.Id() && body->Active() && (!against.EffectBody() || att.sthresh == INFINITY)) {
            if (body->Hull(0xffff).Intersects(against.Hull(0xffff)) && CPhBody::BodiesIntersect(*body, against, 0, 0xffff))
                against.SetWarped(0, 0);
        }
    } else if (att.item.Type() == Type_()) {
        CPhCompound *comp = att.item.ResolveCompound();
        if (comp)
            comp->ValidateBodyPlacement(against);
    }
}
}

namespace NRadEngine {
void CPhCompound::ValidateBodyPlacement(CPhBody &against) {
    if (!against.Active())
        return;
    for (unsigned __int64 i = 0; i < attach.Used(); ++i)
        ValidateBodyPlacement(i, against);
}
}

namespace NRadEngine {
void CPhCompound::ValidateCompoundPlacement(CPhCompound &against)
{
    for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
        SPhAttachment &att = attach[i];
        if (att.Detached())
            continue;
        if (att.item.Type() == CPhBody::Type_()) {
            CPhBody *body = att.item.ResolveBody();
            if (body && body->Active())
                against.ValidateBodyPlacement(*body);
        } else if (att.item.Type() == Type_()) {
            CPhCompound *comp = att.item.ResolveCompound();
            if (comp)
                comp->ValidateCompoundPlacement(against);
        }
    }
}
}

namespace NRadEngine {
unsigned int CPhCompound::HasEffects(unsigned __int64 index) const {
    const SPhAttachment &att = attach[index];
    if (att.Detached())
        return 0;
    if (att.item.Type() == CPhBody::Type_()) {
        const CPhBody *body = att.item.ResolveBody();
        if (body)
            return body->EffectBody();
    } else if (att.item.Type() == Type_()) {
        const CPhCompound *comp = att.item.ResolveCompound();
        if (comp)
            return comp->HasEffects();
    }
    return 0;
}
}

namespace NRadEngine {
void CPhCompound::SetMode(unsigned __int64 index, unsigned int dynamic, unsigned int effect)
{
    SPhAttachment &att = attach[index];
    if (att.Detached())
        return;
    if (att.item.Type() == CPhBody::Type_()) {
        CPhBody *body = att.item.ResolveBody();
        if (body) {
            if (effect) {
                body->SetEffectBody_();
                if (body->PackedSphereEffect())
                    opts.hassphereeffects = 1;
                else
                    opts.hassofteffects = 1;
            } else if (dynamic) {
                body->SetDynamicMode_();
            } else {
                body->SetStaticMode_();
            }
        }
    } else if (att.item.Type() == Type_()) {
        CPhCompound *comp = att.item.ResolveCompound();
        if (comp) {
            if (effect) {
                comp->SetEffectCompound(0);
                if (comp->opts.hassphereeffects)
                    opts.hassphereeffects = 1;
                if (comp->opts.hassofteffects)
                    opts.hassofteffects = 1;
            } else if (dynamic) {
                comp->SetDynamicMode(0);
            } else {
                comp->SetStaticMode(0);
            }
        }
    }
}
}

namespace NRadEngine {
void CPhCompound::CountIterations(unsigned __int64 index) {
    SPhAttachment &att = attach[index];
    if (att.Detached())
        return;
    if (att.item.Type() == CPhBody::Type_()) {
        CPhBody *body = att.item.ResolveBody();
        if (body && body->Active())
            iters = CMath::Max(iters, (unsigned int)body->Iterations());
    } else if (att.item.Type() == Type_()) {
        CPhCompound *comp = att.item.ResolveCompound();
        if (comp) {
            comp->CountIterations();
            iters = CMath::Max(iters, (unsigned int)comp->Iterations());
        }
    }
}
}
namespace NRadEngine {
void CPhCompound::Priority(unsigned __int64 index, float &highest) const
{
    SPhAttachment &att = attach[index];
    if (att.Detached())
        return;
    float priority = highest;
    if (att.item.Type() == CPhBody::Type_()) {
        CPhBody *body = att.item.ResolveBody();
        if (body && body->Active())
            priority = body->StaticMode() ? INFINITY : body->Priority();
    } else if (att.item.Type() == Type_()) {
        CPhCompound *comp = att.item.ResolveCompound();
        if (comp)
            priority = comp->Priority();
    }
    if (priority > highest)
        highest = priority;
}
}

namespace NRadEngine {
void CPhCompound::Mass(unsigned __int64 index, float priority, float &mass) const {
    const SPhAttachment &att = attach[index];
    if (att.Detached())
        return;
    if (att.item.Type() == CPhBody::Type_()) {
        const CPhBody *body = att.item.ResolveBody();
        if (body && body->Active() && body->Priority() == priority)
            mass += body->DefMass();
    } else if (att.item.Type() == Type_()) {
        const CPhCompound *comp = att.item.ResolveCompound();
        if (comp && comp->Priority() == priority)
            mass += comp->Mass(priority);
    }
}
}

namespace NRadEngine {
void CPhCompound::COMImmediate(unsigned __int64 index, float priority, C3Vector &com, float &counter) const
{
    SPhAttachment &att = attach[index];
    if (att.Detached())
        return;
    if (att.item.Type() == CPhBody::Type_()) {
        CPhBody *body = att.item.ResolveBody();
        if (body && body->Active() && (body->Priority() == priority || (body->StaticMode() && priority == INFINITY))) {
            const float mass = body->DefMass();
            counter += mass;
            com += CGeoMath::CenterOfMassParticle(body->PRange()) * mass;
        }
    } else if (att.item.Type() == Type_()) {
        CPhCompound *comp = att.item.ResolveCompound();
        if (comp && comp->Priority() == priority) {
            const float mass = comp->Mass(priority);
            counter += mass;
            com += comp->COMImmediate(priority) * mass;
        }
    }
}
}

namespace NRadEngine {

float CPhCompound::Priority() const
{
    RAD_ASSERT(SettingUp() == false);
    float priority = -INFINITY;
    CPhBody *prox = proxy.ResolveBody();
    if (prox)
        return prox->Priority();
    for (unsigned __int64 i = 0; i < attach.Used(); ++i)
        Priority(i, priority);
    return priority;
}
}

namespace NRadEngine {
void CPhCompound::Hull(unsigned __int64 index, CKDop<3> &hull) const
{
    const SPhAttachment &att = attach[index];
    if (att.Detached())
        return;
    if (att.item.Type() == CPhBody::Type_()) {
        CPhBody *body = att.item.ResolveBody();
        if (body && body->Active())
            hull.Unite(body->Hull(0xffff));
    } else if (att.item.Type() == Type_()) {
        CPhCompound *comp = att.item.ResolveCompound();
        if (comp)
            hull.Unite(comp->Hull());
    }
}
}

namespace NRadEngine {
unsigned int CPhCompound::GoToSleep()
{
    opts.sleeping = 0;
    for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
        SPhAttachment &att = attach[i];
        if (att.Detached())
            continue;
        if (att.item.Type() == CPhBody::Type_()) {
            CPhBody *body = att.item.ResolveBody();
            if (body && body->Active()) {
                if (body->EffectBody() && body->HasMotion())
                    return 0;
                else if (!body->EffectBody() && !body->Asleep())
                    return 0;
            }
        } else if (att.item.Type() == Type_()) {
            CPhCompound *comp = att.item.ResolveCompound();
            if (comp && !comp->GoToSleep())
                return 0;
        }
    }
    opts.sleeping = 1;
    return 1;
}
}

namespace NRadEngine {
void CPhCompound::BeAwake_(unsigned int restart)
{
    if (Asleep()) {
        opts.sleeping = 0;
        for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
            SPhAttachment &att = attach[i];
            if (att.Detached())
                continue;
            if (att.item.Type() == CPhBody::Type_()) {
                CPhBody *body = att.item.ResolveBody();
                if (body && body->Active())
                    body->BeAwake_(restart, 0);
            } else if (att.item.Type() == Type_()) {
                CPhCompound *comp = att.item.ResolveCompound();
                if (comp && comp->Asleep())
                    comp->BeAwake_(restart);
            }
        }
    }
    CPhCompound *parent = Compound();
    if (parent)
        parent->BeAwake_(restart);
}
}

namespace NRadEngine {
void CPhCompound::ForceAwake_(unsigned int restart)
{
    opts.sleeping = 0;
    for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
        SPhAttachment &att = attach[i];
        if (att.Detached())
            continue;
        if (att.item.Type() == CPhBody::Type_()) {
            CPhBody *body = att.item.ResolveBody();
            if (body && body->Active())
                body->BeAwake_(restart, 0);
        } else if (att.item.Type() == Type_()) {
            CPhCompound *comp = att.item.ResolveCompound();
            if (comp)
                comp->ForceAwake_(restart);
        }
    }
}
}

namespace NRadEngine {
void CPhCompound::ValidateShapeMatchData()
{
    RAD_ASSERT(SettingUp() == false);
    if (opts.shapematchdata)
        return;
    priority_ = Priority();
    geocom_ = GeoCOM(priority_);
    CacheGeoOffset(geocom_);
    opts.shapematchdata = 1;
}
}

namespace NRadEngine {
void CPhCompound::ValidatePointMatchData()
{
    if (opts.pointmatchdata)
        return;
    for (unsigned __int64 i = 0; i < pconstr.Used(); ++i) {
        SPhPartRangeAddtl &addtl = paddtls[i];
        if (addtl.Detached())
            continue;
        addtl.priority_ = -INFINITY;
        addtl.devcnt_ = 0.0f;
        addtl.devacc_ = 0.0f;
        const SPhCompoundData::SPartRange &range = pconstr[i];
        for (unsigned __int64 j = 0; j < range.count; ++j) {
            const SPhCompoundData::SPartRef &ref = pcdefin[range.start + j];
            SPhAttachment &att = attach[ref.body];
            if (att.Detached())
                continue;
            CPhBody *body = att.item.ResolveBody();
            if (body && body->Active())
                addtl.priority_ = CMath::Max(addtl.priority_, body->Priority());
        }
    }
    opts.pointmatchdata = 1;
}
}

namespace NRadEngine {
void CPhCompound::ApplyPointMatching(float)
{
    ValidatePointMatchData();
    for (unsigned __int64 i = 0; i < pconstr.Used(); ++i) {
        SPhPartRangeAddtl &addtl = paddtls[i];
        if (addtl.Detached() || addtl.priority_ == -INFINITY)
            continue;
        C3Vector com(0.0f);
        float totmass = 0.0f;
        const SPhCompoundData::SPartRange &range = pconstr[i];
        for (unsigned __int64 j = 0; j < range.count; ++j) {
            const SPhCompoundData::SPartRef &ref = pcdefin[range.start + j];
            SPhAttachment &att = attach[ref.body];
            if (att.Detached()) {
                addtl.SetDetached();
                break;
            }
            CPhBody *body = att.item.ResolveBody();
            if (!body) {
                addtl.SetDetached();
                break;
            }
            if (body->Active() && body->Priority() == addtl.priority_) {
                const C3Vector &p = body->particles[ref.part].p;
                const float mass = body->Mass();
                com += p * mass;
                totmass += mass;
            }
        }
        if (addtl.Detached())
            continue;
        com = com * (1.0f / totmass);
        for (unsigned __int64 j = 0; j < range.count; ++j) {
            const SPhCompoundData::SPartRef &ref = pcdefin[range.start + j];
            SPhAttachment &att = attach[ref.body];
            if (att.Detached())
                continue;
            CPhBody *body = att.item.ResolveBody();
            if (body && body->Active()) {
                C3Vector &p = body->particles[ref.part].p;
                addtl.devcnt_ += 1.0f;
                addtl.devacc_ += (p - com).Mag();
                p = com;
            }
        }
    }
}
}

namespace NRadEngine {

void CPhCompound::ComputeFrame()
{
    ValidateShapeMatchData();
    if (priority_ == -INFINITY)
        return;
    CPhBody *prox = proxy.ResolveBody();
    if (prox) {
        prox->UpdateCachedMassProperties(0, 1, 0);
        prox->UpdateCachedOrientation();
        com_ = prox->COMImmediate();
        ori_ = prox->OrientImmediate();
    } else {
        com_ = COMImmediate(priority_);
        C34Matrix oepm(0.0f);
        PrepareOrientation(priority_, com_, oepm);
        ori_ = CGeoMath::FinalizeOrientation(oepm, eigen);
    }
}
}

namespace NRadEngine {
void CPhCompound::ApplyShapeMatching(float dt) {
    BeginSubstep(dt);
    ComputeFrame();
    C33Matrix ori(false);
    ToRotation_(ori_, ori);
    ApplyShapeMatching(com_, ori, CGeoMath::LinearizeStrength(shapek, dt), dt);
}
}

namespace NRadEngine {
void CPhCompound::InitializePointMatching()
{
    for (unsigned __int64 i = 0; i < pconstr.Used(); ++i) {
        SPhPartRangeAddtl &addtl = paddtls[i];
        addtl.priority_ = -INFINITY;
        addtl.strain_ = 0.0f;
        addtl.devcnt_ = 0.0f;
        addtl.devacc_ = 0.0f;
        addtl.slim_ = 0.0f;
        addtl.smin_ = 0.0f;
        addtl.sthresh_ = 0.0f;
        const SPhCompoundData::SPartRange &range = pconstr[i];
        for (unsigned __int64 j = 0; j < range.count; ++j) {
            const SPhCompoundData::SPartRef &ref = pcdefin[range.start + j];
            SPhAttachment &att = attach[ref.body];
            if (addtl.sthresh_ < att.sthresh)
                addtl.sthresh_ = att.sthresh;
            if (addtl.smin_ < att.smin)
                addtl.smin_ = att.smin;
            if (addtl.slim_ < att.slim)
                addtl.slim_ = att.slim;
            CPhBody *b = att.item.ResolveBody();
            if (b) {
                if (!b->locmodeidx.Used()) {
                    b->locmodeidx.Reset(0, b->NumParticles());
                    b->locmodeidx.GrowAll(0xffffffff);
                }
                b->locmodeidx[ref.part] = (unsigned int)i;
            }
        }
    }
}
}

namespace NRadEngine {
void CPhCompound::ProjectInternalConstraints(float inviter) {
    if (LocalMode())
        ApplyPointMatching(inviter);
    else
        ApplyShapeMatching(inviter);
}
}

namespace NRadEngine {
void CPhCompound::ClearAccumulators() {
    if (proxy.ResolveBody()) {
        SPhAttachment &p = attach[proxidx];
        p.devacc_ = 0.0f;
        p.devcnt_ = 0.0f;
    } else {
        for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
            SPhAttachment &a = attach[i];
            if (!a.Detached()) {
                a.devacc_ = 0.0f;
                a.devcnt_ = 0.0f;
                if (a.item.Type() == type_) {
                    if (CPhCompound *c = a.item.ResolveCompound()) c->ClearAccumulators();
                }
            }
        }
    }
}
}
namespace NRadEngine {
static unsigned int TestDOPs(CKDop<3> dop0, CKDop<3> dop1, float d)
{
    dop0.Stretch(d);
    dop1.Stretch(d);
    return dop0.Intersects(dop1);
}
}

namespace NRadEngine {
static unsigned int CloseEnoughSpheres(const CPhBody &b0, const CPhBody &b1, float d)
{
    if (!b0.PackedSphereEffect() || !b1.PackedSphereEffect())
        return 0;
    CPhBodyReadParticles read0(b0);
    CPhBodyReadParticles read1(b1);
    const CTable<CPhParticle> &particles0 = read0.Particles();
    const CTable<CPhParticle> &particles1 = read1.Particles();
    const unsigned __int64 count0 = particles0.Used();
    const unsigned __int64 count1 = particles1.Used();
    const float sqd = d * d;
    for (unsigned __int64 i = 0; i < count0; ++i) {
        const C3Vector &p0 = particles0[i].p;
        for (unsigned __int64 j = 0; j < count1; ++j)
            if ((particles1[j].p - p0).SquaredMag() < sqd)
                return 1;
    }
    return 0;
}
}

namespace NRadEngine {
static unsigned int CloseEnoughPartsToTris(const CPhBody &b0, const CPhBody &b1, float d)
{
    if (!b1.Geo().HasFull())
        return 0;
    CPhBodyReadParticles read0(b0);
    CPhBodyReadParticles read1(b1);
    const CTable<CPhParticle> &particles0 = read0.Particles();
    const CTable<CPhParticle> &particles1 = read1.Particles();
    const CStreamTable<CPhTriangle> &tris1 = b1.Geo().Full().triangles;
    const unsigned __int64 count0 = particles0.Used();
    const unsigned __int64 count1 = tris1.Used();
    const float sqd = d * d;
    for (unsigned __int64 i = 0; i < count0; ++i) {
        const C3Vector &p0 = particles0[i].p;
        for (unsigned __int64 j = 0; j < count1; ++j) {
            const CPhTriangle &tri1 = tris1[j];
            const C3Vector &t0 = particles1[tri1.p0].p;
            const C3Vector &t1 = particles1[tri1.p1].p;
            const C3Vector &t2 = particles1[tri1.p2].p;
            const C3Vector closest = CGeoMath::ClosestTrianglePoint(p0, t0, t1, t2);
            if ((p0 - closest).SquaredMag() < sqd)
                return 1;
        }
    }
    return 0;
}
}

namespace NRadEngine {
static unsigned int CloseEnoughEdges(const CPhBody &b0, const CPhBody &b1, float d)
{
    if (b0.PackedSphereEffect() || b1.PackedSphereEffect())
        return 0;
    RAD_ASSERT(b0.Geo().HasFull());
    RAD_ASSERT(b1.Geo().HasFull());
    CPhBodyReadParticles read0(b0);
    CPhBodyReadParticles read1(b1);
    const CTable<CPhParticle> &particles0 = read0.Particles();
    const CTable<CPhParticle> &particles1 = read1.Particles();
    const CStreamTable<CPhEdge> &edges0 = b0.Geo().Full().edges;
    const CStreamTable<CPhEdge> &edges1 = b1.Geo().Full().edges;
    const unsigned __int64 count0 = edges0.Used();
    const unsigned __int64 count1 = edges1.Used();
    C3Vector ep(false);
    C3Vector fp(false);
    float ew;
    float fw;
    for (unsigned __int64 i = 0; i < count0; ++i) {
        const CPhEdge &edge0 = edges0[i];
        const C3Vector &e0p0 = particles0[edge0.p0].p;
        const C3Vector &e0p1 = particles0[edge0.p1].p;
        for (unsigned __int64 j = 0; j < count1; ++j) {
            const CPhEdge &edge1 = edges1[j];
            const C3Vector &e1p0 = particles1[edge1.p0].p;
            const C3Vector &e1p1 = particles1[edge1.p1].p;
            if (CGeoMath::EdgeCollision(e0p0, e0p1, e1p0, e1p1, ep, fp, ew, fw, d))
                return 1;
        }
    }
    return 0;
}
}

namespace NRadEngine {
static unsigned int CloseEnoughSphereEdges(const CPhBody &b0, const CPhBody &b1, float d)
{
    if (!b0.PackedSphereEffect() || b1.PackedSphereEffect())
        return 0;
    RAD_ASSERT(b1.Geo().HasFull());
    CPhBodyReadParticles read0(b0);
    CPhBodyReadParticles read1(b1);
    const CTable<CPhParticle> &particles0 = read0.Particles();
    const CTable<CPhParticle> &particles1 = read1.Particles();
    const CStreamTable<CPhEdge> &edges1 = b1.Geo().Full().edges;
    const unsigned __int64 count0 = particles0.Used();
    const unsigned __int64 count1 = edges1.Used();
    const float sqd = d * d;
    for (unsigned __int64 i = 0; i < count0; ++i) {
        const C3Vector &p0 = particles0[i].p;
        for (unsigned __int64 j = 0; j < count1; ++j) {
            const CPhEdge &edge1 = edges1[j];
            const C3Vector &e1p0 = particles1[edge1.p0].p;
            const C3Vector &e1p1 = particles1[edge1.p1].p;
            float t;
            const C3Vector closest = CGeoMath::ClosestPointOnSegment(e1p0, e1p1, p0, t);
            if ((p0 - closest).SquaredMag() < sqd)
                return 1;
        }
    }
    return 0;
}
}

namespace NRadEngine {

unsigned int CPhCompound::AreConnected(const CPhBody &b0, const CPhBody &b1, float d)
{
    RAD_ASSERT(b0.Id() != b1.Id());
    if (!TestDOPs(b0.Hull(0xffff), b1.Hull(0xffff), d))
        return 0;
    if (b0.PackedSphereEffect())
        d += b0.Geo().Sphere().sphradius;
    if (b1.PackedSphereEffect())
        d += b1.Geo().Sphere().sphradius;
    if (CloseEnoughSpheres(b0, b1, d))
        return 1;
    if (CloseEnoughPartsToTris(b0, b1, d) || CloseEnoughPartsToTris(b1, b0, d))
        return 1;
    if (CloseEnoughEdges(b0, b1, d))
        return 1;
    if (CloseEnoughSphereEdges(b0, b1, d) || CloseEnoughSphereEdges(b1, b0, d))
        return 1;
    return 0;
}
}

namespace NRadEngine {
unsigned int CPhCompound::AreConnected(const CPhBody &b, const CPhCompound &c, float d)
{
    if (!TestDOPs(b.Hull(0xffff), c.Hull(), d))
        return 0;
    for (unsigned __int64 i = 0; i < c.attach.Used(); ++i) {
        const SPhAttachment &att = c.attach[i];
        if (att.Detached())
            continue;
        if (att.item.Type() == CPhBody::Type_()) {
            CPhBody *body = att.item.ResolveBody();
            if (body && AreConnected(b, *body, d))
                return 1;
        } else if (att.item.Type() == Type_()) {
            CPhCompound *comp = att.item.ResolveCompound();
            if (comp && AreConnected(b, *comp, d))
                return 1;
        }
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CPhCompound::AreConnected(const CPhCompound &c0, const CPhCompound &c1, float d)
{
    if (!TestDOPs(c0.Hull(), c1.Hull(), d))
        return 0;
    for (unsigned __int64 i = 0; i < c0.attach.Used(); ++i) {
        const SPhAttachment &att0 = c0.attach[i];
        if (att0.Detached())
            continue;
        for (unsigned __int64 j = 0; j < c1.attach.Used(); ++j) {
            const SPhAttachment &att1 = c1.attach[j];
            if (att1.Detached())
                continue;
            if (AreConnected(att0, att1, d))
                return 1;
        }
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CPhCompound::AreConnected(const SPhAttachment &a0, const SPhAttachment &a1, float d)
{
    CPhBody *body0 = 0;
    CPhBody *body1 = 0;
    CPhCompound *comp0 = 0;
    CPhCompound *comp1 = 0;
    if (a0.item.Type() == CPhBody::Type_())
        body0 = a0.item.ResolveBody();
    else if (a0.item.Type() == Type_())
        comp0 = a0.item.ResolveCompound();
    if (a1.item.Type() == CPhBody::Type_())
        body1 = a1.item.ResolveBody();
    else if (a1.item.Type() == Type_())
        comp1 = a1.item.ResolveCompound();
    if (body0) {
        if (body1)
            return AreConnected(*body0, *body1, d);
        else if (comp1)
            return AreConnected(*body0, *comp1, d);
    } else if (comp0) {
        if (body1)
            return AreConnected(*body1, *comp0, d);
        else if (comp1)
            return AreConnected(*comp1, *comp0, d);
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CPhCompound::HasValidAttachments() const
{
    for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
        const SPhAttachment &att = attach[i];
        if (att.Detached())
            continue;
        if (att.item.Type() == CPhBody::Type_()) {
            if (att.item.ResolveBody())
                return 1;
        } else if (att.item.Type() == Type_()) {
            if (att.item.ResolveCompound())
                return 1;
        }
    }
    return 0;
}
}

namespace NRadEngine {
unsigned __int64 CPhCompound::ValidAttachments() const
{
    unsigned __int64 count = 0;
    for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
        const SPhAttachment &att = attach[i];
        if (att.Detached())
            continue;
        if (att.item.Type() == CPhBody::Type_()) {
            if (att.item.ResolveBody())
                ++count;
        } else if (att.item.Type() == Type_()) {
            if (att.item.ResolveCompound())
                ++count;
        }
    }
    return count;
}
}

namespace NRadEngine {
void CPhCompound::Reset()
{
    CPhZone &zone = ItemZone();
    if (fx.Initialized())
        RAD_CHECK_NOBREAK(fx.Shutdown());
    if (fx.Loaded())
        RAD_CHECK_NOBREAK(fx.Unload(1));
    for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
        SPhAttachment &att = attach[i];
        if (!ResetKillsDetached() && att.Detached())
            continue;
        if (att.item.Type() == CPhBody::Type_()) {
            CPhBody *body = att.item.ResolveBody();
            if (body)
                zone.DeleteBody(body->Id());
        } else if (att.item.Type() == Type_()) {
            CPhCompound *comp = att.item.ResolveCompound();
            if (comp)
                zone.DeleteCompound(comp->Id());
        }
    }
    attach.Reset();
    detallp = 0.0f;
    shapek = 1.0f;
    pcdefin.Reset();
    pconstr.Reset();
    paddtls.Reset();
    conns.Reset();
    compound.Reset();
    compoundi = 0xffff;
    proxy = CPhTarget();
    proxidx = (unsigned __int64)-1;
    opts.killwhenempty = 1;
    opts.hassphereeffects = 0;
    opts.hassofteffects = 0;
    opts.pointmatchdata = 0;
    opts.shapematchdata = 0;
    opts.mustevaluate = 0;
    opts.settingup = 0;
    opts.sleeping = 0;
    opts.fraceffect = 0;
    opts.effect = 0;
    opts.dynamic = 0;
    opts.localmode = 0;
    opts.killdetached = 0;
    opts.killcontroller = 0;
    rtag_ = 0;
}
}

namespace NRadEngine {
void CPhCompound::Recover(unsigned __int64 index, const C3Vector &com, const C3Vector &lvel, const C3Vector &avel, const C34Matrix &g2z)
{
    RAD_ASSERT(parts.Used() == pcount);
    SPhAttachment &att = attach[index];
    if (att.Detached())
        return;
    if (att.item.Type() == CPhBody::Type_()) {
        CPhBody *body = att.item.ResolveBody();
        if (body) {
            body->SetDisableFromCompound(0);
            body->Touch();
            const CStreamTable<CPhParticle> &parts = body->Geo().Particles();
            const unsigned __int64 pcount = body->particles.Used();
            for (unsigned __int64 i = 0; i < pcount; ++i) {
                C3Vector p = parts[i].p * g2z;
                C3Vector r = p - com;
                body->particles[i].p = p;
                body->pvelvects[i] = lvel + C3Vector::Cross(avel, r);
            }
            body->UpdateCachedData(1);
        }
    } else if (att.item.Type() == Type_()) {
        CPhCompound *comp = att.item.ResolveCompound();
        if (comp) {
            comp->SetLocallyActive(1);
            comp->Recover(com, lvel, avel, g2z);
        }
    }
}
}

namespace NRadEngine {
void CPhCompound::DetachBodyAt(unsigned __int64 index, unsigned int validate)
{
    const SPhAttachment &att = attach[index];
    if (att.item.Type() != CPhBody::Type_() || att.Detached())
        return;
    CPhBody *body = att.item.ResolveBody();
    if (!body)
        return;
    body->SetDisableFromCompound(0);
    SPhCompoundEventRecord::Send(SPhCompoundEventRecord::eDetached, Target(), att.item, 0.0f, att.strain_, att.slim);
    Detach(index, 0);
    const unsigned int isproxy = body == proxy.ResolveBody();
    proxy = CPhTarget();
    if (isproxy) {
        const C3Vector &geocom = body->Geo().CenterOfMass();
        const C3Vector &com = body->COMImmediate();
        const CQuaternion &orient = body->OrientImmediate();
        C3Vector lvel = CGeoMath::LinearVelocity(body->VelRange());
        C3Vector avel = CGeoMath::AngularVelocity(body->PRange(), body->VelRange());
        C34Matrix g2z;
        g2z.Translate(com);
        g2z.Rotate(orient);
        g2z.Translate(-geocom);
        Recover(com, lvel, avel, g2z);
    }
    if (isproxy || body->DestroyOnDetach()) {
        body->ItemZone().DeleteBody(body->Id());
    } else if (validate && body->Active() && !body->PackedSphereEffect()) {
        CPhCompound *root = Root();
        root->ValidateBodyPlacement(*body);
    }
}
}

namespace NRadEngine {
void CPhCompound::DetachCompoundAt(unsigned __int64 index, unsigned int validate)
{
    const SPhAttachment &att = attach[index];
    if (att.item.Type() != Type_() || att.Detached())
        return;
    CPhCompound *comp = att.item.ResolveCompound();
    if (!comp)
        return;
    comp->SetLocallyActive(1);
    SPhCompoundEventRecord::Send(SPhCompoundEventRecord::eDetached, Target(), att.item, 0.0f, att.strain_, att.slim);
    Detach(index, 0);
    if (validate) {
        CPhCompound *root = Root();
        comp->ValidateCompoundPlacement(*root);
    }
}
}

namespace NRadEngine {
void CPhCompound::FailDetachBodyAt(unsigned __int64 index)
{
    const SPhAttachment &att = attach[index];
    if (att.item.Type() != CPhBody::Type_() || att.Detached())
        return;
    CPhBody *body = att.item.ResolveBody();
    if (!body)
        return;
    if (body->StaticMode())
        body->ClearVelocity();
}
}

namespace NRadEngine {
void CPhCompound::FailDetachCompoundAt(unsigned __int64 i) {
    SPhAttachment &a = attach[i];
    if (a.item.Type() == type_ && a.strain_ != -1.0f) {
        CPhCompound *c = a.item.ResolveCompound();
        if (c)
            for (unsigned __int64 j = 0, n = c->attach.Used(); j < n; ++j) {
                if (c->attach[j].item.Type() == CPhBody::Type_()) c->FailDetachBodyAt(j);
                else if (c->attach[j].item.Type() != type_) c->FailDetachCompoundAt(j);
            }
    }
}
}

namespace NRadEngine {
void CPhCompound::DetachAll(const C3Vector &com, unsigned int validate)
{
    RAD_ASSERT(SettingUp() == false);
    if (proxidx != (unsigned __int64)-1)
        DetachBodyAt(proxidx, validate);
    for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
        const SPhAttachment &att = attach[i];
        if (att.Detached())
            continue;
        if (att.item.Type() == CPhBody::Type_())
            DetachBodyAt(i, validate);
        else if (att.item.Type() != Type_())
            DetachCompoundAt(i, validate);
    }
    attach.RemoveAll();
    SPhCompoundEventRecord::SendAllDetached(Target(), com, LastAppliedImpulse());
}
}

namespace NRadEngine {
void CPhCompound::ApplyImpulse(const C3Vector &at, const C3Vector &im, CPhTarget bodytarget) {
    CPhBody *body = bodytarget.ResolveBody();
    if (body && body->Active() && body->Root() == this) {
        CPhCompound *cur = body->Compound();
        RAD_ASSERT(cur != 0);
        unsigned __int64 index = (unsigned __int64)-1;
        if (cur == this) {
            index = body->compoundi;
        } else {
            while (cur->Compound() != this) {
                cur = cur->Compound();
                RAD_ASSERT(cur != 0);
            }
            index = cur->compoundi;
        }
        if (index == (unsigned __int64)-1)
            return;
        SetMustEvaluate();
        CThreadData<CStackAllocator, 0> alloc;
        CSimpleTable<unsigned __int64> indices;
        indices.AllocTemp(*alloc, Attachments().Used());
        indices.Grow(index);
        for (unsigned __int64 i = 0, used = conns.Used(); i < used; ++i) {
            const SPhAttConn &conn = conns[i];
            if (conn.a0 == index || conn.a1 == index)
                indices.Grow(conn.a0 ^ conn.a1 ^ index);
        }
        const float priority = Priority();
        float mass = 0.0f;
        const unsigned __int64 used = indices.Used();
        for (unsigned __int64 i = 0; i < used; ++i)
            Mass(indices[i], priority, mass);
        const float imass = 1.0f / mass;
        if (mass > FLT_EPSILON) {
            C3Vector com(0.0f);
            float cnt = 0.0f;
            for (unsigned __int64 i = 0; i < used; ++i)
                COMImmediate(indices[i], priority, com, cnt);
            RAD_ASSERT(cnt > FLT_EPSILON);
            com *= 1.0f / cnt;
            C33Matrix it(0.0f);
            for (unsigned __int64 i = 0; i < used; ++i)
                InertiaTensor(indices[i], priority, com, it);
            C33Matrix iit(false);
            if (CGeoMath::InverseTensor(iit, it)) {
                for (unsigned __int64 i = 0; i < used; ++i)
                    ApplyImpulse(at, im, indices[i], imass, com, iit);
            }
        }
        indices.FreeTemp(*alloc);
    } else if (bodytarget == CPhTarget(kEmptySymbol, CPhId(0xffffffff), CPhId(0xffffffff), 0)) {
        SetMustEvaluate();
        const float priority = Priority();
        float mass = 0.0f;
        const unsigned __int64 used = Attachments().Used();
        for (unsigned __int64 i = 0; i < used; ++i)
            Mass(i, priority, mass);
        const float imass = 1.0f / mass;
        if (mass > FLT_EPSILON) {
            C3Vector com(0.0f);
            float cnt = 0.0f;
            for (unsigned __int64 i = 0; i < used; ++i)
                COMImmediate(i, priority, com, cnt);
            RAD_ASSERT(cnt > FLT_EPSILON);
            com *= 1.0f / cnt;
            C33Matrix it(0.0f);
            for (unsigned __int64 i = 0; i < used; ++i)
                InertiaTensor(i, priority, com, it);
            C33Matrix iit(false);
            if (CGeoMath::InverseTensor(iit, it)) {
                for (unsigned __int64 i = 0; i < used; ++i)
                    ApplyImpulse(at, im, i, imass, com, iit);
            }
        }
    }
}
}

namespace NRadEngine {
void CPhCompound::BeginSetup(unsigned __int64 nitems)
{
    Reset();
    attach.Grow(SPhAttachment(), nitems);
    opts.settingup = 1;
}
}

namespace NRadEngine {
void CPhCompound::SetProxy(const CPhTarget &t) { proxy = t; }
}

namespace NRadEngine {
void CPhCompound::Attach(unsigned __int64 index, const SPhAttachment &item)
{
    SPhAttachment &att = attach[index];
    att = item;
    CPhBody *prox = proxy.ResolveBody();
    if (att.item.Type() == CPhBody::Type_()) {
        CPhBody *body = att.item.ResolveBody();
        if (body) {
            body->SetController(self);
            body->compound = self;
            body->compoundi = (unsigned short)index;
            if (prox) {
                if (body == prox)
                    proxidx = index;
                else
                    body->SetDisableFromCompound(1);
            }
        }
    } else if (att.item.Type() == Type_()) {
        CPhCompound *comp = att.item.ResolveCompound();
        if (comp) {
            comp->SetController(self);
            comp->compound = self;
            comp->compoundi = (unsigned short)index;
            if (prox)
                comp->SetLocallyActive(0);
        }
    }
}
}

namespace NRadEngine {
void CPhCompound::SetLocalMode(const CTable<SPhCompoundData::SPartRef> &refs, const CTable<SPhCompoundData::SPartRange> &ranges) {
    pcdefin = refs;
    pconstr = ranges;
    paddtls.Reset(0, pconstr.Used());
    paddtls.GrowAll(SPhPartRangeAddtl());
    opts.localmode = 1;
}
}

namespace NRadEngine {
void CPhCompound::EndSetup()
{
    RAD_ASSERT(SettingUp());
    opts.sleeping = 0;
    opts.settingup = 0;
    CountIterations();
}

void CPhCompound::PrepareFirst()
{
    if (LocalMode()) {
        InitializePointMatching();
    } else if (proxidx == (unsigned __int64)-1) {
        opts.shapematchdata = 0;
        ComputeFrame();
    } else if (IsRoot()) {
        for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
            if (i == proxidx)
                continue;
            SPhAttachment &att = attach[i];
            CPhBody *b = 0;
            if (att.item.Type() == CPhBody::Type_())
                b = att.item.ResolveBody();
            CPhCompound *c = 0;
            if (att.item.Type() == Type_())
                c = att.item.ResolveCompound();
            if (b)
                b->SetDisableFromCompound(1);
            else if (c)
                c->SetLocallyActive(0);
        }
        ComputeFrame();
    }
}
}

namespace NRadEngine {
void CPhCompound::BeginAutoFracture(float connectiondistance)
{
    ResetAutoFracture();
    if (LocalMode())
        return;
    for (unsigned __int64 i = 0; i < attach.Used(); ++i) {
        SPhAttachment &att0 = attach[i];
        if (att0.Detached())
            continue;
        for (unsigned __int64 j = i + 1; j < attach.Used(); ++j) {
            SPhAttachment &att1 = attach[j];
            if (att1.Detached())
                continue;
            if (AreConnected(att0, att1, connectiondistance))
                conns.Grow(SPhAttConn((unsigned short)i, (unsigned short)j));
        }
    }
}
}

namespace NRadEngine {
void CPhCompound::SetFx(CSymbol64 name) {
    OutputError(fx.UnloadAndShutdown(), NWriteLog::eError);
    if (name != kEmptySymbol)
        OutputError(fx.LoadAndInit(name, 0), NWriteLog::eError);
}
}
