#include "engine/libs/dyndata/cdynitemblock.h"
#include "engine/libs/dyndata/cdyndata.h"
namespace NRadEngine {
void CDynItemBlock::Initialize(char *blockaddress) {
    RAD_ASSERT(blockaddress == 0 || (char *)this < blockaddress);
    end = blockaddress;
    if (!blockaddress)
        return;
    SEndMarker &marker = *(SEndMarker *)blockaddress;
    marker.count = 0;
    __int64 blockoffset = blockaddress - (char *)this;
    RAD_ASSERT(blockoffset >= 0 && blockoffset <= 0xffff);
    marker.blockoffset = (unsigned short)blockoffset;
    CDynData *active = CDynData::Active();
    if (active)
        active->RegisterOffset(&end);
}
const CDynTypeName *CDynItemBlock::ItemType(unsigned __int64 index) const {
    SItemHeader *header = Header(index);
    if (!header)
        return 0;
    return (const CDynTypeName *)header->type.Pointer();
}
}
