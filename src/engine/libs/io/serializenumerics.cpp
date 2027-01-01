#include "io/serialize.h"
#include "error/errormacros.h"
#include "essentials/csymbol64.h"
#include "containers/cmemparms.h"
#include "containers/ctable.h"
#include "essentials/cmemorycontext.h"
#include "audio/symbols/csoundsymbol.h"
#include "numerics/uint24.h"
#include "essentials/cmemory.h"
#include "numerics/cmath.h"
#include "containers/cflags.h"
#include "numerics/c2vector.h"
#include "numerics/c3vector.h"
#include "numerics/c4vector.h"
#include "numerics/cobb.h"
#include "gs/data/cgfullscreeneffectsettings.h"
#include "numerics/csphere.h"
#include "numerics/ctransf.h"
#include "numerics/crange.h"
#include "io/cserializer.h"

#define SERIALIZE_ITEM(s, item, name) { int erval = SerializeItem(s, item, RAD_SYM(name)); if (erval) return erval; }
#include "engine/libs/io/serializenumerics.h"
namespace NRadEngine {
int Serialize(CSerializer &s, C3Vector &v) {
    RAD_CHECK_RETURN(SerializeItem(s, v.x, RAD_SYM("x")));
    RAD_CHECK_RETURN(SerializeItem(s, v.y, RAD_SYM("y")));
    RAD_CHECK_RETURN(SerializeItem(s, v.z, RAD_SYM("z")));
    return 0;
}
}
#include "engine/libs/io/serializenumerics.h"
namespace NRadEngine {
int Serialize(CSerializer &s, C4Vector &v) {
    RAD_CHECK_RETURN(SerializeItem(s, v.x, RAD_SYM("x")));
    RAD_CHECK_RETURN(SerializeItem(s, v.y, RAD_SYM("y")));
    RAD_CHECK_RETURN(SerializeItem(s, v.z, RAD_SYM("z")));
    RAD_CHECK_RETURN(SerializeItem(s, v.w, RAD_SYM("w")));
    return 0;
}
}
#include "engine/libs/io/serializenumerics.h"
namespace NRadEngine {
int Serialize(CSerializer &s, COBB &obb) {
    RAD_CHECK_RETURN(SerializeItem(s, obb.center, RAD_SYM("center")));
    RAD_CHECK_RETURN(SerializeItem<C4Vector>(s, obb.ori, RAD_SYM("ori")));
    RAD_CHECK_RETURN(SerializeItem(s, obb.halfdims, RAD_SYM("halfdims")));
    return 0;
}
}
namespace NRadEngine {

int Serialize(CSerializer &s, CRange &range) {
    SERIALIZE_ITEM(s, range.l, "l");
    SERIALIZE_ITEM(s, range.h, "h");
    return 0;
}

}
#include "engine/libs/io/serializenumerics.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/c3ivector.h"
#include "engine/libs/numerics/cirange.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/halfvectors.h"
namespace NRadEngine {
int Serialize(CSerializer &s, C2Vector &v) {
    RAD_CHECK_RETURN(SerializeItem(s, v.x, RAD_SYM("x")));
    RAD_CHECK_RETURN(SerializeItem(s, v.y, RAD_SYM("y")));
    return 0;
}
}
namespace NRadEngine {
int Serialize(CSerializer &s, C3iVector &v) {
    RAD_CHECK_RETURN(SerializeItem(s, v.x, RAD_SYM("x")));
    RAD_CHECK_RETURN(SerializeItem(s, v.y, RAD_SYM("y")));
    RAD_CHECK_RETURN(SerializeItem(s, v.z, RAD_SYM("z")));
    return 0;
}
}
namespace NRadEngine {
int Serialize(CSerializer &s, C33Matrix &v) {
    RAD_CHECK_RETURN(SerializeItem(s, v.a0, RAD_SYM("a0")));
    RAD_CHECK_RETURN(SerializeItem(s, v.a1, RAD_SYM("a1")));
    RAD_CHECK_RETURN(SerializeItem(s, v.a2, RAD_SYM("a2")));
    RAD_CHECK_RETURN(SerializeItem(s, v.b0, RAD_SYM("b0")));
    RAD_CHECK_RETURN(SerializeItem(s, v.b1, RAD_SYM("b1")));
    RAD_CHECK_RETURN(SerializeItem(s, v.b2, RAD_SYM("b2")));
    RAD_CHECK_RETURN(SerializeItem(s, v.c0, RAD_SYM("c0")));
    RAD_CHECK_RETURN(SerializeItem(s, v.c1, RAD_SYM("c1")));
    RAD_CHECK_RETURN(SerializeItem(s, v.c2, RAD_SYM("c2")));
    return 0;
}
}
namespace NRadEngine {
int Serialize(CSerializer &s, C34Matrix &v) {
    RAD_CHECK_RETURN(SerializeItem(s, v.a0, RAD_SYM("a0")));
    RAD_CHECK_RETURN(SerializeItem(s, v.a1, RAD_SYM("a1")));
    RAD_CHECK_RETURN(SerializeItem(s, v.a2, RAD_SYM("a2")));
    RAD_CHECK_RETURN(SerializeItem(s, v.b0, RAD_SYM("b0")));
    RAD_CHECK_RETURN(SerializeItem(s, v.b1, RAD_SYM("b1")));
    RAD_CHECK_RETURN(SerializeItem(s, v.b2, RAD_SYM("b2")));
    RAD_CHECK_RETURN(SerializeItem(s, v.c0, RAD_SYM("c0")));
    RAD_CHECK_RETURN(SerializeItem(s, v.c1, RAD_SYM("c1")));
    RAD_CHECK_RETURN(SerializeItem(s, v.c2, RAD_SYM("c2")));
    RAD_CHECK_RETURN(SerializeItem(s, v.d0, RAD_SYM("d0")));
    RAD_CHECK_RETURN(SerializeItem(s, v.d1, RAD_SYM("d1")));
    RAD_CHECK_RETURN(SerializeItem(s, v.d2, RAD_SYM("d2")));
    return 0;
}
}
namespace NRadEngine {
int Serialize(CSerializer &s, C44Matrix &v) {
    RAD_CHECK_RETURN(SerializeItem(s, v.a0, RAD_SYM("a0")));
    RAD_CHECK_RETURN(SerializeItem(s, v.a1, RAD_SYM("a1")));
    RAD_CHECK_RETURN(SerializeItem(s, v.a2, RAD_SYM("a2")));
    RAD_CHECK_RETURN(SerializeItem(s, v.a3, RAD_SYM("a3")));
    RAD_CHECK_RETURN(SerializeItem(s, v.b0, RAD_SYM("b0")));
    RAD_CHECK_RETURN(SerializeItem(s, v.b1, RAD_SYM("b1")));
    RAD_CHECK_RETURN(SerializeItem(s, v.b2, RAD_SYM("b2")));
    RAD_CHECK_RETURN(SerializeItem(s, v.b3, RAD_SYM("b3")));
    RAD_CHECK_RETURN(SerializeItem(s, v.c0, RAD_SYM("c0")));
    RAD_CHECK_RETURN(SerializeItem(s, v.c1, RAD_SYM("c1")));
    RAD_CHECK_RETURN(SerializeItem(s, v.c2, RAD_SYM("c2")));
    RAD_CHECK_RETURN(SerializeItem(s, v.c3, RAD_SYM("c3")));
    RAD_CHECK_RETURN(SerializeItem(s, v.d0, RAD_SYM("d0")));
    RAD_CHECK_RETURN(SerializeItem(s, v.d1, RAD_SYM("d1")));
    RAD_CHECK_RETURN(SerializeItem(s, v.d2, RAD_SYM("d2")));
    RAD_CHECK_RETURN(SerializeItem(s, v.d3, RAD_SYM("d3")));
    return 0;
}
}
namespace NRadEngine {
int Serialize(CSerializer &s, CBox &v) {
    RAD_CHECK_RETURN(SerializeItem(s, v.b, RAD_SYM("b")));
    RAD_CHECK_RETURN(SerializeItem(s, v.t, RAD_SYM("t")));
    return 0;
}
}
namespace NRadEngine {
int Serialize(CSerializer &s, CQuaternion &v) { return Serialize(s, *(C4Vector *)&v); }
}
namespace NRadEngine {
int Serialize(CSerializer &s, CTransfQ &t) {
    RAD_CHECK_RETURN(SerializeItem<C4Vector>(s, t.R(), RAD_SYM("R")));
    RAD_CHECK_RETURN(SerializeItem(s, t.T(), RAD_SYM("T")));
    RAD_CHECK_RETURN(SerializeItem(s, t.s, RAD_SYM("S")));
    return 0;
}
}
namespace NRadEngine {

int Serialize(CSerializer &s, CSphere &sphere) {
    RAD_CHECK_RETURN(SerializeItem(s, sphere.c, RAD_SYM("c")));
    RAD_CHECK_RETURN(SerializeItem(s, sphere.r, RAD_SYM("r")));
    return 0;
}

}

