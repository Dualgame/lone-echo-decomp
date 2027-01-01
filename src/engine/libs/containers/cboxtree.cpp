#include "error/errormacros.h"
#include "containers/cmemparms.h"
#include "containers/ctable.h"
#include "essentials/cstream.h"
#include "io/serializers.h"
#include "essentials/cmemorycontext.h"
#include "containers/cflags.h"
#include "numerics/cmath.h"
#include "essentials/cmemory.h"
#include "numerics/cbox.h"
#include "containers/cboxtree.h"
#define RAD_CHECK(x) { int erval = (x); if (erval != 0) return erval; }

namespace NRadEngine {

CBoxTree::CBoxTree()
{
}

CBoxTree::~CBoxTree()
{
}

void CBoxTree::Reset()
{
    nodes.Reset();
}

void CBoxTree::Detach()
{
    nodes.Detach();
}

int CBoxTree::AttachToStream(CStream &s)
{
    RAD_RETURN_ON_ERROR(nodes.AttachToStream(s));
    return 0;
}

}

#include "engine/libs/io/serialize.h"
namespace NRadEngine {
int CBoxTree::SNode::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, box, RAD_SYM("box")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, childa, RAD_SYM("childa")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, childb, RAD_SYM("childb")));
    return 0;
}

int CBoxTree::Serialize(CSerializer &serializer) {
    CSerializerEnableBulk bulk(serializer, 1);
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, nodes, RAD_SYM("nodes")));
    return 0;
}
}
