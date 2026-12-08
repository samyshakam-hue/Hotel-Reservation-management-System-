#ifndef HOTEL_SYSTEM_H
#define HOTEL_SYSTEM_H
// ============================================================
//  HotelSystem.h - business logic that connects all data structures
//
//  Customer records ........ Singly Linked List  (CustomerList)
//  Customer ID lookup ....... Hash Table          (HashTable)
//  Room indexing ............ AVL Tree            (AVLTree)
//  Reservation history ...... Doubly Linked List  (ReservationList)
//  Room waiting list ........ Queue               (WaitingQueue)
//  Recent ops / Undo ........ Stack               (OperationStack)
//  Housekeeping rotation .... Circular Linked List(HousekeepingRing)
//  Facilities & services .... Graph               (FacilityGraph)
// ============================================================
#include <sstream>
#include "Models.h"
#include "Utils.h"
#include "SinglyLinkedList.h"
#include "DoublyLinkedList.h"
#include "CircularLinkedList.h"
#include "Stack.h"
#include "Queue.h"
#include "AVLTree.h"
#include "HashTable.h"
#include "Graph.h"
#include "Algorithms.h"

class HotelSystem {
private:
    CustomerList      customers;
    HashTable         customerIndex;
    AVLTree           rooms;
    ReservationList   history;
    WaitingQueue      waitingList;
    OperationStack    undoStack;
    HousekeepingRing  housekeeping;
    FacilityGraph     facilities;
    int  nextResId;
    bool sampleLoaded;

    // ---------- helpers ----------
    std::string customerName(int id) const {
        Customer* c = customerIndex.find(id);
        return c ? c->name : std::string("(deleted)");
    }
    std::string chooseRoomType() {
        std::cout << "  1) Single   2) Double   3) Suite\n";
        int c = readInt("Room type: ", 1, 3);
        return c == 1 ? "Single" : (c == 2 ? "Double" : "Suite");
    }
    static void printReservationHeader() {
        std::cout << std::left << std::setw(8) << "Res#" << std::setw(24) << "Customer"
                  << std::setw(7) << "Room" << std::setw(8) << "Nights" << std::setw(12) << "Status" << "\n"
                  << std::string(59, '-') << "\n";
    }
    void printReservation(const Reservation& r) const {
        std::ostringstream cs; cs << r.customerId << " " << customerName(r.customerId);
        std::cout << std::left << std::setw(8) << r.resId << std::setw(24) << cs.str()
                  << std::setw(7) << r.roomNumber << std::setw(8) << r.nights
                  << std::setw(12) << statusToString(r.status) << "\n";
    }
    int chooseFacility(const std::string& prompt) const {
        return readInt(prompt, 0, facilities.vertexCount() - 1);
    }

    // ---------- core booking logic ----------
    Reservation* createReservation(int cid, Room* room, int nights) {
        room->available = false;
        Reservation r(nextResId++, cid, room->number, nights);
        Reservation* p = history.addEnd(r);
        undoStack.push(Operation(OP_BOOK, p->resId, cid, room->number, RES_BOOKED));
        return p;
    }

    // When a room of 'type' becomes free, serve the oldest waiting request of that type
    void processWaitingList(const std::string& type0) {
        std::string type = type0;
        while (true) {
            Room* room = rooms.findFirstAvailable(type);
            if (!room) break;
            WaitingRequest w;
            if (!waitingList.dequeueFirstMatching(type, w)) break;
            Reservation* p = createReservation(w.customerId, room, w.nights);
            std::cout << "  >> Waiting list: " << customerName(w.customerId) << " received room "
                      << room->number << " (Reservation #" << p->resId << ")\n";
        }
    }

    void freeRoom(int number) {
        Room* r = rooms.search(number);
        if (!r) return;
        r->available = true;
        std::string type = r->type;
        processWaitingList(type);
    }

    void addCustomerInternal(int id, const std::string& n, const std::string& ph, const std::string& nat) {
        if (customerIndex.find(id)) return;
        Customer* p = customers.insertEnd(Customer(id, n, ph, nat));
        customerIndex.insert(id, p);
    }

public:
    HotelSystem() : nextResId(5001), sampleLoaded(false) {}

