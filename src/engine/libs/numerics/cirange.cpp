#include "engine/libs/essentials/csymbol.h"
#include "os/thread/csysthread.h"
#include "numerics/crandom.h"
#include "threading/cthreaddata.h"
#include "numerics/cirange.h"

namespace NRadEngine {

int CiRange::_rnd(int rn) const { return (int)(CThreadData<CRandom, 0>::Instance()->real_() * rn); }

}
