#pragma once
#include "numerics/c34matrix.h"
#include "numerics/csphere.h"
#include "numerics/cobb.h"

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cpheventbase.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { class C34Matrix; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { template <class T0> class CPhTable; }
namespace NRadEngine { class CPhRegionEvent; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine {
class CPhRegionEvent : public ::NRadEngine::CPhEventBase {
protected:
    static const ::NRadEngine::CSymbol64 type_;
public:
    ::NRadEngine::CTransfQS trs;
    ::NRadEngine::CFlagsT<unsigned int,1> eventtype;
    ::NRadEngine::CFlagsT<unsigned int,1> bodymask;
    unsigned short gridid;
    ::NRadEngine::SPad<6> pad0_;
    ::NRadEngine::CBox bounds;
    ::NRadEngine::CTable<::NRadEngine::CSphere> spheres;
    ::NRadEngine::CTable<::NRadEngine::CSphere> spheres_;
    ::NRadEngine::CTable<::NRadEngine::COBB> boxes;
    ::NRadEngine::CTable<::NRadEngine::C34Matrix> boxes_;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> inbs;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> cand;
protected:
    unsigned int RayInterferes(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float &);
    void GenerateEvents();
    void FireEvents(const ::NRadEngine::CPhBody *);
    void Translate_(const ::NRadEngine::C3Vector &);
public:
    unsigned __int64 classification;
    static ::NRadEngine::CSymbol64 Type_();
    CPhRegionEvent(CSymbol64 type = type_)
        : CPhEventBase(type)
        , trs(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f))
        , eventtype(0)
        , bodymask(0)
        , gridid(0xffff)
        , pad0_(0)
        , bounds()
        , spheres(CMemParmsT<unsigned __int64>(0, 1))
        , spheres_(CMemParmsT<unsigned __int64>(0, 1))
        , boxes(CMemParmsT<unsigned __int64>(0, 1))
        , boxes_(CMemParmsT<unsigned __int64>(0, 1))
        , inbs(CMemParmsT<unsigned __int64>(0, 0x20))
        , cand(CMemParmsT<unsigned __int64>(0, 0x20))
        , classification(0)
    {
        bounds.b = C3Vector(HUGE_VALF);
        bounds.t = C3Vector(-HUGE_VALF);
    }
    void Destruct_();
    void AddSphere(CSphere sphere, unsigned int updatebounds)
    {
        spheres.Grow(sphere);
        spheres_.Grow(CSphere(C3Vector::zero, 0.0f));
        bounds = CBox::Union(bounds, CBox(sphere.c - sphere.r, sphere.c + sphere.r));
        if (updatebounds)
            UpdateBounds();
    }
    void AddBox(::NRadEngine::COBB, unsigned int);
    void RemoveVolumes();
    void UpdateBounds();
    ::NRadEngine::CBox Bounds() const;
    const ::NRadEngine::CTable<::NRadEngine::CSphere> & Spheres() const;
    const ::NRadEngine::CTable<::NRadEngine::COBB> & Boxes() const;
    const ::NRadEngine::C3Vector & Position() const;
    void SetPosition(const ::NRadEngine::C3Vector &, unsigned int);
    const ::NRadEngine::CQuaternion & Orientation() const;
    void SetOrientation(const ::NRadEngine::CQuaternion &, unsigned int);
    const ::NRadEngine::CTransfQS & Transf() const;
    ::NRadEngine::CFlagsT<unsigned int,1> EventType() const;
    ::NRadEngine::CFlagsT<unsigned int,1> & EventType();
    ::NRadEngine::CFlagsT<unsigned int,1> BodyMask() const;
    ::NRadEngine::CFlagsT<unsigned int,1> & BodyMask();
    unsigned int BodyInterferes(const ::NRadEngine::CPhBody &);
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> & BodiesInEvent() const;
    void ResetInEventRegion();
    void ForceExitEvents();
    void ForceExitEvent(const ::NRadEngine::CPhTarget &);
    void ReplaceOrExitEvent(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &);
    unsigned __int64 MemoryUsage() const;
    friend class CPhZone;
    template <class TABLE> friend struct SPhTranslateTask;
};
}
static_assert(sizeof(::NRadEngine::CPhRegionEvent) == 520, "sizeof NRadEngine::CPhRegionEvent");
static_assert(offsetof(::NRadEngine::CPhRegionEvent, trs) == 88, "offsetof NRadEngine::CPhRegionEvent::trs");
static_assert(offsetof(::NRadEngine::CPhRegionEvent, eventtype) == 136, "offsetof NRadEngine::CPhRegionEvent::eventtype");
static_assert(offsetof(::NRadEngine::CPhRegionEvent, bodymask) == 140, "offsetof NRadEngine::CPhRegionEvent::bodymask");
static_assert(offsetof(::NRadEngine::CPhRegionEvent, gridid) == 144, "offsetof NRadEngine::CPhRegionEvent::gridid");
static_assert(offsetof(::NRadEngine::CPhRegionEvent, pad0_) == 146, "offsetof NRadEngine::CPhRegionEvent::pad0_");
static_assert(offsetof(::NRadEngine::CPhRegionEvent, bounds) == 152, "offsetof NRadEngine::CPhRegionEvent::bounds");
static_assert(offsetof(::NRadEngine::CPhRegionEvent, spheres) == 176, "offsetof NRadEngine::CPhRegionEvent::spheres");
static_assert(offsetof(::NRadEngine::CPhRegionEvent, spheres_) == 232, "offsetof NRadEngine::CPhRegionEvent::spheres_");
static_assert(offsetof(::NRadEngine::CPhRegionEvent, boxes) == 288, "offsetof NRadEngine::CPhRegionEvent::boxes");
static_assert(offsetof(::NRadEngine::CPhRegionEvent, boxes_) == 344, "offsetof NRadEngine::CPhRegionEvent::boxes_");
static_assert(offsetof(::NRadEngine::CPhRegionEvent, inbs) == 400, "offsetof NRadEngine::CPhRegionEvent::inbs");
static_assert(offsetof(::NRadEngine::CPhRegionEvent, cand) == 456, "offsetof NRadEngine::CPhRegionEvent::cand");
static_assert(offsetof(::NRadEngine::CPhRegionEvent, classification) == 512, "offsetof NRadEngine::CPhRegionEvent::classification");
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/c34matrix.h"
namespace NRadEngine {
inline void CPhRegionEvent::AddBox(COBB box, unsigned int updatebounds) {
    boxes.Grow(box);
    boxes_.Grow(C34Matrix());
    box.ComputeAABB(&bounds);
    if (updatebounds)
        UpdateBounds();
}
inline void CPhRegionEvent::SetPosition(const C3Vector &pos, unsigned int updatebounds) {
    trs.SetT(pos);
    if (updatebounds)
        UpdateBounds();
}
inline void CPhRegionEvent::SetOrientation(const CQuaternion &ori, unsigned int updatebounds) {
    trs.SetQ(ori);
    if (updatebounds)
        UpdateBounds();
}
}
namespace NRadEngine { inline CSymbol64 CPhRegionEvent::Type_() { return type_; } }

namespace NRadEngine {
}

namespace NRadEngine {
}

inline const ::NRadEngine::CTable<::NRadEngine::CPhTarget> &NRadEngine::CPhRegionEvent::BodiesInEvent() const { return inbs; }

inline ::NRadEngine::CFlagsT<unsigned int,1> & NRadEngine::CPhRegionEvent::BodyMask() { return bodymask; }
inline const ::NRadEngine::CTable<::NRadEngine::COBB> & NRadEngine::CPhRegionEvent::Boxes() const { return boxes; }
inline ::NRadEngine::CFlagsT<unsigned int,1> & NRadEngine::CPhRegionEvent::EventType() { return eventtype; }
inline const ::NRadEngine::C3Vector & NRadEngine::CPhRegionEvent::Position() const { return trs.T(); }
inline void NRadEngine::CPhRegionEvent::ResetInEventRegion() { inbs.Reset(); }
inline const ::NRadEngine::CTable<::NRadEngine::CSphere> & NRadEngine::CPhRegionEvent::Spheres() const { return spheres; }
inline const ::NRadEngine::CTransfQS & NRadEngine::CPhRegionEvent::Transf() const { return trs; }
