#ifndef UTILS_H
#define UTILS_H
// ============================================================
//  Utils.h - safe input helpers (invalid-input handling)
// ============================================================
#include <iostream>
#include <sstream>
#include <string>
#include <cctype>

struct InputEnded {};   // thrown when the input stream ends (Ctrl+D / Ctrl+Z)

inline std::string toLower(std::string s) {
    for (size_t i = 0; i < s.size(); ++i) s[i] = (char)std::tolower((unsigned char)s[i]);
    return s;
}

inline std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace((unsigned char)s[a])) ++a;
    while (b > a && std::isspace((unsigned char)s[b - 1])) --b;
    return s.substr(a, b - a);
}

inline std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) throw InputEnded();
    return trim(line);
}

inline std::string readNonEmpty(const std::string& prompt) {
    while (true) {
        std::string s = readLine(prompt);
        if (!s.empty()) return s;
        std::cout << "  ! Input cannot be empty. Try again.\n";
    }
}

inline int readInt(const std::string& prompt, int lo, int hi) {
    while (true) {
        std::string line = readLine(prompt);
        std::istringstream iss(line);
        long v; char extra;
        if (iss >> v && !(iss >> extra) && v >= lo && v <= hi) return (int)v;
        std::cout << "  ! Invalid input. Enter a whole number between " << lo << " and " << hi << ".\n";
    }
}

inline double readDouble(const std::string& prompt, double lo, double hi) {
    while (true) {
        std::string line = readLine(prompt);
        std::istringstream iss(line);
        double v; char extra;
        if (iss >> v && !(iss >> extra) && v >= lo && v <= hi) return v;
        std::cout << "  ! Invalid input. Enter a number between " << lo << " and " << hi << ".\n";
    }
}

inline bool readYesNo(const std::string& prompt) {
    while (true) {
        std::string s = toLower(readLine(prompt));
        if (s == "y" || s == "yes") return true;
        if (s == "n" || s == "no") return false;
        std::cout << "  ! Please answer y or n.\n";
    }
}

inline std::string readPhone(const std::string& prompt) {
    while (true) {
        std::string s = readNonEmpty(prompt);
        bool ok = s.size() >= 7 && s.size() <= 15;
        for (size_t i = 0; i < s.size() && ok; ++i)
            if (!std::isdigit((unsigned char)s[i]) && !(i == 0 && s[i] == '+')) ok = false;
        if (ok) return s;
        std::cout << "  ! Phone must be 7-15 digits (optional leading +).\n";
    }
}
#endif
