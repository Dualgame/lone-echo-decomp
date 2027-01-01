#include "engine/libs/essentials/inspect.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/os/utilities/csysservice.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
class CNSUser;
static CNSUser *gUsers[4] = {0};
static CFixedStringT<512> gLocalUserDataCacheDir;
}

#include "engine/libs/os/csysmodule.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/netservice/cnsprovider.h"
#include "engine/libs/os/csysuuid.h"
#include <stddef.h>
#include "essentials/callocator.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "netservice/cnsprovider.h"
#include "netservice/cnsuser.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/netservice/cnsuser.h"
#include "error/cerrmsg.h"
#include "plugin/cmoduleloader.h"
#include "engine/libs/plugin/cmoduleloader.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { template <class T0> struct STcpMsg; }
namespace NRadEngine { struct SNSLoginProfileResult; }
namespace NRadEngine {
struct SLoginConnection {
public:
    ::NRadEngine::SUuid loginid;
    void OnFailed();
    void LoginResultCB(const ::NRadEngine::STcpMsg<::NRadEngine::SNSLoginProfileResult> &);
};
}
static_assert(sizeof(::NRadEngine::SLoginConnection) == 16, "sizeof NRadEngine::SLoginConnection");
static_assert(offsetof(::NRadEngine::SLoginConnection, loginid) == 0, "offsetof NRadEngine::SLoginConnection::loginid");

#include "broadcast/ctcpbroadcaster.h"
#include "broadcast/tcpbroadcastertypes.h"
#include "engine/libs/netservice/nsuserevents.h"
#include "netservice/nsuserevents_service.h"
#include "error/errormacros.h"
#include "engine/libs/logging/writelog.h"
#include "engine/libs/essentials/utils.h"
#include "os/utilities/csysusers.h"
#include "engine/libs/network/curicontainer.h"
#include "engine/libs/network/uritypes.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/essentials/cglobal.h"

namespace NRadEngine {
static CBroadcaster *gBroadcaster;
static CTcpBroadcaster *gTcpBroadcaster;
static unsigned __int64 gNumUsers;
static unsigned int gOverlayActive;
static SLoginConnection gLoginConnection = {kInvalidLoginId};
}

namespace NRadEngine {

void SLoginConnection::LoginResultCB(const STcpMsg<SNSLoginProfileResult> &rec)
{
    if (rec.sender == gTcpBroadcaster->ConnectionPeer(RAD_SYM("login")) && rec->result == (ENSHandshakeResult)11)
        loginid = rec->loginid;
}
}

namespace NRadEngine {
static unsigned __int64 GetUserIdx(LocalUserID localid) {
    const unsigned __int64 count = CNSProvider::NumUsers();
    for (unsigned __int64 i = 0; i < count; ++i) {
        if (gUsers[i] && gUsers[i]->LocalID() == localid)
            return i;
    }
    return (unsigned __int64)-1;
}
}

namespace NRadEngine {
template <class F>
static int FindMethod(unsigned __int64 handle, F &method, const char *name)
{
    if (!handle)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/netservice/cnsprovider.cpp", 98, RAD_SYM("RAD:CODE ERROR"), "Net service provider not initialized");
    if (!CSysModule::FindMethod(method, handle, name)) {
        CFixedStringT<512> modulename;
        CSysModule::GetModuleName(handle, modulename);
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/netservice/cnsprovider.cpp", 104, RAD_SYM("RAD:CODE ERROR"), "Method '%s' is unimplemented for net service provider '%s'", name, modulename.data);
    }
    return 0;
}
}

namespace NRadEngine {
extern const unsigned short kNSLoginTcpPort;
extern const unsigned short kNSLoginWsPort;
CSymbol64 CNSProvider::ProviderID(unsigned __int64 handle)
{
    __int64 (*fn)();
    OutputError(FindMethod(handle, fn, "ProviderID"), NWriteLog::eError);
    return CSymbol64(fn());
}
}

namespace NRadEngine {
unsigned int CNSProvider::HasBroadcaster() { return gTcpBroadcaster != 0; }
}

namespace NRadEngine {
CTcpBroadcaster &CNSProvider::Broadcaster()
{
    return *gTcpBroadcaster;
}
}

