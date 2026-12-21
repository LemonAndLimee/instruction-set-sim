#pragma once

#ifdef _WIN32
    #define ARCH_EXPORT __declspec(dllexport)
    #define ARCH_CALL __cdecl
#else
    #define ARCH_EXPORT __attribute__((visibility("default")))
    #define ARCH_CALL
#endif

#include <stdint.h>

// Information about the specific architecture library
struct ArchitectureInfo
{
    uint32_t version;
    const char* name;
};

// Result of assembling a program string into architecture-specific program representation
struct AssemblyResult
{
    bool result;
    void* program;
};

// Result of an instruction execution
struct ExecutionResult
{
    bool result;
    unsigned int programCounter;
};

extern "C"
{
/**
 * \brief  Returns info about the current architecture, e.g. name, version.
 */
ARCH_EXPORT ArchitectureInfo* ARCH_CALL getArchitectureInfo();
typedef ArchitectureInfo* (*getArchitectureInfoFn)();

/**
 * \brief  Assembles program string into architecture-specific form. Handles bit lengths,
 *         labels, instruction syntax, etc. Outputs struct containing result code and pointer
 *         to program.
 */
ARCH_EXPORT void ARCH_CALL assemble(const char* program, AssemblyResult* result);
typedef void (*assembleFn)(const char*, AssemblyResult*);

/**
 * \brief  Sets up memories and loads program of instructions. Sets registers, flags, etc. to
 *         startup states.
 */
ARCH_EXPORT void ARCH_CALL initialise(void* program);

/**
 * \brief  Runs the next instruction.
 */
ARCH_EXPORT ExecutionResult ARCH_CALL step();
}