    // ============ DASHBOARD ============
    void showDashboard() const {
        std::cout << "\n=== Customers: " << customers.size()
                  << " | Rooms available: " << rooms.availableCount() << "/" << rooms.size()
                  << " | Active reservations: "
                  << history.countByStatus(RES_BOOKED) + history.countByStatus(RES_CHECKED_IN)
                  << " | Waiting: " << waitingList.size()
                  << " | Undo stack: " << undoStack.size() << " ===\n";
    }

    // ============ CUSTOMERS ============
    void registerCustomer() {
        int id = readInt("Customer ID (positive number): ", 1, 999999999);
        if (customerIndex.find(id)) { std::cout << "  ! A customer with this ID already exists.\n"; return; }
        std::string name = readNonEmpty("Name: ");
        std::string phone = readPhone("Phone: ");
        std::string nat = readNonEmpty("Nationality: ");
        addCustomerInternal(id, name, phone, nat);
        std::cout << "  Customer registered successfully.\n";
    }

    void updateCustomer() {
        int id = readInt("Customer ID to update: ", 1, 999999999);
        Customer* c = customerIndex.find(id);
        if (!c) { std::cout << "  ! Customer not found.\n"; return; }
        std::cout << "Current data:\n"; printCustomerHeader(); printCustomer(*c);
        std::cout << "(press Enter to keep the current value)\n";
        std::string s = readLine("New name: ");        if (!s.empty()) c->name = s;
        while (true) {
            s = readLine("New phone: ");
            if (s.empty()) break;
            bool ok = s.size() >= 7 && s.size() <= 15;
            for (size_t i = 0; i < s.size() && ok; ++i)
                if (!std::isdigit((unsigned char)s[i]) && !(i == 0 && s[i] == '+')) ok = false;
            if (ok) { c->phone = s; break; }
            std::cout << "  ! Phone must be 7-15 digits.\n";
        }
        s = readLine("New nationality: ");             if (!s.empty()) c->nationality = s;
        std::cout << "  Customer updated.\n";
    }

    void deleteCustomer() {
        int id = readInt("Customer ID to delete: ", 1, 999999999);
        if (!customerIndex.find(id)) { std::cout << "  ! Customer not found.\n"; return; }
        if (history.hasActiveReservation(id)) {
            std::cout << "  ! Cannot delete: the customer has an active reservation.\n"; return;
        }
        while (waitingList.removeCustomer(id)) {}      // remove from waiting list
        customerIndex.remove(id);                      // remove from hash table
        customers.remove(id);                          // remove from linked list (frees memory)
        std::cout << "  Customer deleted.\n";
    }

    void displayAllCustomers() const { customers.display(); }

    void searchCustomerById() {
        int id = readInt("Customer ID: ", 1, 999999999);
        Customer* c = customerIndex.find(id);          // hash table: O(1) average
        if (!c) { std::cout << "  Not found.\n"; return; }
        printCustomerHeader(); printCustomer(*c);
    }

    void searchCustomerByName() {
        std::string name = readNonEmpty("Full name: ");
        Customer* c = customers.searchByName(name);    // linear search: O(n)
        if (!c) { std::cout << "  Not found.\n"; return; }
        printCustomerHeader(); printCustomer(*c);
    }

    void searchCustomerBinary() {
        Customer* arr; int n = customers.toArray(arr);
        if (n == 0) { std::cout << "  (no customers)\n"; return; }
        insertionSortCustomersById(arr, n);            // binary search needs sorted data
        int id = readInt("Customer ID: ", 1, 999999999);
        int steps = 0;
        int idx = binarySearchCustomerById(arr, n, id, steps);
        if (idx < 0) std::cout << "  Not found (" << steps << " comparisons).\n";
        else { printCustomerHeader(); printCustomer(arr[idx]); std::cout << "Binary search used " << steps << " comparison(s) among " << n << " records.\n"; }
        delete[] arr;
    }

