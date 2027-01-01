#include "physics/cphid.h"
#include "physics/cphsystem.h"
#include "physics/cphzone.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CPhItem::type_ = RAD_SYM("physics|cphitem");
}
namespace NRadEngine {
void CPhTarget::ValidateTag() const {}

}

namespace NRadEngine {
CPhZone *CPhTarget::ResolveZone() const { return HasTarget() ? Resolve<CPhZone>(CPhSystem::CurrentSystem().Zones()) : 0; }
}

namespace NRadEngine {
CPhRegionEvent *CPhTarget::ResolveRegionEvent() const {
    return HasTarget() ? Resolve(TargetZone().RegionEvents()) : 0;
}
}
namespace NRadEngine {

}
namespace NRadEngine {

}
namespace NRadEngine {

}
namespace NRadEngine {

}
namespace NRadEngine {

}
namespace NRadEngine {

}
namespace NRadEngine {

}
namespace NRadEngine {

}
namespace NRadEngine {

}
namespace NRadEngine {

}

namespace NRadEngine {
CPhConstraintEvent *CPhTarget::ResolveConstraintEvent() const {
    return HasTarget() ? Resolve(TargetZone().ConstraintEvents()) : 0;
}
}

namespace NRadEngine {
CPhBody *CPhTarget::ResolveBody() const {
    return HasTarget() ? Resolve(TargetZone().Bodies()) : 0;
}
}

namespace NRadEngine {
CPhCompound *CPhTarget::ResolveCompound() const {
    return HasTarget() ? Resolve(TargetZone().Compounds()) : 0;
}
}

namespace NRadEngine {
CPhForceField *CPhTarget::ResolveForceField() const {
    return HasTarget() ? Resolve(TargetZone().ForceFields()) : 0;
}
}

namespace NRadEngine {
CPhScript *CPhTarget::ResolveScript() const {
    return HasTarget() ? Resolve(TargetZone().Scripts()) : 0;
}
}

namespace NRadEngine {
CPhSkeleton *CPhTarget::ResolveSkeleton() const {
    return HasTarget() ? Resolve(TargetZone().Skeletons()) : 0;
}
}

namespace NRadEngine {
CPhPinConstraint *CPhTarget::ResolvePinConstraint() const {
    return HasTarget() ? Resolve(TargetZone().PinConstraints()) : 0;
}
}

namespace NRadEngine {
CPhDistanceConstraints *CPhTarget::ResolveDistanceConstraints() const { return HasTarget() ? Resolve(TargetZone().DistanceConstraintsTable()) : 0; }
}

namespace NRadEngine {
CPhShapeConstraints *CPhTarget::ResolveShapeConstraints() const { return HasTarget() ? Resolve(TargetZone().ShapeConstraintsTable()) : 0; }
}

namespace NRadEngine {
CPhPressureConstraints *CPhTarget::ResolvePressureConstraints() const { return HasTarget() ? Resolve(TargetZone().PressureConstraintsTable()) : 0; }
}

namespace NRadEngine {
CPhInternalConstraints *CPhTarget::ResolveInternalConstraints() const {
    if (CPhInternalConstraints *c = ResolveDistanceConstraints())
        return c;
    if (CPhInternalConstraints *c = ResolveShapeConstraints())
        return c;
    return ResolvePressureConstraints();
}
}

namespace NRadEngine {
CPhContact *CPhTarget::ResolveContact() const {
    return HasTarget() ? Resolve(TargetZone().ContactsTable()) : 0;
}
}
namespace NRadEngine {
CPhItem *CPhTarget::ResolveItem() const {
    if (type == CPhZone::Type_())
        return ResolveZone();
    if (type == CPhBody::Type_())
        return ResolveBody();
    if (type == CPhCompound::Type_())
        return ResolveCompound();
    if (type == CPhForceField::Type_())
        return ResolveForceField();
    if (type == CPhScript::Type_())
        return ResolveScript();
    if (type == CPhRegionEvent::Type_())
        return ResolveRegionEvent();
    if (type == CPhConstraintEvent::Type_())
        return ResolveConstraintEvent();
    if (type == CPhSkeleton::Type_())
        return ResolveSkeleton();
    if (type == CPhPinConstraint::Type_())
        return ResolvePinConstraint();
    if (type == CPhContact::Type_())
        return ResolveContact();
    return ResolveInternalConstraints();
}
}

namespace NRadEngine {
CPhZone &CPhTarget::TargetZone() const { return CPhSystem::CurrentSystem().Zone(zone); }
}

namespace NRadEngine {
unsigned int CPhItem::Active() const {
    if (!Alive() || !LocallyActive())
        return 0;
    if (controller.HasTarget()) {
        CPhItem *c = controller.ResolveItem();
        if (!c || !c->Active())
            return 0;
    }
    return 1;
}
}

namespace NRadEngine {
void CPhItem::SetLocallyActive(unsigned int s) { status.SetTo(1, s); }
}
