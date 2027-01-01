#include "engine/libs/essentials/inspect.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/json/cjsontraversal.h"
#include "engine/libs/netservice/cnsuser.h"
#include <stddef.h>
#include "json/cjsontraversal.h"
#include "netservice/cnsuser.h"
#include "os/utilities/csysusers.h"
#include "engine/libs/os/utilities/csysusers.h"
namespace NRadEngine { class CNSUser; }
class NRadEngine::CNSUser::CTraversal : public ::NRadEngine::CJsonTraversal {
public:
    ::NRadEngine::CNSUser & user;
protected:
    virtual void ProcessBoolean(const char *, const char *);
    virtual void ProcessInt(const char *, const char *);
    virtual void ProcessReal(const char *, const char *);
    virtual void ProcessString(const char *, const char *);
public:
    CTraversal(::NRadEngine::CNSUser &);
};
static_assert(sizeof(::NRadEngine::CNSUser::CTraversal) == 40, "sizeof NRadEngine::CNSUser::CTraversal");
#include "io/cfilesp.h"
#include "os/csysfile.h"
#include "netservice/cnsprovider.h"
#include "error/errormacros.h"
#include "essentials/cmemorycontext.h"
#include "json/json.h"
#include "engine/libs/netservice/nsuserevents.h"
#include "engine/libs/netservice/nsuserevents_service.h"
#include "engine/libs/broadcast/ctcpbroadcaster.h"
#include "engine/libs/logging/writelog.h"

namespace NRadEngine {
void CNSUser::CTraversal::ProcessInt(const char *outpath, const char *inpath)
{
    CJsonTraversal::ProcessInt(outpath, inpath);
    if (user.providerid.usertype != 1)
    {
        unsigned int guest = 0;
        if (user.id.value == 0)
            guest = CSysUsers::GetAccountID(user.localuserid).value == 0;
        if (!guest)
        {
            user.ProcessInt(outpath, input->Int(inpath, 0, 0));
        }
    }
}
}

namespace NRadEngine {
void CNSUser::CTraversal::ProcessBoolean(const char *outpath, const char *inpath)
{
    CJsonTraversal::ProcessBoolean(outpath, inpath);
    if (user.providerid.usertype != 1)
    {
        unsigned int guest = 0;
        if (user.id.value == 0)
            guest = CSysUsers::GetAccountID(user.localuserid).value == 0;
        if (!guest)
        {
            user.ProcessBoolean(outpath, input->Boolean(inpath, 0, 0));
        }
    }
}
}

namespace NRadEngine {
void CNSUser::CTraversal::ProcessReal(const char *outpath, const char *inpath)
{
    CJsonTraversal::ProcessReal(outpath, inpath);
    if (user.providerid.usertype != 1)
    {
        unsigned int guest = 0;
        if (user.id.value == 0)
            guest = CSysUsers::GetAccountID(user.localuserid).value == 0;
        if (!guest)
        {
            user.ProcessReal(outpath, input->Real(inpath, 0.0f, 0));
        }
    }
}
}

namespace NRadEngine {
void CNSUser::CTraversal::ProcessString(const char *outpath, const char *inpath) {
    CJsonTraversal::ProcessString(outpath, inpath);
    if (!user.IsGuest()) {
        user.ProcessString(outpath, input->TString(inpath, "", 0));
    }
}
}
namespace NRadEngine {
inline CNSUser::CTraversal::CTraversal(CNSUser &u) : CJsonTraversal(), user(u) {}
}

namespace NRadEngine {

void CNSUser::LoginResultCB(const STcpMsg<SNSLoginProfileResult> &rec)
{
    if (rec.sender != CNSProvider::Broadcaster().ConnectionPeer(RAD_SYM("login")))
        return;
    if (rec->userid != UserID())
        return;
    do { } while (0);
    do { } while (0);
    loginpending = 0;
    if (rec->result == (ENSHandshakeResult)11) {
        if (OutputError(SNSLoginProfileResult::Decode(rec, data, readonlydata), NWriteLog::eError)) {
            SNSLoginResult().SendLocal(broadcaster, (ENSHandshakeResult)10, rec->userid, 0);
            return;
        }
        loginid = rec->loginid;
        loggedin = 1;
        if (!IsGuest())
            displayname = readonlydata.TString("displayname", "", 0);
        SaveLocalData(data, "profile_rw.json");
        SaveLocalData(readonlydata, "profile_ro.json");
    }
    SNSLoginResult().SendLocal(broadcaster, rec->result, rec->userid, rec->maybestale);
}
}

namespace NRadEngine {
static const char *const kProfileFile = "profile_rw.json";
static const char *const kReadOnlyProfileFile = "profile_ro.json";
}

namespace NRadEngine {
void CNSUser::RefreshDataCB(const STcpMsg<SNSRefreshProfileResult> &rec)
{
    if (rec.sender != CNSProvider::Broadcaster().ConnectionPeer(RAD_SYM("login")))
        return;
    if (rec->userid != UserID())
        return;
    if (rec->result != (ENSHandshakeResult)11)
        return;
    CJson profile;
    OutputError(profile.DecodeFrom(static_cast<const char *>(rec.buf), rec.size - 1), NWriteLog::eError);
    readonlydata.Clear("", 0);
    CTraversal traversal(*this);
    traversal.Traverse(readonlydata, profile, "");
    SaveLocalData(readonlydata, kReadOnlyProfileFile);
}
}

