#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ckdop.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/data/cphdata.h"
#include <stddef.h>
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SPhApplyForceData; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { template <class T0> class CPhTable; }
namespace NRadEngine { class CPhForceField; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine {
struct SPhFieldCand {
public:
    ::NRadEngine::CPhBody * owner;
    ::NRadEngine::CTransfQ framefrom;
    ::NRadEngine::CTransfQ frameto;
    ::NRadEngine::C34Matrix invframedelta;
    ::NRadEngine::C3Vector fromprev;
    ::NRadEngine::C3Vector toprev;
    ::NRadEngine::CSphere from;
    ::NRadEngine::CSphere to;
    ::NRadEngine::CKDop<3> hull;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CSphere a;
    ::NRadEngine::CSphere b;
    ::NRadEngine::C3Vector axis;
    ::NRadEngine::C3Vector apex;
    float slope;
    float x;
    float y;
    float dota;
    float dotb;
    float dotacone;
    float dotbcone;
    void UpdateCachedData();
    unsigned int RejectPoint(::NRadEngine::C3Vector &) const;
    unsigned int ProjectPoint(::NRadEngine::C3Vector &) const;
};
}
static_assert(sizeof(::NRadEngine::SPhFieldCand) == 336, "sizeof NRadEngine::SPhFieldCand");
static_assert(offsetof(::NRadEngine::SPhFieldCand, owner) == 0, "offsetof NRadEngine::SPhFieldCand::owner");
static_assert(offsetof(::NRadEngine::SPhFieldCand, framefrom) == 8, "offsetof NRadEngine::SPhFieldCand::framefrom");
static_assert(offsetof(::NRadEngine::SPhFieldCand, frameto) == 40, "offsetof NRadEngine::SPhFieldCand::frameto");
static_assert(offsetof(::NRadEngine::SPhFieldCand, invframedelta) == 72, "offsetof NRadEngine::SPhFieldCand::invframedelta");
static_assert(offsetof(::NRadEngine::SPhFieldCand, fromprev) == 120, "offsetof NRadEngine::SPhFieldCand::fromprev");
static_assert(offsetof(::NRadEngine::SPhFieldCand, toprev) == 132, "offsetof NRadEngine::SPhFieldCand::toprev");
static_assert(offsetof(::NRadEngine::SPhFieldCand, from) == 144, "offsetof NRadEngine::SPhFieldCand::from");
static_assert(offsetof(::NRadEngine::SPhFieldCand, to) == 160, "offsetof NRadEngine::SPhFieldCand::to");
static_assert(offsetof(::NRadEngine::SPhFieldCand, hull) == 176, "offsetof NRadEngine::SPhFieldCand::hull");
static_assert(offsetof(::NRadEngine::SPhFieldCand, flags) == 248, "offsetof NRadEngine::SPhFieldCand::flags");
static_assert(offsetof(::NRadEngine::SPhFieldCand, a) == 252, "offsetof NRadEngine::SPhFieldCand::a");
static_assert(offsetof(::NRadEngine::SPhFieldCand, b) == 268, "offsetof NRadEngine::SPhFieldCand::b");
static_assert(offsetof(::NRadEngine::SPhFieldCand, axis) == 284, "offsetof NRadEngine::SPhFieldCand::axis");
static_assert(offsetof(::NRadEngine::SPhFieldCand, apex) == 296, "offsetof NRadEngine::SPhFieldCand::apex");
static_assert(offsetof(::NRadEngine::SPhFieldCand, slope) == 308, "offsetof NRadEngine::SPhFieldCand::slope");
static_assert(offsetof(::NRadEngine::SPhFieldCand, x) == 312, "offsetof NRadEngine::SPhFieldCand::x");
static_assert(offsetof(::NRadEngine::SPhFieldCand, y) == 316, "offsetof NRadEngine::SPhFieldCand::y");
static_assert(offsetof(::NRadEngine::SPhFieldCand, dota) == 320, "offsetof NRadEngine::SPhFieldCand::dota");
static_assert(offsetof(::NRadEngine::SPhFieldCand, dotb) == 324, "offsetof NRadEngine::SPhFieldCand::dotb");
static_assert(offsetof(::NRadEngine::SPhFieldCand, dotacone) == 328, "offsetof NRadEngine::SPhFieldCand::dotacone");
static_assert(offsetof(::NRadEngine::SPhFieldCand, dotbcone) == 332, "offsetof NRadEngine::SPhFieldCand::dotbcone");
namespace NRadEngine {
struct SPhFieldContact {
public:
    ::NRadEngine::C3Vector pfric;
    ::NRadEngine::C3Vector imp;
    ::NRadEngine::C3Vector dir;
    float dist;
    unsigned int pidx;
};
}
static_assert(sizeof(::NRadEngine::SPhFieldContact) == 44, "sizeof NRadEngine::SPhFieldContact");
static_assert(offsetof(::NRadEngine::SPhFieldContact, pfric) == 0, "offsetof NRadEngine::SPhFieldContact::pfric");
static_assert(offsetof(::NRadEngine::SPhFieldContact, imp) == 12, "offsetof NRadEngine::SPhFieldContact::imp");
static_assert(offsetof(::NRadEngine::SPhFieldContact, dir) == 24, "offsetof NRadEngine::SPhFieldContact::dir");
static_assert(offsetof(::NRadEngine::SPhFieldContact, dist) == 36, "offsetof NRadEngine::SPhFieldContact::dist");
static_assert(offsetof(::NRadEngine::SPhFieldContact, pidx) == 40, "offsetof NRadEngine::SPhFieldContact::pidx");
namespace NRadEngine {
class CPhForceField : public ::NRadEngine::CPhItem {
protected:
    static const ::NRadEngine::CSymbol64 type_;
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CPhTarget ownerfrom;
    ::NRadEngine::CPhTarget ownerto;
    unsigned int jointidxfrom;
    unsigned int jointidxto;
    ::NRadEngine::CTransfQ localfrom;
    ::NRadEngine::CTransfQ localto;
    ::NRadEngine::CSphere desiredfrom;
    ::NRadEngine::CSphere desiredto;
    ::NRadEngine::C3Vector fromprev;
    ::NRadEngine::C3Vector toprev;
    ::NRadEngine::CTransfQ frame;
    ::NRadEngine::CTransfQ frameprev;
    ::NRadEngine::CPhTarget excluded;
    ::NRadEngine::SPhApplyForceData data;
    unsigned int pad0;
    struct {
    public:
        unsigned int enabled : 1;
        unsigned int disabledforperformance : 1;
        unsigned int hasprev : 1;
        unsigned int forcefield : 1;
        unsigned int rejectionfield : 1;
        unsigned int ascollision : 1;
        unsigned int manualupdate : 1;
        unsigned int warped : 1;
        unsigned int unused : 24;
    } opts;
    unsigned int AsForceField() const;
    unsigned int AsCollision() const { return Active() && ResolveAsCollision(); }
    static ::NRadEngine::CSymbol64 Type_();
    CPhForceField(CSymbol64 type = type_) : CPhItem(type), fromprev(0.0f), toprev(0.0f)
    {
        Reset();
    }
    void Setup(const ::NRadEngine::SPhApplyForceData &);
    void Destruct_();
    void Reset();
    void StartFrame();
    void Update();
    void Finalize();
    void Translate_(const ::NRadEngine::C3Vector &);
    unsigned int Enabled() const;
    void SetEnabled(unsigned int);
    unsigned int Active() const;
    unsigned int ApplyAsForceField() const;
    void SetApplyAsForceField(unsigned int);
    unsigned int RejectionField() const;
    void SetRejectionField(unsigned int);
    unsigned int ResolveAsCollision() const;
    void SetResolveAsCollision(unsigned int);
    unsigned int ManualUpdate() const;
    void SetManualUpdate(unsigned int);
    const ::NRadEngine::CPhTarget & OwnerFrom() const;
    void SetOwnerFrom(::NRadEngine::CPhTarget);
    const ::NRadEngine::CPhTarget & OwnerTo() const;
    void SetOwnerTo(::NRadEngine::CPhTarget);
    ::NRadEngine::CPhTarget OwnerBody() const;
    const unsigned int & JointIndexFrom() const;
    void SetJointIndexFrom(unsigned int);
    const unsigned int & JointIndexTo() const;
    void SetJointIndexTo(unsigned int);
    const ::NRadEngine::CTransfQ & LocalFrom() const;
    void SetLocalFrom(const ::NRadEngine::CTransfQ &);
    const ::NRadEngine::CTransfQ & LocalTo() const;
    void SetLocalTo(const ::NRadEngine::CTransfQ &);
    const ::NRadEngine::CSphere & DesiredFrom() const;
    void SetDesiredFrom(const ::NRadEngine::CSphere &);
    const ::NRadEngine::CSphere & DesiredTo() const;
    void SetDesiredTo(const ::NRadEngine::CSphere &);
    const ::NRadEngine::CTransfQ & FramePrev() const;
    const ::NRadEngine::CTransfQ & Frame() const;
    ::NRadEngine::CSymbol64 Name() const;
    void SetName(::NRadEngine::CSymbol64);
    void Warp();
    void SetWarped();
    const ::NRadEngine::CPhTarget & ExcludedBody() const;
    void SetExcludedBody(::NRadEngine::CPhTarget);
    const ::NRadEngine::SPhApplyForceData & Data() const;
    ::NRadEngine::SPhApplyForceData & Data();
};
}
static_assert(sizeof(::NRadEngine::CPhForceField) == 448, "sizeof NRadEngine::CPhForceField");
static_assert(offsetof(::NRadEngine::CPhForceField, name) == 56, "offsetof NRadEngine::CPhForceField::name");
static_assert(offsetof(::NRadEngine::CPhForceField, ownerfrom) == 64, "offsetof NRadEngine::CPhForceField::ownerfrom");
static_assert(offsetof(::NRadEngine::CPhForceField, ownerto) == 88, "offsetof NRadEngine::CPhForceField::ownerto");
static_assert(offsetof(::NRadEngine::CPhForceField, jointidxfrom) == 112, "offsetof NRadEngine::CPhForceField::jointidxfrom");
static_assert(offsetof(::NRadEngine::CPhForceField, jointidxto) == 116, "offsetof NRadEngine::CPhForceField::jointidxto");
static_assert(offsetof(::NRadEngine::CPhForceField, localfrom) == 120, "offsetof NRadEngine::CPhForceField::localfrom");
static_assert(offsetof(::NRadEngine::CPhForceField, localto) == 152, "offsetof NRadEngine::CPhForceField::localto");
static_assert(offsetof(::NRadEngine::CPhForceField, desiredfrom) == 184, "offsetof NRadEngine::CPhForceField::desiredfrom");
static_assert(offsetof(::NRadEngine::CPhForceField, desiredto) == 200, "offsetof NRadEngine::CPhForceField::desiredto");
static_assert(offsetof(::NRadEngine::CPhForceField, fromprev) == 216, "offsetof NRadEngine::CPhForceField::fromprev");
static_assert(offsetof(::NRadEngine::CPhForceField, toprev) == 228, "offsetof NRadEngine::CPhForceField::toprev");
static_assert(offsetof(::NRadEngine::CPhForceField, frame) == 240, "offsetof NRadEngine::CPhForceField::frame");
static_assert(offsetof(::NRadEngine::CPhForceField, frameprev) == 272, "offsetof NRadEngine::CPhForceField::frameprev");
static_assert(offsetof(::NRadEngine::CPhForceField, excluded) == 304, "offsetof NRadEngine::CPhForceField::excluded");
static_assert(offsetof(::NRadEngine::CPhForceField, data) == 328, "offsetof NRadEngine::CPhForceField::data");
static_assert(offsetof(::NRadEngine::CPhForceField, pad0) == 440, "offsetof NRadEngine::CPhForceField::pad0");
static_assert(offsetof(::NRadEngine::CPhForceField, opts) == 444, "offsetof NRadEngine::CPhForceField::opts");

inline void NRadEngine::CPhForceField::Destruct_()
{
    Reset();
    ::NRadEngine::CPhItem::Destruct_();
}
namespace NRadEngine {
inline void CPhForceField::SetEnabled(unsigned int on) { opts.enabled = on; }
inline void CPhForceField::SetManualUpdate(unsigned int on) { opts.manualupdate = on; }
inline void CPhForceField::SetApplyAsForceField(unsigned int on) { opts.forcefield = on; }
inline void CPhForceField::SetRejectionField(unsigned int on) { opts.rejectionfield = on; }
inline void CPhForceField::SetResolveAsCollision(unsigned int on) { opts.ascollision = on; }
}

namespace NRadEngine { inline CSymbol64 CPhForceField::Type_() { return type_; } }
namespace NRadEngine {
inline unsigned int CPhForceField::ResolveAsCollision() const { return opts.ascollision; }
inline unsigned int CPhForceField::ManualUpdate() const { return opts.manualupdate; }
inline unsigned int CPhForceField::RejectionField() const { return opts.rejectionfield; }
}

namespace NRadEngine {
inline unsigned int CPhForceField::Active() const { return CPhItem::Active() && opts.enabled && !opts.disabledforperformance; }
inline unsigned int CPhForceField::ApplyAsForceField() const { return opts.forcefield; }
inline unsigned int CPhForceField::AsForceField() const { return Active() && ApplyAsForceField(); }
}

namespace NRadEngine {
inline void CPhForceField::SetWarped() { opts.warped = 1; }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::SPhApplyForceData & NRadEngine::CPhForceField::Data() { return data; }
inline const ::NRadEngine::CSphere & NRadEngine::CPhForceField::DesiredFrom() const { return desiredfrom; }
inline const ::NRadEngine::CSphere & NRadEngine::CPhForceField::DesiredTo() const { return desiredto; }
inline const ::NRadEngine::CPhTarget & NRadEngine::CPhForceField::ExcludedBody() const { return excluded; }
inline const ::NRadEngine::CTransfQ & NRadEngine::CPhForceField::Frame() const { return frame; }
inline const ::NRadEngine::CTransfQ & NRadEngine::CPhForceField::FramePrev() const { return frameprev; }
inline void NRadEngine::CPhForceField::SetDesiredFrom(const ::NRadEngine::CSphere &a0) { desiredfrom = a0; }
inline void NRadEngine::CPhForceField::SetDesiredTo(const ::NRadEngine::CSphere &a0) { desiredto = a0; }
inline void NRadEngine::CPhForceField::SetExcludedBody(::NRadEngine::CPhTarget a0) { excluded = a0; }
inline void NRadEngine::CPhForceField::SetJointIndexFrom(unsigned int a0) { jointidxfrom = a0; }
inline void NRadEngine::CPhForceField::SetJointIndexTo(unsigned int a0) { jointidxto = a0; }
inline void NRadEngine::CPhForceField::SetLocalFrom(const ::NRadEngine::CTransfQ &a0) { localfrom = a0; }
inline void NRadEngine::CPhForceField::SetLocalTo(const ::NRadEngine::CTransfQ &a0) { localto = a0; }
inline void NRadEngine::CPhForceField::SetName(::NRadEngine::CSymbol64 a0) { name = a0; }
inline void NRadEngine::CPhForceField::SetOwnerFrom(::NRadEngine::CPhTarget a0) { ownerfrom = a0; }
inline void NRadEngine::CPhForceField::SetOwnerTo(::NRadEngine::CPhTarget a0) { ownerto = a0; }
