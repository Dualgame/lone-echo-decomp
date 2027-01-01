#pragma once

namespace NRadEngine { namespace NRadGame {
class CR14NetComponentSystems {
public:
    static void InstallFactories();
    static void UninstallFactories();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetComponentSystems) == 1, "sizeof NRadEngine::NRadGame::CR14NetComponentSystems");
