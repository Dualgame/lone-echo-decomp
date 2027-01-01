#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CPhCompound; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
struct SPhCustomConstraintEventRecord {
    static const char * TypeName();
    static ::NRadEngine::CSymbol64 TypeId();
    enum EType : int { eBeforeSolver = 0, eBeforeInternalConstraints = 1, eBeforeExternalConstraints = 2, eBeforeCollision = 3, eAfterSecondaryCollisionResolution = 4, eBeforeProcessContacts = 5 };
    float inviter;
    ::NRadEngine::SPad<4> pad0;
    static void MakeFilter(::NRadEngine::CFixedStringT<128> &, ::NRadEngine::SPhCustomConstraintEventRecord::EType, const ::NRadEngine::CPhZone &);
    static ::NRadEngine::CSymbol64 MakeFilter(::NRadEngine::SPhCustomConstraintEventRecord::EType, const ::NRadEngine::CPhZone &);
    void Send(::NRadEngine::SPhCustomConstraintEventRecord::EType, ::NRadEngine::CPhId, float);
};
}
static_assert(sizeof(::NRadEngine::SPhCustomConstraintEventRecord) == 8, "sizeof NRadEngine::SPhCustomConstraintEventRecord");
static_assert(offsetof(::NRadEngine::SPhCustomConstraintEventRecord, inviter) == 0, "offsetof NRadEngine::SPhCustomConstraintEventRecord::inviter");
static_assert(offsetof(::NRadEngine::SPhCustomConstraintEventRecord, pad0) == 4, "offsetof NRadEngine::SPhCustomConstraintEventRecord::pad0");
namespace NRadEngine {
struct SPhExternalSolverEventRecord {
    static const char * TypeName();
    static ::NRadEngine::CSymbol64 TypeId();
    unsigned __int64 pad0;
    static void MakeFilter(::NRadEngine::CFixedStringT<128> &, const ::NRadEngine::CPhZone &);
    static ::NRadEngine::CSymbol64 MakeFilter(const ::NRadEngine::CPhZone &);
    void Send(::NRadEngine::CPhId);
};
}
static_assert(sizeof(::NRadEngine::SPhExternalSolverEventRecord) == 8, "sizeof NRadEngine::SPhExternalSolverEventRecord");
static_assert(offsetof(::NRadEngine::SPhExternalSolverEventRecord, pad0) == 0, "offsetof NRadEngine::SPhExternalSolverEventRecord::pad0");
namespace NRadEngine {
struct SPhCollisionEventRecord {
    static const char * TypeName();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::CPhTarget contact;
    unsigned int bodyidx;
    unsigned int pad_;
    enum EEvent : int { eContact = 0, eCollision = 1 };
    static void MakeFilter(::NRadEngine::CFixedStringT<128> &, ::NRadEngine::SPhCollisionEventRecord::EEvent, const ::NRadEngine::CPhBody &);
    static ::NRadEngine::CSymbol64 MakeFilter(::NRadEngine::SPhCollisionEventRecord::EEvent, const ::NRadEngine::CPhBody &);
    void Send(::NRadEngine::SPhCollisionEventRecord::EEvent);
};
}
static_assert(sizeof(::NRadEngine::SPhCollisionEventRecord) == 32, "sizeof NRadEngine::SPhCollisionEventRecord");
static_assert(offsetof(::NRadEngine::SPhCollisionEventRecord, contact) == 0, "offsetof NRadEngine::SPhCollisionEventRecord::contact");
static_assert(offsetof(::NRadEngine::SPhCollisionEventRecord, bodyidx) == 24, "offsetof NRadEngine::SPhCollisionEventRecord::bodyidx");
static_assert(offsetof(::NRadEngine::SPhCollisionEventRecord, pad_) == 28, "offsetof NRadEngine::SPhCollisionEventRecord::pad_");
namespace NRadEngine {
struct SPhSeparatedEventRecord {
    static const char * TypeName();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::CPhTarget collider;
    ::NRadEngine::CPhTarget collidee;
    enum EEvent : int { eSeparated = 0, eCollisionFailure = 1, eEmergency1Reached = 2 };
    void Flip();
    static void MakeFilter(::NRadEngine::CFixedStringT<128> &, ::NRadEngine::SPhSeparatedEventRecord::EEvent, const ::NRadEngine::CPhTarget &);
    static ::NRadEngine::CSymbol64 MakeFilter(::NRadEngine::SPhSeparatedEventRecord::EEvent, const ::NRadEngine::CPhTarget &);
    void Send(::NRadEngine::SPhSeparatedEventRecord::EEvent);
};
}
static_assert(sizeof(::NRadEngine::SPhSeparatedEventRecord) == 48, "sizeof NRadEngine::SPhSeparatedEventRecord");
static_assert(offsetof(::NRadEngine::SPhSeparatedEventRecord, collider) == 0, "offsetof NRadEngine::SPhSeparatedEventRecord::collider");
static_assert(offsetof(::NRadEngine::SPhSeparatedEventRecord, collidee) == 24, "offsetof NRadEngine::SPhSeparatedEventRecord::collidee");
namespace NRadEngine {
struct SPhMotionEventRecord {
    static const char * TypeName();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::CPhTarget body;
    ::NRadEngine::C3Vector from;
    ::NRadEngine::C3Vector to;
    enum EEvent : int { eMotionWarning = 0 };
    static void MakeFilter(::NRadEngine::CFixedStringT<128> &, ::NRadEngine::SPhMotionEventRecord::EEvent, const ::NRadEngine::CPhTarget &);
    static ::NRadEngine::CSymbol64 MakeFilter(::NRadEngine::SPhMotionEventRecord::EEvent, const ::NRadEngine::CPhTarget &);
    void Send(::NRadEngine::SPhMotionEventRecord::EEvent);
};
}
static_assert(sizeof(::NRadEngine::SPhMotionEventRecord) == 48, "sizeof NRadEngine::SPhMotionEventRecord");
static_assert(offsetof(::NRadEngine::SPhMotionEventRecord, body) == 0, "offsetof NRadEngine::SPhMotionEventRecord::body");
static_assert(offsetof(::NRadEngine::SPhMotionEventRecord, from) == 24, "offsetof NRadEngine::SPhMotionEventRecord::from");
static_assert(offsetof(::NRadEngine::SPhMotionEventRecord, to) == 36, "offsetof NRadEngine::SPhMotionEventRecord::to");
namespace NRadEngine {
struct SPhCompoundEventRecord {
    static const char * TypeName();
    static ::NRadEngine::CSymbol64 TypeId();
    ::NRadEngine::CPhTarget compound;
    ::NRadEngine::CPhTarget attachment;
    ::NRadEngine::CPhTarget attachment2;
    float straindelta;
    float straintotal;
    float strainlimit;
    ::NRadEngine::C3Vector separateat;
    ::NRadEngine::C3Vector lastimpulse;
    unsigned int pad0;
    enum EEvent : int { eStrain = 0, eDetached = 1, eFractured = 2, eConnectionBroken = 3, eAllDetached = 4 };
    static void MakeFilter(::NRadEngine::CFixedStringT<128> &, ::NRadEngine::SPhCompoundEventRecord::EEvent, const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhCompound &);
    static void MakeFilter(::NRadEngine::CFixedStringT<128> &, ::NRadEngine::SPhCompoundEventRecord::EEvent, const ::NRadEngine::CPhTarget &);
    static ::NRadEngine::CSymbol64 MakeFilter(::NRadEngine::SPhCompoundEventRecord::EEvent, const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhCompound &);
    static ::NRadEngine::CSymbol64 MakeFilter(::NRadEngine::SPhCompoundEventRecord::EEvent, const ::NRadEngine::CPhTarget &);
    SPhCompoundEventRecord();
    void Send(::NRadEngine::SPhCompoundEventRecord::EEvent);
    static void Send(::NRadEngine::SPhCompoundEventRecord::EEvent, const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &, float, float, float);
    static void SendConnectionBroken(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &, const ::NRadEngine::C3Vector &);
    static void SendAllDetached(const ::NRadEngine::CPhTarget &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
};
}
static_assert(sizeof(::NRadEngine::SPhCompoundEventRecord) == 112, "sizeof NRadEngine::SPhCompoundEventRecord");
static_assert(offsetof(::NRadEngine::SPhCompoundEventRecord, compound) == 0, "offsetof NRadEngine::SPhCompoundEventRecord::compound");
static_assert(offsetof(::NRadEngine::SPhCompoundEventRecord, attachment) == 24, "offsetof NRadEngine::SPhCompoundEventRecord::attachment");
static_assert(offsetof(::NRadEngine::SPhCompoundEventRecord, attachment2) == 48, "offsetof NRadEngine::SPhCompoundEventRecord::attachment2");
static_assert(offsetof(::NRadEngine::SPhCompoundEventRecord, straindelta) == 72, "offsetof NRadEngine::SPhCompoundEventRecord::straindelta");
static_assert(offsetof(::NRadEngine::SPhCompoundEventRecord, straintotal) == 76, "offsetof NRadEngine::SPhCompoundEventRecord::straintotal");
static_assert(offsetof(::NRadEngine::SPhCompoundEventRecord, strainlimit) == 80, "offsetof NRadEngine::SPhCompoundEventRecord::strainlimit");
static_assert(offsetof(::NRadEngine::SPhCompoundEventRecord, separateat) == 84, "offsetof NRadEngine::SPhCompoundEventRecord::separateat");
static_assert(offsetof(::NRadEngine::SPhCompoundEventRecord, lastimpulse) == 96, "offsetof NRadEngine::SPhCompoundEventRecord::lastimpulse");
static_assert(offsetof(::NRadEngine::SPhCompoundEventRecord, pad0) == 108, "offsetof NRadEngine::SPhCompoundEventRecord::pad0");

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::SPhCollisionEventRecord::TypeId() { return RAD_SYM("SPhCollisionEventRecord"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SPhCompoundEventRecord::TypeId() { return RAD_SYM("SPhCompoundEventRecord"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SPhCustomConstraintEventRecord::TypeId() { return RAD_SYM("SPhCustomConstraintEventRecord"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SPhExternalSolverEventRecord::TypeId() { return RAD_SYM("SPhExternalSolverEventRecord"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SPhMotionEventRecord::TypeId() { return RAD_SYM("SPhMotionEventRecord"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SPhSeparatedEventRecord::TypeId() { return RAD_SYM("SPhSeparatedEventRecord"); }
}

namespace NRadEngine {
inline void SPhSeparatedEventRecord::Flip() {
    const CPhTarget t = collider;
    collider = collidee;
    collidee = t;
}
}
