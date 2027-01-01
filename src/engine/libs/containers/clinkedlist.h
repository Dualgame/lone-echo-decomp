#pragma once

#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {

template <class T> class CLinkedList;

template <class T> class CLinkedNode {
public:
    T *previous;
    T *next;
    CLinkedList<T> *root;
protected:
    void Reset_() {
        next = 0;
        previous = 0;
        root = 0;
    }
public:
    CLinkedNode() : previous(0), next(0), root(0) {}
    CLinkedNode(const CLinkedNode &) { Reset_(); }
    virtual ~CLinkedNode() { Remove(); }
    CLinkedNode &operator=(const CLinkedNode &) { Reset_(); return *this; }
    T *Previous() const { return previous; }
    T *Next() const { return next; }
    void Remove() {
        if (!root) {
            RAD_ASSERT(next == 0 && previous == 0);
            return;
        }
        if (!previous) {
            if (!next) {
                RAD_ASSERT(root->Head() == this && root->Tail() == this);
                root->SetHead_(0);
                root->SetTail_(0);
            } else {
                RAD_ASSERT(root->Head() == this && next->root == root);
                root->SetHead_(next);
                next->previous = 0;
            }
        } else if (!next) {
            RAD_ASSERT(root->Tail() == this && previous->root == root);
            root->SetTail_(previous);
            previous->next = 0;
        } else {
            RAD_ASSERT(previous->root == root && next->root == root);
            previous->next = next;
            next->previous = previous;
        }
        Reset_();
    }
    void SetNext_(T *node) { next = node; }
    void SetPrevious_(T *node) { previous = node; }
    void SetRoot_(void *list) { root = static_cast<CLinkedList<T> *>(list); }
};

template <class T> class CLinkedList {
public:
    T *head;
    T *tail;
    CLinkedList() : head(0), tail(0) {}
    virtual ~CLinkedList() { RAD_ASSERT(Head() == 0);}
    T *Head() const { return head; }
    T *Tail() const { return tail; }
    unsigned int Count() const;
    void Insert(T *node) {
        RAD_ASSERT(node != 0);
        node->Remove();
        node->SetRoot_(this);
        if (head)
            head->SetPrevious_(node);
        node->SetNext_(head);
        head = node;
        if (!tail)
            tail = node;
    }
    void InsertAtEnd(T *node) {
        RAD_ASSERT(node != 0);
        node->Remove();
        node->SetRoot_(this);
        if (tail)
            tail->SetNext_(node);
        node->SetPrevious_(tail);
        tail = node;
        if (!head)
            head = node;
    }
    void InsertBefore(T *node, T *next) {
        RAD_ASSERT(node != 0);
        RAD_ASSERT(next && next->Root() == vpointer(this));
        RAD_ASSERT(node != next);
        node->Remove();
        node->SetRoot_(this);
        T *previous = next->Previous();
        if (previous)
            previous->SetNext_(node);
        else
            head = node;
        node->SetNext_(next);
        node->SetPrevious_(previous);
        next->SetPrevious_(node);
    }
protected:
    friend class CLinkedNode<T>;
    void SetHead_(T *node) { head = node; }
    void SetTail_(T *node) { tail = node; }
};

}

namespace NRadEngine {
template <class T> unsigned int CLinkedList<T>::Count() const {
    unsigned int count = 0;
    const T *node = Head();
    while (node) {
        node = static_cast<const T *>(node->Next());
        ++count;
    }
    return count;
}
}
