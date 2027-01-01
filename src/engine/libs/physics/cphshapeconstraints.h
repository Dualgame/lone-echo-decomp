#pragma once

#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphinternalconstraints.h"
#include <stddef.h>
namespace NRadEngine { struct SPxClusterData; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SPhShapeProjectTask; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { struct SPhParticleA; }
namespace NRadEngine { template <class T0> class CPhTable; }
namespace NRadEngine { class CPhShapeConstraints; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine {
class CPhShapeConstraints : public ::NRadEngine::CPhInternalConstraints {
public:
    struct SConstraint {
    public:
        unsigned int idx;
        ::NRadEngine::SPad<12> pad_;
        ::NRadEngine::CGeoMath::SEigenBasis eigen;
    };
protected:
    static const ::NRadEngine::CSymbol64 type_;
public:
    ::NRadEngine::CTable<::NRadEngine::SPxClusterData> clusters;
    ::NRadEngine::CTable<unsigned short> dindices;
    ::NRadEngine::CTable<float> dweights;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> doffsets;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> offsets;
    ::NRadEngine::CTable<::NRadEngine::CPhShapeConstraints::SConstraint> constraints;
protected:
    void ProjectRange(::NRadEngine::SPhShapeProjectTask *) const;
public:
    static ::NRadEngine::CSymbol64 Type_();
    CPhShapeConstraints(CSymbol64 type = type_)
        : CPhInternalConstraints(type), clusters(CMemParmsT<unsigned __int64>(0, 32)), dindices(CMemParmsT<unsigned __int64>(0, 32)), dweights(CMemParmsT<unsigned __int64>(0, 32)), doffsets(CMemParmsT<unsigned __int64>(0, 32)), offsets(CMemParmsT<unsigned __int64>(0, 32)), constraints(CMemParmsT<unsigned __int64>(0, 32))
    {
    }
    void Destruct_()
    {
        clusters.Reset();
        dindices.Reset();
        dweights.Reset();
        doffsets.Reset();
        offsets.Reset();
        constraints.Reset();
        CPhInternalConstraints::Destruct_();
    }
    void SetupFullBody(const ::NRadEngine::CPhTarget &);
    void SetupParticles(const ::NRadEngine::CPhTarget &);
    void SetupBending(const ::NRadEngine::CPhTarget &);
    void SetupSurface(const ::NRadEngine::CPhTarget &);
    void SetupFEM(unsigned int, const ::NRadEngine::CPhTarget &);
    void SetupClusters(const ::NRadEngine::CPhTarget &);
    const ::NRadEngine::SPxClusterData & Cluster(unsigned __int64) const;
    ::NRadEngine::CGeoMath::SCluster GeoCluster(unsigned __int64) const;
    void Revert();
    void Freeze();
    void Project(float, ::NRadEngine::SPhParticleA *, float) const;
    unsigned __int64 MemoryUsage() const;
    friend struct SPhShapeProjectTask;
};
}
static_assert(sizeof(::NRadEngine::CPhShapeConstraints) == 408, "sizeof NRadEngine::CPhShapeConstraints");
static_assert(offsetof(::NRadEngine::CPhShapeConstraints, clusters) == 72, "offsetof NRadEngine::CPhShapeConstraints::clusters");
static_assert(offsetof(::NRadEngine::CPhShapeConstraints, dindices) == 128, "offsetof NRadEngine::CPhShapeConstraints::dindices");
static_assert(offsetof(::NRadEngine::CPhShapeConstraints, dweights) == 184, "offsetof NRadEngine::CPhShapeConstraints::dweights");
static_assert(offsetof(::NRadEngine::CPhShapeConstraints, doffsets) == 240, "offsetof NRadEngine::CPhShapeConstraints::doffsets");
static_assert(offsetof(::NRadEngine::CPhShapeConstraints, offsets) == 296, "offsetof NRadEngine::CPhShapeConstraints::offsets");
static_assert(offsetof(::NRadEngine::CPhShapeConstraints, constraints) == 352, "offsetof NRadEngine::CPhShapeConstraints::constraints");
static_assert(sizeof(::NRadEngine::CPhShapeConstraints::SConstraint) == 144, "sizeof NRadEngine::CPhShapeConstraints::SConstraint");
static_assert(offsetof(::NRadEngine::CPhShapeConstraints::SConstraint, idx) == 0, "offsetof NRadEngine::CPhShapeConstraints::SConstraint::idx");
static_assert(offsetof(::NRadEngine::CPhShapeConstraints::SConstraint, pad_) == 4, "offsetof NRadEngine::CPhShapeConstraints::SConstraint::pad_");
static_assert(offsetof(::NRadEngine::CPhShapeConstraints::SConstraint, eigen) == 16, "offsetof NRadEngine::CPhShapeConstraints::SConstraint::eigen");

#include "engine/libs/physics/data/spxdata.h"
namespace NRadEngine {
inline const SPxClusterData &CPhShapeConstraints::Cluster(unsigned __int64 i) const { return clusters[i]; }
inline CGeoMath::SCluster CPhShapeConstraints::GeoCluster(unsigned __int64 i) const {
    const SPxClusterData &cluster = Cluster(i);
    CGeoMath::SCluster result(cluster.indices.count, 0, 0);
    if (cluster.indices.count)
        result.indices = &dindices[cluster.indices.index];
    if (cluster.weights.count)
        result.weights = &dweights[cluster.weights.index];
    return result;
}
}

namespace NRadEngine {
}

namespace NRadEngine {
}
