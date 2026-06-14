cmake_minimum_required(VERSION 3.10)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

include(FetchContent)

FetchContent_Declare(
    doctest
    GIT_REPOSITORY https://github.com/doctest/doctest.git
    GIT_TAG v2.4.11
)

FetchContent_MakeAvailable(doctest)

add_executable(test_tracker
    test_tracker.cpp
    ../src/habit.cpp
    ../src/tracker.cpp
    ../src/file_io.cpp
)

target_include_directories(test_tracker PRIVATE 
    ../src
    ${doctest_SOURCE_DIR}
)

target_link_libraries(test_tracker PUBLIC doctest)