namespace NRadEngine {
int Serialize(CSerializer &s, CiRange &v) {
    RAD_CHECK_RETURN(SerializeItem(s, v.l, RAD_SYM("l")));
    RAD_CHECK_RETURN(SerializeItem(s, v.h, RAD_SYM("h")));
    return 0;
}
int Serialize(CSerializer &s, CTransfQS &v) {
    RAD_CHECK_RETURN(SerializeItem(s, v.R(), RAD_SYM("R")));
    RAD_CHECK_RETURN(SerializeItem(s, v.T(), RAD_SYM("T")));
    RAD_CHECK_RETURN(SerializeItem(s, v.S(), RAD_SYM("S")));
    RAD_CHECK_RETURN(SerializePad(s, v.padding, "v.padding", __FILE__, __LINE__));
    return 0;
}
int Serialize(CSerializer &s, CHalf &v) {
    RAD_CHECK_RETURN(SerializeItem(s, v.x, RAD_SYM("x")));
    return 0;
}
int Serialize(CSerializer &s, C2HVector &v) {
    RAD_CHECK_RETURN(SerializeItem(s, v.x, RAD_SYM("x")));
    RAD_CHECK_RETURN(SerializeItem(s, v.y, RAD_SYM("y")));
    return 0;
}
int Serialize(CSerializer &s, C3HVector &v) {
    RAD_CHECK_RETURN(SerializeItem(s, v.x, RAD_SYM("x")));
    RAD_CHECK_RETURN(SerializeItem(s, v.y, RAD_SYM("y")));
    RAD_CHECK_RETURN(SerializeItem(s, v.z, RAD_SYM("z")));
    return 0;
}
int Serialize(CSerializer &s, C4HVector &v) {
    RAD_CHECK_RETURN(SerializeItem(s, v.x, RAD_SYM("x")));
    RAD_CHECK_RETURN(SerializeItem(s, v.y, RAD_SYM("y")));
    RAD_CHECK_RETURN(SerializeItem(s, v.z, RAD_SYM("z")));
    RAD_CHECK_RETURN(SerializeItem(s, v.w, RAD_SYM("w")));
    return 0;
}
template <int N> int Serialize(CSerializer &s, CKDop<N> &v) {
    RAD_RETURN_ON_ERROR(SerializeItemArray(s, 3 * N, v.l, RAD_SYM("l")));
    RAD_RETURN_ON_ERROR(SerializeItemArray(s, 3 * N, v.h, RAD_SYM("h")));
    return 0;
}
template int Serialize(CSerializer &, CKDop<3> &);
}
