#include "engine/libs/audio/wwise/cwwiselowlevelio.h"
#include "engine/libs/essentials/inspect.h"

namespace NRadEngine {
CWwiseLowLevelIO::CWwiseLowLevelIO() : deviceid(AK_INVALID_DEVICE_ID), asyncopen(0) {}
}

namespace NRadEngine {
CWwiseLowLevelIO::~CWwiseLowLevelIO()
{
}
}

namespace NRadEngine {
AKRESULT CWwiseLowLevelIO::Initialize(const AkDeviceSettings &devicesettings, unsigned int asyncopen_)
{
    if (devicesettings.uSchedulerTypeFlags != AK_SCHEDULER_DEFERRED_LINED_UP)
        return AK_Fail;
    if (AK::StreamMgr::GetFileLocationResolver())
        return AK_Fail;
    asyncopen = asyncopen_;
    AK::StreamMgr::SetFileLocationResolver(this);
    deviceid = AK::StreamMgr::CreateDevice(devicesettings, this);
    return deviceid != AK_INVALID_DEVICE_ID ? AK_Success : AK_Fail;
}
}

namespace NRadEngine {
void CWwiseLowLevelIO::Shutdown()
{
    AK::StreamMgr::SetFileLocationResolver(0);
    AK::StreamMgr::DestroyDevice(deviceid);
}
}
