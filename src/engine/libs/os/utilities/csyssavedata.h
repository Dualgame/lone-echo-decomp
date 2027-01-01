#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { namespace SaveLoad { class Job; }}
namespace NRadEngine { namespace SaveLoad { class CSave; }}
namespace NRadEngine { namespace SaveLoad { class CLoad; }}
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine { struct SStreamingRequestData; }
namespace NRadEngine {
struct SStreamingRequestData {
    SStreamingRequestData(void *, unsigned __int64, ::NRadEngine::CAllocator *, char *, unsigned __int64, unsigned __int64, unsigned int);
    unsigned __int64 status;
    void *userdata;
    unsigned __int64 userindex;
    ::NRadEngine::CAllocator * memspace;
    unsigned __int64 alignment;
    char *resultaddr;
    unsigned __int64 resultdatasize;
    unsigned int suppressbreakonerr;
    ::NRadEngine::SPad<4> pad;
};
}
static_assert(sizeof(::NRadEngine::SStreamingRequestData) == 64, "sizeof NRadEngine::SStreamingRequestData");
static_assert(offsetof(::NRadEngine::SStreamingRequestData, status) == 0, "offsetof NRadEngine::SStreamingRequestData::status");
static_assert(offsetof(::NRadEngine::SStreamingRequestData, userdata) == 8, "offsetof NRadEngine::SStreamingRequestData::userdata");
static_assert(offsetof(::NRadEngine::SStreamingRequestData, userindex) == 16, "offsetof NRadEngine::SStreamingRequestData::userindex");
static_assert(offsetof(::NRadEngine::SStreamingRequestData, memspace) == 24, "offsetof NRadEngine::SStreamingRequestData::memspace");
static_assert(offsetof(::NRadEngine::SStreamingRequestData, alignment) == 32, "offsetof NRadEngine::SStreamingRequestData::alignment");
static_assert(offsetof(::NRadEngine::SStreamingRequestData, resultaddr) == 40, "offsetof NRadEngine::SStreamingRequestData::resultaddr");
static_assert(offsetof(::NRadEngine::SStreamingRequestData, resultdatasize) == 48, "offsetof NRadEngine::SStreamingRequestData::resultdatasize");
static_assert(offsetof(::NRadEngine::SStreamingRequestData, suppressbreakonerr) == 56, "offsetof NRadEngine::SStreamingRequestData::suppressbreakonerr");
static_assert(offsetof(::NRadEngine::SStreamingRequestData, pad) == 60, "offsetof NRadEngine::SStreamingRequestData::pad");
namespace NRadEngine {
class CSysSaveData {
public:
    enum Status : int { eStatusIdle = 0, eStatusSaving = 1, eStatusSaveComplete = 2, eStatusSaveError = 3, eStatusSaveCancelled = 4, eStatusLoading = 5, eStatusLoadComplete = 6, eStatusLoadError = 7, eStatusLoadCancelled = 8, eStatusCheckingAutosave = 9, eStatusCheckAutosaveComplete = 10, eStatusCheckingUsersave = 11, eStatusCheckUsersaveComplete = 12, eStatusCheckError = 13, eStatusSaveAcessingDisk = 14, eStatusCheckAutosaveAccessingDisk = 15, eStatusCheckUsersaveAccessingDisk = 16, eStatusLoadAccessingDisk = 17, eStatusInhibited = 18, eStatusResumed = 19 };
protected:
    static ::NRadEngine::SaveLoad::Job * jobthread;
    static ::NRadEngine::SaveLoad::CSave * save;
    static ::NRadEngine::SaveLoad::CLoad * load;
    static ::NRadEngine::CSysSaveData::Status status;
    static unsigned int savecomplete;
    static unsigned int loadcomplete;
    static ::NRadEngine::CMemBlock * savebuffer;
    static unsigned int autosaves;
    static unsigned int usersaves;
    static void SaveStreamingCB(::NRadEngine::SStreamingRequestData &);
    static void LoadStreamingCB(::NRadEngine::SStreamingRequestData &);
public:
    static void Initialize();
    static void Shutdown();
    static ::NRadEngine::CSysSaveData::Status Update();
    static int StartNewGame(const ::NRadEngine::CFixedStringT<512> &, const ::NRadEngine::CMemBlock &, const ::NRadEngine::CFixedStringT<128> &, const ::NRadEngine::CFixedStringT<128> &, const ::NRadEngine::CFixedStringT<1024> &, const ::NRadEngine::CFixedStringT<128> &, const ::NRadEngine::CMemBlock &);
    static int ResumeGame(const ::NRadEngine::CFixedStringT<512> &, ::NRadEngine::CMemBlock &);
    static int SaveGameData(const ::NRadEngine::CFixedStringT<512> &, const ::NRadEngine::CMemBlock &, const ::NRadEngine::CFixedStringT<128> &, const ::NRadEngine::CFixedStringT<128> &, const ::NRadEngine::CFixedStringT<1024> &, unsigned int, const ::NRadEngine::CMemBlock &);
    static int LoadGameData(const ::NRadEngine::CFixedStringT<512> &, ::NRadEngine::CMemBlock &, unsigned int);
    static int SaveProfileData(const ::NRadEngine::CFixedStringT<512> &, const ::NRadEngine::CMemBlock &, const ::NRadEngine::CFixedStringT<128> &, const ::NRadEngine::CFixedStringT<128> &, const ::NRadEngine::CFixedStringT<1024> &, const ::NRadEngine::CMemBlock &);
    static int LoadProfileData(const ::NRadEngine::CFixedStringT<512> &, ::NRadEngine::CMemBlock &);
    static int RenameSaveData(const ::NRadEngine::CFixedStringT<512> &, const ::NRadEngine::CFixedStringT<512> &);
    static int DeleteSaveData(const ::NRadEngine::CFixedStringT<512> &);
    static int AutosaveCheck();
    static unsigned int HasAutosave();
    static int UsersaveCheck();
    static unsigned int HasUsersave();
    static ::NRadEngine::CSysSaveData::Status GetStatus();
    static void EnumerateGameData(::NRadEngine::CTable<::NRadEngine::CFixedStringT<512> > &);
    static void TimeStamp(const ::NRadEngine::CFixedStringT<512> &, __int64 &);
};
}
static_assert(sizeof(::NRadEngine::CSysSaveData) == 1, "sizeof NRadEngine::CSysSaveData");

inline NRadEngine::CSysSaveData::Status NRadEngine::CSysSaveData::GetStatus() { return status; }