namespace NRadEngine {
int CNSProvider::Create(unsigned __int64 &handle, const char *modulename, const void *data)
{
    Destroy(handle);
    handle = CModuleLoader::Load(CFixedStringT<512>(modulename), data);
    if (handle == 0)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/netservice/cnsprovider.cpp", 173, RAD_SYM("RAD:CODE ERROR"), "Failed to load net service provider '%s'", modulename);
    return 0;
}
}

namespace NRadEngine {
void CNSProvider::Destroy(unsigned __int64 handle)
{
    if (handle == 0)
        return;
    DeleteUsers();
    CModuleLoader::Unload(handle);
}
}

namespace NRadEngine {
void CNSProvider::InitGlobals(unsigned __int64 handle, CFastAllocator *allocator)
{
    void (*method)(CFastAllocator *);
    OutputError(FindMethod(handle, method, "InitGlobals"), NWriteLog::eError);
    method(allocator);
}
}

namespace NRadEngine {
void CNSProvider::Update(unsigned __int64 handle)
{
    const unsigned __int64 elapsedus = CGlobal<CClock>(0)->TimeDeltaUs();
    void (*method)(unsigned __int64);
    OutputError(FindMethod(handle, method, "Update"), NWriteLog::eError);
    method(elapsedus);
}
}

namespace NRadEngine {
const CFixedStringT<512> &CNSProvider::LocalUserDataCacheDir()
{
    return gLocalUserDataCacheDir;
}
}

namespace NRadEngine {
unsigned int CNSProvider::LoginHasConnection()
{
    return gTcpBroadcaster && gTcpBroadcaster->HasConnection(RAD_SYM("login"));
}
}

namespace NRadEngine {
int CNSProvider::ConnectLogin(CBroadcaster &broadcaster, CTcpBroadcaster &tcpbroadcaster, CUriContainer &loginuri)
{
    gBroadcaster = &broadcaster;
    gTcpBroadcaster = &tcpbroadcaster;
    STcpConnectionSettings loginconnconfig;
    loginconnconfig.portdefaults[SUriScheme::eTcp] = kNSLoginTcpPort;
    loginconnconfig.portdefaults[SUriScheme::eWs] = kNSLoginWsPort;
    gTcpBroadcaster->UnlistenAll(&gLoginConnection);
    gTcpBroadcaster->Listen(&gLoginConnection, &SLoginConnection::LoginResultCB, 0);
    gTcpBroadcaster->BeginConnection(RAD_SYM("login"), (ETcpBroadcastConnectionMode)0, loginuri, loginconnconfig);
    return 0;
}
}

namespace NRadEngine {
void CNSProvider::DisconnectLogin()
{
    if (gTcpBroadcaster) {
        gTcpBroadcaster->EndConnection(RAD_SYM("login"));
        gTcpBroadcaster->UnlistenAll(&gLoginConnection);
        gTcpBroadcaster = 0;
        gBroadcaster = 0;
    }
}
}

namespace NRadEngine {
void CNSProvider::Logout(SNSUserID userid)
{
    SNSLogout().Send(*gTcpBroadcaster, gLoginConnection.loginid, userid);
}
}

namespace NRadEngine {
CNSUser *CNSProvider::CreateUser(unsigned __int64 handle, LocalUserID localid)
{
    CNSUser *(*fn)(CBroadcaster *, CTcpBroadcaster *, LocalUserID);
    if (OutputError(FindMethod(handle, fn, "CreateUser"), NWriteLog::eError))
        return NULL;
    SNSUserID userid(SNSProviderID(ProviderID(handle)), CSysUsers::GetAccountID(localid));
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Creating user %s", userid.ToString().Ascii()); } while (0);
    gUsers[gNumUsers] = fn(gBroadcaster, gTcpBroadcaster, localid);
    gUsers[gNumUsers++]->Initialize(gLoginConnection.loginid);
    return gUsers[gNumUsers - 1];
}
}

