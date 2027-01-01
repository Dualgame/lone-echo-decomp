#pragma once

namespace NRadEngine { class CJson; }
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine {
class CNSLeaderboards {
public:
    static unsigned int Enabled(unsigned __int64);
    static void Initialize(unsigned __int64, const ::NRadEngine::CJson &);
    static void Terminate();
    static void Refresh();
    static unsigned int Initializing();
    static unsigned __int64 Count();
    static const char * Stat(unsigned __int64);
    static const char * DisplayName(unsigned __int64);
    static unsigned __int64 EntryCount(unsigned __int64);
    static int EntryRank(unsigned __int64, unsigned __int64);
    static const char * EntryUserName(unsigned __int64, unsigned __int64);
    static int EntryScore(unsigned __int64, unsigned __int64);
    static unsigned int ReplayExists(unsigned __int64, unsigned __int64);
    static void DownloadReplay(unsigned __int64, unsigned __int64);
    static unsigned int ReplayDownloading();
    static unsigned int ReplayDownloaded(unsigned __int64, unsigned __int64);
    static ::NRadEngine::CMemBlock ReplayData();
    static void SubmitScore(unsigned __int64, int);
    static unsigned int NeedReplay();
    static void SubmitReplay(const ::NRadEngine::CMemBlock &);
    static unsigned int ReplaySubmissionFailed();
    static unsigned int Submitting();
};
}
static_assert(sizeof(::NRadEngine::CNSLeaderboards) == 1, "sizeof NRadEngine::CNSLeaderboards");
