#include "input/cinputcontext.h"
#include "os/csysstring.h"
#include "resource/cresource.h"
#include "resource/cresourceinstance.h"
#include "runtime/cpassthroughresource.h"
#include "animation/cskeletonresource.h"
#include "gs/cgtexturestreamingresource.h"
#include "gs/cgstandaloneshader.h"
#include "gs/cgfseffectsresource.h"
#include "gs/cgmeshlistresource.h"
#include "gs/cgvisibilityresource.h"
#include "components/cactordataresource.h"
#include "components/ccomponentspaceresource.h"
#include "animation/canimsetresource.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/simd/intrin_x86.h"
#include "engine/libs/numerics/cmathutil.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "engine/libs/io/serializers.h"
#include "game/resource/cradsourceresource.h"
#include "runtime/cquantizerresource.h"
#include "archive/carchiveresource.h"
#include "game/r14/r14resources/cr14pointscanresource.h"
#include "input/cinputdevice.h"
#include "input/data/sinputcontextdata.h"
#include "containers/ctablext.h"

namespace NRadEngine {

inline CInputContext::SContextButtonStatus::SContextButtonStatus(unsigned __int64 d, unsigned __int64 i)
    : deviceidx(d), inputid(i), canreadvalue(1) {}
inline __int64 CInputContext::SContextButtonStatus::Compare(const SContextButtonStatus &a, const SContextButtonStatus &b)
{
    if (a.deviceidx < b.deviceidx)
        return -1;
    if (a.deviceidx > b.deviceidx)
        return 1;
    if (a.inputid < b.inputid)
        return -1;
    if (a.inputid > b.inputid)
        return 1;
    return 0;
}

void CInputContext::Initialize(const SInputContextData &data)
{
    for (unsigned __int64 i = 0; i < data.devicedata.Used(); i++) {
        const SInputContextDeviceData &devicedata = data.devicedata[i];
        const CInputRemap *remap = CInputDeviceSet::InputRemap(devicedata.devicetype);
        unsigned __int64 idx = CInputDeviceSet::DeviceIdx(devicedata.devicetype);
        if (remap && idx != (unsigned __int64)-1) {
            for (unsigned __int64 j = 0; j < devicedata.inputs.Used(); j++) {
                SContextButtonStatus status(idx, remap->InputID(devicedata.inputs[j]));
                unsigned __int64 at;
                if (!contextbuttons.BinarySearch(status, at))
                    contextbuttons.Insert(at, &status, 1);
            }
        }
    }
    flags.Set(2, 0);
}

void CInputContext::SetButtonReadStatus(unsigned __int64 index, unsigned int canread)
{
    contextbuttons[index].canreadvalue = canread;
}

unsigned int CInputContext::CanRead(unsigned __int64 devidx, unsigned __int64 button)
{
    SContextButtonStatus key(devidx, button);
    unsigned __int64 index;
    if (contextbuttons.BinarySearch(key, index))
        return contextbuttons[index].canreadvalue;
    return 0;
}

}
