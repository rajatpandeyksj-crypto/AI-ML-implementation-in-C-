cmake_minimum_required(VERSION 3.14)
project(ExamGenSolver CXX)

# C++17 Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler Optimization Flags
if(MSVC)
    add_compile_options(/W4 /O2)
else()
    add_compile_options(-Wall -Wextra -O3)
endif()

# Create build directory for outputs
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR})

# Include core_solver directory
include_directories(core_solver)

# Build Solver Executable
add_executable(solver core_solver/solver.cpp)

# Print Status Output
message(STATUS "ExamGen C++ Constraint Solver target configured successfully.")