    void displayCustomersSorted() {
        Customer* arr; int n = customers.toArray(arr);
        if (n == 0) { std::cout << "  (no customers)\n"; return; }
        std::cout << "  1) Sort by name   2) Sort by ID\n";
        int c = readInt("Choice: ", 1, 2);
        if (c == 1) insertionSortCustomersByName(arr, n); else insertionSortCustomersById(arr, n);
        printCustomerHeader();
        for (int i = 0; i < n; ++i) printCustomer(arr[i]);
        delete[] arr;
    }

    // ============ ROOMS ============
    void addRoom() {
        int number = readInt("Room number (1-9999): ", 1, 9999);
        if (rooms.search(number)) { std::cout << "  ! Room already exists.\n"; return; }
        std::string type = chooseRoomType();
        double price = readDouble("Price per night: ", 1, 100000);
        int floor = number >= 100 ? number / 100 : 1;
        rooms.setLogRotations(true);
        rooms.insert(Room(number, type, price, floor));
        rooms.setLogRotations(false);
        std::cout << "  Room added. AVL tree height = " << rooms.treeHeight() << "\n";
    }

    void removeRoom() {
        int number = readInt("Room number to delete: ", 1, 9999);
        Room* r = rooms.search(number);
        if (!r) { std::cout << "  ! Room not found.\n"; return; }
        if (!r->available) { std::cout << "  ! Room is occupied/reserved; cannot delete.\n"; return; }
        rooms.remove(number);
        std::cout << "  Room deleted.\n";
    }

    void updateRoomPrice() {
        int number = readInt("Room number: ", 1, 9999);
        Room* r = rooms.search(number);
        if (!r) { std::cout << "  ! Room not found.\n"; return; }
        r->price = readDouble("New price per night: ", 1, 100000);
        std::cout << "  Price updated.\n";
    }

    void displayAllRooms() const { rooms.displayInorder(false); }
    void displayAvailableRooms() const { rooms.displayInorder(true); }

    void displayRoomsByPrice() {
        Room* arr; int n = rooms.toArray(arr);
        if (n == 0) { std::cout << "  (no rooms)\n"; return; }
        selectionSortRoomsByPrice(arr, n);
        printRoomHeader();
        for (int i = 0; i < n; ++i) printRoom(arr[i]);
        delete[] arr;
    }

    void searchRoomAVL() {
        int number = readInt("Room number: ", 1, 9999);
        Room* r = rooms.search(number);                // AVL: O(log n)
        if (!r) { std::cout << "  Not found.\n"; return; }
        printRoomHeader(); printRoom(*r);
    }

    void searchRoomCompare() {
        Room* arr; int n = rooms.toArray(arr);         // inorder = already sorted by number
        if (n == 0) { std::cout << "  (no rooms)\n"; return; }
        int number = readInt("Room number: ", 1, 9999);
        int s1 = 0, s2 = 0;
        int i1 = linearSearchRoomByNumber(arr, n, number, s1);
        int i2 = binarySearchRoomByNumber(arr, n, number, s2);
        std::cout << "Linear search : " << (i1 >= 0 ? "found" : "not found") << " after " << s1 << " comparison(s)\n";
        std::cout << "Binary search : " << (i2 >= 0 ? "found" : "not found") << " after " << s2 << " comparison(s)\n";
        if (i2 >= 0) { printRoomHeader(); printRoom(arr[i2]); }
        delete[] arr;
    }

    void showAVLStructure() const {
        rooms.displayStructure();
        std::cout << "Rooms=" << rooms.size() << "  Height=" << rooms.treeHeight()
                  << "  Total rotations so far=" << rooms.rotationCount() << "\n";
    }

