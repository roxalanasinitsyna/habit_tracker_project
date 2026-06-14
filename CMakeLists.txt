cmake_minimum_required(VERSION 3.10)
project(HabitTracker)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(habit_tracker
    src/main.cpp
    src/habit.cpp
    src/tracker.cpp
    src/file_io.cpp
    src/cli.cpp
)

target_include_directories(habit_tracker PRIVATE src)

enable_testing()
add_subdirectory(tests)

add_test(NAME habit-tracker-tests COMMAND test_tracker)