namespace NRadEngine {
unsigned int CNSUser::HasLocalData(const char *name)
{
    const CFixedStringT<512> &cachedir = CNSProvider::LocalUserDataCacheDir();
    if (cachedir.data[0]) {
        CFixedStringT<512> path;
        path.SPrintF("%s|%s|%s", cachedir.data, CSysUsers::GetOfflineID(localuserid), name);
        CFileSp filepath(path);
        return CSysFile::FileExists(filepath.Path(), 0);
    }
    return 0;
}
}

namespace NRadEngine {
int CNSUser::LoadLocalData(CJson &json, const char *name)
{
    const CFixedStringT<512> &cachedir = CNSProvider::LocalUserDataCacheDir();
    if (cachedir.data[0]) {
        CFixedStringT<512> path;
        path.SPrintF("%s|%s|%s", cachedir.data, CSysUsers::GetOfflineID(localuserid), name);
        CFileSp filepath(path);
        int erval = json.DecodeFrom(filepath, 0);
        if (erval)
            return erval;
    }
    return 0;
}
}

namespace NRadEngine {
void CNSUser::SaveLocalData(const CJson &json, const char *name)
{
    const CFixedStringT<512> &cachedir = CNSProvider::LocalUserDataCacheDir();
    if (cachedir.data[0]) {
        CFixedStringT<512> path;
        path.SPrintF("%s|%s|%s", cachedir.data, CSysUsers::GetOfflineID(localuserid), name);
        CFileSp filepath(path);
        OutputError(json.EncodeTo(filepath, 0, 0), NWriteLog::eError);
    }
}
}

namespace NRadEngine {
void CNSUser::Initialize(const SUuid &login)
{
    loginready = !LoginInfoRequired();
    loginid = login;
    tcpbroadcaster.Listen(this, &CNSUser::LoginResultCB, 0);
    tcpbroadcaster.Listen(this, &CNSUser::RefreshDataCB, 1);
}
}

namespace NRadEngine {
void CNSUser::Update()
{
    UpdateInternal();
    if (IsGuest())
        dirty = 0;
    if (dirty) {
        if (!offline) {
            if (loggedin) {
                dirty = 0;
                SNSUpdateProfile().Send(tcpbroadcaster, loginid, UserID(), data);
                SendData();
                SaveLocalData(data, kProfileFile);
            }
        } else {
            dirty = 0;
            SaveLocalData(data, kProfileFile);
        }
    }
}
}

namespace NRadEngine {
void CNSUser::RequestLogin()
{
    offline = 0;
    RequestLoginInternal();
    loginpending = 1;
}
}

const ::NRadEngine::SUuid & NRadEngine::CNSUser::LoginId() const { return loginid; }

::NRadEngine::SNSProviderID NRadEngine::CNSUser::ProviderID() const { return providerid; }

namespace NRadEngine {
LocalUserID CNSUser::LocalID() const
{
    return localuserid;
}
}

namespace NRadEngine {
SNSUserID CNSUser::UserID() const { return SNSUserID(ProviderID(), AccountID()); }
}

namespace NRadEngine {
unsigned int CNSUser::IsGuest() const
{
    if (providerid.usertype == 1)
        return 1;
    if (id.value != 0)
        return 0;
    return CSysUsers::GetAccountID(localuserid).value == 0;
}
}

namespace NRadEngine {
const char *CNSUser::DisplayName() const
{
    if (displayname[0])
        return displayname.Ascii();
    return CSysUsers::GetOnlineID(localuserid);
}
}

namespace NRadEngine {
CFixedStringT<36> CNSUser::UniqueName() const
{
    return CFixedStringT<36>(MakeTStrPrintF<512>("%s|%016llx", ProviderID().PlatformCode(), (unsigned __int64)AccountID()).Ascii());
}
}

namespace NRadEngine {
void CNSUser::Traverse(const CJson &input) {
    CTraversal(*this).Traverse(readonlydata, input, "");
    SaveLocalData(readonlydata, "profile_ro.json");
}
}

::NRadEngine::CJson & NRadEngine::CNSUser::Data() { return data; }
const ::NRadEngine::CJson & NRadEngine::CNSUser::ReadOnlyData() const { return readonlydata; }

namespace NRadEngine {
void CNSUser::SetDirty()
{
    dirty = 1;
}
}

namespace NRadEngine {
void CNSUser::RefreshData()
{
    if (!offline) {
        if (!IsGuest())
            SNSRefreshProfile().Send(tcpbroadcaster, loginid, UserID(), 1);
    } else {
        if (HasLocalData(kReadOnlyProfileFile))
            OutputError(LoadLocalData(readonlydata, kReadOnlyProfileFile), NWriteLog::eError);
    }
}
}
