#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H
// ============================================================
//  DoublyLinkedList.h - Reservation history (Doubly Linked List)
//  forward + backward traversal
// ============================================================
#include "Models.h"

class ReservationList {
public:
    struct Node {
        Reservation data;
        Node* prev;
        Node* next;
        explicit Node(const Reservation& r) : data(r), prev(nullptr), next(nullptr) {}
    };
private:
    Node* head;
    Node* tail;
    int count;
public:
    ReservationList() : head(nullptr), tail(nullptr), count(0) {}
    ~ReservationList() {
        while (head) { Node* t = head; head = head->next; delete t; }
    }
    ReservationList(const ReservationList&) = delete;
    ReservationList& operator=(const ReservationList&) = delete;

    Reservation* addEnd(const Reservation& r) {
        Node* n = new Node(r);
        if (!tail) head = tail = n;
        else { tail->next = n; n->prev = tail; tail = n; }
        ++count;
        return &n->data;
    }

    Reservation* findById(int id) {
        for (Node* c = head; c; c = c->next) if (c->data.resId == id) return &c->data;
        return nullptr;
    }

    bool removeById(int id) {
        for (Node* c = head; c; c = c->next) {
            if (c->data.resId == id) {
                if (c->prev) c->prev->next = c->next; else head = c->next;
                if (c->next) c->next->prev = c->prev; else tail = c->prev;
                delete c; --count;
                return true;
            }
        }
        return false;
    }

    bool hasActiveReservation(int customerId) const {
        for (Node* c = head; c; c = c->next)
            if (c->data.customerId == customerId &&
                (c->data.status == RES_BOOKED || c->data.status == RES_CHECKED_IN)) return true;
        return false;
    }

    int countByStatus(ResStatus s) const {
        int n = 0;
        for (Node* c = head; c; c = c->next) if (c->data.status == s) ++n;
        return n;
    }

    // Forward traversal: oldest -> newest
    template <class F> void forEachForward(F f) const {
        for (Node* c = head; c; c = c->next) f(c->data);
    }
    // Backward traversal: newest -> oldest
    template <class F> void forEachBackward(F f) const {
        for (Node* c = tail; c; c = c->prev) f(c->data);
    }

    int size() const { return count; }
};
#endif
