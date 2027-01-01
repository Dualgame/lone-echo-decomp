#include "types.h"
#include "essentials/callocator.h"
#include "engine/libs/essentials/inspect.h"

namespace NRadEngine {

void CAllocator::LinkChildToParent(CAllocator *child, CAllocator *parent)
{
    if (parent != nullptr && child != nullptr) {
        if (child->parent != nullptr) {
            UnlinkChildFromParent(child, child->parent);
        }
        child->parent = parent;

        if (parent->child == nullptr) {
            parent->child = child;
        } else {
            CAllocator *sib = parent->child;
            while (sib->sibling != nullptr) {
                sib = sib->sibling;
            }
            sib->sibling = child;
        }
    }
}

void CAllocator::UnlinkChildFromParent(CAllocator *child, CAllocator *parent)
{
    if (child != nullptr && parent != nullptr) {
        if (parent->child == child) {
            parent->child = child->sibling;
        } else if (parent->child != nullptr) {
            CAllocator *prev = parent->child;
            CAllocator *curr = prev->sibling;
            while (curr != child) {
                prev = curr;
                if (curr == nullptr) {
                    return;
                }
                curr = curr->sibling;
            }
            prev->sibling = curr->sibling;
            child->parent = nullptr;
            child->sibling = nullptr;
        }
    }
}

CAllocator::CAllocator() : label(nullptr), parent(nullptr), child(nullptr), sibling(nullptr), flags(0)
{
    flags.Set(eThreadSafe);
}

CAllocator::~CAllocator()
{
}

void CAllocator::Initialize(CAllocator *parent_, const char *label_)
{
    label = label_;
    LinkChildToParent(this, parent_);
}

void CAllocator::Shutdown()
{
    label = nullptr;
    if (parent != nullptr) {
        UnlinkChildFromParent(this, parent);
    }

    parent = nullptr;
    child = nullptr;
    sibling = nullptr;
    flags.Set(eThreadSafe);
}

unsigned __int64 CAllocator::AllocationSize(const void *memory) const
{
    (void)memory;
    return 0;
}

}

namespace NRadEngine {
unsigned int CAllocator::MemIsInAllocator(const void *, unsigned __int64) const { return 0; }
unsigned int CAllocator::IsElephantAllocator() const { return 0; }
}
