cmake_minimum_required(VERSION 3.20)
project(Kursovaya LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(replacer src/replacer.cpp)
target_include_directories(replacer PUBLIC include)

add_executable(Kursovaya src/main.cpp)
target_link_libraries(Kursovaya PRIVATE replacer)

if(MSVC)
    target_compile_options(replacer PRIVATE /utf-8)
    target_compile_options(Kursovaya PRIVATE /utf-8)
endif()

include(CTest)
if(BUILD_TESTING)
    find_package(GTest CONFIG QUIET)

    if(NOT GTest_FOUND)
        include(FetchContent)
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
        set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

        FetchContent_Declare(googletest
                GIT_REPOSITORY https://github.com/google/googletest.git
                GIT_TAG 03597a01ee50ed33e9dfd640b249b4be3799d395
        )
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(replacer_tests tests.cpp)
    target_link_libraries(replacer_tests PRIVATE replacer GTest::gtest_main)

    if(MSVC)
        target_compile_options(replacer_tests PRIVATE /utf-8)
    endif()

    include(GoogleTest)
    gtest_discover_tests(replacer_tests)
endif()