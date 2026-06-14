#include "file_io.h"

#include <fstream>
#include <sstream>

#include "exceptions.h"

std::vector<Habit> readHabits(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw FileError("Couldn't open the habits file: " + path);
    }

    std::vector<Habit> habits;
    std::string line;
    int line_number {0};

    while (std::getline(file, line)) {
        ++line_number;
        if (line.empty()) continue;

        std::istringstream ss(line);
        std::string id_str, name, unit;

        if (!std::getline(ss, id_str, ';') ||
            !std::getline(ss, name, ';') ||
            !std::getline(ss, unit)) {
            throw ParseError("Format error in the habits file, line " +
                             std::to_string(line_number) + ": " + line);
        }

        int id {std::stoi(id_str)};
        habits.emplace_back(id, name, unit);
    }

    return habits;
}

std::map<int, std::map<std::string, int>> readMarks(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return {};
    }

    std::map<int, std::map<std::string, int>> marks;
    std::string line;
    int line_number {0};

    while (std::getline(file, line)) {
        ++line_number;
        if (line.empty()) continue;

        std::istringstream ss(line);
        std::string id_str, date, amount_str;

        if (!std::getline(ss, id_str, ';') ||
            !std::getline(ss, date, ';') ||
            !std::getline(ss, amount_str)) {
            throw ParseError("Format error in the habits file, line" +
                             std::to_string(line_number) + ": " + line);
        }

        int id {std::stoi(id_str)};
        int amount {std::stoi(amount_str)};
        marks[id][date] = amount;
    }

    return marks;
}

void writeHabits(const std::string& path, const std::vector<Habit>& habits) {
    std::ofstream file(path);
    if (!file.is_open()) {
        throw FileError("Couldn't create a habits file: " + path);
    }

    for (const auto& habit : habits) {
        file << habit.getId() << ';' << habit.getName() << ';'
             << habit.getUnit() << '\n';
    }
    if (!file) {
        throw FileError("Error writing to the habits file: " + path);
    }
}

void writeMarks(
    const std::string& path,
    const std::map<int, std::map<std::string, int>>& marks) {
    std::ofstream file(path);
    if (!file.is_open()) {
        throw FileError("Failed to create a mark file: " + path);
    }

    for (const auto& [habit_id, dates] : marks) {
        for (const auto& [date, amount] : dates) {
            file << habit_id << ';' << date << ';' << amount << '\n';
        }
    }
    if (!file) {
        throw FileError("Error writing to the marks file: " + path);
    }
}