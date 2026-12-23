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

// Result of an instruction execution
struct ExecutionResult
{
    bool result;
    unsigned int programCounter;
};

extern "C"
{
/**
 * \brief  Prints information and specs about the architecture. Returns info struct
 *         with common attributes e.g. name, version. If print is set to false, only
 *         the struct is returned, with no print message.
 */
ARCH_EXPORT ArchitectureInfo* ARCH_CALL getArchitectureInfo(bool print);
typedef ArchitectureInfo* (*getArchitectureInfoFn)(bool);

/**
 * \brief  Loads and assembles program string into architecture-specific form.
 *         Handles bit lengths, labels, instruction syntax, etc. Returns success status.
 */
ARCH_EXPORT bool ARCH_CALL loadProgram(const char* programStr);
typedef bool (*loadProgramFn)(const char*);

/**
 * \brief  Resets memories, registers, flags, etc. to default states. Does not reset
 *         currently loaded program.
 */
ARCH_EXPORT void ARCH_CALL reset();
typedef void (*resetFn)();

/**
 * \brief  Runs the next instruction.
 */
ARCH_EXPORT ExecutionResult ARCH_CALL step();
}