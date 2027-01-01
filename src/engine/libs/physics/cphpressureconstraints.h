#pragma once
#include "physics/data/spxdata.h"

#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphinternalconstraints.h"
#include <stddef.h>
namespace NRadEngine { struct SPxCtPressureData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SPhPressureProjectTask; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { struct SPhParticleA; }
namespace NRadEngine { template <class T0> class CPhTable; }
namespace NRadEngine { class CPhPressureConstraints; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine {
class CPhPressureConstraints : public ::NRadEngine::CPhInternalConstraints {
public:
    struct SConstraint {
    public:
        float volume;
    };
protected:
    static const ::NRadEngine::CSymbol64 type_;
public:
    ::NRadEngine::CTable<::NRadEngine::SPxCtPressureData> data;
    ::NRadEngine::CTable<unsigned short> indices;
    float pressure;
    float convergence;
    ::NRadEngine::CTable<::NRadEngine::CPhPressureConstraints::SConstraint> constraints;
protected:
    void GeneratePressureVolume(::NRadEngine::SPxCtPressureData &);
    void ProjectRange(::NRadEngine::SPhPressureProjectTask *) const;
public:
    static ::NRadEngine::CSymbol64 Type_();
    CPhPressureConstraints(CSymbol64 type = type_)
        : CPhInternalConstraints(type)
        , data(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
        , indices(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
        , pressure(1.0f)
        , convergence(1.0f)
        , constraints(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    {
    }
    void Destruct_() {
        data.Reset();
        indices.Reset();
        constraints.Reset();
        CPhInternalConstraints::Destruct_();
    }
    void SetupFullBody(const ::NRadEngine::CPhTarget &);
    const ::NRadEngine::SPxCtPressureData & Definition(unsigned __int64) const;
    float Pressure() const;
    void SetPressure(float);
    float Convergence() const;
    void SetConvergence(float);
    void Revert();
    void Freeze();
    void Project(float, ::NRadEngine::SPhParticleA *, float) const;
    unsigned __int64 MemoryUsage() const;
    friend struct SPhPressureProjectTask;
};
}
static_assert(sizeof(::NRadEngine::CPhPressureConstraints) == 248, "sizeof NRadEngine::CPhPressureConstraints");
static_assert(offsetof(::NRadEngine::CPhPressureConstraints, data) == 72, "offsetof NRadEngine::CPhPressureConstraints::data");
static_assert(offsetof(::NRadEngine::CPhPressureConstraints, indices) == 128, "offsetof NRadEngine::CPhPressureConstraints::indices");
static_assert(offsetof(::NRadEngine::CPhPressureConstraints, pressure) == 184, "offsetof NRadEngine::CPhPressureConstraints::pressure");
static_assert(offsetof(::NRadEngine::CPhPressureConstraints, convergence) == 188, "offsetof NRadEngine::CPhPressureConstraints::convergence");
static_assert(offsetof(::NRadEngine::CPhPressureConstraints, constraints) == 192, "offsetof NRadEngine::CPhPressureConstraints::constraints");
static_assert(sizeof(::NRadEngine::CPhPressureConstraints::SConstraint) == 4, "sizeof NRadEngine::CPhPressureConstraints::SConstraint");
static_assert(offsetof(::NRadEngine::CPhPressureConstraints::SConstraint, volume) == 0, "offsetof NRadEngine::CPhPressureConstraints::SConstraint::volume");

namespace NRadEngine {
}

namespace NRadEngine {
}

inline float NRadEngine::CPhPressureConstraints::Convergence() const { return convergence; }
inline const ::NRadEngine::SPxCtPressureData & NRadEngine::CPhPressureConstraints::Definition(unsigned __int64 a0) const { return data[a0]; }
inline float NRadEngine::CPhPressureConstraints::Pressure() const { return pressure; }
inline void NRadEngine::CPhPressureConstraints::SetConvergence(float a0) { convergence = a0; }
inline void NRadEngine::CPhPressureConstraints::SetPressure(float a0) { pressure = a0; }
