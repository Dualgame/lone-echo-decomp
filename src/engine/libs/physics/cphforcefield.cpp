#include "physics/cphforcefield.h"
#include "numerics/c3vector.h"
#include "numerics/csphere.h"
#include "numerics/ctransf.h"
#include "physics/data/cphdata.h"
#include "numerics/cmath.h"

#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphjoint.h"
#include "engine/libs/physics/cphskeleton.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CPhForceField::type_ = RAD_SYM("physics|cphforcefield");
}

namespace NRadEngine {
void SPhFieldCand::UpdateCachedData()
{
    flags.Clear(3);

    a = from.r < to.r ? from : to;
    b = from.r < to.r ? to : from;

    a.r += 0.02f;
    b.r += 0.02f;

    C3Vector delta = b.c - a.c;
    float mag = delta.Mag();

    if (mag + a.r <= b.r + 1.1920929e-07f)
    {
        flags.Set(1);
        return;
    }

    float imag = 1.0f / mag;
    axis = delta * imag;

    dota = C3Vector::Dot(a.c, axis);
    dotb = C3Vector::Dot(b.c, axis);

    float dr = b.r - a.r;
    if (dr < 0.001f)
    {
        a.r = b.r;
        flags.Set(2);
        return;
    }

    apex = b.c - (b.r / dr) * delta;

    float slope = (mag * a.r) / dr;
    float hyp = CMath::Sqrt(slope * slope - a.r * a.r);
    this->slope = a.r / hyp;
    x = 1.0f / CMath::Sqrt(1.0f + this->slope * this->slope);
    y = this->slope * x;
    dotacone = a.r / this->slope;
    dotbcone = b.r / this->slope;
}
}

namespace NRadEngine {
static unsigned int RejectSphere(C3Vector &p, const CSphere &s) {
    C3Vector delta = p - s.c;
    float dist = delta.Mag();
    if (dist > s.r || dist < 1.1920929e-07f)
        return 0;
    p = s.c + delta * (s.r / dist);
    return 1;
}
}

namespace NRadEngine {
unsigned int SPhFieldCand::RejectPoint(C3Vector &p) const {
    if (flags.True(1))
        return RejectSphere(p, b);
    float dist = C3Vector::Dot(p, axis);
    if (dist <= dota - a.r || dist >= dotb + b.r)
        return 0;
    if (flags.True(2)) {
        if (dist < dota)
            return RejectSphere(p, a);
        if (dist > dotb)
            return RejectSphere(p, b);
        C3Vector delta = p - a.c;
        C3Vector along = C3Vector::Dot(delta, axis) * axis;
        C3Vector perp = delta - along;
        float perpmag = perp.Mag();
        if (perpmag > b.r || perpmag < 1.1920929e-07f)
            return 0;
        p = a.c + along + perp * (b.r / perpmag);
        return 1;
    } else {
        C3Vector v = p - apex;
        float vmag = v.Mag();
        float adv = C3Vector::Dot(axis, v);
        if (vmag < 1.1920929e-07f || adv / vmag < x)
            return 0;
        C3Vector perp = v - adv * axis;
        float perpmag = perp.Mag();
        if (perpmag < 1.1920929e-07f)
            return 0;
        C3Vector dir = x * axis + perp * (y / perpmag);
        dist = C3Vector::Dot(v, dir);
        if (dist < dotacone)
            return RejectSphere(p, a);
        if (dist > dotbcone)
            return RejectSphere(p, b);
        p = apex + dist * dir;
        return 1;
    }
}
}

namespace NRadEngine {
void CPhForceField::Setup(const SPhApplyForceData &d) {
    Reset();
    data = d;
    fromprev = d.from.c;
    toprev = d.to.c;
}
}

namespace NRadEngine {
void CPhForceField::Reset()
{
    data = SPhApplyForceData();

    ownerfrom.Reset();
    ownerto.Reset();

    jointidxfrom = jointidxto = 0xffffffff;

    localfrom = localto = CTransfQ();
    desiredfrom = desiredto = CSphere();
    fromprev = toprev = C3Vector();
    frame = frameprev = CTransfQ();

    excluded.Reset();

    opts.enabled = 1;
    opts.disabledforperformance = 0;
    opts.hasprev = 0;
    opts.forcefield = 1;
    opts.ascollision = 0;
    opts.manualupdate = 0;

    pad0 = 0;
}
}

namespace NRadEngine {
void CPhForceField::StartFrame() {
    if (data.flags.True(0x1000)) {
        CPhSkeleton *skel = ownerfrom.ResolveSkeleton();
        if (skel)
            skel->Joints()[jointidxfrom].AddField();
    }
    if (data.flags.True(0x2000)) {
        CPhSkeleton *skel = ownerto.ResolveSkeleton();
        if (skel)
            skel->Joints()[jointidxto].AddField();
    }
}
}

namespace NRadEngine {
void CPhForceField::Update() {
    if (!ManualUpdate()) {
        if (data.flags.True(0x1000)) {
            CPhSkeleton *skel = ownerfrom.ResolveSkeleton();
            if (skel) {
                frame = skel->Joints()[jointidxfrom].World();
                CTransfQ world = CTransfQ::CalcChild(frame, localfrom);
                if (!opts.hasprev || opts.warped) {
                    frameprev = frame;
                    fromprev = world.T();
                }
                data.from.c = world.T();
                data.from.r = world.S();
            }
        } else {
            CPhBody *body = ownerfrom.ResolveBody();
            if (body) {
                frame = CTransfQ(body->PosImmediate(), body->OrientImmediate());
                CTransfQ world = CTransfQ::CalcChild(frame, localfrom);
                if (!opts.hasprev || body->Warped() || opts.warped) {
                    frameprev = frame;
                    fromprev = world.T();
                }
                data.from.c = world.T();
                data.from.r = world.S() * body->GoalScale();
            }
        }
        if (data.flags.True(0x2000)) {
            CPhSkeleton *skel = ownerto.ResolveSkeleton();
            if (skel) {
                CTransfQ frame = skel->Joints()[jointidxto].World();
                CTransfQ world = CTransfQ::CalcChild(frame, localto);
                if (!opts.hasprev || opts.warped)
                    toprev = world.T();
                data.to.c = world.T();
                data.to.r = world.S();
            }
        } else {
            CPhBody *body = ownerto.ResolveBody();
            if (body) {
                CTransfQ frame(body->PosImmediate(), body->OrientImmediate());
                CTransfQ world = CTransfQ::CalcChild(frame, localto);
                if (!opts.hasprev || body->Warped() || opts.warped)
                    toprev = world.T();
                data.to.c = world.T();
                data.to.r = world.S() * body->GoalScale();
            }
        }
    } else {
        data.from = DesiredFrom();
        data.to = DesiredTo();
    }
}
}

namespace NRadEngine {
void CPhForceField::Finalize() {
    fromprev = data.from.c;
    toprev = data.to.c;
    frameprev = frame;
    opts.hasprev = 1;
    opts.warped = 0;
}
}

namespace NRadEngine {
void CPhForceField::Translate_(const C3Vector &offset) {
    data.from.c += offset;
    data.to.c += offset;
    desiredfrom.c += offset;
    desiredto.c += offset;
    fromprev += offset;
    toprev += offset;
    frame.T() += offset;
    frameprev.T() += offset;
}
}

namespace NRadEngine {
CPhTarget CPhForceField::OwnerBody() const {
    if (data.flags.False(0x1000) && ownerfrom.ResolveBody())
        return ownerfrom;
    if (data.flags.False(0x2000) && ownerto.ResolveBody())
        return ownerto;
    return CPhTarget();
}
}
