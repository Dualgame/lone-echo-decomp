#include "physics/cphregionevent.h"
#include "events/cevent.h"
#include "physics/cphbody.h"
#include "physics/cphzone.h"
#include "numerics/c34matrix.h"
#include "numerics/cbox.h"
#include "numerics/cobb.h"
#include "numerics/csphere.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CPhRegionEvent::type_ = RAD_SYM("physics|cphregionevent");
}
#include "containers/csparsegrid.h"
#include "containers/csparsegrid_internal2.h"
#include "numerics/ckdop.h"
#include "numerics/cmath.h"
#include "numerics/ctransf.h"
#include "physics/cphzonegrids.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/numerics/cgeomath_impl.h"

namespace NRadEngine {
unsigned int CPhRegionEvent::BodyInterferes(const CPhBody &body)
{
    if (body.InterfereMode() == SPhBodyData::ePosition) {
        const C3Vector &com = body.COMImmediate();
        for (unsigned __int64 i = 0, used = spheres.Used(); i < used; ++i) {
            if (spheres_[i].Intersects(com))
                return 1;
        }
        for (unsigned __int64 i = 0, used = boxes.Used(); i < used; ++i) {
            const COBB &box = boxes[i];
            CBox aabb(-box.HalfDims(), box.HalfDims());
            C3Vector p = com * boxes_[i];
            if (p.x < aabb.t.x && p.y < aabb.t.y && p.z < aabb.t.z && p.x > aabb.b.x && p.y > aabb.b.y && p.z > aabb.b.z)
                return 1;
        }
        return 0;
    }
    for (unsigned __int64 i = 0, used = spheres.Used(); i < used; ++i) {
        CSphere s = spheres[i];
        s.c = s.c * trs;
        if (body.Interferes(s))
            return 1;
    }
    for (unsigned __int64 i = 0, used = boxes.Used(); i < used; ++i) {
        COBB b = boxes[i].Transform(CTransfQ(trs.T(), trs.R()));
        if (body.Interferes(b))
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
void CPhRegionEvent::GenerateEvents() {
    RAD_ASSERT(boxes.Used() == boxes_.Used() && spheres.Used() == spheres_.Used());
    SPhRegionEventRecord evt;
    evt.region = Target();
    for (unsigned __int64 i = inbs.Used(); i > 0; --i) {
        const CPhTarget wasin = inbs[i - 1];
        unsigned int stillin = 0;
        CPhBody *wasinbody = wasin.ResolveBody();
        if (wasinbody) {
            stillin = wasinbody->Asleep();
            for (unsigned __int64 j = 0; j < cand.Used() && !stillin; ++j) {
                if (cand[j] == wasin) {
                    stillin = 1;
                    const unsigned __int64 last = cand.Used() - 1;
                    if (j < last)
                        cand[j] = cand[last];
                    cand.RemoveLast();
                }
            }
        }
        if (!stillin) {
            if (i < inbs.Used())
                inbs[i - 1] = inbs[inbs.Last()];
            inbs.RemoveLast();
            evt.body = wasin;
            evt.Send(SPhRegionEventRecord::eExit, 1);
        }
    }
    for (unsigned __int64 j = 0; j < cand.Used(); ++j) {
        evt.body = cand[j];
        inbs.Grow(evt.body);
        evt.Send(SPhRegionEventRecord::eEnter, 1);
    }
    cand.SetUsed(0);
}
}

namespace NRadEngine {
void CPhRegionEvent::Translate_(const C3Vector &offset) {
    trs.SetT(trs.T() + offset);
    for (unsigned __int64 i = 0, used = spheres.Used(); i < used; ++i) {
        CSphere sphere = spheres[i];
        sphere.c += trs.T();
        spheres_[i] = sphere;
    }
    for (unsigned __int64 i = 0, used = boxes.Used(); i < used; ++i) {
        const COBB box = boxes[i].Transform(CTransfQ(trs.T(), trs.Q(), 1.0f));
        CTransfQ(box.Center(), box.Orientation(), 1.0f).ToMatrixInverse(boxes_[i]);
    }
}
}

namespace NRadEngine {
void CPhRegionEvent::RemoveVolumes() {
    bounds.b = C3Vector(INFINITY);
    bounds.t = C3Vector(-INFINITY);
    spheres.RemoveAll();
    spheres_.RemoveAll();
    boxes.RemoveAll();
    boxes_.RemoveAll();
}

void CPhRegionEvent::Destruct_() {
    do { } while (0);
    ForceExitEvents();
    ResetInEventRegion();
    RemoveVolumes();
    spheres.Reset();
    spheres_.Reset();
    boxes.Reset();
    boxes_.Reset();
    trs = CTransfQS(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f));
    if (gridid != 0xffff) {
        ItemZone().Grids().BoundsEvent().DeleteRecord(gridid);
        gridid = 0xffff;
    }
    ItemZone().LargeRegionEvents().FindAndRemove(Id());
    cand.Reset();
    CPhEventBase::Destruct_();
}
}

namespace NRadEngine {
void CPhRegionEvent::UpdateBounds() {
    CSparseGrid &grid = ItemZone().Grids().BoundsEvent();
    CSet<unsigned short, CTable> &largerevnts = ItemZone().LargeRegionEvents();
    RAD_ASSERT(Id().id == (unsigned short)Id().id);
    unsigned short eventid = (unsigned short)Id().id;
    const float maxvolume = (float)(CMath::Cube(10.0f * grid.CellSide()));
    if (bounds.NotEmpty() && bounds.Volume() > maxvolume) {
        if (gridid != 0xffff) {
            grid.DeleteRecord(gridid);
            gridid = 0xffff;
        }
        largerevnts.Add(eventid);
    } else {
        if (gridid == 0xffff)
            gridid = grid.CreateRecord(eventid, 0xffff, 0xffff);
        else
            grid.DeleteTokensOf(gridid);
        {
            for (unsigned __int64 i = 0, count = spheres.Used(); i < count; ++i) {
                CSphere s = spheres[i];
                s.c += trs.T();
                grid.Voxelize<3>(CKDop<3>(s), s, s, gridid);
                spheres_[i] = s;
            }
        }
        {
            for (unsigned __int64 i = 0, count = boxes.Used(); i < count; ++i) {
                COBB b = boxes[i].Transform(CTransfQ(trs.T(), trs.Q(), 1.0f));
                grid.Voxelize<3>(CKDop<3>(b), gridid);
                CTransfQ(b.Center(), b.Orientation(), 1.0f).ToMatrixInverse(boxes_[i]);
            }
        }
        largerevnts.FindAndRemove(eventid);
    }
}
}

namespace NRadEngine {
void CPhRegionEvent::ForceExitEvents() {
    if (!Active())
        return;
    CPhZone &zone = self.TargetZone();
    SPhRegionEventRecord record;
    record.region = self;
    unsigned __int64 n = inbs.Used();
    while (n--) {
        record.body = inbs[n];
        inbs.RemoveLast();
        record.Send(SPhRegionEventRecord::eExit, zone.IsLocked());
    }
    inbs.RemoveAll();
}
}

namespace NRadEngine {
void CPhRegionEvent::ForceExitEvent(const CPhTarget &target) {
    if (!Active())
        return;
    CPhZone &zone = self.TargetZone();
    SPhRegionEventRecord record;
    record.region = self;
    record.body = target;
    for (unsigned __int64 i = 0; i < inbs.Used(); ++i) {
        if (record.body == inbs[i]) {
            inbs[i] = inbs[inbs.Used() - 1];
            inbs.SetUsed(inbs.Used() - 1);
            record.Send(SPhRegionEventRecord::eExit, zone.IsLocked());
            break;
        }
    }
}
}

namespace NRadEngine {
void CPhRegionEvent::ReplaceOrExitEvent(const CPhTarget &from, const CPhTarget &to) {
    if (!Active())
        return;
    for (unsigned __int64 i = 0; i < inbs.Used(); ++i) {
        if (inbs[i] == from) {
            CPhBody *body = to.ResolveBody();
            if (body && BodyInterferes(*body)) {
                inbs[i] = to;
            } else {
                SPhRegionEventRecord record;
                record.region = self;
                record.body = from;
                inbs[i] = inbs[inbs.Used() - 1];
                inbs.SetUsed(inbs.Used() - 1);
                record.Send(SPhRegionEventRecord::eExit, self.TargetZone().IsLocked());
            }
            break;
        }
    }
}
}
