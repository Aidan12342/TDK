#include <iostream>
#include <string>

class ErrorHandler {
public:
    static void reportError(const std::string& message, int line, const std::string& file) {
        std::cerr << "Error: " << message << " at " << file << ":" << line << "\n";
    }

    static void reportStackTrace() {
        std::cerr << "Stack trace:\n";
        std::cerr << "  at main (main.trek:10)\n";
        std::cerr << "  at foo (main.trek:5)\n";
    }
};