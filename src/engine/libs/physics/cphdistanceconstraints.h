#pragma once
#include "engine/libs/physics/data/spxdata.h"

#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphinternalconstraints.h"
#include "engine/libs/physics/data/cphdata.h"
#include <stddef.h>
namespace NRadEngine { struct SPxCtDistanceData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SPhDistanceProjectTask; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { struct SPhCtDistanceData; }
namespace NRadEngine { struct SPhParticleA; }
namespace NRadEngine { template <class T0> class CPhTable; }
namespace NRadEngine { class CPhDistanceConstraints; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine {
class CPhDistanceConstraints : public ::NRadEngine::CPhInternalConstraints {
public:
    struct SConstraint {
    public:
        float dist;
    };
protected:
    static const ::NRadEngine::CSymbol64 type_;
public:
    ::NRadEngine::CTable<::NRadEngine::SPxCtDistanceData> data;
    ::NRadEngine::CTable<::NRadEngine::CPhDistanceConstraints::SConstraint> constraints;
    unsigned __int64 mode;
    float compress;
    float stretch;
protected:
    void SetupCons(unsigned __int64, unsigned int, unsigned int);
    void ProjectRange(::NRadEngine::SPhDistanceProjectTask *) const;
public:
    static ::NRadEngine::CSymbol64 Type_();
    CPhDistanceConstraints(CSymbol64 type = type_)
        : CPhInternalConstraints(type)
        , data(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
        , constraints(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    {
    }
    void Destruct_() {
        data.Reset();
        constraints.Reset();
        CPhInternalConstraints::Destruct_();
    }
    void SetupEdges(const ::NRadEngine::CPhTarget &, ::NRadEngine::SPhBodyData::EDistMode);
    void SetupOpposites(const ::NRadEngine::CPhTarget &, ::NRadEngine::SPhBodyData::EDistMode);
    void SetupExplicit(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CTable<::NRadEngine::SPhCtDistanceData> &, ::NRadEngine::SPhBodyData::EDistMode, float, float);
    unsigned __int64 Used() const;
    const ::NRadEngine::SPxCtDistanceData & Definition(unsigned __int64) const;
    const ::NRadEngine::CPhDistanceConstraints::SConstraint & Constraint(unsigned __int64) const;
    float CompressPercent() const;
    void SetCompressPercent(float);
    float StretchPercent() const;
    void SetStretchPercent(float);
    void Revert();
    void Freeze();
    void Project(float, ::NRadEngine::SPhParticleA *, float) const;
    unsigned __int64 MemoryUsage() const;
    friend struct SPhDistanceProjectTask;
};
}
static_assert(sizeof(::NRadEngine::CPhDistanceConstraints) == 200, "sizeof NRadEngine::CPhDistanceConstraints");
static_assert(offsetof(::NRadEngine::CPhDistanceConstraints, data) == 72, "offsetof NRadEngine::CPhDistanceConstraints::data");
static_assert(offsetof(::NRadEngine::CPhDistanceConstraints, constraints) == 128, "offsetof NRadEngine::CPhDistanceConstraints::constraints");
static_assert(offsetof(::NRadEngine::CPhDistanceConstraints, mode) == 184, "offsetof NRadEngine::CPhDistanceConstraints::mode");
static_assert(offsetof(::NRadEngine::CPhDistanceConstraints, compress) == 192, "offsetof NRadEngine::CPhDistanceConstraints::compress");
static_assert(offsetof(::NRadEngine::CPhDistanceConstraints, stretch) == 196, "offsetof NRadEngine::CPhDistanceConstraints::stretch");
static_assert(sizeof(::NRadEngine::CPhDistanceConstraints::SConstraint) == 4, "sizeof NRadEngine::CPhDistanceConstraints::SConstraint");
static_assert(offsetof(::NRadEngine::CPhDistanceConstraints::SConstraint, dist) == 0, "offsetof NRadEngine::CPhDistanceConstraints::SConstraint::dist");

namespace NRadEngine {
}

namespace NRadEngine {
}

inline const ::NRadEngine::CPhDistanceConstraints::SConstraint & NRadEngine::CPhDistanceConstraints::Constraint(unsigned __int64 a0) const { return constraints[a0]; }
inline const ::NRadEngine::SPxCtDistanceData & NRadEngine::CPhDistanceConstraints::Definition(unsigned __int64 a0) const { return data[a0]; }
inline unsigned __int64 NRadEngine::CPhDistanceConstraints::Used() const { return data.Used(); }
