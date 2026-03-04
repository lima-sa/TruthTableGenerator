cmake_minimum_required(VERSION 3.15)
project(TruthTableGenerator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Основная программа
add_executable(truthtable
    src/main.cpp
    src/evaluator.cpp
    src/ui.cpp
)

target_include_directories(truthtable PRIVATE src)

option(BUILD_TESTS "Build unit tests" ON)

if(BUILD_TESTS)
    enable_testing()

    add_executable(tests
        tests/test_evaluator.cpp
        src/evaluator.cpp
    )

    target_include_directories(tests PRIVATE src tests)


    add_test(NAME EvaluatorUnitTests COMMAND tests)
endif()