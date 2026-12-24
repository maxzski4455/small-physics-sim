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

# Spring example executable
add_executable(
    simple_spring_example
    src/examples/simple_spring_example.cpp
    src/modules/simulator.cpp
)
target_include_directories(simple_spring_example PRIVATE src/modules)

target_link_libraries(
    simple_spring_example PRIVATE Eigen3::Eigen
    nlohmann_json::nlohmann_json
)

# Pendulum executable
add_executable(
    pendulum_example
    src/examples/pendulum_example.cpp
    src/modules/simulator.cpp
)
target_include_directories(pendulum_example PRIVATE src/modules)

target_link_libraries(
    pendulum_example PRIVATE
    Eigen3::Eigen
    nlohmann_json::nlohmann_json
)



# Sliding puck executable
add_executable(
    puck_example
    src/examples/puck_example.cpp
    src/modules/simulator.cpp
)

target_include_directories(puck_example PRIVATE src/modules)

target_link_libraries(
    puck_example PRIVATE
    Eigen3::Eigen
    nlohmann_json::nlohmann_json
)

FetchContent_Declare(Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.5.4)
FetchContent_MakeAvailable(Catch2)

enable_testing()

add_executable(
    tests
    src/tests/testing_simulator.cpp
    src/modules/simulator.cpp
)
target_include_directories(tests PRIVATE src/modules)
target_link_libraries(
    tests PRIVATE 
    Catch2::Catch2WithMain
    Eigen3::Eigen nlohmann_json::nlohmann_json
)
add_test(NAME simulator_tests COMMAND tests)