#pragma once
#include "engine/libs/gs/data/sgirradiancevolumedata.h"

#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgirradiancevolumes.h"
#include "engine/libs/gs/cgmaterial.h"
#include "engine/libs/gs/cgshadersetresource.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/resource/cresourceinstance.h"
#include "engine/libs/simulation/particles/cparticlesystem.h"
#include <stddef.h>
namespace NRadEngine { class CQuantizerResource; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGRenderCollector; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class CGReflectionProbes; }
namespace NRadEngine { class CParticleSystem; }
namespace NRadEngine { class CGMaterial; }
namespace NRadEngine { class CGShaderSetInstance; }
namespace NRadEngine { class CGDynamicDrawData; }
namespace NRadEngine { class CParticleSystemData; }
namespace NRadEngine { struct TTaskGroup; }
namespace NRadEngine {
class CGParticleSystemInstance : public ::NRadEngine::CResourceInstance {
public:
    unsigned __int64 probeoverrideslot;
    unsigned __int64 probeboxoverrideslot;
    ::NRadEngine::CSimpleTable<::NRadEngine::CQuantizerResource *> quantizers;
    ::NRadEngine::CParticleSystem psystem;
    ::NRadEngine::CGMaterial material;
    ::NRadEngine::CGShaderSetInstance shaderset;
    ::NRadEngine::C44Matrix transform;
    ::NRadEngine::CGDynamicDrawData drawdata;
    unsigned int visidx;
    unsigned short usevertexlighting;
    unsigned short useambientspecular;
    unsigned __int64 reflectionubidx;
    unsigned __int64 vertsperedge;
    ::NRadEngine::SGIrradianceQuery irradiancecache;
    ::NRadEngine::C3Vector irradiancecachepos;
    ::NRadEngine::SPad<4> pad;
    CGParticleSystemInstance()
        : psystem(CParticleSystem::DefaultInit()), visidx(0xffffffff), usevertexlighting(0), useambientspecular(0), reflectionubidx((unsigned __int64)-1),
          vertsperedge((unsigned __int64)-1), irradiancecachepos(0.0f), pad(0)
    {
        probeoverrideslot = (unsigned __int64)-1;
        probeboxoverrideslot = (unsigned __int64)-1;
        irradiancecachepos.Set(-FLT_MAX, -FLT_MAX, FLT_MAX);
    }
    virtual ~CGParticleSystemInstance() {}
    virtual int Load(::NRadEngine::CSymbol64, unsigned int);
    virtual int Unload(unsigned int);
    virtual int Initialize();
    virtual int Shutdown();
    void Render(::NRadEngine::CGRenderCollector &, const ::NRadEngine::C44Matrix &, unsigned __int64, const ::NRadEngine::CGReflectionProbes *);
    void Update(float, const ::NRadEngine::C44Matrix &);
    const ::NRadEngine::CParticleSystem & ParticleSystem() const;
    ::NRadEngine::CParticleSystem & ParticleSystem();
    const ::NRadEngine::CGMaterial & Material() const;
    const ::NRadEngine::CGShaderSetInstance & ShaderSet() const;
    const ::NRadEngine::C44Matrix & Transform() const;
    ::NRadEngine::C44Matrix & Transform();
    ::NRadEngine::CSymbol64 AssetID() const;
    ::NRadEngine::CGDynamicDrawData & DrawData();
    unsigned int VisibilityIndex() const;
    unsigned int SceneInstance() const;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CQuantizerResource *> & Quantizers() const;
    const ::NRadEngine::CParticleSystemData & Data() const;
    unsigned int HasData() const;
    unsigned __int64 VerticesPerEdge() const;
    void SetVisibilityIndex(unsigned int);
    void SetSceneInstance(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CGParticleSystemInstance) == 2104, "sizeof NRadEngine::CGParticleSystemInstance");
static_assert(offsetof(::NRadEngine::CGParticleSystemInstance, probeoverrideslot) == 24, "offsetof NRadEngine::CGParticleSystemInstance::probeoverrideslot");
static_assert(offsetof(::NRadEngine::CGParticleSystemInstance, probeboxoverrideslot) == 32, "offsetof NRadEngine::CGParticleSystemInstance::probeboxoverrideslot");
static_assert(offsetof(::NRadEngine::CGParticleSystemInstance, quantizers) == 40, "offsetof NRadEngine::CGParticleSystemInstance::quantizers");
static_assert(offsetof(::NRadEngine::CGParticleSystemInstance, psystem) == 72, "offsetof NRadEngine::CGParticleSystemInstance::psystem");
static_assert(offsetof(::NRadEngine::CGParticleSystemInstance, material) == 776, "offsetof NRadEngine::CGParticleSystemInstance::material");
static_assert(offsetof(::NRadEngine::CGParticleSystemInstance, shaderset) == 920, "offsetof NRadEngine::CGParticleSystemInstance::shaderset");
static_assert(offsetof(::NRadEngine::CGParticleSystemInstance, transform) == 1232, "offsetof NRadEngine::CGParticleSystemInstance::transform");
static_assert(offsetof(::NRadEngine::CGParticleSystemInstance, drawdata) == 1296, "offsetof NRadEngine::CGParticleSystemInstance::drawdata");
static_assert(offsetof(::NRadEngine::CGParticleSystemInstance, visidx) == 1960, "offsetof NRadEngine::CGParticleSystemInstance::visidx");
static_assert(offsetof(::NRadEngine::CGParticleSystemInstance, usevertexlighting) == 1964, "offsetof NRadEngine::CGParticleSystemInstance::usevertexlighting");
static_assert(offsetof(::NRadEngine::CGParticleSystemInstance, useambientspecular) == 1966, "offsetof NRadEngine::CGParticleSystemInstance::useambientspecular");
static_assert(offsetof(::NRadEngine::CGParticleSystemInstance, reflectionubidx) == 1968, "offsetof NRadEngine::CGParticleSystemInstance::reflectionubidx");
static_assert(offsetof(::NRadEngine::CGParticleSystemInstance, vertsperedge) == 1976, "offsetof NRadEngine::CGParticleSystemInstance::vertsperedge");
static_assert(offsetof(::NRadEngine::CGParticleSystemInstance, irradiancecache) == 1984, "offsetof NRadEngine::CGParticleSystemInstance::irradiancecache");
static_assert(offsetof(::NRadEngine::CGParticleSystemInstance, irradiancecachepos) == 2088, "offsetof NRadEngine::CGParticleSystemInstance::irradiancecachepos");
static_assert(offsetof(::NRadEngine::CGParticleSystemInstance, pad) == 2100, "offsetof NRadEngine::CGParticleSystemInstance::pad");
namespace NRadEngine {
class CGParticleSystemUpdate {
protected:
    static const char * const taskname;
    static const char * const syncname;
public:
    ::NRadEngine::TTaskGroup * syncgroup;
    unsigned int initialized;
    ::NRadEngine::SPad<4> _pad;
    CGParticleSystemUpdate();
    ~CGParticleSystemUpdate();
    void Initialize();
    void Shutdown();
    void Update(::NRadEngine::CParticleSystem &, float, const ::NRadEngine::C44Matrix &, const ::NRadEngine::C44Matrix &);
    void SyncTasks();
    unsigned int IsInitialized();
};
}
static_assert(sizeof(::NRadEngine::CGParticleSystemUpdate) == 16, "sizeof NRadEngine::CGParticleSystemUpdate");
static_assert(offsetof(::NRadEngine::CGParticleSystemUpdate, syncgroup) == 0, "offsetof NRadEngine::CGParticleSystemUpdate::syncgroup");
static_assert(offsetof(::NRadEngine::CGParticleSystemUpdate, initialized) == 8, "offsetof NRadEngine::CGParticleSystemUpdate::initialized");
static_assert(offsetof(::NRadEngine::CGParticleSystemUpdate, _pad) == 12, "offsetof NRadEngine::CGParticleSystemUpdate::_pad");
#include "engine/libs/simulation/particles/cparticlesystemresource.h"
namespace NRadEngine {
inline const CParticleSystemData &CGParticleSystemInstance::Data() const { RAD_ASSERT(resource != 0); return static_cast<const CParticleSystemResource *>(resource)->Data(); }
inline unsigned int CGParticleSystemInstance::HasData() const { RAD_ASSERT(resource != 0); return static_cast<const CParticleSystemResource *>(resource)->HasData(); }
inline const CSimpleTable<CQuantizerResource *> &CGParticleSystemInstance::Quantizers() const { return quantizers; }
}

inline ::NRadEngine::C44Matrix & NRadEngine::CGParticleSystemInstance::Transform() { return transform; }
inline void NRadEngine::CGParticleSystemInstance::SetVisibilityIndex(unsigned int idx) { visidx = idx; }
inline void NRadEngine::CGParticleSystemInstance::SetSceneInstance(unsigned int on) { psystem.SetSceneInstance(on); }

inline const ::NRadEngine::CParticleSystem & NRadEngine::CGParticleSystemInstance::ParticleSystem() const { return psystem; }
inline ::NRadEngine::CParticleSystem & NRadEngine::CGParticleSystemInstance::ParticleSystem() { return psystem; }
inline ::NRadEngine::CGDynamicDrawData & NRadEngine::CGParticleSystemInstance::DrawData() { return drawdata; }
inline const ::NRadEngine::CGMaterial & NRadEngine::CGParticleSystemInstance::Material() const { return material; }
inline unsigned __int64 NRadEngine::CGParticleSystemInstance::VerticesPerEdge() const { return vertsperedge; }

namespace NRadEngine {
}

#include <float.h>
namespace NRadEngine {
}

namespace NRadEngine {
inline CGParticleSystemUpdate::~CGParticleSystemUpdate() {}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CGParticleSystemUpdate::CGParticleSystemUpdate() : syncgroup(nullptr), initialized(0) {}

inline unsigned int NRadEngine::CGParticleSystemUpdate::IsInitialized() { return initialized; }