    // ============ RESERVATIONS ============
    void reserveRoom() {
        if (rooms.size() == 0) { std::cout << "  ! No rooms in the hotel yet.\n"; return; }
        int cid = readInt("Customer ID: ", 1, 999999999);
        Customer* c = customerIndex.find(cid);
        if (!c) { std::cout << "  ! Customer not found. Register the customer first.\n"; return; }
        std::cout << "Customer: " << c->name << "\n";
        std::cout << "  1) Choose a specific room number\n  2) Choose a room type (auto-assign)\n";
        int mode = readInt("Choice: ", 1, 2);
        int nights = readInt("Number of nights (1-365): ", 1, 365);
        Room* room = nullptr; std::string type;
        if (mode == 1) {
            int num = readInt("Room number: ", 1, 9999);
            room = rooms.search(num);
            if (!room) { std::cout << "  ! Room not found.\n"; return; }
            type = room->type;
            if (!room->available) { std::cout << "  Room " << num << " is not available.\n"; room = nullptr; }
        } else {
            type = chooseRoomType();
            room = rooms.findFirstAvailable(type);
        }
        if (room) {
            Reservation* p = createReservation(cid, room, nights);
            std::cout << "  Reservation #" << p->resId << " created: room " << room->number << " (" << room->type
                      << "), " << nights << " night(s), total = " << std::fixed << std::setprecision(2)
                      << room->price * nights << "\n";
            return;
        }
        std::cout << "  No available room of type " << type << ".\n";
        if (waitingList.contains(cid, type)) { std::cout << "  You are already on the waiting list for this type.\n"; return; }
        if (readYesNo("Join the waiting list for a " + type + " room? (y/n): ")) {
            waitingList.enqueue(WaitingRequest(cid, type, nights));
            std::cout << "  Added to waiting list. Queue size = " << waitingList.size() << "\n";
        }
    }

    void cancelReservation() {
        int id = readInt("Reservation ID: ", 1, 999999999);
        Reservation* r = history.findById(id);
        if (!r) { std::cout << "  ! Reservation not found.\n"; return; }
        if (r->status != RES_BOOKED && r->status != RES_CHECKED_IN) {
            std::cout << "  ! Only Booked / Checked-in reservations can be cancelled (status: " << statusToString(r->status) << ").\n";
            return;
        }
        undoStack.push(Operation(OP_CANCEL, r->resId, r->customerId, r->roomNumber, r->status));
        r->status = RES_CANCELLED;
        std::cout << "  Reservation #" << id << " cancelled.\n";
        freeRoom(r->roomNumber);
    }

    void checkIn() {
        int id = readInt("Reservation ID: ", 1, 999999999);
        Reservation* r = history.findById(id);
        if (!r) { std::cout << "  ! Reservation not found.\n"; return; }
        if (r->status != RES_BOOKED) { std::cout << "  ! Only a Booked reservation can check in (status: " << statusToString(r->status) << ").\n"; return; }
        r->status = RES_CHECKED_IN;
        std::cout << "  " << customerName(r->customerId) << " checked in to room " << r->roomNumber << ".\n";
    }

    void checkOut() {
        int id = readInt("Reservation ID: ", 1, 999999999);
        Reservation* r = history.findById(id);
        if (!r) { std::cout << "  ! Reservation not found.\n"; return; }
        if (r->status != RES_CHECKED_IN) { std::cout << "  ! Only a Checked-in reservation can check out (status: " << statusToString(r->status) << ").\n"; return; }
        Room* room = rooms.search(r->roomNumber);
        r->status = RES_CHECKED_OUT;
        if (room) std::cout << "  Bill: " << r->nights << " night(s) x " << std::fixed << std::setprecision(2)
                            << room->price << " = " << room->price * r->nights << "\n";
        std::string who;
        if (housekeeping.assignNext(who)) std::cout << "  Housekeeping: room " << r->roomNumber << " assigned to " << who << " (rotation).\n";
        freeRoom(r->roomNumber);
    }

    void showHistoryForward() const {
        if (history.size() == 0) { std::cout << "  (no reservations)\n"; return; }
        std::cout << "History - oldest to newest (forward traversal):\n";
        printReservationHeader();
        history.forEachForward([this](const Reservation& r) { printReservation(r); });
    }
    void showHistoryBackward() const {
        if (history.size() == 0) { std::cout << "  (no reservations)\n"; return; }
        std::cout << "History - newest to oldest (backward traversal):\n";
        printReservationHeader();
        history.forEachBackward([this](const Reservation& r) { printReservation(r); });
    }
    void showCustomerHistory() {
        int cid = readInt("Customer ID: ", 1, 999999999);
        if (!customerIndex.find(cid)) { std::cout << "  ! Customer not found.\n"; return; }
        int found = 0;
        printReservationHeader();
        history.forEachForward([&](const Reservation& r) { if (r.customerId == cid) { printReservation(r); ++found; } });
        if (!found) std::cout << "  (this customer has no reservations)\n";
    }

