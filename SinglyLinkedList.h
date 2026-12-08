#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H
// ============================================================
//  SinglyLinkedList.h - Customer records (Singly Linked List)
//  insertion, deletion, searching, traversal
// ============================================================
#include "Models.h"
#include "Utils.h"

class CustomerList {
public:
    struct Node {
        Customer data;
        Node* next;
        explicit Node(const Customer& c) : data(c), next(nullptr) {}
    };
private:
    Node* head;
    Node* tail;      // tail pointer makes insertion at the end O(1)
    int count;
public:
    CustomerList() : head(nullptr), tail(nullptr), count(0) {}
    ~CustomerList() { clear(); }
    CustomerList(const CustomerList&) = delete;
    CustomerList& operator=(const CustomerList&) = delete;

    void clear() {
        while (head) { Node* t = head; head = head->next; delete t; }
        tail = nullptr; count = 0;
    }

    // Insertion at the end - returns pointer to the stored record
    Customer* insertEnd(const Customer& c) {
        Node* n = new Node(c);
        if (!tail) head = tail = n;
        else { tail->next = n; tail = n; }
        ++count;
        return &n->data;
    }

    // Deletion by ID
    bool remove(int id) {
        Node* prev = nullptr;
        Node* cur = head;
        while (cur && cur->data.id != id) { prev = cur; cur = cur->next; }
        if (!cur) return false;
        if (prev) prev->next = cur->next; else head = cur->next;
        if (cur == tail) tail = prev;
        delete cur;
        --count;
        return true;
    }

    // Linear search by ID
    Customer* searchById(int id) {
        for (Node* c = head; c; c = c->next) if (c->data.id == id) return &c->data;
        return nullptr;
    }

    // Linear search by name (case-insensitive exact match)
    Customer* searchByName(const std::string& name) {
        std::string key = toLower(name);
        for (Node* c = head; c; c = c->next) if (toLower(c->data.name) == key) return &c->data;
        return nullptr;
    }

    // Traversal
    void display() const {
        if (!head) { std::cout << "  (no customers)\n"; return; }
        printCustomerHeader();
        for (Node* c = head; c; c = c->next) printCustomer(c->data);
        std::cout << "Total: " << count << " customer(s)\n";
    }

    // Copy the list to a dynamic array (used for sorting + binary search)
    int toArray(Customer*& arr) const {
        arr = count > 0 ? new Customer[count] : nullptr;
        int i = 0;
        for (Node* c = head; c; c = c->next) arr[i++] = c->data;
        return count;
    }

    int size() const { return count; }
};
#endif
