#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <cstdio>
#include <fstream>

#include "exceptions.h"
#include "file_io.h"
#include "tracker.h"

TEST_CASE("addHabit") {
    Tracker tracker;

    SUBCASE("Positive: adding a habit") {
        int id = tracker.addHabit("Reading", "pages");
        CHECK(id > 0);
        CHECK(tracker.getHabits().size() == 1);
        CHECK(tracker.getHabits()[0].getName() == "Reading");
        CHECK(tracker.getHabits()[0].getUnit() == "pages");
    }

    SUBCASE("Negative: empty name") {
        CHECK_THROWS_AS(tracker.addHabit("", "pages"), ValidationError);
    }

    SUBCASE("Negative: an empty unit of measurement") {
        CHECK_THROWS_AS(tracker.addHabit("Reading", ""), ValidationError);
    }
}

TEST_CASE("markHabit") {
    Tracker tracker;

    SUBCASE("Positive: mark of completion") {
        int id = tracker.addHabit("Running", "kilometers");
        tracker.markHabit(id, "2026-05-28", 5);
        const auto& marks = tracker.getMarks();
        CHECK(marks.at(id).at("2026-05-28") == 5);
    }

    SUBCASE("Negative: non-existent id") {
        CHECK_THROWS_AS(tracker.markHabit(999, "2026-05-28", 5), NotFoundError);
    }

    SUBCASE("Negative: non-positive quantity") {
        int id = tracker.addHabit("Running", "kilometers");
        CHECK_THROWS_AS(tracker.markHabit(id, "2026-05-28", 0), ValidationError);
        CHECK_THROWS_AS(tracker.markHabit(id, "2026-05-28", -3), ValidationError);
    }

    SUBCASE("Negative: incorrect date format") {
        int id = tracker.addHabit("Running", "kilometers");
        CHECK_THROWS_AS(tracker.markHabit(id, "2026/05/28", 5), ValidationError);
        CHECK_THROWS_AS(tracker.markHabit(id, "28-05-2026", 5), ValidationError);
    }
}

TEST_CASE("getStreak") {
    Tracker tracker;

    SUBCASE("Positive: several days in a row") {
        int id = tracker.addHabit("Water", "glasses");
        tracker.markHabit(id, "2026-05-28", 8);
        tracker.markHabit(id, "2026-05-27", 7);
        tracker.markHabit(id, "2026-05-26", 6);
        int streak = tracker.getStreak(id);
        CHECK(streak == 3);
    }

    SUBCASE("Positive: one day") {
        int id = tracker.addHabit("Water", "glasses");
        tracker.markHabit(id, "2026-05-28", 8);
        int streak = tracker.getStreak(id);
        CHECK(streak == 1);
    }

    SUBCASE("Negative: no marks") {
        int id = tracker.addHabit("Water", "glasses");
        int streak = tracker.getStreak(id);
        CHECK(streak == 0);
    }

    SUBCASE("Negative: the strike is aborted") {
        int id = tracker.addHabit("Water", "glasses");
        tracker.markHabit(id, "2026-05-28", 8);
        tracker.markHabit(id, "2026-05-26", 6);
        int streak = tracker.getStreak(id);
        CHECK(streak == 1);
    }

    SUBCASE("Marginal: marks in reverse order") {
        int id = tracker.addHabit("Meditation", "minutes");
        tracker.markHabit(id, "2026-05-26", 10);
        tracker.markHabit(id, "2026-05-28", 10);
        tracker.markHabit(id, "2026-05-27", 10);
        CHECK(tracker.getStreak(id) == 3);
    }

    SUBCASE("Negative: non-existent id") {
        CHECK_THROWS_AS(tracker.getStreak(999), NotFoundError);
    }
}

TEST_CASE("editMark") {
    Tracker tracker;

    SUBCASE("Positive: editing the mark") {
        int id = tracker.addHabit("Reading", "pages");
        tracker.markHabit(id, "2026-05-28", 30);
        tracker.editMark(id, "2026-05-28", 50);
        const auto& marks = tracker.getMarks();
        CHECK(marks.at(id).at("2026-05-28") == 50);
    }

    SUBCASE("Negative: editing a non-existent mark") {
        int id = tracker.addHabit("Reading", "pages");
        CHECK_THROWS_AS(tracker.editMark(id, "2026-05-28", 30), NotFoundError);
    }
}

TEST_CASE("editHabitName") {
    Tracker tracker;

    SUBCASE("Positive: name change") {
        int id = tracker.addHabit("Old", "pc");
        tracker.editHabitName(id, "New");
        CHECK(tracker.findHabit(id).getName() == "New");
    }

    SUBCASE("Negative: empty name") {
        int id = tracker.addHabit("New", "pc");
        CHECK_THROWS_AS(tracker.editHabitName(id, ""), ValidationError);
    }

    SUBCASE("Negative: non-existent id") {
        CHECK_THROWS_AS(tracker.editHabitName(999, "New"), NotFoundError);
    }
}

TEST_CASE("editHabitUnit") {
    Tracker tracker;

    SUBCASE("Positive: changing the unit of measurement") {
        int id = tracker.addHabit("Habit", "old");
        tracker.editHabitUnit(id, "new");
        CHECK(tracker.findHabit(id).getUnit() == "new");
    }

    SUBCASE("Negative: an empty unit") {
        int id = tracker.addHabit("Habit", "pc");
        CHECK_THROWS_AS(tracker.editHabitUnit(id, ""), ValidationError);
    }
}

