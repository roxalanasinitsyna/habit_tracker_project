#include <iostream>
#include <string>
#include <fstream>
#include <sys/stat.h>

#include "cli.h"

#ifdef _WIN32
    #include <direct.h>
    #define mkdir _mkdir
#else
    #include <sys/stat.h>
#endif

int main(int argc, char* argv[]) {
    std::string habits_path {"../data/habits.txt"};
    std::string marks_path {"../data/marks.txt"};

    if (argc >= 2) {
        habits_path = argv[1];
    }
    if (argc >= 3) {
        marks_path = argv[2];
    }

    struct stat st;
    if (stat("../data", &st) != 0) {
        mkdir("../data");
    }

    std::ofstream(habits_path, std::ios::app);
    std::ofstream(marks_path, std::ios::app);

    try {
        runCLI(habits_path, marks_path);
    } catch (const std::exception& e) {
        std::cerr << "Critical error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}