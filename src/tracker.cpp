#include "tracker.h"

#include <algorithm>
#include <cctype>
#include <ctime>
#include <sstream>

#include "exceptions.h"

bool Tracker::isValidDate(const std::string& date) const {
    if (date.length() != 10) return false;
    if (date[4] != '-' || date[7] != '-') return false;

    for (size_t i {0}; i < date.length(); i++) {
        if (i == 4 || i == 7) continue;
        if (!std::isdigit(static_cast<unsigned char>(date[i]))) return false;
    }

    int year {std::stoi(date.substr(0, 4))};
    int month {std::stoi(date.substr(5, 2))};
    int day {std::stoi(date.substr(8, 2))};

    if (year < 2000 || year > 2100) return false;
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > 31) return false;

    if (month == 2) {
        bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if (day > (isLeap ? 29 : 28)) return false;
    } else if (month == 4 || month == 6 || month == 9 || month == 11) {
        if (day > 30) return false;
    }

    return true;
}

int Tracker::addHabit(const std::string& name, const std::string& unit) {
    if (name.empty()) {
        throw ValidationError("The habit name cannot be empty");
    }
    if (unit.empty()) {
        throw ValidationError("Unit of measurement cannot be empty");
    }
    int id {next_id_++};
    habits_.emplace_back(id, name, unit);
    return id;
}

void Tracker::markHabit(int habit_id, const std::string& date, int amount) {
    findHabit(habit_id);
    if (!isValidDate(date)) {
        throw ValidationError("Invalid date format: " + date + ". Expected YYYY-MM-DD");
    }
    if (amount <= 0) {
        throw ValidationError("The execution quantity must be a positive number");
    }
    marks_[habit_id][date] = amount;
}

void Tracker::editMark(int habit_id, const std::string& date, int new_amount) {
    findHabit(habit_id);
    if (!isValidDate(date)) {
        throw ValidationError("Invalid date format: " + date + ". Expected YYYY-MM-DD");
    }
    if (new_amount <= 0) {
        throw ValidationError("The execution quantity must be a positive number");
    }
    auto habit_marks_it {marks_.find(habit_id)};
    if (habit_marks_it == marks_.end()) {
        throw NotFoundError("Mark not found: habit has no entries");
    }
    auto date_it {habit_marks_it->second.find(date)};
    if (date_it == habit_marks_it->second.end()) {
        throw NotFoundError("The mark was not found for the specified date");
    }
    date_it->second = new_amount;
}

void Tracker::editHabitName(int habit_id, const std::string& new_name) {
    if (new_name.empty()) {
        throw ValidationError("The habit name cannot be empty");
    }
    for (auto& habit : habits_) {
        if (habit.getId() == habit_id) {
            habit.setName(new_name);
            return;
        }
    }
    throw NotFoundError("A habit with an id=" + std::to_string(habit_id) + "  not found");
}

void Tracker::editHabitUnit(int habit_id, const std::string& new_unit) {
    if (new_unit.empty()) {
        throw ValidationError("Unit of measurement cannot be empty");
    }
    for (auto& habit : habits_) {
        if (habit.getId() == habit_id) {
            habit.setUnit(new_unit);
            return;
        }
    }
    throw NotFoundError("A habit with an id=" + std::to_string(habit_id) + "  not found");
}

std::vector<std::pair<Habit, int>> Tracker::getTopHabits(int n) const {
    std::vector<std::pair<int, int>> sums;
    for (const auto& habit : habits_) {
        int total {0};
        auto it {marks_.find(habit.getId())};
        if (it != marks_.end()) {
            for (const auto& date_mark : it->second) {
                total += date_mark.second;
            }
        }
        sums.emplace_back(habit.getId(), total);
    }

    std::sort(sums.begin(), sums.end(),
              [](const auto& a, const auto& b) { return a.second > b.second; });

    std::vector<std::pair<Habit, int>> result;
    int count {0};
    for (const auto& [id, total] : sums) {
        if (count >= n) break;
        result.emplace_back(findHabit(id), total);
        count++;
    }
    return result;
}

int Tracker::getStreak(int habit_id) const {
    findHabit(habit_id);
    auto habit_marks_it {marks_.find(habit_id)};
    if (habit_marks_it == marks_.end() || habit_marks_it->second.empty()) {
        return 0;
    }

    const auto& dates_map {habit_marks_it->second};
    std::vector<std::string> dates;
    for (const auto& [date, _] : dates_map) {
        dates.push_back(date);
    }
    std::sort(dates.begin(), dates.end(), std::greater<std::string>());

    if (dates.empty()) return 0;

    auto parseDate = [](const std::string& date_str) -> std::tm {
        std::tm tm = {};
        std::istringstream ss{date_str};
        ss >> tm.tm_year;
        ss.ignore(1);
        ss >> tm.tm_mon;
        ss.ignore(1);
        ss >> tm.tm_mday;
        tm.tm_year -= 1900;
        tm.tm_mon -= 1;
        return tm;
    };

    auto toTimeT = [](const std::tm& tm) -> std::time_t {
        std::tm copy {tm};
        return std::mktime(&copy);
    };

    const int seconds_per_day {86400};
    std::time_t current {toTimeT(parseDate(dates[0]))};
    int streak {1};

    for (size_t i {1}; i < dates.size(); i++) {
        std::time_t prev {toTimeT(parseDate(dates[i]))};
        std::time_t diff {current - prev};
        if (diff == seconds_per_day) {
            streak++;
            current = prev;
        } else if (diff > seconds_per_day) {
            break;
        }
    }

    return streak;
}

HabitStats Tracker::getHabitStats(int habit_id) const {
    findHabit(habit_id);
    HabitStats stats {0, 0.0, 0};

    auto it {marks_.find(habit_id)};
    if (it != marks_.end()) {
        stats.total_days = static_cast<int>(it->second.size());
        for (const auto& [date, amount] : it->second) {
            stats.total_units += amount;
        }
        if (stats.total_days > 0) {
            stats.avg_per_day = static_cast<double>(stats.total_units) / stats.total_days;
        }
    }

    return stats;
}

const std::vector<Habit>& Tracker::getHabits() const { return habits_; }

const std::map<int, std::map<std::string, int>>& Tracker::getMarks() const {
    return marks_;
}

void Tracker::loadData(std::vector<Habit> habits,
                       std::map<int, std::map<std::string, int>> marks) {
    habits_ = std::move(habits);
    marks_  = std::move(marks);
    next_id_ = 1;
    for (const auto& h : habits_) {
        if (h.getId() >= next_id_) {
            next_id_ = h.getId() + 1;
        }
    }
}

const Habit& Tracker::findHabit(int habit_id) const {
    for (const auto& habit : habits_) {
        if (habit.getId() == habit_id) {
            return habit;
        }
    }
    throw NotFoundError("A habit with an id=" + std::to_string(habit_id) + "  not found");
}