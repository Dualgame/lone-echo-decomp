#include "scene/cnode.h"
#include "engine/libs/numerics/srbftypes.h"
#include "presence/cpresence.h"
#include "essentials/callocator.h"
#include "essentials/callocatorselect.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "audio/symbols/csoundsymbol.h"
#include "engine/libs/gs/cgresourcetracker.h"

namespace NRadEngine {
void CNode::RemoveAll()
{
    while (children.Head())
    {
        if (children.Head()->status.True(4))
            children.Head()->LinkToParent(0);
        else
        {
            CAllocatorSelect sel(&children.Head()->Allocator());
            CAllocator *old = CMemoryContext::CurrentPtr();
            CMemoryContext::SetCurrent(CMemoryContext::CurrentPtr());
            CMemoryContext::CurrentPtr()->Free(CMemory::Destruct(children.Head()));
            CMemoryContext::SetCurrent(old);
        }
    }
}
}

namespace NRadEngine {
void CNode::UnlinkChild(CNode *child) {
    if (!child)
        return;
    child->Remove();
}
}

namespace NRadEngine {
void CNode::LinkChild(CNode *node)
{
    if (!node)
        return;
    CLinkedList<CNode> *list = &children;
    node->Remove();
    node->root = (CLinkedList<CPresence> *)list;
    if (list->tail)
        list->tail->next = node;
    node->previous = list->tail;
    list->tail = node;
    if (!list->head)
        list->head = node;
}
}

namespace NRadEngine {
void CNode::UpdateParameter(CSymbol64 name, CSoundSymbol sname, float value) {
    CNode *iterator = children.Head();
    while (iterator) {
        CNode *iternext = static_cast<CNode *>(iterator->Next());
        if (iterator->Visible())
            iterator->UpdateParameter(name, sname, value);
        iterator = iternext;
    }
}
}

namespace NRadEngine {
void CNode::SetCurrentLevel(CSymbol64 level) {
    for (CNode *child = children.Head(); child; child = (CNode *)child->Next())
        child->SetCurrentLevel(level);
}
}

namespace NRadEngine {
void NRadEngine::CNode::LinkToParent(NRadEngine::CNode *into)
{
    if (parent == into)
        return;

    CNode *pprev = parent;
    parent = into;
    if (pprev)
        pprev->UnlinkChild(this);
    if (parent)
        parent->LinkChild(this);
}
}

namespace NRadEngine {
CNode::CNode(const CPresenceTaggedInit &init) : CPresenceTagged(init), status(0), padding(0) {
    status.SetTo(1, 1);
    status.SetTo(2, 1);
    parent = 0;
    framenum = 0;
}
}

namespace NRadEngine {
CNode::~CNode() {
    RemoveAll();
    LinkToParent(0);
}
}

namespace NRadEngine {
void CNode::Condemn() {
    LinkToParent(0);
    CPresence::Condemn();
}
}

namespace NRadEngine {
unsigned int CNode::ftag;
}
