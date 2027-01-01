#include "presence/cpresencetagged.h"
#include "presence/cpresencereg.h"
#include "environment/cenvdata.h"
namespace NRadEngine {
CPresenceTagged::CPresenceTagged(const CPresenceTaggedInit &init) : CPresence(init) {
    CEnvData<CPresenceReg, 0>::Instance_().AssociateTag(this);
}
}

namespace NRadEngine {
CPresenceTagged::~CPresenceTagged()
{
    if (tag != 0xffffffff) {
        CEnvData<CPresenceReg, 0>::Instance_().ReleaseTag(tag, this);
    }
    btag = 0xffffffff;
    tag = 0xffffffff;
}
}
