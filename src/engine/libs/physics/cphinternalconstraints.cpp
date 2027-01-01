#include "engine/libs/physics/cphinternalconstraints.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CPhInternalConstraints::type_ = RAD_SYM("physics|cphinternalconstraints");
}

namespace NRadEngine {
void CPhInternalConstraints::UpdateTransientData() const { const_cast<CPhInternalConstraints *>(this)->b = Body().ResolveBody(); }
}

namespace NRadEngine {
CPhInternalConstraints::CPhInternalConstraints(CSymbol64 type) : CPhItem(type), k(1.0f), b(nullptr) {}
}

namespace NRadEngine {
void CPhInternalConstraints::Setup(const CPhTarget &body) {
    SetController(body);
    UpdateTransientData();
}
}

namespace NRadEngine {
void CPhInternalConstraints::Destruct_() {
    SetController(CPhTarget(kEmptySymbol, CPhId(), CPhId(), 0));
    CPhItem::Destruct_();
}
}
