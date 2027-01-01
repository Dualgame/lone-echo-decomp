#pragma once
#include "engine/libs/crypt/crypt.h"

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/netservice/nstypes.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> struct SMsgReg; }
namespace NRadEngine { struct SNSChatMsgReliable; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SNSUserID; }
namespace NRadEngine { struct SNSChatMsgMailbox; }
namespace NRadEngine { struct SNSChatTalking; }
namespace NRadEngine { struct SNSProviderUIVisible; }
namespace NRadEngine { struct SNSProviderUIHidden; }
namespace NRadEngine { class CTcpBroadcaster; }
namespace NRadEngine { class CFastAllocator; }
namespace NRadEngine { class CBroadcaster; }
namespace NRadEngine { class CUriContainer; }
namespace NRadEngine { class CNSUser; }
namespace NRadEngine { struct LocalUserID; }
namespace NRadEngine { class CNSIUser; }
namespace NRadEngine { class CNSILeaderboards; }
namespace NRadEngine { class CNSISocial; }
namespace NRadEngine { class CJson; }
namespace NRadEngine { struct SPeer; }
namespace NRadEngine { struct UserAccountID; }
namespace NRadEngine {
struct SNSChatMsgReliable {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSChatMsgReliable> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SNSUserID srcid;
    ::NRadEngine::SNSUserID trgid;
    SNSChatMsgReliable(::NRadEngine::SNSUserID, ::NRadEngine::SNSUserID);
};
}
static_assert(sizeof(::NRadEngine::SNSChatMsgReliable) == 32, "sizeof NRadEngine::SNSChatMsgReliable");
static_assert(offsetof(::NRadEngine::SNSChatMsgReliable, srcid) == 0, "offsetof NRadEngine::SNSChatMsgReliable::srcid");
static_assert(offsetof(::NRadEngine::SNSChatMsgReliable, trgid) == 16, "offsetof NRadEngine::SNSChatMsgReliable::trgid");
namespace NRadEngine {
struct SNSChatMsgMailbox {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSChatMsgMailbox> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SNSUserID srcid;
    ::NRadEngine::SNSUserID trgid;
    SNSChatMsgMailbox(::NRadEngine::SNSUserID, ::NRadEngine::SNSUserID);
};
}
static_assert(sizeof(::NRadEngine::SNSChatMsgMailbox) == 32, "sizeof NRadEngine::SNSChatMsgMailbox");
static_assert(offsetof(::NRadEngine::SNSChatMsgMailbox, srcid) == 0, "offsetof NRadEngine::SNSChatMsgMailbox::srcid");
static_assert(offsetof(::NRadEngine::SNSChatMsgMailbox, trgid) == 16, "offsetof NRadEngine::SNSChatMsgMailbox::trgid");
namespace NRadEngine {
struct SNSChatTalking {
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSChatTalking> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
    ::NRadEngine::SNSUserID id;
    SNSChatTalking(::NRadEngine::SNSUserID);
};
}
static_assert(sizeof(::NRadEngine::SNSChatTalking) == 16, "sizeof NRadEngine::SNSChatTalking");
static_assert(offsetof(::NRadEngine::SNSChatTalking, id) == 0, "offsetof NRadEngine::SNSChatTalking::id");
namespace NRadEngine {
struct SNSProviderUIVisible {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSProviderUIVisible> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SNSProviderUIVisible) == 1, "sizeof NRadEngine::SNSProviderUIVisible");
namespace NRadEngine {
struct SNSProviderUIHidden {
public:
    void EnforceTypeMatch();
    const ::NRadEngine::SMsgReg<::NRadEngine::SNSProviderUIHidden> & MsgReg();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}
static_assert(sizeof(::NRadEngine::SNSProviderUIHidden) == 1, "sizeof NRadEngine::SNSProviderUIHidden");
namespace NRadEngine {
class CNSProvider {
public:
    static const unsigned __int64 kInvalid;
    static unsigned int ModalUIVisible(unsigned __int64);
    static void OpenURL(unsigned __int64, const char *);
    static ::NRadEngine::CSymbol64 ProviderID(unsigned __int64);
    static unsigned int HasBroadcaster();
    static ::NRadEngine::CTcpBroadcaster & Broadcaster();
    static int Create(unsigned __int64 &, const char *, const void *);
    static void Destroy(unsigned __int64);
    static void InitGlobals(unsigned __int64, ::NRadEngine::CFastAllocator *);
    static void ProcessLocalEvents(unsigned __int64);
    static void Update(unsigned __int64);
    static unsigned int LoginHasConnection();
    static unsigned int LoginConnected();
    static int ConnectLogin(::NRadEngine::CBroadcaster &, ::NRadEngine::CTcpBroadcaster &, ::NRadEngine::CUriContainer &);
    static void DisconnectLogin();
    static void EnableLocalUserDataCache(const ::NRadEngine::CFixedStringT<512> &);
    static void DisableLocalUserDataCache();
    static const ::NRadEngine::CFixedStringT<512> & LocalUserDataCacheDir();
    static void Logout(::NRadEngine::SNSUserID);
    static ::NRadEngine::CNSUser * CreateUser(unsigned __int64, ::NRadEngine::LocalUserID);
    static void DeleteUser(unsigned __int64, ::NRadEngine::LocalUserID);
    static void DeleteUsers();
    static unsigned __int64 NumUsers();
    static unsigned int AllowGuests(unsigned __int64);
    static ::NRadEngine::CNSUser * UserByUniqueID(::NRadEngine::SNSUserID);
    static ::NRadEngine::CNSUser * UserByLocalID(::NRadEngine::LocalUserID);
    static ::NRadEngine::CNSUser * UserByIndex(unsigned __int64);
    static ::NRadEngine::CNSIUser * User(unsigned __int64);
    static ::NRadEngine::CNSILeaderboards * Leaderboards(unsigned __int64);
    static ::NRadEngine::CNSISocial * Social(unsigned __int64);
    static unsigned int BeginOnlinePermissionCheck(::NRadEngine::LocalUserID);
    static unsigned int UpdateOnlinePermissionCheck(unsigned int &);
    static void CancelOnlinePermissionCheck();
    static void Purchase(const ::NRadEngine::SNSUserID &, const ::NRadEngine::CJson &);
    static void RefreshItemPurchaseCatalog(const ::NRadEngine::SNSUserID &);
    static void PurchaseItem(const ::NRadEngine::SNSUserID &, const char *);
    static void AudioStartRecording(unsigned __int64);
    static void AudioEndRecording(unsigned __int64);
    static unsigned int AudioIsRecording(unsigned __int64);
    static unsigned __int64 AudioDataAvailable(unsigned __int64);
    static unsigned __int64 AudioRead(unsigned __int64, void *, unsigned __int64);
    static unsigned __int64 AudioDecode(unsigned __int64, void *, unsigned __int64, const void *, unsigned __int64);
    static void LocalUserEnterChat(unsigned __int64, ::NRadEngine::LocalUserID);
    static void LocalUserExitChat(unsigned __int64, ::NRadEngine::LocalUserID);
    static void RemoteUserEnterChat(unsigned __int64, ::NRadEngine::SNSUserID);
    static void RemoteUserExitChat(unsigned __int64, ::NRadEngine::SNSUserID);
    static void RemoteUserMute(unsigned __int64, ::NRadEngine::SNSUserID);
    static void RemoteUserUnmute(unsigned __int64, ::NRadEngine::SNSUserID);
    static void ProcessOutgoingChat(unsigned __int64, ::NRadEngine::CBroadcaster *, ::NRadEngine::SPeer);
    static void ProcessIncomingChat(unsigned __int64, ::NRadEngine::SNSUserID, const void *, unsigned __int64);
    static void SetRichPresence(unsigned __int64, ::NRadEngine::LocalUserID, const char *, const char * *, unsigned __int64);
    static void RemoveRichPresence(unsigned __int64, ::NRadEngine::LocalUserID);
    static void ResetRichPresence(unsigned __int64);
    static unsigned __int64 MicSampleRate(unsigned __int64);
    static unsigned __int64 MicCaptureSize(unsigned __int64);
    static unsigned __int64 MicBufferSize(unsigned __int64);
    static unsigned int MicDetected(unsigned __int64);
    static int MicCreate(unsigned __int64);
    static void MicDestroy(unsigned __int64);
    static void MicStart(unsigned __int64);
    static void MicStop(unsigned __int64);
    static unsigned __int64 MicAvailable(unsigned __int64);
    static unsigned __int64 MicPcmInt16(unsigned __int64, short *, unsigned __int64);
    static unsigned __int64 MicPcmFloat32(unsigned __int64, float *, unsigned __int64);
    static unsigned __int64 VoipSampleRate(unsigned __int64);
    static unsigned __int64 VoipPacketSize(unsigned __int64);
    static unsigned __int64 VoipBufferSize(unsigned __int64);
    static void VoipMute(unsigned __int64);
    static void VoipUnmute(unsigned __int64);
    static void VoipCall(unsigned __int64, ::NRadEngine::UserAccountID);
    static void VoipHangup(unsigned __int64, ::NRadEngine::UserAccountID);
    static void VoipAnswer(unsigned __int64, ::NRadEngine::UserAccountID);
    static unsigned __int64 VoipAvailable(unsigned __int64, ::NRadEngine::UserAccountID);
    static unsigned __int64 VoipPcmInt16(unsigned __int64, ::NRadEngine::UserAccountID, short *, unsigned __int64);
    static unsigned __int64 VoipPcmFloat32(unsigned __int64, ::NRadEngine::UserAccountID, float *, unsigned __int64);
    static unsigned int VoipPushToTalkKey(unsigned __int64, ::NRadEngine::UserAccountID, unsigned __int64 &, unsigned __int64 &);
    static int VoipCreateEncoder(unsigned __int64);
    static void VoipDestroyEncoder(unsigned __int64);
    static int VoipSetBitRate(unsigned __int64, int);
    static int VoipCreateDecoder(unsigned __int64, ::NRadEngine::UserAccountID);
    static void VoipDestroyDecoder(unsigned __int64, ::NRadEngine::UserAccountID);
    static unsigned __int64 VoipEncodePcmInt16(unsigned __int64, const short *, unsigned __int64, char *, unsigned __int64);
    static unsigned __int64 VoipEncodePcmFloat32(unsigned __int64, const float *, unsigned __int64, char *, unsigned __int64);
    static void VoipDecode(unsigned __int64, ::NRadEngine::UserAccountID, const char *, unsigned __int64);
    static unsigned __int64 VoipDecodedPcmInt16(unsigned __int64, ::NRadEngine::UserAccountID, short *, unsigned __int64);
    static unsigned __int64 VoipDecodedPcmFloat32(unsigned __int64, ::NRadEngine::UserAccountID, float *, unsigned __int64);
    static int Censor(char *, const char *);
    static unsigned int CensorFinished(int);
    static void CensorAbort(int);
    const char * CrashReportUserName(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CNSProvider) == 1, "sizeof NRadEngine::CNSProvider");

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::SNSChatMsgMailbox::TypeId() { return RAD_SYM("SNSChatMsgMailbox"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSChatMsgReliable::TypeId() { return RAD_SYM("SNSChatMsgReliable"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSChatTalking::TypeId() { return RAD_SYM("SNSChatTalking"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSProviderUIHidden::TypeId() { return RAD_SYM("SNSProviderUIHidden"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SNSProviderUIVisible::TypeId() { return RAD_SYM("SNSProviderUIVisible"); }
}

#include "engine/libs/broadcast/cbroadcaster_internal.h"
namespace NRadEngine {
inline const char *SNSChatMsgReliable::TypeName() { return "SNSChatMsgReliable"; }
inline const SMsgReg<SNSChatMsgReliable> &SNSChatMsgReliable::MsgReg() { return SMsgReg<SNSChatMsgReliable>::inst; }
template <> struct SBroadcasterMessageReliable<SNSChatMsgMailbox> { enum { value = 0 }; };
inline const char *SNSChatMsgMailbox::TypeName() { return "SNSChatMsgMailbox"; }
inline const SMsgReg<SNSChatMsgMailbox> &SNSChatMsgMailbox::MsgReg() { return SMsgReg<SNSChatMsgMailbox>::inst; }
template <> struct SBroadcasterMessageReliable<SNSChatTalking> { enum { value = 0 }; };
inline const char *SNSChatTalking::TypeName() { return "SNSChatTalking"; }
inline const SMsgReg<SNSChatTalking> &SNSChatTalking::MsgReg() { return SMsgReg<SNSChatTalking>::inst; }
inline const char *SNSProviderUIVisible::TypeName() { return "SNSProviderUIVisible"; }
inline const SMsgReg<SNSProviderUIVisible> &SNSProviderUIVisible::MsgReg() { return SMsgReg<SNSProviderUIVisible>::inst; }
inline const char *SNSProviderUIHidden::TypeName() { return "SNSProviderUIHidden"; }
inline const SMsgReg<SNSProviderUIHidden> &SNSProviderUIHidden::MsgReg() { return SMsgReg<SNSProviderUIHidden>::inst; }
}

inline void NRadEngine::CNSProvider::LocalUserEnterChat(unsigned __int64, ::NRadEngine::LocalUserID) {}
inline void NRadEngine::CNSProvider::LocalUserExitChat(unsigned __int64, ::NRadEngine::LocalUserID) {}
inline void NRadEngine::CNSProvider::ProcessIncomingChat(unsigned __int64, ::NRadEngine::SNSUserID, const void *, unsigned __int64) {}
inline void NRadEngine::CNSProvider::RemoteUserEnterChat(unsigned __int64, ::NRadEngine::SNSUserID) {}
inline void NRadEngine::CNSProvider::RemoteUserExitChat(unsigned __int64, ::NRadEngine::SNSUserID) {}
inline void NRadEngine::CNSProvider::RemoteUserMute(unsigned __int64, ::NRadEngine::SNSUserID) {}
inline void NRadEngine::CNSProvider::RemoteUserUnmute(unsigned __int64, ::NRadEngine::SNSUserID) {}
inline void NRadEngine::CNSProvider::RemoveRichPresence(unsigned __int64, ::NRadEngine::LocalUserID) {}
inline void NRadEngine::CNSProvider::ResetRichPresence(unsigned __int64) {}
inline void NRadEngine::CNSProvider::SetRichPresence(unsigned __int64, ::NRadEngine::LocalUserID, const char *, const char * *, unsigned __int64) {}
inline unsigned __int64 NRadEngine::SNSProviderUIHidden::TypeSize() { return 0; }
inline unsigned __int64 NRadEngine::SNSProviderUIVisible::TypeSize() { return 0; }
