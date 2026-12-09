cmake_minimum_required(VERSION 3.28)
project("Small Physics Sim")
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Force C++23 or newer for module support
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Define your executable in the app folder
add_executable(
    sim 
    src/main.cpp 
)

# Target directories
target_include_directories(
    sim PRIVATE src/modules
    /usr/local/include 
)

target_link_directories(sim PRIVATE /usr/local/lib)

find_package(Eigen3 REQUIRED NO_MODULE)

target_link_libraries(sim PRIVATE
    Eigen3::Eigen
    "-framework CoreVideo"
    "-framework IOKit"
    "-framework Cocoa"
    "-framework GLUT"
    "-framework OpenGL"
)
