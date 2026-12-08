#ifndef STACK_H
#define STACK_H
// ============================================================
//  Stack.h - Recent booking operations / Undo  (push, pop, peek)
// ============================================================
#include "Models.h"

class OperationStack {
private:
    struct Node {
        Operation data;
        Node* next;
        Node(const Operation& o, Node* n) : data(o), next(n) {}
    };
    Node* topNode;
    int count;
public:
    OperationStack() : topNode(nullptr), count(0) {}
    ~OperationStack() { while (topNode) { Node* t = topNode; topNode = topNode->next; delete t; } }
    OperationStack(const OperationStack&) = delete;
    OperationStack& operator=(const OperationStack&) = delete;

    void push(const Operation& o) { topNode = new Node(o, topNode); ++count; }

    bool pop(Operation& out) {
        if (!topNode) return false;               // empty-stack protection
        Node* t = topNode;
        out = t->data;
        topNode = topNode->next;
        delete t; --count;
        return true;
    }

    bool peek(Operation& out) const {
        if (!topNode) return false;
        out = topNode->data;
        return true;
    }

    bool isEmpty() const { return topNode == nullptr; }
    int size() const { return count; }

    // most recent first
    template <class F> void forEach(F f) const {
        for (Node* c = topNode; c; c = c->next) f(c->data);
    }
};
#endif
