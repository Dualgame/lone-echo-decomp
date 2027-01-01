#include <windows.h>
#include "os/csysstring.h"
#include "resource/cresource.h"
#include "resource/cresourceinstance.h"
#include "runtime/cpassthroughresource.h"
#include "animation/cskeletonresource.h"
#include "gs/cgtexturestreamingresource.h"
#include "gs/cgstandaloneshader.h"
#include "gs/cgfseffectsresource.h"
#include "gs/cgmeshlistresource.h"
#include "gs/cgvisibilityresource.h"
#include "engine/libs/simd/intrin_x86.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "animation/canimsetresource.h"
#include "runtime/cquantizerresource.h"
#include "archive/carchiveresource.h"
#include "io/cfilesp.h"
#include "containers/cfixedstring.h"
#include "os/csysmodule.h"
#include "plugin/cmodulemethods.h"

namespace NRadEngine {

unsigned __int64 CSysModule::Load(const CFixedStringT<512> &module, void *data, unsigned int main, unsigned int findfirst) {
    if (findfirst) {
        unsigned __int64 mlib = FindModule(module.data);
        if (mlib)
            return mlib;
    }
    wchar_t wmodule[512];
    CSysString::ToWideChar(wmodule, module.data, 512);
    unsigned __int64 library = (unsigned __int64)LoadLibraryW(wmodule);
    if (library) {
        if (main) {
            CModuleMethod<int (*)(const void *), CRadPluginMainName> pluginmain(library);
            if (pluginmain.Valid()) {
                int err = pluginmain(data);
                if (err != 0)
                    ProxyHandleError(err);
            }
        }
    }
    return library;
}

void CSysModule::Unload(unsigned __int64 module, unsigned int shutdown) {
    if (module) {
        if (shutdown) {
            CModuleMethod<int (*)(), CRadPluginShutdownName> pluginshutdown(module);
            if (pluginshutdown.Valid())
                pluginshutdown();
        }
        FreeLibrary((HMODULE)module);
    }
}

char *CSysModule::FindMethod(unsigned __int64 module, const char *name) {
    if (!name)
        return 0;
    if (!module)
        return 0;
    return (char *)GetProcAddress((HMODULE)module, name);
}

unsigned __int64 CSysModule::FindModule(const char *name) {
    wchar_t wname[512];
    CSysString::ToWideChar(wname, name, 512);
    return (unsigned __int64)GetModuleHandleW(wname);
}

void CSysModule::GetModuleFile(unsigned __int64 module, CFixedStringT<512> &path) {
    wchar_t filenamew[512];
    GetModuleFileNameW((HMODULE)module, filenamew, 512);
    WideCharToMultiByte(CP_UTF8, 0, filenamew, -1, path.data, 512, 0, 0);
}

void CSysModule::GetModuleDirectory(unsigned __int64 module, CFixedStringT<512> &path) {
    GetModuleFile(module, path);
    unsigned __int64 idx = path.LastIndexOf('\\');
    if (idx != (unsigned __int64)-1)
        path.data[idx] = 0;
}

void CSysModule::GetModuleName(unsigned __int64 module, CFixedStringT<512> &filename) {
    GetModuleFile(module, filename);
    filename = CFileSp::PathFileName(filename);
}

}

namespace NRadEngine {
static unsigned __int64 kInitialModuleHandle;
unsigned __int64 CSysModule::CurrentModuleHandle() { return kInitialModuleHandle; }
void CSysModule::SetCurrentModuleHandle(unsigned __int64 handle) { kInitialModuleHandle = handle; }
}
