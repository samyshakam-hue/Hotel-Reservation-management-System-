#ifndef HASH_TABLE_H
#define HASH_TABLE_H
// ============================================================
//  HashTable.h - Customer ID lookup
//  Hash function: key % capacity
//  Collision resolution: SEPARATE CHAINING (linked list per bucket)
//  Automatic rehash when average chain length > 2
// ============================================================
#include "Models.h"

class HashTable {
private:
    struct Node {
        int key;
        Customer* value;     // points to the record stored in the singly linked list
        Node* next;
        Node(int k, Customer* v, Node* n) : key(k), value(v), next(n) {}
    };
    Node** buckets;
    int capacity;
    int count;
    int collisions;

    static int hashFn(int key, int cap) { return key % cap; }

    void rehash() {
        int newCap = capacity * 2 + 1;
        Node** nb = new Node*[newCap];
        for (int i = 0; i < newCap; ++i) nb[i] = nullptr;
        for (int i = 0; i < capacity; ++i) {
            Node* c = buckets[i];
            while (c) {
                Node* nx = c->next;
                int idx = hashFn(c->key, newCap);
                c->next = nb[idx]; nb[idx] = c;
                c = nx;
            }
        }
        delete[] buckets;
        buckets = nb; capacity = newCap;
    }
public:
    explicit HashTable(int cap = 11) : capacity(cap), count(0), collisions(0) {
        buckets = new Node*[capacity];
        for (int i = 0; i < capacity; ++i) buckets[i] = nullptr;
    }
    ~HashTable() {
        for (int i = 0; i < capacity; ++i) {
            Node* c = buckets[i];
            while (c) { Node* t = c; c = c->next; delete t; }
        }
        delete[] buckets;
    }
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    bool insert(int key, Customer* value) {
        if (find(key)) return false;
        if ((double)(count + 1) / capacity > 2.0) rehash();
        int idx = hashFn(key, capacity);
        if (buckets[idx]) ++collisions;              // collision: bucket already used
        buckets[idx] = new Node(key, value, buckets[idx]);
        ++count;
        return true;
    }

    Customer* find(int key) const {
        for (Node* c = buckets[hashFn(key, capacity)]; c; c = c->next)
            if (c->key == key) return c->value;
        return nullptr;
    }

    bool remove(int key) {
        int idx = hashFn(key, capacity);
        Node* prev = nullptr; Node* cur = buckets[idx];
        while (cur && cur->key != key) { prev = cur; cur = cur->next; }
        if (!cur) return false;
        if (prev) prev->next = cur->next; else buckets[idx] = cur->next;
        delete cur; --count;
        return true;
    }

    void display() const {
        std::cout << "Capacity=" << capacity << "  Items=" << count
                  << "  Load factor=" << std::fixed << std::setprecision(2) << (double)count / capacity
                  << "  Collisions so far=" << collisions << "\n";
        for (int i = 0; i < capacity; ++i) {
            std::cout << "[" << std::setw(2) << i << "]";
            for (Node* c = buckets[i]; c; c = c->next) std::cout << " -> " << c->key;
            std::cout << "\n";
        }
    }
    int size() const { return count; }
};
#endif