TEST_CASE("getHabitStats") {
    Tracker tracker;

    SUBCASE("Positive: counting statistics") {
        int id = tracker.addHabit("Sport", "hours");
        tracker.markHabit(id, "2026-05-26", 2);
        tracker.markHabit(id, "2026-05-27", 3);
        tracker.markHabit(id, "2026-05-28", 5);
        HabitStats stats = tracker.getHabitStats(id);
        CHECK(stats.total_units == 10);
        CHECK(stats.total_days == 3);
        CHECK(stats.avg_per_day == doctest::Approx(3.33333));
    }

    SUBCASE("Positive: no marks") {
        int id = tracker.addHabit("Yoga", "minutes");
        HabitStats stats = tracker.getHabitStats(id);
        CHECK(stats.total_units == 0);
        CHECK(stats.total_days == 0);
        CHECK(stats.avg_per_day == 0.0);
    }

    SUBCASE("Negative: non-existent id") {
        CHECK_THROWS_AS(tracker.getHabitStats(999), NotFoundError);
    }
}

TEST_CASE("getTopHabits") {
    Tracker tracker;

    SUBCASE("Empty tracker") {
        auto top = tracker.getTopHabits(5);
        CHECK(top.empty());
    }

    SUBCASE("One habit") {
        int id = tracker.addHabit("Reading", "pages");
        tracker.markHabit(id, "2026-05-28", 30);
        tracker.markHabit(id, "2026-05-27", 20);
        auto top = tracker.getTopHabits(5);
        CHECK(top.size() == 1);
        CHECK(top[0].first.getName() == "Reading");
        CHECK(top[0].second == 50);
    }

    SUBCASE("Sort in descending order") {
        int id1 = tracker.addHabit("Reading", "pages");
        int id2 = tracker.addHabit("Water", "glasses");
        int id3 = tracker.addHabit("Running", "kilometers");
        tracker.markHabit(id1, "2026-05-28", 10);
        tracker.markHabit(id2, "2026-05-28", 50);
        tracker.markHabit(id3, "2026-05-28", 30);
        auto top = tracker.getTopHabits(3);
        CHECK(top[0].first.getName() == "Water");
        CHECK(top[1].first.getName() == "Running");
        CHECK(top[2].first.getName() == "Reading");
    }

    SUBCASE("Limiting the number of n") {
        int id1 = tracker.addHabit("A", "pc");
        int id2 = tracker.addHabit("B", "pc");
        int id3 = tracker.addHabit("C", "pc");
        tracker.markHabit(id1, "2026-05-28", 100);
        tracker.markHabit(id2, "2026-05-28", 200);
        tracker.markHabit(id3, "2026-05-28", 300);
        auto top = tracker.getTopHabits(1);
        CHECK(top.size() == 1);
        CHECK(top[0].first.getName() == "C");
    }
}

TEST_CASE("findHabit") {
    Tracker tracker;

    SUBCASE("Positive: habit is found") {
        int id = tracker.addHabit("Swimming", "metres");
        const auto& habit = tracker.findHabit(id);
        CHECK(habit.getName() == "Swimming");
        CHECK(habit.getUnit() == "metres");
    }

    SUBCASE("Negative: habit not found") {
        CHECK_THROWS_AS(tracker.findHabit(42), NotFoundError);
    }

    SUBCASE("Negative: negative id") {
        CHECK_THROWS_AS(tracker.findHabit(-1), NotFoundError);
    }
}

TEST_CASE("loadData") {
    Tracker tracker;

    std::vector<Habit> habits;
    habits.emplace_back(5, "Yoga", "minutes");

    std::map<int, std::map<std::string, int>> marks;
    marks[5]["2026-05-28"] = 30;

    tracker.loadData(std::move(habits), std::move(marks));

    CHECK(tracker.getHabits().size() == 1);
    CHECK(tracker.getHabits()[0].getId() == 5);
    CHECK(tracker.getStreak(5) == 1);
}

TEST_CASE("readHabits") {
    const std::string test_file = "test_habits.txt";

    SUBCASE("Positive: correct file") {
        std::ofstream out(test_file);
        out << "1;Reading;Pages\n";
        out << "2;Water;Glasses\n";
        out.close();

        auto habits = readHabits(test_file);
        CHECK(habits.size() == 2);
        CHECK(habits[0].getId() == 1);
        CHECK(habits[0].getName() == "Reading");
        CHECK(habits[0].getUnit() == "Pages");
        CHECK(habits[1].getId() == 2);
        CHECK(habits[1].getName() == "Water");
        CHECK(habits[1].getUnit() == "Glasses");
    }

    SUBCASE("Negative: invalid string format") {
        std::ofstream out(test_file);
        out << "1;Only two fields\n";
        out.close();

        CHECK_THROWS_AS(readHabits(test_file), ParseError);
    }

    SUBCASE("Negative: a non-existent file") {
        CHECK_THROWS_AS(readHabits("nonexistent_file.txt"), FileError);
    }

    std::remove(test_file.c_str());
}

TEST_CASE("writeHabits + readHabits") {
    const std::string test_file = "test_write_habits.txt";

    std::vector<Habit> habits;
    habits.emplace_back(1, "Running", "km");
    habits.emplace_back(2, "Sleep", "hours");

    writeHabits(test_file, habits);
    auto loaded = readHabits(test_file);

    CHECK(loaded.size() == 2);
    CHECK(loaded[0].getId() == 1);
    CHECK(loaded[0].getName() == "Running");
    CHECK(loaded[1].getId() == 2);
    CHECK(loaded[1].getName() == "Sleep");

    std::remove(test_file.c_str());
}