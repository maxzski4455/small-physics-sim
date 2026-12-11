cmake_minimum_required(VERSION 3.28)
project("Small Physics Sim")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Force C++23 or newer for module support
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Eigen3 REQUIRED NO_MODULE)

# Test simulation exectuable
add_executable(
    sim 
    src/main.cpp 
)
# Target directories
target_include_directories(sim PRIVATE src/modules)
# Link necessary libraries
target_link_libraries(sim PRIVATE Eigen3::Eigen)


# Spring example executable
add_executable(
    simple_spring_example
    src/examples/simple_spring_example.cpp
)

target_include_directories(simple_spring_example PRIVATE src/modules)

target_link_libraries(simple_spring_example PRIVATE Eigen3::Eigen )


