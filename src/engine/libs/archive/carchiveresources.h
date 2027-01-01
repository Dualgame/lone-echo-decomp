#pragma once

namespace NRadEngine {
class CArchiveResources {
public:
    static void InstallFactories();
    static void UninstallFactories();
};
}
static_assert(sizeof(::NRadEngine::CArchiveResources) == 1, "sizeof NRadEngine::CArchiveResources");
