#ifndef QUEUE_H
#define QUEUE_H
// ============================================================
//  Queue.h - Waiting list for rooms (FIFO)  enqueue, dequeue, display
// ============================================================
#include "Models.h"

class WaitingQueue {
private:
    struct Node {
        WaitingRequest data;
        Node* next;
        explicit Node(const WaitingRequest& w) : data(w), next(nullptr) {}
    };
    Node* front;
    Node* rear;
    int count;
public:
    WaitingQueue() : front(nullptr), rear(nullptr), count(0) {}
    ~WaitingQueue() { while (front) { Node* t = front; front = front->next; delete t; } }
    WaitingQueue(const WaitingQueue&) = delete;
    WaitingQueue& operator=(const WaitingQueue&) = delete;

    void enqueue(const WaitingRequest& w) {
        Node* n = new Node(w);
        if (!rear) front = rear = n;
        else { rear->next = n; rear = n; }
        ++count;
    }

    bool dequeue(WaitingRequest& out) {
        if (!front) return false;                 // empty-queue protection
        Node* t = front;
        out = t->data;
        front = front->next;
        if (!front) rear = nullptr;
        delete t; --count;
        return true;
    }

    bool peek(WaitingRequest& out) const {
        if (!front) return false;
        out = front->data;
        return true;
    }

    // First (oldest) request that wants this room type - keeps FIFO order per type
    bool dequeueFirstMatching(const std::string& type, WaitingRequest& out) {
        Node* prev = nullptr; Node* cur = front;
        while (cur && cur->data.roomType != type) { prev = cur; cur = cur->next; }
        if (!cur) return false;
        out = cur->data;
        if (prev) prev->next = cur->next; else front = cur->next;
        if (cur == rear) rear = prev;
        delete cur; --count;
        return true;
    }

    // Remove the first request of a given customer (cancel waiting)
    bool removeCustomer(int customerId) {
        Node* prev = nullptr; Node* cur = front;
        while (cur && cur->data.customerId != customerId) { prev = cur; cur = cur->next; }
        if (!cur) return false;
        if (prev) prev->next = cur->next; else front = cur->next;
        if (cur == rear) rear = prev;
        delete cur; --count;
        return true;
    }

    bool contains(int customerId, const std::string& type) const {
        for (Node* c = front; c; c = c->next)
            if (c->data.customerId == customerId && c->data.roomType == type) return true;
        return false;
    }

    bool isEmpty() const { return front == nullptr; }
    int size() const { return count; }

    template <class F> void forEach(F f) const {
        for (Node* c = front; c; c = c->next) f(c->data);
    }
};
#endif
