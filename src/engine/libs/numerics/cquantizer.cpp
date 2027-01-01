#include "error/errormacros.h"
#include "containers/cmemparms.h"
#include "containers/ctable.h"
#include "essentials/cstream.h"
#include "io/serializers.h"
#include "essentials/cmemorycontext.h"
#include "containers/cflags.h"
#include "numerics/cmath.h"
#include "essentials/cmemory.h"
#include "numerics/c2vector.h"
#include "gs/data/cgfullscreeneffectsettings.h"
#include "numerics/cquantizer.h"
#include "essentials/callocator.h"
#include "containers/cmemblock.h"
#define RAD_CHECK(x) { int erval = (x); if (erval != 0) return erval; }

namespace NRadEngine {

int CQuantizer::AttachToStream(CStream &s) {
    RAD_RETURN_ON_ERROR(qfunc.AttachToStream(s));
    RAD_RETURN_ON_ERROR(s.Read(1, &qrange));
    RAD_RETURN_ON_ERROR(s.Read(1, &qstpi));
    return s.Read(1, &status);
}

}
