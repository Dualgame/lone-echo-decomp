#pragma once

#include "engine/libs/presence/cfactoryinstaller.h"
#include <stddef.h>
namespace NRadEngine { class CParticleSystemCyclePool; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CParticleSystemResource; }
namespace NRadEngine {
class CSimulationData {
public:
    unsigned __int64 curtick;
    ::NRadEngine::CParticleSystemCyclePool * pspool;
    static ::NRadEngine::CSymbol64 ID();
    CSimulationData();
    ~CSimulationData();
    unsigned __int64 CurrentTick() const;
    const ::NRadEngine::CParticleSystemCyclePool * CyclePool() const;
    ::NRadEngine::CParticleSystemCyclePool * CyclePool();
    void SetRandomSeed(unsigned __int64);
    void SetCurrentTick(unsigned __int64);
    void SetCyclePool(::NRadEngine::CParticleSystemCyclePool *);
    void Heartbeat();
};
}
static_assert(sizeof(::NRadEngine::CSimulationData) == 16, "sizeof NRadEngine::CSimulationData");
static_assert(offsetof(::NRadEngine::CSimulationData, curtick) == 0, "offsetof NRadEngine::CSimulationData::curtick");
static_assert(offsetof(::NRadEngine::CSimulationData, pspool) == 8, "offsetof NRadEngine::CSimulationData::pspool");
namespace NRadEngine {
class CSimulation {
public:
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CParticleSystemResource,::NRadEngine::CFactory> * psresource;
    CSimulation();
    ~CSimulation();
    int Initialize();
    int Shutdown();
};
}
static_assert(sizeof(::NRadEngine::CSimulation) == 8, "sizeof NRadEngine::CSimulation");
static_assert(offsetof(::NRadEngine::CSimulation, psresource) == 0, "offsetof NRadEngine::CSimulation::psresource");
inline ::NRadEngine::CParticleSystemCyclePool *NRadEngine::CSimulationData::CyclePool() { return pspool; }
inline unsigned __int64 NRadEngine::CSimulationData::CurrentTick() const { return curtick; }

namespace NRadEngine {
inline void CSimulationData::SetCyclePool(CParticleSystemCyclePool *pool) { pspool = pool; }
}

inline NRadEngine::CSimulation::~CSimulation() {}

inline NRadEngine::CSimulationData::~CSimulationData() {}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CSimulation::CSimulation() : psresource(nullptr) {}
inline NRadEngine::CSimulationData::CSimulationData() : curtick(0), pspool(nullptr) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CSimulationData::ID() { return RAD_SYM("CSimulationData"); }
