#include "runtime/data/cncaconnection.h"
#include "runtime/data/connectiontypes.h"
namespace NRadEngine {
CSymbol64 CncaConnection::PropertyType(EConnectionType type) {
    CSymbol64 ptype = kEmptySymbol;
    if (type == eConnectionActor)
        ptype = RAD_SYM("ActorConnection");
    else if (type == eConnectionPoint)
        ptype = RAD_SYM("PointConnection");
    else if (type == eConnectionTransform)
        ptype = RAD_SYM("TransformConnection");
    else if (type == eConnectionSphere)
        ptype = RAD_SYM("SphereConnection");
    else if (type == eConnectionBox)
        ptype = RAD_SYM("BoxConnection");
    else if (type == eConnectionSpline)
        ptype = RAD_SYM("SplineConnection");
    else if (type == eConnectionUnknown)
        ptype = RAD_SYM("Connection");
    return ptype;
}
}
#include "engine/libs/properties/cpropertylist.h"
