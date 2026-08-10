#include "engine.hpp"
#include <iostream>

int main() {
    DatabaseEngine engine("database.db");

    if (!engine.open()) {
        std::cerr << "Failed to open database engine.\n";
        return 1;
    }

    std::cout << "Advanced Database Engine is online.\n";
    std::cout << "Enter SQL (or QUIT):\n";

    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) {
            break;
        }
        if (line == "QUIT" || line == "EXIT") {
            break;
        }
        if (line.empty()) {
            continue;
        }

        if (!engine.execute(line)) {
            std::cout << "ERROR: Unable to execute statement.\n";
        }
    }

    std::cout << "Shutting down engine.\n";
    return 0;
}
