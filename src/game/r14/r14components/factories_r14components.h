#pragma once

namespace NRadEngine { namespace NRadGame {
class CR14ComponentSystems {
public:
    static void InstallFactories();
    static void UninstallFactories();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ComponentSystems) == 1, "sizeof NRadEngine::NRadGame::CR14ComponentSystems");
