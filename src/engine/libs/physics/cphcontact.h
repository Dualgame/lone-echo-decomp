#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphparticle.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CPhSamplePoint; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { template <class T0> class CPhTable; }
namespace NRadEngine { class CPhContact; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine {
class CPhContact : public ::NRadEngine::CPhItem {
public:
    struct SData;
    struct SData {
    public:
        ::NRadEngine::C3Vector poc;
        ::NRadEngine::C3Vector nrm;
        ::NRadEngine::C3Vector clv;
    };
protected:
    static const ::NRadEngine::CSymbol64 type_;
public:
    ::NRadEngine::CPhTarget b[2];
    ::NRadEngine::CPhSamplePoint p[2];
    unsigned int frametag;
    unsigned short next;
    ::NRadEngine::CFlagsT<unsigned short,1> flags;
    unsigned __int64 impactdelay;
    ::NRadEngine::CPhContact::SData cur;
    ::NRadEngine::CPhContact::SData prev;
    ::NRadEngine::CPhContact::SData avg;
    float sum;
    static ::NRadEngine::CSymbol64 Type_();
    CPhContact(CSymbol64 type = type_) : CPhItem(type), flags(0) {}
    void Initialize(const ::NRadEngine::CPhBody &, const ::NRadEngine::CPhBody &, unsigned int);
    static unsigned short HashKey(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &);
    unsigned short HashKey() const;
    ::NRadEngine::CPhTarget Body(unsigned __int64) const;
    const ::NRadEngine::CPhSamplePoint & SamplePoint(unsigned __int64) const;
    const ::NRadEngine::C3Vector & PointOfCollision() const;
    C3Vector Normal(unsigned __int64 i) const {
        return i == 0 ? cur.nrm : -cur.nrm;
    }
    float Pressure() const;
    C3Vector ClosingVelocity(unsigned __int64 idx) const
    {
        return idx == 0 ? cur.clv : -cur.clv;
    }
    float ImpactSpeed() const;
    ::NRadEngine::C3Vector ImpactVelocity(unsigned __int64) const;
    unsigned int First();
    void SetFirst(unsigned int);
    unsigned int Bump();
    void SetBump(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CPhContact) == 272, "sizeof NRadEngine::CPhContact");
static_assert(offsetof(::NRadEngine::CPhContact, b) == 56, "offsetof NRadEngine::CPhContact::b");
static_assert(offsetof(::NRadEngine::CPhContact, p) == 104, "offsetof NRadEngine::CPhContact::p");
static_assert(offsetof(::NRadEngine::CPhContact, frametag) == 144, "offsetof NRadEngine::CPhContact::frametag");
static_assert(offsetof(::NRadEngine::CPhContact, next) == 148, "offsetof NRadEngine::CPhContact::next");
static_assert(offsetof(::NRadEngine::CPhContact, flags) == 150, "offsetof NRadEngine::CPhContact::flags");
static_assert(offsetof(::NRadEngine::CPhContact, impactdelay) == 152, "offsetof NRadEngine::CPhContact::impactdelay");
static_assert(offsetof(::NRadEngine::CPhContact, cur) == 160, "offsetof NRadEngine::CPhContact::cur");
static_assert(offsetof(::NRadEngine::CPhContact, prev) == 196, "offsetof NRadEngine::CPhContact::prev");
static_assert(offsetof(::NRadEngine::CPhContact, avg) == 232, "offsetof NRadEngine::CPhContact::avg");
static_assert(offsetof(::NRadEngine::CPhContact, sum) == 268, "offsetof NRadEngine::CPhContact::sum");
static_assert(sizeof(::NRadEngine::CPhContact::SData) == 36, "sizeof NRadEngine::CPhContact::SData");
static_assert(offsetof(::NRadEngine::CPhContact::SData, poc) == 0, "offsetof NRadEngine::CPhContact::SData::poc");
static_assert(offsetof(::NRadEngine::CPhContact::SData, nrm) == 12, "offsetof NRadEngine::CPhContact::SData::nrm");
static_assert(offsetof(::NRadEngine::CPhContact::SData, clv) == 24, "offsetof NRadEngine::CPhContact::SData::clv");
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine { inline CSymbol64 CPhContact::Type_() { return type_; } }
namespace NRadEngine {
inline CPhTarget CPhContact::Body(unsigned __int64 i) const { RAD_ASSERT(i < 2); return b[i]; }
}

namespace NRadEngine {
inline unsigned short CPhContact::HashKey(const CPhTarget &b0, const CPhTarget &b1) {
    RAD_ASSERT(b0id < b1id);
    const unsigned short i0 = (unsigned short)(unsigned int)b0.Id();
    const unsigned short i1 = (unsigned short)(unsigned int)b1.Id();
    return (unsigned short)(i0 ^ (unsigned short)(i1 << 7) ^ (unsigned short)(i1 >> 9));
}
inline float CPhContact::ImpactSpeed() const { return C3Vector::Dot(-cur.clv, cur.nrm); }
inline unsigned short CPhContact::HashKey() const { return HashKey(b[0], b[1]); }
}

namespace NRadEngine {
inline C3Vector CPhContact::ImpactVelocity(unsigned __int64 idx) const { return -ImpactSpeed() * Normal(idx); }
}

namespace NRadEngine {
inline const CPhSamplePoint &CPhContact::SamplePoint(unsigned __int64 idx) const {
    RAD_ASSERT(idx < 2);
    return p[idx];
}
}

namespace NRadEngine {
inline const C3Vector &CPhContact::PointOfCollision() const { return cur.poc; }
}

namespace NRadEngine {
}

inline unsigned int NRadEngine::CPhContact::Bump() { return flags.True(2); }
inline unsigned int NRadEngine::CPhContact::First() { return flags.True(1); }
inline void NRadEngine::CPhContact::SetBump(unsigned int a0) { flags.SetTo(2, a0); }
inline void NRadEngine::CPhContact::SetFirst(unsigned int a0) { flags.SetTo(1, a0); }

namespace NRadEngine {
}
