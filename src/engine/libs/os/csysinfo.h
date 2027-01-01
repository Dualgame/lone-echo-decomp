#pragma once

#include "engine/libs/containers/cfixedstring.h"
namespace NRadEngine { class CString; }
namespace NRadEngine { enum EGPUType : int; }
namespace NRadEngine {
enum EGPUType : int { eGPUTypeUnknown = 0, eGPUTypeNvidia = 1, eGPUTypeAMD = 2, eGPUTypeIntel = 3 };
}
namespace NRadEngine {
class CSysInfo {
public:
    static unsigned int UID();
    static void GetExecutableFile(::NRadEngine::CFixedStringT<512> &);
    static void GetExecutableDirectory(::NRadEngine::CFixedStringT<512> &);
    static void GetLocalAppDataDirectory(::NRadEngine::CFixedStringT<512> &);
    static void GetHostIP(::NRadEngine::CFixedStringT<64> &);
    static void GetEnvironment(const char *, ::NRadEngine::CString &);
    static void GetEnvironment(const char *, ::NRadEngine::CFixedStringT<512> &);
    static void SetEnvironment(const char *, const char *);
    static void FindProjectDirFromExeDir(const ::NRadEngine::CFixedStringT<512> &, ::NRadEngine::CFixedStringT<512> &);
    static void SetProjectDirFrom(const ::NRadEngine::CFixedStringT<512> &);
    static const char * GetProjectDir();
    static const char * GetBranchName();
    static unsigned int Is64Bit();
    static unsigned __int64 GetNumberOfProcessors();
    static unsigned __int64 GetNumPhysicalProcessors();
    static void GetProcessorInfo(::NRadEngine::CFixedStringT<64> &);
    static unsigned __int64 PhysicalCPUMemory();
    static void SetGPUType(::NRadEngine::EGPUType);
    static ::NRadEngine::EGPUType GPUType();
    static void SetAdapterName(const ::NRadEngine::CFixedStringT<128> &);
    static const char * AdapterName();
    static void SetDriverVersion(const ::NRadEngine::CFixedStringT<128> &);
    static const char * DriverVersion();
    static void SetGPUMemory(unsigned __int64);
    static unsigned __int64 GPUMemory();
    static void SetGPUTeraFlops(double);
    static double GPUTeraFlops();
    static const char * GetCommandLineArgs();
    static unsigned __int64 GetProcessCommittedMemoryUsage();
    static unsigned __int64 GetProcessPeakCommittedMemoryUsage();
    static unsigned __int64 GetProcessWorkingSetSize();
    static unsigned __int64 GetProcessPeakWorkingSetSize();
    static unsigned __int64 GetSystemCommittedMemoryUsage();
    static unsigned __int64 GetSystemMaxCommittedMemory();
    static unsigned __int64 GetSystemPhysicalMemoryUsage();
};
}
static_assert(sizeof(::NRadEngine::CSysInfo) == 1, "sizeof NRadEngine::CSysInfo");
