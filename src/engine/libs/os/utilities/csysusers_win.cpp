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
#include "io/cfiletypes.h"
#include "containers/cfixedstring.h"
#include "essentials/cglobal.h"
#include "plugin/cmoduleloader.h"
#include "os/csysmodule.h"
#include "os/utilities/csysusers.h"
#include "os/utilities/sysusers_defines.h"
#include "essentials/cmemory.h"

namespace NRadEngine {

static const unsigned __int64 kMaxLocalUsers = 4;
static CFixedStringT<21> offlineid;
static unsigned int userids[kMaxLocalUsers];
static unsigned int nonetwork;
static unsigned __int64 handle;

void CSysUsers::Initialize(const char *provider) {
    for (unsigned int i = 0; i < kMaxLocalUsers; ++i) userids[i] = i;
    if (provider && provider[0] && CGlobal<CFileTypes, 0>::Instance()) {
        handle = CModuleLoader::Load(CFixedStringT<512>(provider), 0);
        if (handle) {
            typedef unsigned int (*InitializeFn)();
            InitializeFn fn = (InitializeFn)CSysModule::FindMethod(handle, "Initialize");
            if (fn && !fn()) {
                CModuleLoader::Unload(handle);
                handle = 0;
            }
        }
    }
}

void CSysUsers::Shutdown() {
    if (handle) {
        typedef void (*ShutdownFn)();
        ShutdownFn fn = (ShutdownFn)CSysModule::FindMethod(handle, "Shutdown");
        if (fn)
            fn();
        CModuleLoader::Unload(handle);
    }
}

UserAccountID CSysUsers::GetAccountID(LocalUserID localid) {
    if (handle) {
        typedef unsigned __int64 (*GetAccountIDFn)(LocalUserID);
        GetAccountIDFn fn = (GetAccountIDFn)CSysModule::FindMethod(handle, "GetAccountID");
        if (fn)
            return UserAccountID(fn(localid));
    }
    return UserAccountID(0);
}

const char *CSysUsers::GetOnlineID(LocalUserID localid) {
    if (handle) {
        typedef const char *(*GetOnlineIDFn)(LocalUserID);
        GetOnlineIDFn fn = (GetOnlineIDFn)CSysModule::FindMethod(handle, "GetOnlineID");
        if (fn)
            return fn(localid);
    }
    return 0;
}

const char *CSysUsers::GetOfflineID(LocalUserID localid) {
    return !localid ? offlineid.Ascii() : "";
}

void CSysUsers::CheckNetwork(LocalUserID) {
    nonetwork = 0;
    if (handle) {
        typedef unsigned int (*LoggedOnFn)();
        LoggedOnFn fn = (LoggedOnFn)CSysModule::FindMethod(handle, "LoggedOn");
        if (fn)
            nonetwork = !fn();
    }
}
}
