#ifndef MODELS_H
#define MODELS_H
// ============================================================
//  Models.h  -  all struct definitions + small print helpers
// ============================================================
#include <iostream>
#include <iomanip>
#include <string>

struct Customer {
    int id;
    std::string name;
    std::string phone;
    std::string nationality;
    Customer() : id(0) {}
    Customer(int i, const std::string& n, const std::string& p, const std::string& nat)
        : id(i), name(n), phone(p), nationality(nat) {}
};

struct Room {
    int number;
    std::string type;      // Single / Double / Suite
    double price;          // price per night
    int floor;
    bool available;
    Room() : number(0), price(0), floor(0), available(true) {}
    Room(int n, const std::string& t, double p, int f)
        : number(n), type(t), price(p), floor(f), available(true) {}
};

enum ResStatus { RES_BOOKED, RES_CHECKED_IN, RES_CHECKED_OUT, RES_CANCELLED };

inline const char* statusToString(ResStatus s) {
    switch (s) {
        case RES_BOOKED:      return "Booked";
        case RES_CHECKED_IN:  return "Checked-in";
        case RES_CHECKED_OUT: return "Checked-out";
        case RES_CANCELLED:   return "Cancelled";
    }
    return "?";
}

struct Reservation {
    int resId;
    int customerId;
    int roomNumber;
    int nights;
    ResStatus status;
    Reservation() : resId(0), customerId(0), roomNumber(0), nights(0), status(RES_BOOKED) {}
    Reservation(int r, int c, int room, int n)
        : resId(r), customerId(c), roomNumber(room), nights(n), status(RES_BOOKED) {}
};

// A customer waiting for a room of a given type
struct WaitingRequest {
    int customerId;
    std::string roomType;
    int nights;
    WaitingRequest() : customerId(0), nights(0) {}
    WaitingRequest(int c, const std::string& t, int n) : customerId(c), roomType(t), nights(n) {}
};

// An operation remembered by the Undo stack
enum OpType { OP_BOOK, OP_CANCEL };
struct Operation {
    OpType type;
    int resId;
    int customerId;
    int roomNumber;
    ResStatus prevStatus;   // status before a cancel (needed to undo it)
    Operation() : type(OP_BOOK), resId(0), customerId(0), roomNumber(0), prevStatus(RES_BOOKED) {}
    Operation(OpType t, int r, int c, int rm, ResStatus p)
        : type(t), resId(r), customerId(c), roomNumber(rm), prevStatus(p) {}
};

// ---------- print helpers ----------
inline void printCustomerHeader() {
    std::cout << std::left << std::setw(8) << "ID" << std::setw(20) << "Name"
              << std::setw(15) << "Phone" << std::setw(14) << "Nationality" << "\n"
              << std::string(57, '-') << "\n";
}
inline void printCustomer(const Customer& c) {
    std::cout << std::left << std::setw(8) << c.id << std::setw(20) << c.name
              << std::setw(15) << c.phone << std::setw(14) << c.nationality << "\n";
}
inline void printRoomHeader() {
    std::cout << std::left << std::setw(8) << "Room" << std::setw(10) << "Type"
              << std::setw(8) << "Floor" << std::setw(10) << "Price" << std::setw(10) << "Status" << "\n"
              << std::string(46, '-') << "\n";
}
inline void printRoom(const Room& r) {
    std::cout << std::left << std::setw(8) << r.number << std::setw(10) << r.type
              << std::setw(8) << r.floor << std::setw(10) << std::fixed << std::setprecision(2) << r.price
              << std::setw(10) << (r.available ? "Available" : "Occupied") << "\n";
}
#endif
