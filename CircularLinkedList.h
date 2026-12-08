#ifndef CIRCULAR_LINKED_LIST_H
#define CIRCULAR_LINKED_LIST_H
// ============================================================
//  CircularLinkedList.h - Housekeeping staff rotation
//  (Circular Linked List: after the last staff member comes the first)
// ============================================================
#include <iostream>
#include <string>
#include <iomanip>

class HousekeepingRing {
private:
    struct Node {
        std::string name;
        int tasks;
        Node* next;
        explicit Node(const std::string& n) : name(n), tasks(0), next(nullptr) {}
    };
    Node* current;   // staff member who gets the NEXT cleaning task
    int count;
public:
    HousekeepingRing() : current(nullptr), count(0) {}
    ~HousekeepingRing() {
        if (!current) return;
        Node* c = current->next;
        while (c != current) { Node* t = c; c = c->next; delete t; }
        delete current;
    }
    HousekeepingRing(const HousekeepingRing&) = delete;
    HousekeepingRing& operator=(const HousekeepingRing&) = delete;

    // add a staff member at the end of the ring (just before 'current')
    void addStaff(const std::string& name) {
        Node* n = new Node(name);
        if (!current) { n->next = n; current = n; }
        else {
            Node* last = current;
            while (last->next != current) last = last->next;
            last->next = n;
            n->next = current;
        }
        ++count;
    }

    bool removeStaff(const std::string& name) {
        if (!current) return false;
        Node* prev = current;
        while (prev->next != current) prev = prev->next;
        Node* cur = current;
        do {
            if (cur->name == name) {
                if (count == 1) { delete cur; current = nullptr; }
                else {
                    prev->next = cur->next;
                    if (cur == current) current = cur->next;
                    delete cur;
                }
                --count;
                return true;
            }
            prev = cur; cur = cur->next;
        } while (cur != current);
        return false;
    }

    // Give the next task to the next person, then move on circularly
    bool assignNext(std::string& who) {
        if (!current) return false;
        who = current->name;
        current->tasks++;
        current = current->next;
        return true;
    }

    // One full circular lap
    void display() const {
        if (!current) { std::cout << "  (no housekeeping staff)\n"; return; }
        std::cout << std::left << std::setw(6) << "#" << std::setw(16) << "Name" << std::setw(8) << "Tasks" << "\n"
                  << std::string(40, '-') << "\n";
        Node* c = current; int i = 1;
        do {
            std::cout << std::left << std::setw(6) << i++ << std::setw(16) << c->name << std::setw(8) << c->tasks
                      << (c == current ? "<-- next task" : "") << "\n";
            c = c->next;
        } while (c != current);
        std::cout << "(after the last member the rotation returns to the first)\n";
    }

    int size() const { return count; }
};
#endif
