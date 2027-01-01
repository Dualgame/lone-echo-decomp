#pragma once

namespace NRadEngine { class CJson; }
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine {
class CNSILeaderboards {
public:
    virtual void Initialize(const ::NRadEngine::CJson &) = 0;
    virtual void Terminate() = 0;
    virtual void Refresh() = 0;
    virtual unsigned int Initializing() = 0;
    virtual unsigned __int64 Count() = 0;
    virtual const char * Stat(unsigned __int64) = 0;
    virtual const char * DisplayName(unsigned __int64) = 0;
    virtual unsigned __int64 EntryCount(unsigned __int64) = 0;
    virtual int EntryRank(unsigned __int64, unsigned __int64) = 0;
    virtual const char * EntryUserName(unsigned __int64, unsigned __int64) = 0;
    virtual int EntryScore(unsigned __int64, unsigned __int64) = 0;
    virtual unsigned int ReplayExists(unsigned __int64, unsigned __int64) = 0;
    virtual void DownloadReplay(unsigned __int64, unsigned __int64) = 0;
    virtual unsigned int ReplayDownloading() = 0;
    virtual unsigned int ReplayDownloaded(unsigned __int64, unsigned __int64) = 0;
    virtual ::NRadEngine::CMemBlock ReplayData() = 0;
    virtual void SubmitScore(unsigned __int64, int) = 0;
    virtual unsigned int NeedReplay() = 0;
    virtual void SubmitReplay(const ::NRadEngine::CMemBlock &) = 0;
    virtual unsigned int ReplaySubmissionFailed() = 0;
    virtual unsigned int Submitting() = 0;
};
}
static_assert(sizeof(::NRadEngine::CNSILeaderboards) == 8, "sizeof NRadEngine::CNSILeaderboards");