namespace NRadEngine {

void CNSProvider::DeleteUser(unsigned __int64 handle, LocalUserID localid) {
    do {
        CSuppressErrorBreakSelect sel(1);
        void (*fn)(LocalUserID) = 0;
        int err = FindMethod(handle, fn, "DeleteUser");
        if (!err)
            fn(localid);
        do {
            if (err != 0)
                ProxyHandleError(err);
        } while (0);
    } while (0);
    const unsigned __int64 idx = GetUserIdx(localid);
    if (idx == (unsigned __int64)-1)
        return;
    do {
        NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Deleting user %s", gUsers[idx]->UserID().ToString().Ascii());
    } while (0);
    RAD_DELETE(gUsers[idx]);
    gUsers[idx] = 0;
    for (unsigned __int64 i = idx; i + 1 < gNumUsers; ++i)
        swap(gUsers[i], gUsers[i + 1]);
    --gNumUsers;
    if (gNumUsers == 0)
        gLoginConnection.loginid = kInvalidLoginId;
}
}
namespace NRadEngine {

void CNSProvider::DeleteUsers() {
    for (unsigned __int64 i = 0; i < 4; ++i) {
        if (gUsers[i] == NULL) {
            continue;
        }
        CAllocator *prevallocator = CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(CMemoryContext::CurrentPtr());
        CMemoryContext::CurrentPtr()->Free(CMemory::Destruct(gUsers[i]));
        CMemoryContext::SetCurrent(prevallocator);
        gUsers[i] = NULL;
    }
    gLoginConnection.loginid = kInvalidLoginId;
    gNumUsers = 0;
}
}

namespace NRadEngine {
unsigned __int64 CNSProvider::NumUsers() { return gNumUsers; }
}

namespace NRadEngine {
CNSUser *CNSProvider::UserByUniqueID(SNSUserID userid)
{
    const unsigned __int64 n = NumUsers();
    for (unsigned __int64 i = 0; i < n; ++i) {
        CNSUser *user = gUsers[i];
        if (user && user->UserID() == userid)
            return user;
    }
    return NULL;
}
}

namespace NRadEngine {
CNSUser *CNSProvider::UserByIndex(unsigned __int64 idx)
{
    if (idx >= 4)
        return 0;
    return gUsers[idx];
}
}

namespace NRadEngine {
CNSISocial *CNSProvider::Social(unsigned __int64 handle)
{
    CNSISocial *(*method)();
    OutputError(FindMethod(handle, method, "Social"), NWriteLog::eError);
    return method();
}
}

namespace NRadEngine {
unsigned __int64 CNSProvider::MicCaptureSize(unsigned __int64 handle)
{
    unsigned __int64 (*method)();
    OutputError(FindMethod(handle, method, "MicCaptureSize"), NWriteLog::eError);
    return method();
}
}

namespace NRadEngine {
unsigned int CNSProvider::MicDetected(unsigned __int64 handle)
{
    unsigned int (*method)();
    OutputError(FindMethod(handle, method, "MicDetected"), NWriteLog::eError);
    return method();
}
}

namespace NRadEngine {
int CNSProvider::MicCreate(unsigned __int64 handle)
{
    int (*method)();
    OutputError(FindMethod(handle, method, "MicCreate"), NWriteLog::eError);
    return method();
}
}

namespace NRadEngine {
void CNSProvider::MicDestroy(unsigned __int64 handle)
{
    void (*method)();
    OutputError(FindMethod(handle, method, "MicDestroy"), NWriteLog::eError);
    method();
}
}

namespace NRadEngine {
void CNSProvider::MicStart(unsigned __int64 handle)
{
    void (*method)();
    OutputError(FindMethod(handle, method, "MicStart"), NWriteLog::eError);
    method();
}
}

namespace NRadEngine {
void CNSProvider::MicStop(unsigned __int64 handle)
{
    void (*method)();
    OutputError(FindMethod(handle, method, "MicStop"), NWriteLog::eError);
    method();
}
}

namespace NRadEngine {
unsigned __int64 CNSProvider::MicAvailable(unsigned __int64 handle)
{
    unsigned __int64 (*method)();
    OutputError(FindMethod(handle, method, "MicAvailable"), NWriteLog::eError);
    return method();
}
}

namespace NRadEngine {
unsigned __int64 CNSProvider::MicPcmFloat32(unsigned __int64 handle, float *pcm, unsigned __int64 pcmsize)
{
    unsigned __int64 (*method)(float *, unsigned __int64);
    OutputError(FindMethod(handle, method, "MicPcmFloat32"), NWriteLog::eError);
    return method(pcm, pcmsize);
}
}

