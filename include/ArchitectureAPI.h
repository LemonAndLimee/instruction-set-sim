#pragma once

#ifdef _WIN32
    #define ARCH_EXPORT __declspec(dllexport)
    #define ARCH_CALL __cdecl
#else
    #define ARCH_EXPORT __attribute__((visibility("default")))
    #define ARCH_CALL
#endif

#include <stdint.h>

struct ArchitectureAPI
{
    uint32_t version;
    const char* name;
};

extern "C"
{
    ARCH_EXPORT ArchitectureAPI* ARCH_CALL
    getArchitectureAPI();
}