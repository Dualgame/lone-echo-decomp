#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CModel; }
namespace NRadEngine { class CModelLoadOptions; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine {
class CModelFeature {
public:
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CModel * model;
    CModelFeature();
    virtual ~CModelFeature() {}
    virtual int InitializeHeartbeat(const ::NRadEngine::CModelLoadOptions &) { flags.Set(1); return 0; }
    int Initialize(const ::NRadEngine::CModelLoadOptions &);
    unsigned int Initialized() const;
    virtual int Shutdown();
    virtual int Swap(const ::NRadEngine::CModelLoadOptions &);
    void OnSimulationBefore(float);
    void OnSimulation(float);
    void OnSimulationAfter(float);
    void Render(::NRadEngine::CGRenderer &);
    void SetModel(::NRadEngine::CModel *);
    void SetManualUpdate(unsigned int);
    unsigned int ManualUpdate();
};
}
static_assert(sizeof(::NRadEngine::CModelFeature) == 24, "sizeof NRadEngine::CModelFeature");
static_assert(offsetof(::NRadEngine::CModelFeature, flags) == 8, "offsetof NRadEngine::CModelFeature::flags");
static_assert(offsetof(::NRadEngine::CModelFeature, pad_) == 12, "offsetof NRadEngine::CModelFeature::pad_");
static_assert(offsetof(::NRadEngine::CModelFeature, model) == 16, "offsetof NRadEngine::CModelFeature::model");
namespace NRadEngine {
}

namespace NRadEngine {
inline CModelFeature::CModelFeature() : flags(0),model(nullptr) {}
}

namespace NRadEngine {
inline int CModelFeature::Shutdown() { return 0; }
inline int CModelFeature::Swap(const ::NRadEngine::CModelLoadOptions &) { return 0; }
}

inline unsigned int NRadEngine::CModelFeature::Initialized() const { return flags.True(1); }
inline unsigned int NRadEngine::CModelFeature::ManualUpdate() { return flags.True(2); }
inline void NRadEngine::CModelFeature::OnSimulation(float) {}
inline void NRadEngine::CModelFeature::SetManualUpdate(unsigned int a0) { flags.SetTo(2, a0); }
inline void NRadEngine::CModelFeature::SetModel(::NRadEngine::CModel *a0) { model = a0; }
