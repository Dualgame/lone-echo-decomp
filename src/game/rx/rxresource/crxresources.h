#pragma once

namespace NRadEngine { namespace NRadGame {
class CRxResources {
public:
    static void InstallFactories();
    static void UninstallFactories();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxResources) == 1, "sizeof NRadEngine::NRadGame::CRxResources");
