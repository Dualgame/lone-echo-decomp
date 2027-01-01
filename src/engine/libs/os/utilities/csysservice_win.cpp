#include "engine/libs/os/utilities/csysservice.h"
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
#include "containers/cfixedstring.h"
#include "plugin/cmoduleloader.h"
#include "essentials/csymbol64.h"
#include "os/csysmodule.h"
#include "os/utilities/csysservice.h"

namespace NRadEngine {

static unsigned long long s_module;

void CSysService::Update() {}

void CSysService::Initialize(const char* moduleName) {
    if (moduleName && *moduleName) {
        s_module = CModuleLoader::Load(CFixedStringT<512>(moduleName), nullptr);
        if (s_module) {
            typedef unsigned int (*InitFn)();
            InitFn fn = (InitFn)CSysModule::FindMethod(s_module, "Initialize");
            if (fn && !fn()) {
                CModuleLoader::Unload(s_module);
                s_module = 0;
            }
        }
    }
}

void CSysService::Shutdown() {
    if (s_module) {
        typedef void (*Fn)();
        Fn fn = (Fn)CSysModule::FindMethod(s_module, "Shutdown");
        if (fn)
            fn();
        CModuleLoader::Unload(s_module);
    }
}

}
