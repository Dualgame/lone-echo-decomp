#include "engine/libs/simulation/sbvhtreedata.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cstream.h"
#include "engine/libs/io/serialize.h"

namespace NRadEngine {
int SBVHTreeData::AttachToStream(CStream &stream) {
    RAD_RETURN_ON_ERROR(triangles.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(nodes.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(stream.Read(1, &root));
    RAD_RETURN_ON_ERROR(stream.SetPos(CStream::eFromCurrent, sizeof(_pad0) + sizeof(_pad1) + sizeof(_pad2)));
    return 0;
}
}

namespace NRadEngine {
void SBVHTreeData::Reset() {
    nodes.Detach();
    triangles.Detach();
}
}

namespace NRadEngine {
int Serialize(CSerializer &serializer, SBVHTreeData &bvh) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, bvh.triangles, RAD_SYM("triangles")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, bvh.nodes, RAD_SYM("nodes")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, bvh.root, RAD_SYM("root")));
    RAD_RETURN_ON_ERROR(SerializePad(serializer, bvh._pad0, "bvh._pad0", __FILE__, __LINE__));
    RAD_RETURN_ON_ERROR(SerializePad(serializer, bvh._pad1, "bvh._pad1", __FILE__, __LINE__));
    RAD_RETURN_ON_ERROR(SerializePad(serializer, bvh._pad2, "bvh._pad2", __FILE__, __LINE__));
    return 0;
}
}
