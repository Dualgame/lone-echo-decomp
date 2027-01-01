#pragma once

namespace NRadEngine { namespace NRadGame {
class CR14Resources {
public:
    static void InstallFactories();
    static void UninstallFactories();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14Resources) == 1, "sizeof NRadEngine::NRadGame::CR14Resources");
