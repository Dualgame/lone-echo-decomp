#include "engine/libs/numerics/srbftypes.h"

#include "engine/libs/physics/cphparticle.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/io/serialize.h"
#include "engine/libs/gs/cgresourcetracker.h"
namespace NRadEngine {
int CPhParticle::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, p, RAD_SYM("p")));
    return 0;
}
int CPhParticleQ::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, q, RAD_SYM("q")));
    return 0;
}
int CPhTetraX::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItemArray(s, 4, ofs, RAD_SYM("ofs")));
    return 0;
}
int CPhTriangle::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, p0, RAD_SYM("p0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p1, RAD_SYM("p1")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p2, RAD_SYM("p2")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, e0, RAD_SYM("e0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, e1, RAD_SYM("e1")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, e2, RAD_SYM("e2")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p3, RAD_SYM("p3")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p4, RAD_SYM("p4")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, polendef, RAD_SYM("polendef")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, polen, RAD_SYM("polen")));
    return 0;
}
int CPhTetra::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, p0, RAD_SYM("p0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p1, RAD_SYM("p1")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p2, RAD_SYM("p2")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p3, RAD_SYM("p3")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p4, RAD_SYM("p4")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p5, RAD_SYM("p5")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p6, RAD_SYM("p6")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p7, RAD_SYM("p7")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, voldef, RAD_SYM("voldef")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, vol, RAD_SYM("vol")));
    return 0;
}
int CPhTetraXP::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItemArray(s, 8, ofs, RAD_SYM("ofs")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, pnum, RAD_SYM("pnum")));
    return 0;
}
int CPhEdge::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, p0, RAD_SYM("p0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p1, RAD_SYM("p1")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p2, RAD_SYM("p2")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, p3, RAD_SYM("p3")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, t0, RAD_SYM("t0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, t1, RAD_SYM("t1")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tcount, RAD_SYM("tcount")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, len, RAD_SYM("len")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bend, RAD_SYM("bend")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, olen, RAD_SYM("olen")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, e0, RAD_SYM("e0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, e1, RAD_SYM("e1")));
    return 0;
}
int CPhJointRef::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, j0, RAD_SYM("j0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, j1, RAD_SYM("j1")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, j2, RAD_SYM("j2")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, j3, RAD_SYM("j3")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, w0, RAD_SYM("w0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, w1, RAD_SYM("w1")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, w2, RAD_SYM("w2")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, w3, RAD_SYM("w3")));
    return 0;
}
int CPhGeoCluster::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, first, RAD_SYM("first")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, count, RAD_SYM("count")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flags, RAD_SYM("flags")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, jointidx, RAD_SYM("jointidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, pos, RAD_SYM("pos")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, skinadd, RAD_SYM("skinadd")));
    return 0;
}
}
