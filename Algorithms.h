#ifndef ALGORITHMS_H
#define ALGORITHMS_H
// ============================================================
//  Algorithms.h - sorting and searching on dynamic arrays
//  Linear search, Binary search, Insertion sort, Selection sort
// ============================================================
#include "Models.h"
#include "Utils.h"

// ---- Insertion sort (customers by name or by ID) ----
inline void insertionSortCustomersByName(Customer* a, int n) {
    for (int i = 1; i < n; ++i) {
        Customer key = a[i];
        int j = i - 1;
        while (j >= 0 && toLower(a[j].name) > toLower(key.name)) { a[j + 1] = a[j]; --j; }
        a[j + 1] = key;
    }
}
inline void insertionSortCustomersById(Customer* a, int n) {
    for (int i = 1; i < n; ++i) {
        Customer key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j].id > key.id) { a[j + 1] = a[j]; --j; }
        a[j + 1] = key;
    }
}

// ---- Selection sort (rooms by price, ties by room number) ----
inline void selectionSortRoomsByPrice(Room* a, int n) {
    for (int i = 0; i < n - 1; ++i) {
        int m = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j].price < a[m].price || (a[j].price == a[m].price && a[j].number < a[m].number)) m = j;
        if (m != i) { Room t = a[i]; a[i] = a[m]; a[m] = t; }
    }
}

// ---- Linear search (steps = number of comparisons) ----
inline int linearSearchRoomByNumber(const Room* a, int n, int number, int& steps) {
    steps = 0;
    for (int i = 0; i < n; ++i) { ++steps; if (a[i].number == number) return i; }
    return -1;
}

// ---- Binary search (array MUST be sorted) ----
inline int binarySearchRoomByNumber(const Room* a, int n, int number, int& steps) {
    int lo = 0, hi = n - 1; steps = 0;
    while (lo <= hi) {
        ++steps;
        int mid = lo + (hi - lo) / 2;
        if (a[mid].number == number) return mid;
        if (a[mid].number < number) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}
inline int binarySearchCustomerById(const Customer* a, int n, int id, int& steps) {
    int lo = 0, hi = n - 1; steps = 0;
    while (lo <= hi) {
        ++steps;
        int mid = lo + (hi - lo) / 2;
        if (a[mid].id == id) return mid;
        if (a[mid].id < id) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}
#endif
