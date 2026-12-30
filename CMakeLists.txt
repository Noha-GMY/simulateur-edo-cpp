cmake_minimum_required(VERSION 3.10)
project(Simulator)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Exécutable principal
add_executable(Simulator
        main.cpp
        Problem.cpp
        Equation.cpp
        UniformTimeDiscretization.cpp
        Variable.cpp
        Variable.h
        EulerIntegrator.cpp
        EulerIntegrator.h
        RungeKutta2.cpp
        RungeKutta2.h
        Timer.cpp
        Timer.h
)
target_include_directories(Simulator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

find_package(Threads)
target_link_libraries(Simulator Threads::Threads)

# 2. Activation de CTest et test d'intégration
enable_testing()
add_test(structure_test Simulator)

# 3. Configuration de GoogleTest et tests unitaires
find_package(GTest REQUIRED)
include(GoogleTest)

add_executable(unit_tests
        test.cpp
        Problem.cpp
        Equation.cpp
        UniformTimeDiscretization.cpp
        Variable.cpp
        EulerIntegrator.cpp
        RungeKutta2.cpp
        Timer.cpp
)
target_include_directories(unit_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(unit_tests PRIVATE GTest::gtest_main Threads::Threads) #fait le lien avec un excutable de

gtest_discover_tests(unit_tests)