    // ============ WAITING LIST (Queue) ============
    void showWaitingList() const {
        if (waitingList.isEmpty()) { std::cout << "  (waiting list is empty)\n"; return; }
        std::cout << std::left << std::setw(5) << "Pos" << std::setw(24) << "Customer"
                  << std::setw(10) << "Type" << std::setw(8) << "Nights" << "\n" << std::string(47, '-') << "\n";
        int pos = 1;
        waitingList.forEach([&](const WaitingRequest& w) {
            std::ostringstream cs; cs << w.customerId << " " << customerName(w.customerId);
            std::cout << std::left << std::setw(5) << pos++ << std::setw(24) << cs.str()
                      << std::setw(10) << w.roomType << std::setw(8) << w.nights << "\n";
        });
    }
    void peekWaitingList() const {
        WaitingRequest w;
        if (!waitingList.peek(w)) { std::cout << "  (waiting list is empty)\n"; return; }
        std::cout << "  Front of the queue: " << w.customerId << " " << customerName(w.customerId)
                  << " wants a " << w.roomType << " for " << w.nights << " night(s).\n";
    }
    void serveFrontOfWaitingList() {
        WaitingRequest w;
        if (!waitingList.peek(w)) { std::cout << "  (waiting list is empty)\n"; return; }
        Room* room = rooms.findFirstAvailable(w.roomType);
        if (!room) { std::cout << "  No " << w.roomType << " room is available for the first customer yet.\n"; return; }
        waitingList.dequeue(w);
        Reservation* p = createReservation(w.customerId, room, w.nights);
        std::cout << "  " << customerName(w.customerId) << " served: room " << room->number << " (Reservation #" << p->resId << ")\n";
    }
    void removeFromWaitingList() {
        int cid = readInt("Customer ID to remove from the waiting list: ", 1, 999999999);
        if (waitingList.removeCustomer(cid)) std::cout << "  Removed from the waiting list.\n";
        else std::cout << "  ! This customer is not on the waiting list.\n";
    }

    // ============ UNDO / RECENT OPERATIONS (Stack) ============
    void showRecentOperations() const {
        if (undoStack.isEmpty()) { std::cout << "  (no recent operations)\n"; return; }
        Operation top; undoStack.peek(top);
        std::cout << "Top of stack (next undo): "
                  << (top.type == OP_BOOK ? "BOOK" : "CANCEL") << " reservation #" << top.resId << "\n";
        std::cout << "Recent operations (newest first):\n";
        int i = 1;
        undoStack.forEach([&](const Operation& o) {
            std::ostringstream line;
            line << i++ << ". ";
            std::cout << "  " << std::left << std::setw(5) << line.str() << std::setw(8)
                      << (o.type == OP_BOOK ? "BOOK" : "CANCEL")
                      << "res#" << o.resId << "  customer " << o.customerId << " " << customerName(o.customerId)
                      << "  room " << o.roomNumber << "\n";
        });
    }

    void undoLast() {
        Operation op;
        if (!undoStack.pop(op)) { std::cout << "  Nothing to undo (stack is empty).\n"; return; }
        Reservation* r = history.findById(op.resId);
        if (!r) { std::cout << "  ! Reservation no longer exists.\n"; return; }
        if (op.type == OP_BOOK) {
            if (r->status != RES_BOOKED) {
                std::cout << "  Cannot undo booking #" << r->resId << ": its status is now " << statusToString(r->status) << ".\n";
                return;
            }
            r->status = RES_CANCELLED;
            std::cout << "  Undo: booking #" << r->resId << " cancelled, room " << r->roomNumber << " released.\n";
            freeRoom(r->roomNumber);
        } else {
            Room* room = rooms.search(r->roomNumber);
            if (r->status != RES_CANCELLED || !room || !room->available) {
                std::cout << "  Cannot undo cancellation of #" << r->resId << ": the room was taken in the meantime.\n";
                return;
            }
            room->available = false;
            r->status = op.prevStatus;
            std::cout << "  Undo: cancellation of #" << r->resId << " reverted (status: " << statusToString(r->status) << ").\n";
        }
    }

