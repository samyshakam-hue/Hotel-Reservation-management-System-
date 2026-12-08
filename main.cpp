// ============================================================
//  Hotel Reservation Management System  -  Group 8
//  Data Structures Lab Project (C++, menu driven)
//  Compile:  g++ -std=c++11 -Wall -o hotel main.cpp
// ============================================================
#include <iostream>
#include "HotelSystem.h"

static void customerMenu(HotelSystem& h) {
    while (true) {
        std::cout << "\n--- CUSTOMERS (Singly Linked List + Hash Table) ---\n"
                     " 1) Register customer\n 2) Update customer\n 3) Delete customer\n"
                     " 4) Display all customers\n 5) Search by ID (hash table)\n"
                     " 6) Search by name (linear search)\n 7) Search by ID (binary search)\n"
                     " 8) Display sorted customers (insertion sort)\n 0) Back\n";
        switch (readInt("Choice: ", 0, 8)) {
            case 1: h.registerCustomer(); break;
            case 2: h.updateCustomer(); break;
            case 3: h.deleteCustomer(); break;
            case 4: h.displayAllCustomers(); break;
            case 5: h.searchCustomerById(); break;
            case 6: h.searchCustomerByName(); break;
            case 7: h.searchCustomerBinary(); break;
            case 8: h.displayCustomersSorted(); break;
            case 0: return;
        }
    }
}

static void roomMenu(HotelSystem& h) {
    while (true) {
        std::cout << "\n--- ROOMS (AVL Tree) ---\n"
                     " 1) Add room\n 2) Delete room\n 3) Update room price\n"
                     " 4) Display all rooms (in-order)\n 5) Display available rooms\n"
                     " 6) Display rooms sorted by price (selection sort)\n"
                     " 7) Search room (AVL tree)\n 8) Compare linear vs binary search\n"
                     " 9) Show AVL tree structure\n 0) Back\n";
        switch (readInt("Choice: ", 0, 9)) {
            case 1: h.addRoom(); break;
            case 2: h.removeRoom(); break;
            case 3: h.updateRoomPrice(); break;
            case 4: h.displayAllRooms(); break;
            case 5: h.displayAvailableRooms(); break;
            case 6: h.displayRoomsByPrice(); break;
            case 7: h.searchRoomAVL(); break;
            case 8: h.searchRoomCompare(); break;
            case 9: h.showAVLStructure(); break;
            case 0: return;
        }
    }
}

static void reservationMenu(HotelSystem& h) {
    while (true) {
        std::cout << "\n--- RESERVATIONS (Doubly Linked List history) ---\n"
                     " 1) Reserve a room\n 2) Cancel reservation\n 3) Check-in\n 4) Check-out\n"
                     " 5) History - forward (oldest -> newest)\n 6) History - backward (newest -> oldest)\n"
                     " 7) A customer's reservation history\n 0) Back\n";
        switch (readInt("Choice: ", 0, 7)) {
            case 1: h.reserveRoom(); break;
            case 2: h.cancelReservation(); break;
            case 3: h.checkIn(); break;
            case 4: h.checkOut(); break;
            case 5: h.showHistoryForward(); break;
            case 6: h.showHistoryBackward(); break;
            case 7: h.showCustomerHistory(); break;
            case 0: return;
        }
    }
}

static void waitingMenu(HotelSystem& h) {
    while (true) {
        std::cout << "\n--- WAITING LIST (Queue) ---\n"
                     " 1) Display waiting list\n 2) Peek front request\n"
                     " 3) Serve front request (dequeue)\n 4) Remove a customer from the list\n 0) Back\n";
        switch (readInt("Choice: ", 0, 4)) {
            case 1: h.showWaitingList(); break;
            case 2: h.peekWaitingList(); break;
            case 3: h.serveFrontOfWaitingList(); break;
            case 4: h.removeFromWaitingList(); break;
            case 0: return;
        }
    }
}

static void undoMenu(HotelSystem& h) {
    while (true) {
        std::cout << "\n--- UNDO / RECENT OPERATIONS (Stack) ---\n"
                     " 1) Show recent operations (peek + list)\n 2) Undo last operation (pop)\n 0) Back\n";
        switch (readInt("Choice: ", 0, 2)) {
            case 1: h.showRecentOperations(); break;
            case 2: h.undoLast(); break;
            case 0: return;
        }
    }
}

static void facilityMenu(HotelSystem& h) {
    while (true) {
        std::cout << "\n--- FACILITIES & SERVICES (Graph - adjacency list) ---\n"
                     " 1) Show facilities and connections\n 2) Add facility\n 3) Connect two facilities\n"
                     " 4) Remove a connection\n 5) Find shortest route (BFS)\n 6) Explore from a facility (DFS)\n 0) Back\n";
        switch (readInt("Choice: ", 0, 6)) {
            case 1: h.showFacilities(); break;
            case 2: h.addFacility(); break;
            case 3: h.connectFacilities(); break;
            case 4: h.disconnectFacilities(); break;
            case 5: h.findRoute(); break;
            case 6: h.exploreFacilities(); break;
            case 0: return;
        }
    }
}

static void housekeepingMenu(HotelSystem& h) {
    while (true) {
        std::cout << "\n--- HOUSEKEEPING ROTATION (Circular Linked List) ---\n"
                     " 1) Show rotation\n 2) Add staff member\n 3) Remove staff member\n"
                     " 4) Assign next cleaning task\n 0) Back\n";
        switch (readInt("Choice: ", 0, 4)) {
            case 1: h.showHousekeeping(); break;
            case 2: h.addHousekeeper(); break;
            case 3: h.removeHousekeeper(); break;
            case 4: h.assignCleaningManually(); break;
            case 0: return;
        }
    }
}

int main() {
    HotelSystem hotel;
    try {
        std::cout << "==============================================\n"
                     "   HOTEL RESERVATION MANAGEMENT SYSTEM\n"
                     "==============================================\n";
        if (readYesNo("Load sample data (20 customers, 24 rooms, 13 reservations)? (y/n): "))
            hotel.loadSampleData();

        bool running = true;
        while (running) {
            hotel.showDashboard();
            std::cout << " 1) Customers\n 2) Rooms\n 3) Reservations / Check-in / Check-out\n"
                         " 4) Waiting list\n 5) Undo / recent operations\n 6) Hotel facilities (graph)\n"
                         " 7) Housekeeping rotation\n 8) Hash table internals\n"
                         " 9) Time complexity analysis\n10) Load sample data\n 0) Exit\n";
            switch (readInt("Choice: ", 0, 10)) {
                case 1: customerMenu(hotel); break;
                case 2: roomMenu(hotel); break;
                case 3: reservationMenu(hotel); break;
                case 4: waitingMenu(hotel); break;
                case 5: undoMenu(hotel); break;
                case 6: facilityMenu(hotel); break;
                case 7: housekeepingMenu(hotel); break;
                case 8: hotel.showHashTable(); break;
                case 9: hotel.showComplexity(); break;
                case 10: hotel.loadSampleData(); break;
                case 0: running = false; break;
            }
        }
        std::cout << "Goodbye!\n";
    } catch (const InputEnded&) {
        std::cout << "\nInput ended. Exiting...\n";
    }
    return 0;   // all destructors free the dynamic memory
}
