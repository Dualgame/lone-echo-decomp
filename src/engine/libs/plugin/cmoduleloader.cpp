#include "plugin/cmoduleloader.h"
#include "io/cfilesp.h"
#include "essentials/csymbol64.h"
#include "environment/cenvironment.h"
#include "error/errormacros.h"
#include "essentials/cglobal.h"
#include "essentials/cmemorycontext.h"
#include "essentials/cplatformservice.h"
#include "essentials/csymbollookup.h"
#include "io/cfiletypes.h"
#include "os/csysmodule.h"
#include "plugin/cmodulemethods.h"
#include "presence/cpresence.h"
#include "presence/cpresencefactory.h"

namespace NRadEngine {
void CModuleLoader::InitMemoryStatics(unsigned __int64 handle) {
    CModuleMethod<int (*)(SMemoryContextData *), CRadPluginSetAllocatorName> setallocator(handle);
    RAD_CHECK_NOBREAK(setallocator(CMemoryContext::Context()));
}
}

namespace NRadEngine {
void CModuleLoader::InitNonMemoryStatics(unsigned __int64 handle) {
    CModuleMethod<int (*)(CPresenceFactory *), CRadPluginSetPresenceFactoryName> setfactory(handle);
    CModuleMethod<int (*)(CFileTypes *), CRadPluginSetFileTypesName> setfiletypes(handle);
    CModuleMethod<int (*)(CEnvironment *), CRadPluginSetEnvironmentName> setenvironment(handle);
    CModuleMethod<int (*)(unsigned int (*)(unsigned int), unsigned int (*)(unsigned int)), CRadPluginSetEnvironmentMethodsName> setenvmethod(handle);
    CModuleMethod<int (*)(const char *(*)(CSymbol32), void (*)(CSymbol32, const char *, CSymbol32, unsigned __int64, unsigned int), const char *(*)(CSymbol64),
                          void (*)(CSymbol64, const char *, CSymbol64, unsigned __int64, unsigned int)),
                  CRadPluginSetSymbolDebugMethodsMethodName>
        setsymboldebugmethod(handle);
    RAD_CHECK_NOBREAK(setfactory(CGlobal<CPresenceFactory>::Instance()));
    RAD_CHECK_NOBREAK(setfiletypes(CGlobal<CFileTypes>::Instance()));
    RAD_CHECK_NOBREAK(setenvironment(CGlobal<CEnvironment>::Instance()));
    RAD_CHECK_NOBREAK(setenvmethod(CPlatformService::InitMethod(), CPlatformService::ShutdownMethod()));
    RAD_CHECK_NOBREAK(setsymboldebugmethod(CSymbolLookup::GetFindMethod32(), CSymbolLookup::GetRecordMethod32(), CSymbolLookup::GetFindMethod64(), CSymbolLookup::GetRecordMethod64()));
}
}

namespace NRadEngine {
unsigned __int64 CModuleLoader::Load(CFixedStringT<512> module, const void *data) {
    CFileSp filesp(module.Ascii(), RAD_SYM("CPlugin"));
    return LoadExplicit(filesp.Path(), data);
}
}

namespace NRadEngine {
unsigned __int64 CModuleLoader::LoadExplicit(CFixedStringT<512> module, const void *data) {
    unsigned __int64 handle = CSysModule::FindModule(module.Ascii());
    if (handle)
        return handle;
    handle = CSysModule::Load(module, 0, 0, 1);
    if (!handle) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "failed to load module %s", module.Ascii()); } while (0);
        return handle;
    }
    InitMemoryStatics(handle);
    InitNonMemoryStatics(handle);
    CModuleMethod<int (*)(unsigned __int64), CRadPluginInitName> init(handle);
    RAD_CHECK_NOBREAK(init(handle));
    CModuleMethod<int (*)(const void *), CRadPluginMainName> pluginmain(handle);
    if (pluginmain.Valid() && OutputError(pluginmain(data), NWriteLog::eError)) {
        Unload(handle);
        handle = 0;
    }
    return handle;
}
}

namespace NRadEngine {
void CModuleLoader::Unload(unsigned __int64 module) {
    if (!module)
        return;
    CModuleMethod<int (*)(), CRadPluginShutdownName> pluginshutdown(module);
    if (pluginshutdown.Valid())
        RAD_CHECK_NOBREAK(pluginshutdown());
    CPresence::ProcessDeathLists((unsigned __int64)-1);
    CSysModule::Unload(module, 0);
}
}
