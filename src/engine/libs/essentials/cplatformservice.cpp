#include "types.h"
#include "essentials/cplatformservice.h"

namespace NRadEngine {

unsigned int (*CPlatformService::initializeenv)(unsigned int) = nullptr;
unsigned int (*CPlatformService::shutdownenv)(unsigned int) = nullptr;

unsigned int (*CPlatformService::InitMethod())(unsigned int)
{
    return initializeenv;
}

unsigned int (*CPlatformService::ShutdownMethod())(unsigned int)
{
    return shutdownenv;
}

void CPlatformService::SetEnvironmentInitialize(unsigned int (*init)(unsigned int))
{
    initializeenv = init;
}

void CPlatformService::SetEnvironmentShutdown(unsigned int (*shutdown)(unsigned int))
{
    shutdownenv = shutdown;
}

unsigned int CPlatformService::InitializeEnvironment(unsigned int mainthread)
{
    if (initializeenv)
        return initializeenv(mainthread);

    return 1;
}

unsigned int CPlatformService::ShutdownEnvironment(unsigned int mainthread)
{
    if (shutdownenv)
        return shutdownenv(mainthread);

    return 1;
}

}
