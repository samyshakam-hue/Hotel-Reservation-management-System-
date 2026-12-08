# Group 8 – Hotel Reservation Management System

**Build & run**
```
g++ -std=c++11 -Wall -o hotel main.cpp
./hotel          (Windows: hotel.exe)
```
(Works in Code::Blocks / Visual Studio / VS Code: add `main.cpp`, keep all `.h` files in the same folder.)

## 1. Files = one module per data structure
| File | Content | Data structure |
|---|---|---|
| `Models.h` | `Customer`, `Room`, `Reservation`, `WaitingRequest`, `Operation` | **struct** |
| `SinglyLinkedList.h` | `CustomerList` | **Singly Linked List** – customer records |
| `DoublyLinkedList.h` | `ReservationList` | **Doubly Linked List** – reservation history (forward + backward) |
| `CircularLinkedList.h` | `HousekeepingRing` | **Circular Linked List** – rotating housekeeping duty |
| `Queue.h` | `WaitingQueue` | **Queue** – waiting list for rooms |
| `Stack.h` | `OperationStack` | **Stack** – recent booking operations / Undo |
| `AVLTree.h` | `AVLTree` | **AVL Tree** – room number indexing (rotations) |
| `HashTable.h` | `HashTable` | **Hash Table** – customer ID lookup (separate chaining) |
| `Graph.h` | `FacilityGraph` | **Graph** – hotel facilities & connected services (adjacency list) |
| `Algorithms.h` | sorts + searches | Linear search, Binary search, Insertion sort, Selection sort |
| `Utils.h` | input validation | invalid-input handling |
| `HotelSystem.h` | business logic | connects everything |
| `main.cpp` | menus | menu-driven UI |

No STL containers are used (no vector/list/stack/queue/map/set/unordered_map). Only `std::string` and streams.

## 2. Why each data structure (for the report)
- **Singly linked list (customers):** customers are added/removed often, size is unknown; tail pointer makes insertion O(1).
- **Hash table (customer ID):** reservations/check-in need the customer by ID instantly → O(1) average.
- **AVL tree (rooms):** rooms must stay sorted by number and searchable in O(log n) even when inserted in sorted order (a plain BST would degrade to a list – the sample data proves it: 19 rotations for 24 rooms).
- **Doubly linked list (history):** the manager reads history oldest→newest and newest→oldest.
- **Queue (waiting list):** fairness – first customer who waited gets the first free room (FIFO).
- **Stack (undo):** the last operation is the first to be undone (LIFO).
- **Circular list (housekeeping):** after the last staff member the rotation returns to the first, so cleaning tasks are shared equally.
- **Graph (facilities):** facilities/services are connected (Lobby–Elevator–Gym–Pool–Spa…); BFS gives the shortest route, DFS explores reachable services.

## 3. How the pieces work together
- **Reserve:** customer found through hash table → room found through AVL (`findFirstAvailable` / `search`) → reservation added to doubly list → operation pushed on stack. If no room: customer joins the queue.
- **Cancel / Check-out / Undo-booking:** room freed → the queue is searched for the oldest request of that room type → that customer gets the room automatically.
- **Check-out:** bill printed + next housekeeper (circular list) assigned.
- **Undo:** pop stack → reverse the operation (cancel a booking / restore a cancellation if the room is still free).

## 4. Time complexity (at least 5 – full table is also in menu option 9)
| Operation | Complexity | Explanation from our code |
|---|---|---|
| AVL insert / search / delete | O(log n) | rotations keep height ≤ 1.44·log₂n |
| Hash insert / search | O(1) avg, O(n) worst | rehash when load > 2; worst = all keys in one chain |
| Singly list search/delete | O(n) | walk node by node; insert-at-end is O(1) (tail) |
| Stack push/pop/peek, Queue enqueue/dequeue | O(1) | only top / front / rear touched |
| Binary search vs Linear search | O(log n) vs O(n) | demo: room 305 → 3 vs 21 comparisons |
| Insertion sort / Selection sort | O(n²) | nested loops |
| Graph BFS / DFS | O(V+E) | adjacency list |

## 5. Sample data (≥ 20 records)
Menu "Load sample data": 20 customers, 24 rooms, 13 reservations, 2 waiting requests, 4 housekeepers, 13 facilities.
All Suites are booked, so **cancel reservation 5001** (menu 3 → 2) shows the waiting list being served automatically.

## 6. Suggested 4-minute demo script
1. Load sample data → show dashboard.
2. Rooms → "Show AVL tree structure"; add room 400 (shows rotation messages).
3. Customers → search by ID (hash), by name (linear), binary search; sorted display.
4. Reservations → reserve a Suite (none left → join waiting list).
5. Cancel 5001 → waiting customer gets the room. Undo → shows stack.
6. Facilities → shortest route Spa → Conference Hall (BFS).
7. Option 9 → complexity table.

## 7. Responsibility table (10 members) – replace names
| # | Member | Responsibility | Also presents |
|---|---|---|---|
| 1 | | `Models.h`, `Utils.h`, `main.cpp` menus | struct, pointers, input validation |
| 2 | | `SinglyLinkedList.h` (customers) + customer menu | singly list |
| 3 | | `DoublyLinkedList.h` (history) | doubly list |
| 4 | | `CircularLinkedList.h` + housekeeping menu | circular list |
| 5 | | `Stack.h` + Undo logic in `HotelSystem.h` | stack |
| 6 | | `Queue.h` + waiting-list logic | queue |
| 7 | | `AVLTree.h` | AVL rotations |
| 8 | | `HashTable.h` | hashing + collisions |
| 9 | | `Graph.h` + facilities menu | graph BFS/DFS |
| 10 | | `Algorithms.h`, complexity analysis, testing, report/slides | sorting & searching |

> Reminder from the project rules: every member must understand the **whole** project, not only his part.
