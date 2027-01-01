#include "engine/libs/io/cbinarystreamserializerattach.h"
#include "runtime/data/sshapelist.h"
namespace NRadEngine {
void SShapeLists::Detach() { pointlist.Detach(); transformlist.Detach(); spherelist.Detach(); boxlist.Detach(); splinelist.Detach(); }
}

#include "runtime/data/sshapelist.h"
#include "runtime/data/ssplinedata.h"
#include "numerics/c3vector.h"
#include "numerics/ctransf.h"
#include "numerics/csphere.h"
#include "numerics/cobb.h"
#include "io/serialize.h"
namespace NRadEngine {
int SShapeLists::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, pointlist, RAD_SYM("pointlist")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, transformlist, RAD_SYM("transformlist")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, spherelist, RAD_SYM("spherelist")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, boxlist, RAD_SYM("boxlist")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, splinelist, RAD_SYM("splinelist")));
    return 0;
}
}
#include "engine/libs/runtime/data/sshapelist.h"
namespace NRadEngine {
int SShapeLists::AttachToStream(CStream &s)
{
    CBinaryStreamSerializerAttach<1> attach(s);
    return Serialize(attach);
}
}
