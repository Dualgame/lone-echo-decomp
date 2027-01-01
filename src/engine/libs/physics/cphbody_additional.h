#pragma once

#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/cphnarrowphase.h"

namespace NRadEngine {
inline void SPhDeltaParms::Construct(CPhZone *z, const CPhCtCollision &coll) {
    zone = z;
    toc = INFINITY;
    pbody = &zone->Body(coll.bp);
    tbody = &zone->Body(coll.bt);
    tri = &tbody->Geo().Full().triangles[coll.t];
    tid = coll.t;
    pid = coll.p;
    dq = CPlane(tbody->particleqs[tri->p0].q, tbody->particleqs[tri->p1].q, tbody->particleqs[tri->p2].q).DistSigned(pbody->particleqs[coll.p].q);
    cstatic = tbody->StaticMode();
    unsigned int psmb = pbody->StaticMultibody();
    unsigned int tsmb = tbody->StaticMultibody();
    ptx = psmb ? 0 : &pbody->pclextras[coll.p];
    t0x = tsmb ? 0 : &tbody->pclextras[tri->p0];
    t1x = tsmb ? 0 : &tbody->pclextras[tri->p1];
    t2x = tsmb ? 0 : &tbody->pclextras[tri->p2];
    ivp = pbody->StaticMode() ? C3Vector(0.0f) : pbody->pvelvects[coll.p];
    ivt0 = pbody->DynamicMode() ? C3Vector(0.0f) : tbody->pvelvects[tri->p0];
    ivt1 = pbody->DynamicMode() ? C3Vector(0.0f) : tbody->pvelvects[tri->p1];
    ivt2 = pbody->DynamicMode() ? C3Vector(0.0f) : tbody->pvelvects[tri->p2];
    unsigned int tag = zone->PTag();
    if (!psmb)
        ptx->ptag = tag;
    if (!tsmb)
        t0x->ptag = t1x->ptag = t2x->ptag = tag;
    mp_ = pbody->InverseMass();
    mt_ = tbody->InverseMass();
    mp_ *= !tbody->StaticMode() && pbody->Priority() > tbody->Priority() ? 0 : 1;
    mt_ *= !pbody->StaticMode() && tbody->Priority() > pbody->Priority() ? 0 : 1;
    foundatoc = 0;
    ftoc = INFINITY;
    avgsum = 0.0f;
    avgpoc = avgnrm = avgclv = C3Vector(0.0f);
}
}

namespace NRadEngine {
inline void SPhEdgeDeltaParms::Construct(CPhZone *z, const CPhCtEdgeCollision &coll) {
    zone = z;
    toc = INFINITY;
    ebody = &zone->Body(coll.be);
    fbody = &zone->Body(coll.bf);
    const SPhGeoFull &egeof = ebody->Geo().Full();
    const SPhGeoFull &fgeof = fbody->Geo().Full();
    eedge = &egeof.edges[coll.e];
    fedge = &fgeof.edges[coll.f];
    etri0 = &egeof.triangles[eedge->t0];
    etri1 = eedge->t1 != 0xffffffff ? &egeof.triangles[eedge->t1] : 0;
    ftri0 = &fgeof.triangles[fedge->t0];
    ftri1 = fedge->t1 != 0xffffffff ? &fgeof.triangles[fedge->t1] : 0;
    unsigned int esmb = ebody->StaticMultibody();
    unsigned int fsmb = fbody->StaticMultibody();
    ep0x = esmb ? 0 : &ebody->pclextras[eedge->p0];
    ep1x = esmb ? 0 : &ebody->pclextras[eedge->p1];
    fp0x = fsmb ? 0 : &fbody->pclextras[fedge->p0];
    fp1x = fsmb ? 0 : &fbody->pclextras[fedge->p1];
    ive0 = ebody->StaticMode() ? C3Vector(0.0f) : ebody->pvelvects[eedge->p0];
    ive1 = ebody->StaticMode() ? C3Vector(0.0f) : ebody->pvelvects[eedge->p1];
    ivf0 = fbody->StaticMode() ? C3Vector(0.0f) : fbody->pvelvects[fedge->p0];
    ivf1 = fbody->StaticMode() ? C3Vector(0.0f) : fbody->pvelvects[fedge->p1];
    unsigned int tag = zone->PTag();
    if (!esmb)
        ep0x->ptag = ep1x->ptag = tag;
    if (!fsmb)
        fp0x->ptag = fp1x->ptag = tag;
    me_ = ebody->InverseMass();
    mf_ = fbody->InverseMass();
    me_ *= !fbody->StaticMode() && ebody->Priority() > fbody->Priority() ? 0 : 1;
    mf_ *= !ebody->StaticMode() && fbody->Priority() > ebody->Priority() ? 0 : 1;
    foundatoc = 0;
    ftoc = INFINITY;
    avgsum = 0.0f;
    avgpoc = avgnrm = avgclv = C3Vector(0.0f);
}
}
