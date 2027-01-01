#include "gs/cgscenesetsdata.h"
#include "essentials/cstream.h"
#include "error/errormacros.h"

namespace NRadEngine {
void CGSceneSetsData::Reset()
{
    sets.Reset();
    setnames.Reset();
    groups.Reset();
    groupnames.Reset();
}
}

namespace NRadEngine {
int CGSceneSetsData::AttachToStream(CStream &stream)
{
    RAD_RETURN_ON_ERROR(sets.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(setnames.AttachToStream(stream));
    RAD_RETURN_ON_ERROR(groups.AttachToStream(stream));
    return groupnames.AttachToStream(stream);
}
}

#include "engine/libs/io/serialize.h"
namespace NRadEngine {
int SSceneSetMaskData::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItemArray(serializer, 4, data, RAD_SYM("data")));
    return 0;
}

int SSceneSetMask::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, mask, RAD_SYM("mask")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, mincount, RAD_SYM("mincount")));
    return 0;
}

int CGSceneSetsData::SGroup::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, start, RAD_SYM("start")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, count, RAD_SYM("count")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, mask, RAD_SYM("mask")));
    return 0;
}

int CGSceneSetsData::SSet::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, group, RAD_SYM("group")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, flags, RAD_SYM("flags")));
    return 0;
}

int CGSceneSetsData::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, sets, RAD_SYM("sets")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, setnames, RAD_SYM("setnames")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, groups, RAD_SYM("groups")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, groupnames, RAD_SYM("groupnames")));
    return 0;
}
}
