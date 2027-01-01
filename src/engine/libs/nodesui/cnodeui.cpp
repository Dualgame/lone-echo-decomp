#include "nodesui/cnodeui.h"
#include "engine/libs/numerics/srbftypes.h"
#include "numerics/ccolortransform.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/threading/cthreaddata.h"

namespace NRadEngine {
void CNodeUI::LinkChild(CNode* child) {
    CNode::LinkChild(child);
    status.Set(0x100);
}
}

namespace NRadEngine {
void CNodeUI::SortChildren() {
    if (status.False(0x100))
        return;
    unsigned __int64 used = children.Count();
    if (!used)
        return;
    CThreadData<CStackAllocator, 0> stackalloc;
    CSimpleTable<SChild> sorttable;
    sorttable.AllocTemp(*stackalloc.Instance(), used);
    sorttable.SetUsed(used);
    CNode *child = children.Head();
    unsigned __int64 i = 0;
    while (child) {
        sorttable[i].child = child;
        if (child->IsType<CNodeUI>())
            sorttable[i].priority = static_cast<CNodeUI *>(child)->Priority();
        else
            sorttable[i].priority = 0;
        child = static_cast<CNode *>(child->Next());
        ++i;
    }
    sorttable.Sort();
    for (i = 0; i < used; ++i)
        children.InsertAtEnd(sorttable[i].child);
    sorttable.FreeTemp(*stackalloc.Instance());
    status.Clear(0x100);
}
}

namespace NRadEngine {
void CNodeUI::LinkToParent(CNode *parent) {
    CNode3D::LinkToParent(parent);
    UpdateAvailableSize();
}
}

namespace NRadEngine {
void CNode::SetVisible(unsigned int s) {
    if (s != 0) {
        status.flags[0] |= 1;
        return;
    }
    status.flags[0] &= ~0x1u;
}
}

namespace NRadEngine {
void CNodeUI::SetVisible(unsigned int visible) { CNode::SetVisible(visible); }
}

namespace NRadEngine {
void CNodeUI::OnSimulationBefore(float dt) {
    for (CNode *child = children.Head(); child; child = static_cast<CNode *>(child->Next())) {
        if (!(child->Category() == CNodeUI::Category_()))
            break;
        if (child->Visible())
            static_cast<CNodeUI *>(child)->OnSimulationBefore(dt);
    }
}
}

namespace NRadEngine {
void CNodeUI::Render(const SRenderContext& context) {
    SortChildren();
    CColorTransformStack::Push();
    CColorTransformStack::ApplyTrans(&lcol);
    CColorTransformStack::Get(&scol);
    for (CNode* child = children.head; child;) {
        CNode* following = static_cast<CNode*>(child->next);
        if (child->status.flags[0] & 1) static_cast<CNodeUI*>(child)->Render(context);
        child = following;
    }
    CColorTransformStack::Pop();
}
}

namespace NRadEngine {
void CNodeUI::UpdateAvailableSize() {
    if (parent && parent->IsType<CNodeUI>()) {
        CNodeUI *uip = static_cast<CNodeUI *>(parent);
        availsize.x = CMath::Min(uip->availsize.x, uip->maxsize.x);
        availsize.y = CMath::Min(uip->availsize.y, uip->maxsize.y);
    } else {
        availsize = C2Vector(HUGE_VALF);
    }
    UpdateChildrenAvailableSizes();
}
}

namespace NRadEngine {
void CNodeUI::UpdateChildrenAvailableSizes()
{
    C2Vector limit(0.0f);
    limit.x = CMath::Min(availsize.x, maxsize.x);
    limit.y = CMath::Min(availsize.y, maxsize.y);
    for (CPresence *iter = children.Head(); iter; iter = iter->Next()) {
        if (iter->IsType<CNodeUI>()) {
            CNodeUI *child = prcast_<CNodeUI>(iter);
            child->availsize = limit;
            child->UpdateChildrenAvailableSizes();
        }
    }
}
}

namespace NRadEngine {
CNodeUI::CNodeUI(const CPresenceTaggedInit &init) : CNode3D(init), availsize(HUGE_VALF), maxsize(HUGE_VALF), cursize(0.0f), priority(0) {
}
}

namespace NRadEngine {
void CNodeUI::SetPriority(__int64 p)
{
    if (priority == p)
        return;
    priority = p;
    if (parent && parent->IsType<CNodeUI>())
        parent->status.Set(0x100);
}
}
