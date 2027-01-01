#pragma once

#include "engine/libs/containers/cmap.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CComponentDataFactory; }
namespace NRadEngine {
class CComponentDataRegistry {
public:
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::CComponentDataFactory> factories;
    void InstallFactories();
    void UninstallFactories();
    void RegisterFactory(::NRadEngine::CSymbol64, const ::NRadEngine::CComponentDataFactory &);
    ::NRadEngine::CComponentDataFactory * Factory(::NRadEngine::CSymbol64) const;
};
}
static_assert(sizeof(::NRadEngine::CComponentDataRegistry) == 64, "sizeof NRadEngine::CComponentDataRegistry");
static_assert(offsetof(::NRadEngine::CComponentDataRegistry, factories) == 0, "offsetof NRadEngine::CComponentDataRegistry::factories");
#include "components/ccomponentdatafactory.h"
