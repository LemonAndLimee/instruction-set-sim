cmake_minimum_required(VERSION 3.20)

project(InstructionSimulator)

set(CMAKE_CXX_STANDARD 20)

# Core simulator
add_executable(simulator
    src/Main.cpp
    src/ArchitectureLibrary.cpp
)
target_include_directories(simulator
    PRIVATE src
    PRIVATE include
)
target_link_libraries(simulator PRIVATE ${CMAKE_DL_LIBS})
target_compile_definitions(simulator PUBLIC LIBS_PATH="build/Debug/")


# Minecraft CPU V2 Library
add_library(MCV2 MODULE
    libs/MCV2/MCV2.cpp
)
target_include_directories(MCV2 PRIVATE include)