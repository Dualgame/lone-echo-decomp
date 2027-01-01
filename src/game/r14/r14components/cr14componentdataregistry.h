#pragma once

namespace NRadEngine { class CComponentDataRegistry; }
namespace NRadEngine { namespace NRadGame {
class CR14ComponentDataRegistry {
public:
    static void InstallFactories(::NRadEngine::CComponentDataRegistry &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ComponentDataRegistry) == 1, "sizeof NRadEngine::NRadGame::CR14ComponentDataRegistry");
