cmake_minimum_required(VERSION 3.28)
project("Small Physics Sim")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Force C++23 or newer for module support
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Eigen3 REQUIRED NO_MODULE)

# For configs
include(FetchContent)
FetchContent_Declare(json URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz)
FetchContent_MakeAvailable(json)


# Library for the simulator
add_library(physics_sim src/core/simulator.cpp)
target_include_directories(physics_sim PUBLIC src)
target_link_libraries(
    simple_spring_example PRIVATE Eigen3::Eigen
    nlohmann_json::nlohmann_json 
)

# Spring example executable
add_executable(
    simple_spring_example
    src/examples/simple_spring_example.cpp
)
target_link_libraries(
    simple_spring_example PRIVATE physics_sim
)

# Pendulum executable
add_executable(
    pendulum_example
    src/examples/pendulum_example.cpp
)
target_link_libraries(
    pendulum_example PRIVATE physics_sim
)



# Sliding puck executable
add_executable(
    puck_example
    src/examples/puck_example.cpp
)

target_link_libraries(
    puck_example PRIVATE physics_sim
)

FetchContent_Declare(Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.4)
FetchContent_MakeAvailable(Catch2)

enable_testing()

add_executable(
    tests
    src/tests/testing_simulator.cpp
)
target_link_libraries(
    tests PRIVATE 
    physics_sim
    Catch2::Catch2WithMain
)
add_test(NAME simulator_tests COMMAND tests)