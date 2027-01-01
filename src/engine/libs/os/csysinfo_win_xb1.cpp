#include "containers/cfixedstring.h"
#include "os/csystime.h"
#include "os/csysmodule.h"
#include "os/csysinfo.h"
#include "os/csysstring.h"
#include <windows.h>

namespace NRadEngine {

static CFixedStringT<512> project_dir;

unsigned int CSysInfo::UID() {
    return (unsigned int)CSysTime::GetInstructionCounter();
}

void CSysInfo::GetExecutableFile(CFixedStringT<512> &path) {
    CSysModule::GetModuleFile(0, path);
}

void CSysInfo::GetExecutableDirectory(CFixedStringT<512> &path) {
    CFixedStringT<512> relpath;
    CSysModule::GetModuleDirectory(0, relpath);
    GetFullPathNameA(relpath.data, 512, path.data, nullptr);
    CSysString::ToLower(path.data, (unsigned __int64)-1);
}

void CSysInfo::SetProjectDirFrom(const CFixedStringT<512> &exedir) {
    FindProjectDirFromExeDir(exedir, project_dir);
}

const char *CSysInfo::GetProjectDir() {
    return project_dir.data;
}

const char *CSysInfo::GetBranchName() {
    return "rad14";
}

unsigned int CSysInfo::Is64Bit() {
    CFixedStringT<512> arch;
    GetEnvironment("PROCESSOR_ARCHITECTURE", arch);
    CFixedStringT<512> archw6432;
    GetEnvironment("PROCESSOR_ARCHITEW6432", archw6432);
    return arch == "AMD64" || archw6432 == "AMD64";
}

const char *CSysInfo::GetCommandLineArgs() {
    return GetCommandLineA();
}

}
