#include "os/thread/csysthread.h"
#include "numerics/crandom.h"
#include "threading/cthreaddata.h"
#include "gs/data/cgfullscreeneffectsettings.h"
#include "numerics/crange.h"

namespace NRadEngine {

}
namespace NRadEngine {

float CRange::_rnd(float rn) const { return CThreadData<CRandom, 0>::Instance()->real_() * rn; }

}
namespace NRadEngine {
float CRange::Value() const { return l + _rnd(h - l); }
}
