cmake_minimum_required(VERSION 3.16)
project(Lab1AvlSet LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

function(EnableWarnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /utf-8)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

add_library(LabCore STATIC core/MyString.cpp core/Serialization.cpp)
target_include_directories(LabCore PUBLIC core interfaces domain tree container ui)
EnableWarnings(LabCore)

add_executable(lab1 ui/ConsoleApp.cpp)
target_link_libraries(lab1 PRIVATE LabCore)
EnableWarnings(lab1)

if(WIN32)
    add_executable(Lab1Gui WIN32 ui/GuiApp.cpp)
    target_link_libraries(Lab1Gui PRIVATE LabCore user32 gdi32)
    if(MINGW)
        target_link_options(Lab1Gui PRIVATE -static -static-libgcc -static-libstdc++)
    endif()
    EnableWarnings(Lab1Gui)
endif()

add_executable(BenchmarkApp benchmark/Benchmark.cpp)
target_link_libraries(BenchmarkApp PRIVATE LabCore)
EnableWarnings(BenchmarkApp)

include(CTest)
if(BUILD_TESTING)
    find_package(GTest CONFIG QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
        FetchContent_Declare(googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.15.2
            GIT_SHALLOW TRUE)
        FetchContent_MakeAvailable(googletest)
    endif()
    add_executable(lab1_tests
        tests/CoreTests.cpp
        tests/AvlTests.cpp
        tests/SetTests.cpp
        tests/DomainTests.cpp
        tests/EnumeratorTests.cpp
        tests/ConsoleTests.cpp
        tests/GuiModelTests.cpp)
    target_link_libraries(lab1_tests PRIVATE LabCore GTest::gtest_main)
    EnableWarnings(lab1_tests)
    include(GoogleTest)
    gtest_discover_tests(lab1_tests)
endif()
