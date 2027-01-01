#pragma once

namespace NRadEngine { class CComponentResourceLoadCallbacks; }
namespace NRadEngine { namespace NRadGame {
class CRxComponentResources {
public:
    static void InstallFactories();
    static void UninstallFactories();
    static int InstallLoadCallbacks(::NRadEngine::CComponentResourceLoadCallbacks &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxComponentResources) == 1, "sizeof NRadEngine::NRadGame::CRxComponentResources");
