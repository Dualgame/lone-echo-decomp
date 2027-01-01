#include "runtime/data/ssplinedata.h"
#include "numerics/cnurbscurve.h"

namespace NRadEngine {
void SSplineData::SetupNurbsCurve(CNurbsCurve &curve) const {
    curve.Initialize(*this);
}
}

#include "io/serialize.h"
#include "numerics/c3vector.h"
namespace NRadEngine {
int SSplineData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, degree, RAD_SYM("degree")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, knots, RAD_SYM("knots")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, controlpoints, RAD_SYM("controlpoints")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, form, RAD_SYM("form")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, samples, RAD_SYM("samples")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, derivatives, RAD_SYM("derivatives")));
    return 0;
}
}
