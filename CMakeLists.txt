cmake_minimum_required(VERSION 3.20)

project(InstructionSimulator)

set(CMAKE_CXX_STANDARD 20)

# Core simulator
add_executable(simulator
    src/Main.cpp
    src/ArchitectureLibrary.cpp
    src/Simulator.cpp
)
target_include_directories(simulator
    PRIVATE src
    PRIVATE include
)
target_link_libraries(simulator PRIVATE ${CMAKE_DL_LIBS})


# Minecraft CPU V2 Library
add_library(MCV2 MODULE
    architectures/MCV2/MCV2.cpp
    architectures/MCV2/Instructions.cpp
    architectures/MCV2/Utility.cpp
    architectures/MCV2/CPU.cpp
)
target_include_directories(MCV2
    PRIVATE include
    PRIVATE architectures/MCV2
)