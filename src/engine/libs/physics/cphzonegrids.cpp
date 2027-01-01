#include "physics/cphzonegrids.h"
#include "containers/csparsegrid.h"
#include "essentials/cmemorycontext.h"
namespace NRadEngine {
void CPhZoneGrids::Setup(float cellsize) {
    Reset();
    stabounds = RAD_NEW(CSparseGrid)(cellsize, 0, 0x10);
    slebounds = RAD_NEW(CSparseGrid)(cellsize, 0, 0x10);
    dynbounds = RAD_NEW(CSparseGrid)(cellsize, 0, 0x10);
    effbounds = RAD_NEW(CSparseGrid)(cellsize, 0, 0x10);
    evtbounds = RAD_NEW(CSparseGrid)(cellsize * 4.0f, 0, 0x10);
    scrbounds = RAD_NEW(CSparseGrid)(cellsize * 4.0f, 0, 0x10);
}
}

namespace NRadEngine {
void CPhZoneGrids::Reset() {
    if (IsReady()) {
        RAD_DELETE(stabounds);
        RAD_DELETE(slebounds);
        RAD_DELETE(dynbounds);
        RAD_DELETE(effbounds);
        RAD_DELETE(evtbounds);
        RAD_DELETE(scrbounds);
        stabounds = 0;
        slebounds = 0;
        dynbounds = 0;
        effbounds = 0;
        evtbounds = 0;
        scrbounds = 0;
    }
}
}

#include "containers/csparsegrid.h"
namespace NRadEngine {

void CPhZoneGrids::Translate(const C3Vector &offset) {
    if (IsReady()) {
        stabounds->TranslateGrid(offset);
        slebounds->TranslateGrid(offset);
        dynbounds->TranslateGrid(offset);
        effbounds->TranslateGrid(offset);
        evtbounds->TranslateGrid(offset);
        scrbounds->TranslateGrid(offset);
    }
}
}
