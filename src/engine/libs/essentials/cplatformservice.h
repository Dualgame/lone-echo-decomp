#pragma once

namespace NRadEngine {
class CPlatformService {
public:
protected:
    static unsigned int (* initializeenv)(unsigned int);
    static unsigned int (* shutdownenv)(unsigned int);
public:
    static unsigned int (* InitMethod())(unsigned int);
    static unsigned int (* ShutdownMethod())(unsigned int);
    static void SetEnvironmentInitialize(unsigned int (*)(unsigned int));
    static void SetEnvironmentShutdown(unsigned int (*)(unsigned int));
    static unsigned int InitializeEnvironment(unsigned int);
    static unsigned int ShutdownEnvironment(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CPlatformService) == 1, "sizeof NRadEngine::CPlatformService");