    // ============ HOUSEKEEPING (Circular Linked List) ============
    void showHousekeeping() const { housekeeping.display(); }
    void addHousekeeper() {
        std::string n = readNonEmpty("Staff name: ");
        housekeeping.addStaff(n);
        std::cout << "  Added to the rotation.\n";
    }
    void removeHousekeeper() {
        std::string n = readNonEmpty("Staff name to remove: ");
        std::cout << (housekeeping.removeStaff(n) ? "  Removed.\n" : "  ! Not found.\n");
    }
    void assignCleaningManually() {
        std::string who;
        if (housekeeping.assignNext(who)) std::cout << "  Next cleaning task assigned to " << who << ".\n";
        else std::cout << "  ! No housekeeping staff.\n";
    }

    // ============ FACILITIES (Graph) ============
    void showFacilities() const { facilities.display(); }
    void addFacility() {
        std::string n = readNonEmpty("Facility / service name: ");
        std::cout << (facilities.addVertex(n) >= 0 ? "  Facility added.\n" : "  ! It already exists.\n");
    }
    void connectFacilities() {
        if (facilities.vertexCount() < 2) { std::cout << "  ! Need at least two facilities.\n"; return; }
        facilities.display();
        int a = chooseFacility("First facility number: ");
        int b = chooseFacility("Second facility number: ");
        std::cout << (facilities.addEdge(a, b) ? "  Connected.\n" : "  ! Already connected or invalid pair.\n");
    }
    void disconnectFacilities() {
        if (facilities.vertexCount() < 2) { std::cout << "  ! Need at least two facilities.\n"; return; }
        facilities.display();
        int a = chooseFacility("First facility number: ");
        int b = chooseFacility("Second facility number: ");
        std::cout << (facilities.removeEdge(a, b) ? "  Connection removed.\n" : "  ! They are not connected.\n");
    }
    void findRoute() {
        if (facilities.vertexCount() == 0) { std::cout << "  (no facilities)\n"; return; }
        facilities.display();
        int a = chooseFacility("From (number): ");
        int b = chooseFacility("To (number): ");
        if (!facilities.shortestPath(a, b)) std::cout << "  No route exists between them.\n";
    }
    void exploreFacilities() {
        if (facilities.vertexCount() == 0) { std::cout << "  (no facilities)\n"; return; }
        facilities.display();
        facilities.dfs(chooseFacility("Start from (number): "));
    }

    // ============ INTERNALS ============
    void showHashTable() const { customerIndex.display(); }

    void showComplexity() const {
        std::cout <<
"\n=========== TIME COMPLEXITY ANALYSIS (based on this implementation) ===========\n"
"Operation                              Complexity      Why\n"
"-------------------------------------------------------------------------------\n"
"AVL insert / search / delete (rooms)   O(log n)        height always <= 1.44 log2(n)\n"
"Hash table insert/search/delete        O(1) average    chains kept short (load <= 2),\n"
"                                       O(n) worst      worst = all keys in one bucket\n"
"Singly list: insert at end             O(1)            tail pointer\n"
"Singly list: search / delete by key    O(n)            must walk the list\n"
"Doubly list: add at end                O(1)            tail pointer\n"
"Doubly list: forward/backward traverse O(n)            visits every node once\n"
"Circular list: assign next staff       O(1)            move 'current' one step\n"
"Circular list: add staff               O(n)            walk to the last node\n"
"Stack push / pop / peek                O(1)            only the top node is touched\n"
"Queue enqueue / dequeue / peek         O(1)            front and rear pointers\n"
"Queue: dequeueFirstMatching            O(n)            scan for the first matching type\n"
"Linear search                          O(n)            up to n comparisons\n"
"Binary search (sorted array)           O(log n)        halves the range each step\n"
"Insertion sort (customers)             O(n^2) worst    O(n) when already sorted\n"
"Selection sort (rooms by price)        O(n^2)          always n(n-1)/2 comparisons\n"
"Graph BFS shortest route / DFS         O(V + E)        adjacency list: each edge visited once\n"
"Graph add edge                         O(deg)          duplicate-edge check\n"
"Find first available room by type      O(n)            in-order scan of the AVL tree\n"
"===============================================================================\n";
    }

