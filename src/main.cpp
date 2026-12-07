/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : main.cpp (driver)
 * Usage    : ./build/ems [data_directory]    (default: ./data)
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include <iostream>

#include "ui/App.h"

int main(int argc, char** argv) {
    std::string dataDir = argc > 1 ? argv[1] : "data";
    try {
        App app(dataDir);
        return app.run();
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }
}
