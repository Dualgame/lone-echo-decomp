#pragma once

namespace NRadEngine { namespace NRadGame {
class CRxComponentSystems {
public:
    static void InstallFactories();
    static void UninstallFactories();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxComponentSystems) == 1, "sizeof NRadEngine::NRadGame::CRxComponentSystems");
