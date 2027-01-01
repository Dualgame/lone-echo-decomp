#pragma once

namespace NRadEngine { class CComponentResourceLoadCallbacks; }
namespace NRadEngine { namespace NRadGame {
class CR14NetComponentResources {
public:
    static void InstallFactories();
    static void UninstallFactories();
    static int InstallLoadCallbacks(::NRadEngine::CComponentResourceLoadCallbacks &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetComponentResources) == 1, "sizeof NRadEngine::NRadGame::CR14NetComponentResources");
