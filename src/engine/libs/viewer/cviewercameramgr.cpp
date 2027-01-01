#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/viewer/cviewerfreecam.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cmemorycontext.h"

#include "game/r14/r14utils/sr14gamesettings.h"
#include "essentials/callocator.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "viewer/cviewercamera.h"

namespace NRadEngine {
static void CopyImportantCameraValues(const CViewerCamera *from, CViewerCamera *to) {
    if (from != nullptr) {
        to->Transform() = from->Transform();
        to->ProjectionMatrix() = from->ProjectionMatrix();
        to->SetFarPlane(from->FarPlane());
        to->SetNearPlane(from->NearPlane());
        to->SetFovy(from->FovY());
        to->SetDisplay(from->Display());
    }
}
}

namespace NRadEngine {
CViewerCameraMgr::CViewerCameraMgr() {
    for (unsigned __int64 i = 0; i < 8; ++i)
        cameras[i] = 0;
}
}

namespace NRadEngine {
CViewerCameraMgr::~CViewerCameraMgr()
{
    for (unsigned __int64 i = 0; i < 8; i++)
    {
        CAllocator &current = *CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(&CMemoryContext::System());
        CAllocator &system = CMemoryContext::System();
        system.Free(CMemory::Destruct(cameras[i]));
        CMemoryContext::SetCurrent(&current);
    }
}
}

namespace NRadEngine {
void CViewerCameraMgr::UseFreeCam(float speed) {
    const unsigned int maxviewports = CGRenderConfig::MaxViewports();
    RAD_ASSERT(maxviewports <= 8);
    for (unsigned int i = 0; i < maxviewports; ++i) {
        CViewerFreeCam *cam = RAD_NEW_IN_(CMemoryContext::System(), CViewerFreeCam)(i);
        cam->SetCameraSpeed(speed);
        CopyImportantCameraValues(cameras[i], cam);
        RAD_DELETE_IN_(CMemoryContext::System(), cameras[i]);
        cameras[i] = cam;
    }
}
}

#include "game/r14/r14utils/sr14gamesettings.h"
namespace NRadEngine {
CViewerCamera &CViewerCameraMgr::Camera(unsigned __int64 idx) { return *cameras[idx]; }
}
