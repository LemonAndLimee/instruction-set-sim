#pragma once

#include <string>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <dlfcn.h>
#endif

#include "ArchitectureAPI.h"

/**
 * \brief  Helper class for loading dynamic libraries representing architectures/instruction sets.
 *         Compatible for different host operating systems.
 */
class ArchitectureLibrary
{
public:
    bool load(const std::string& name);
    void unload();

    ~ArchitectureLibrary()
    {
        unload();
    }

    // Loaded functions exported by the library
    getArchitectureInfoFn m_getArchitectureInfo;
    loadProgramFn m_loadProgram;
    getLabelAddrFn m_getLabelAddr;
    resetFn m_reset;
    getVarInfoFn m_getVarInfo;
    stepFn m_step;

private:
    void* getFunction(const char* name);

#ifdef _WIN32
    HMODULE handle = nullptr;
#else
    void* handle = nullptr;
#endif
};