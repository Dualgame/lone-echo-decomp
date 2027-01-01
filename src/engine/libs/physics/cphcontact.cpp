#include "engine/libs/essentials/csymbol64.h"
#include "containers/cflags.h"
#include "physics/cphbody.h"
namespace NRadEngine {
const CSymbol64 CPhContact::type_ = RAD_SYM("physics|cphcontact");
}

namespace NRadEngine {
void CPhContact::Initialize(const CPhBody &body0, const CPhBody &body1, unsigned int tag) {
    frametag = tag;
    next = 0xffff;
    flags = CFlagsT<unsigned short, 1>(3);
    impactdelay = 0;
    cur = prev = avg = SData();
    sum = 0.0f;
    if (body0.Id() < body1.Id()) {
        b[0] = body0.Target();
        b[1] = body1.Target();
    } else {
        b[1] = body0.Target();
        b[0] = body1.Target();
    }
}
}
