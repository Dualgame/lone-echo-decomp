#pragma once

#include <AK/SoundEngine/Common/AkStreamMgrModule.h>
#include <stddef.h>
enum AKRESULT : int;
struct AkDeviceSettings;
enum AkOpenMode : int;
struct AkFileSystemFlags;
struct AkFileDesc;
struct AkIoHeuristics;
struct AkAsyncIOTransferInfo;
struct AkDeviceDesc;
namespace NRadEngine {
class CWwiseLowLevelIO : public ::AK::StreamMgr::IAkFileLocationResolver, public ::AK::StreamMgr::IAkIOHookDeferred {
public:
    unsigned long deviceid;
    unsigned int asyncopen;
protected:
    static ::AKRESULT GetFullFilePath(unsigned long, wchar_t *);
public:
    CWwiseLowLevelIO();
    virtual ~CWwiseLowLevelIO();
    ::AKRESULT Initialize(const ::AkDeviceSettings &, unsigned int);
    void Shutdown();
    virtual ::AKRESULT Open(const wchar_t *, ::AkOpenMode, ::AkFileSystemFlags *, bool &, ::AkFileDesc &);
    virtual ::AKRESULT Open(unsigned long, ::AkOpenMode, ::AkFileSystemFlags *, bool &, ::AkFileDesc &);
    virtual ::AKRESULT Read(::AkFileDesc &, const ::AkIoHeuristics &, ::AkAsyncIOTransferInfo &);
    virtual ::AKRESULT Write(::AkFileDesc &, const ::AkIoHeuristics &, ::AkAsyncIOTransferInfo &);
    virtual void Cancel(::AkFileDesc &, ::AkAsyncIOTransferInfo &, bool &);
    virtual ::AKRESULT Close(::AkFileDesc &);
    virtual unsigned long GetBlockSize(::AkFileDesc &);
    virtual void GetDeviceDesc(::AkDeviceDesc &);
    virtual unsigned long GetDeviceData();
};
}
static_assert(sizeof(::NRadEngine::CWwiseLowLevelIO) == 24, "sizeof NRadEngine::CWwiseLowLevelIO");
static_assert(offsetof(::NRadEngine::CWwiseLowLevelIO, deviceid) == 16, "offsetof NRadEngine::CWwiseLowLevelIO::deviceid");
static_assert(offsetof(::NRadEngine::CWwiseLowLevelIO, asyncopen) == 20, "offsetof NRadEngine::CWwiseLowLevelIO::asyncopen");
