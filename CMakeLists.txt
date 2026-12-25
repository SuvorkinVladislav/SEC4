cmake_minimum_required(VERSION 3.20)

project(Kursovaya LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(replacer src/replacer.cpp)
target_include_directories(replacer PUBLIC include)

add_executable(Kursovaya src/main.cpp)
target_link_libraries(Kursovaya PRIVATE replacer)

include(FetchContent)

FetchContent_Declare(googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG 03597a01ee50ed33e9dfd640b249b4be3799d395
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(replacer_tests tests.cpp)
target_link_libraries(replacer_tests PRIVATE replacer GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(replacer_tests)