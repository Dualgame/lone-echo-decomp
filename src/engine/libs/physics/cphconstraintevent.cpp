#include "engine/libs/physics/cphconstraintevent.h"
#include "engine/libs/gs/cgresourcetracker.h"

#include "engine/libs/physics/cphconstraintevent.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CPhConstraintEvent::type_ = RAD_SYM("physics|cphconstraintevent");
}
#include "physics/cphbody.h"

namespace NRadEngine {
void CPhConstraintEvent::Destruct_() {
    proc = 0;
    CPhEventBase::Destruct_();
}
}

namespace NRadEngine {
void CPhConstraintEvent::ExecuteEventResponse(const SPhConstraintEventRecord &record) {
    CPhBody *body = record.body.ResolveBody();
    if (proc && (name == kEmptySymbol || name == record.jointname) &&
        (remaining == 0xffffffff || (body && remaining == body->Constraints())))
        proc(record);
}
}