    // ============ SAMPLE DATA ============
    void loadSampleData() {
        if (sampleLoaded) { std::cout << "  Sample data was already loaded.\n"; return; }
        sampleLoaded = true;
        std::ostringstream sink;
        std::streambuf* old = std::cout.rdbuf(sink.rdbuf());   // silence internal messages

        const char* names[20] = {"Ahmed Hassan","Mona Ali","Omar Khaled","Sara Mahmoud","Youssef Adel",
            "Nour Ibrahim","Khaled Samir","Hana Tarek","Mostafa Reda","Laila Fathy","Karim Nabil","Dina Salah",
            "Tamer Hossam","Rania Essam","Ali Gamal","Salma Wael","Hossam Magdy","Mariam Sherif","Ziad Emad","Farida Osama"};
        const char* nats[20] = {"Egyptian","Egyptian","Saudi","Egyptian","Emirati","Egyptian","Egyptian","British","Egyptian","German",
            "Egyptian","Egyptian","Saudi","Egyptian","Emirati","Egyptian","Egyptian","British","Egyptian","German"};
        for (int i = 0; i < 20; ++i) {
            std::ostringstream ph; ph << "0100" << 1234500 + i * 7;
            addCustomerInternal(1001 + i, names[i], ph.str(), nats[i]);
        }
        for (int i = 0; i < 8; ++i) rooms.insert(Room(101 + i, "Single", 50, 1));
        for (int i = 0; i < 8; ++i) rooms.insert(Room(201 + i, "Double", 80, 2));
        for (int i = 0; i < 8; ++i) rooms.insert(Room(301 + i, "Suite", 150, 3));

        housekeeping.addStaff("Hassan"); housekeeping.addStaff("Mahmoud");
        housekeeping.addStaff("Fatma");  housekeeping.addStaff("Amira");

        const char* fac[13] = {"Lobby","Reception","Restaurant","Gym","Swimming Pool","Spa","Elevator",
            "Floor 1 Rooms","Floor 2 Rooms","Floor 3 Suites","Laundry","Conference Hall","Parking"};
        for (int i = 0; i < 13; ++i) facilities.addVertex(fac[i]);
        int e[14][2] = {{0,1},{0,2},{0,6},{0,11},{0,12},{6,7},{6,8},{6,9},{6,3},{3,4},{4,5},{7,10},{2,10},{1,11}};
        for (int i = 0; i < 14; ++i) facilities.addEdge(e[i][0], e[i][1]);

        int suiteNights[8] = {2, 3, 1, 4, 2, 5, 3, 2};
        for (int i = 0; i < 8; ++i) createReservation(1001 + i, rooms.search(301 + i), suiteNights[i]);
        createReservation(1009, rooms.search(101), 2);
        createReservation(1010, rooms.search(102), 1);
        createReservation(1011, rooms.search(201), 3);
        createReservation(1012, rooms.search(202), 2);
        for (int id = 5001; id <= 5003; ++id) history.findById(id)->status = RES_CHECKED_IN;
        history.findById(5009)->status = RES_CHECKED_IN;
        // customer of res 5003 checks out, room 303 is re-booked by another customer
        history.findById(5003)->status = RES_CHECKED_OUT;
        { std::string w; housekeeping.assignNext(w); }
        rooms.search(303)->available = true;
        createReservation(1013, rooms.search(303), 2);
        // two customers wait for a Suite
        waitingList.enqueue(WaitingRequest(1014, "Suite", 2));
        waitingList.enqueue(WaitingRequest(1015, "Suite", 3));

        std::cout.rdbuf(old);
        std::cout << "  Sample data loaded: 20 customers, 24 rooms, 13 reservations, 2 waiting requests,\n"
                     "  4 housekeepers and 13 facilities. All Suites are booked, so a cancellation\n"
                     "  will automatically serve the waiting list.\n";
    }
};
#endif
