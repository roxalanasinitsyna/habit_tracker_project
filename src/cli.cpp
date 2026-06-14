#include "cli.h"

#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

#include "file_io.h"
#include "tracker.h"

void printMenu() {
    std::cout << "\nHabit Tracker\n"
              << "1) Add habit\n"
              << "2) Mark completion\n"
              << "3) Edit a mark\n"
              << "4) Edit a habit\n"
              << "5) Top Habits\n"
              << "6) Strike out of habit\n"
              << "7) Habit statistics\n"
              << "8) Show all habits\n"
              << "9) Exit\n"
              << "Select an action: ";
}

std::string getTodayDate() {
    std::time_t now{std::time(nullptr)};
    std::tm* local{std::localtime(&now)};
    std::ostringstream oss;
    oss << std::put_time(local, "%Y-%m-%d");
    return oss.str();
}

void runCLI(const std::string& habits_path, const std::string& marks_path) {
    Tracker tracker;

    auto habits {readHabits(habits_path)};
    auto marks {readMarks(marks_path)};
    tracker.loadData(std::move(habits), std::move(marks));

    std::string choice;
    while (true) {
        printMenu();
        std::getline(std::cin, choice);

        try {
            if (choice == "1") {
                std::cout << "Habit name: ";
                std::string name;
                std::getline(std::cin, name);
                std::cout << "Unit of measurement: ";
                std::string unit;
                std::getline(std::cin, unit);
                int id {tracker.addHabit(name, unit)};
                std::cout << "The habit was added, id=" << id << "\n";

            } else if (choice == "2") {
                std::cout << "Habit ID: ";
                std::string id_str;
                std::getline(std::cin, id_str);
                int id {std::stoi(id_str)};
                std::cout << "Quantity: ";
                std::string amount_str;
                std::getline(std::cin, amount_str);
                int amount {std::stoi(amount_str)};
                tracker.markHabit(id, getTodayDate(), amount);
                std::cout << "The mark has been added.\n";

            } else if (choice == "3") {
                std::cout << "Habit ID: ";
                std::string id_str;
                std::getline(std::cin, id_str);
                int id {std::stoi(id_str)};
                std::cout << "Date (YYYY-MM-DD): ";
                std::string date;
                std::getline(std::cin, date);
                std::cout << "New quantity: ";
                std::string amount_str;
                std::getline(std::cin, amount_str);
                int amount {std::stoi(amount_str)};
                tracker.editMark(id, date, amount);
                std::cout << "The mark has been updated.\n";

            } else if (choice == "4") {
                std::cout << "Habit ID: ";
                std::string id_str;
                std::getline(std::cin, id_str);
                int id {std::stoi(id_str)};
                std::cout << "1. Change the name\n2. Change the unit of measurement\n";
                std::string subchoice;
                std::getline(std::cin, subchoice);
                if (subchoice == "1") {
                    std::cout << "New name: ";
                    std::string new_name;
                    std::getline(std::cin, new_name);
                    tracker.editHabitName(id, new_name);
                    std::cout << "The name has been changed.\n";
                } else if (subchoice == "2") {
                    std::cout << "New unit of measurement: ";
                    std::string new_unit;
                    std::getline(std::cin, new_unit);
                    tracker.editHabitUnit(id, new_unit);
                    std::cout << "The unit of measurement has been changed.\n ";
                } else {
                    std::cout << "Wrong choice\n";
                }

            } else if (choice == "5") {
                std::cout << "How many habits to show: ";
                std::string n_str;
                std::getline(std::cin, n_str);
                int n {std::stoi(n_str)};
                auto top {tracker.getTopHabits(n)};
                std::cout << "\nTop-" << n << " habits:\n";
                for (size_t i {0}; i < top.size(); ++i) {
                    std::cout << i + 1 << ". " << top[i].first.getName()
                              << " — " << top[i].second << " "
                              << top[i].first.getUnit() << "\n";
                }

            } else if (choice == "6") {
                std::cout << "Habit ID: ";
                std::string id_str;
                std::getline(std::cin, id_str);
                int id {std::stoi(id_str)};
                int streak {tracker.getStreak(id)};
                const auto& habit {tracker.findHabit(id)};
                std::cout << "Strike for \"" << habit.getName()
                          << "\": " << streak << " days\n";

            } else if (choice == "7") {
                std::cout << "Habit ID: ";
                std::string id_str;
                std::getline(std::cin, id_str);
                int id {std::stoi(id_str)};
                HabitStats stats {tracker.getHabitStats(id)};
                const auto& habit {tracker.findHabit(id)};
                std::cout << "\n=== Statistics for \"" << habit.getName() << "\" ===\n";
                std::cout << "Total completed: " << stats.total_units << " " << habit.getUnit() << "\n";
                std::cout << "Days with marks: " << stats.total_days << "\n";
                std::cout << "Average per day: " << stats.avg_per_day << " " << habit.getUnit() << "\n";

            } else if (choice == "8") {
                std::cout << "\nList of all Habits\n";
                const auto& habits_list {tracker.getHabits()};
                if (habits_list.empty()) {
                    std::cout << "No added habits\n";
                } else {
                    for (const auto& habit : habits_list) {
                        std::cout << "ID: " << habit.getId()
                                  << ", Name: " << habit.getName()
                                  << ", Units of measurement: " << habit.getUnit() << "\n";
                    }
                }

            } else if (choice == "9") {
                writeHabits(habits_path, tracker.getHabits());
                writeMarks(marks_path, tracker.getMarks());
                std::cout << "The data is saved. Goodbye!\n";
                break;

            } else {
                std::cout << "Wrong choice. Please, try again.\n";
            }
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
        }
    }
}