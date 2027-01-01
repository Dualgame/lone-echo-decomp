#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { struct SPhPinConstraintData; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class C34Matrix; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { template <class T0> class CPhTable; }
namespace NRadEngine { class CPhPinConstraint; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine {
class CPhPinConstraint : public ::NRadEngine::CPhItem {
protected:
    static const ::NRadEngine::CSymbol64 type_;
public:
    const ::NRadEngine::SPhPinConstraintData * data;
    ::NRadEngine::CPhTarget parent;
    ::NRadEngine::CPhTarget child;
    ::NRadEngine::CGeoMath::SEigenBasis eigen;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float strain;
    struct {
    public:
        ::NRadEngine::C3Vector com;
        ::NRadEngine::C3Vector breakingvel;
        ::NRadEngine::CTable<::NRadEngine::C3Vector> childoffsets;
        ::NRadEngine::CTable<::NRadEngine::C3Vector> stchildoffsets;
        ::NRadEngine::CTable<::NRadEngine::C3Vector> parentoffsets;
        ::NRadEngine::CTable<::NRadEngine::C3Vector> stparentoffsets;
    } inst;
protected:
    ::NRadEngine::C3Vector ComputeCOM(::NRadEngine::CPhBody *, ::NRadEngine::CPhBody *, unsigned int, unsigned int);
    void ShapeMatchCluster(::NRadEngine::CPhBody *, const ::NRadEngine::CTable<::NRadEngine::C3Vector> &, unsigned __int64, unsigned __int64, const ::NRadEngine::CQuaternion &, const ::NRadEngine::C3Vector &, float);
    void ShapeMatchCluster(::NRadEngine::CPhBody *, const ::NRadEngine::CTable<::NRadEngine::C3Vector> &, unsigned __int64, unsigned __int64, const ::NRadEngine::C3Vector &, float);
    void ShapeMatchBody(::NRadEngine::CPhBody *, const ::NRadEngine::CTable<::NRadEngine::C3Vector> &, const ::NRadEngine::CQuaternion &, const ::NRadEngine::C3Vector &, float);
    void ShapeMatchBody(::NRadEngine::CPhBody *, const ::NRadEngine::CTable<::NRadEngine::C3Vector> &, const ::NRadEngine::C3Vector &, float);
    ::NRadEngine::C3Vector ComputeClusterAverageVelocity(::NRadEngine::CPhBody *, unsigned __int64, unsigned __int64);
    ::NRadEngine::C3Vector ComputeBodyAverageVelocity(::NRadEngine::CPhBody *);
    ::NRadEngine::C3Vector ComputeSeparatingVelocity(::NRadEngine::CPhBody *, ::NRadEngine::CPhBody *);
    unsigned int ProcessBreakability(::NRadEngine::C3Vector, float);
    void PrepareOriMatrix(::NRadEngine::CPhBody *, ::NRadEngine::CPhBody *, unsigned int, unsigned int, const ::NRadEngine::C3Vector &, ::NRadEngine::C34Matrix &);
    void LinkBodies();
    void UnlinkBodies();
public:
    static ::NRadEngine::CSymbol64 Type_();
    CPhPinConstraint(::NRadEngine::CSymbol64 = type_);
    void Setup(const ::NRadEngine::SPhPinConstraintData &, const ::NRadEngine::CTable<::NRadEngine::CPhTarget> &, const ::NRadEngine::CTransfQ &);
    void Destruct_();
    void Translate_(const ::NRadEngine::C3Vector &);
    void Apply(float);
    ::NRadEngine::CPhTarget & Parent();
    ::NRadEngine::CPhTarget & Child();
    void Break();
    void Unbreak();
    void SetBreakable(unsigned int);
    unsigned int Broken() const;
    unsigned int Breakable() const;
    unsigned int BreakableByStrain() const;
    unsigned int ProjectiveBreaking() const;
    ::NRadEngine::CSymbol64 Name() const;
    unsigned __int64 MemoryUsage() const;
};
}
static_assert(sizeof(::NRadEngine::CPhPinConstraint) == 496, "sizeof NRadEngine::CPhPinConstraint");
static_assert(offsetof(::NRadEngine::CPhPinConstraint, data) == 56, "offsetof NRadEngine::CPhPinConstraint::data");
static_assert(offsetof(::NRadEngine::CPhPinConstraint, parent) == 64, "offsetof NRadEngine::CPhPinConstraint::parent");
static_assert(offsetof(::NRadEngine::CPhPinConstraint, child) == 88, "offsetof NRadEngine::CPhPinConstraint::child");
static_assert(offsetof(::NRadEngine::CPhPinConstraint, eigen) == 112, "offsetof NRadEngine::CPhPinConstraint::eigen");
static_assert(offsetof(::NRadEngine::CPhPinConstraint, flags) == 240, "offsetof NRadEngine::CPhPinConstraint::flags");
static_assert(offsetof(::NRadEngine::CPhPinConstraint, strain) == 244, "offsetof NRadEngine::CPhPinConstraint::strain");
static_assert(offsetof(::NRadEngine::CPhPinConstraint, inst) == 248, "offsetof NRadEngine::CPhPinConstraint::inst");
namespace NRadEngine { inline CSymbol64 CPhPinConstraint::Type_() { return type_; } }

#include "engine/libs/physics/data/cphdata.h"
namespace NRadEngine {
inline unsigned int CPhPinConstraint::Breakable() const { return flags.True(2) && data->breakingvel != C3Vector::zero; }
}

inline unsigned int NRadEngine::CPhPinConstraint::Broken() const { return flags.True(1); }
inline ::NRadEngine::CPhTarget & NRadEngine::CPhPinConstraint::Child() { return child; }
inline ::NRadEngine::CPhTarget & NRadEngine::CPhPinConstraint::Parent() { return parent; }
inline void NRadEngine::CPhPinConstraint::SetBreakable(unsigned int a0) { flags.SetTo(2, a0); }
