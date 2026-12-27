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

struct AssemblyResult
{
    bool status;
    // Array of instruction addresses corresponding to line numbers.
    // Corresponding addr = array[line num - 1]
    int* lineNumAddrs;
};

// Data type of a watched variable
enum VarDType
{
    UINT8_T,
    UINT16_T,
    UINT32_T
};

struct VariableInfo
{
    void* pointer;
    // Data type storing the variable (used for conversion).
    // Not equivalent to the bit lengths of the field in the CPU.
    VarDType dataType;
};

// Result of a single instruction execution.
struct ExecutionResult
{
    // True if successful, false to stop execution if error or halt
    bool status;
    // The next line number, derived from the next PC value. Used to
    // stop in case of breakpoints.
    size_t nextLineNum;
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
ARCH_EXPORT AssemblyResult ARCH_CALL loadProgram(const char* programStr);
typedef AssemblyResult (*loadProgramFn)(const char*);

/**
 * \brief  Returns address corresponding to branch label (used for breakpoints). Returns -1
 *         if label can't be resolved.
 */
ARCH_EXPORT int ARCH_CALL getLabelAddr(const char* label);
typedef int (*getLabelAddrFn)(const char*);

/**
 * \brief  Resets memories, registers, flags, etc. to default states. Does not reset
 *         currently loaded program.
 */
ARCH_EXPORT void ARCH_CALL reset();
typedef void (*resetFn)();

/**
 * \brief  Retrieves information about a variable, to be used by the simulator code.
 *         Contains pointer to variable, as well as the number of bytes used by the
 *         data type storing it.
 *         If the variable string is invalid, it will return false.
 */
ARCH_EXPORT bool ARCH_CALL getVarInfo(const char* variable, VariableInfo* info);
typedef bool (*getVarInfoFn)(const char*, VariableInfo*);

/**
 * \brief  Runs the next instruction. Returns true for a successful instruction
 *         execution, and false for error or a no-op to stop the program.
 */
ARCH_EXPORT ExecutionResult ARCH_CALL step();
typedef ExecutionResult (*stepFn)();
}