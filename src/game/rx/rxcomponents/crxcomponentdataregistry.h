#pragma once

namespace NRadEngine { class CComponentDataRegistry; }
namespace NRadEngine { namespace NRadGame {
class CRxComponentDataRegistry {
public:
    static void InstallFactories(::NRadEngine::CComponentDataRegistry &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxComponentDataRegistry) == 1, "sizeof NRadEngine::NRadGame::CRxComponentDataRegistry");
