#include "nodes/ceventnode.h"
#include "engine/libs/physics/cphregionevent.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/cquaternion.h"

namespace NRadEngine {
void CEventNode::SetEvent(CPhTarget target)
{
    for (CNode *p = parent; p && !p->status.True(0x10); p = p->parent)
        p->status.Set(0x10);
    evt = target;
    status.Set(0x88);
}
}
namespace NRadEngine {
void CEventNode::LinkToParent(CNode *into) {
    CNode *oldparent = parent;
    CNode3D::LinkToParent(into);
    if (HasPhysics() || ChildHasPhysics()) {
        CNode *cur = oldparent;
        while (cur) {
            unsigned int clear = 1;
            for (const CNode *child = cur->Children().Head(); child; child = (const CNode *)child->Next()) {
                if (child->HasPhysics() || child->ChildHasPhysics()) {
                    clear = 0;
                    break;
                }
            }
            if (clear) {
                cur->SetChildHasPhysics(0);
                cur = cur->Parent();
            } else
                cur = 0;
        }
        for (cur = parent; cur; cur = cur->Parent()) {
            if (cur->ChildHasPhysics())
                break;
            cur->SetChildHasPhysics(1);
        }
    }
}
}

namespace NRadEngine {
void CEventNode::PushTransformToPhysics(const CTransfQ &xf, unsigned int force, unsigned int a3)
{
    force = force || status.True(0x80);
    if (force) {
        CPhRegionEvent *event = evt.ResolveRegionEvent();
        if (event) {
            event->SetOrientation((xf.R() * ToLocal().R()).Normalized(), 0);
            event->SetPosition(ToLocal().T() * xf, 0);
            event->ItemZone().MTLock();
            event->UpdateBounds();
            event->ItemZone().MTUnlock();
        }
        status.Clear(0x80);
    }
    CNode3D::PushTransformToPhysics(xf, force, a3);
}
}

namespace NRadEngine {
void CEventNode::PullTransformFromPhysics(const CTransfQ &xf)
{
    CPhRegionEvent *event = evt.ResolveRegionEvent();
    if (event && event->LocallyActive()) {
        CTransfQ localxf(ToLocal());
        localxf.SetS(1.0f);
        localxf.Append(xf.Inverse());
        event->SetOrientation(localxf.R().Normalized(), 0);
        event->SetPosition(localxf.T(), 0);
        event->ItemZone().MTLock();
        event->UpdateBounds();
        event->ItemZone().MTUnlock();
    }
    status.Clear(0x80);
    CNode3D::PullTransformFromPhysics(xf);
}
}