namespace NRadEngine {
unsigned __int64 CNSProvider::VoipSampleRate(unsigned __int64 handle)
{
    unsigned __int64 (*method)();
    OutputError(FindMethod(handle, method, "VoipSampleRate"), NWriteLog::eError);
    return method();
}
}

namespace NRadEngine {
unsigned __int64 CNSProvider::VoipPacketSize(unsigned __int64 provider)
{
    unsigned __int64 (*method)();
    OutputError(FindMethod(provider, method, "VoipPacketSize"), NWriteLog::eError);
    return method();
}
}

namespace NRadEngine {
int CNSProvider::VoipCreateEncoder(unsigned __int64 handle)
{
    int (*method)();
    OutputError(FindMethod(handle, method, "VoipCreateEncoder"), NWriteLog::eError);
    return method();
}
}

namespace NRadEngine {
void CNSProvider::VoipDestroyEncoder(unsigned __int64 handle)
{
    void (*method)();
    OutputError(FindMethod(handle, method, "VoipDestroyEncoder"), NWriteLog::eError);
    method();
}
}

namespace NRadEngine {
int CNSProvider::VoipCreateDecoder(unsigned __int64 handle, UserAccountID accountid)
{
    int (*method)(UserAccountID);
    OutputError(FindMethod(handle, method, "VoipCreateDecoder"), NWriteLog::eError);
    return method(accountid);
}
}

namespace NRadEngine {
void CNSProvider::VoipDestroyDecoder(unsigned __int64 handle, UserAccountID accountid)
{
    void (*method)(UserAccountID);
    OutputError(FindMethod(handle, method, "VoipDestroyDecoder"), NWriteLog::eError);
    method(accountid);
}
}

namespace NRadEngine {
unsigned __int64 CNSProvider::VoipEncodePcmFloat32(unsigned __int64 handle, const float *pcm, unsigned __int64 pcmsize, char *data, unsigned __int64 datasize)
{
    unsigned __int64 (*method)(const float *, unsigned __int64, char *, unsigned __int64);
    OutputError(FindMethod(handle, method, "VoipEncodePcmFloat32"), NWriteLog::eError);
    return method(pcm, pcmsize, data, datasize);
}
}

namespace NRadEngine {
void CNSProvider::VoipDecode(unsigned __int64 handle, UserAccountID accountid, const char *data, unsigned __int64 datasize)
{
    void (*method)(UserAccountID, const char *, unsigned __int64);
    OutputError(FindMethod(handle, method, "VoipDecode"), NWriteLog::eError);
    method(accountid, data, datasize);
}
}

namespace NRadEngine {
unsigned __int64 CNSProvider::VoipDecodedPcmInt16(unsigned __int64 handle, UserAccountID accountid, short *pcm, unsigned __int64 pcmsize)
{
    unsigned __int64 (*method)(UserAccountID, short *, unsigned __int64);
    OutputError(FindMethod(handle, method, "VoipDecodedPcmInt16"), NWriteLog::eError);
    return method(accountid, pcm, pcmsize);
}
}

namespace NRadEngine {
int CNSProvider::Censor(char *censored, const char *uncensored)
{
    CSysString::Copy(censored, uncensored, CSysString::Length(uncensored) + 1);
    return 0;
}
}

unsigned int NRadEngine::CNSProvider::CensorFinished(int) { return 1; }
void NRadEngine::CNSProvider::CensorAbort(int) {}

namespace NRadEngine {
unsigned int CNSProvider::ModalUIVisible(unsigned __int64 handle)
{
    unsigned int (*method)();
    return handle && !OutputError(FindMethod(handle, method, "ModalUIVisible"), NWriteLog::eError) && method();
}

void CNSProvider::ProcessLocalEvents(unsigned __int64 handle)
{
    unsigned int active = ModalUIVisible(handle);
    if (gOverlayActive != active) {
        gOverlayActive = active;
        if (gBroadcaster) {
            if (gOverlayActive)
                gBroadcaster->SendLocalEvent(SNSProviderUIVisible());
            else
                gBroadcaster->SendLocalEvent(SNSProviderUIHidden());
        }
    }
}
}
