#pragma once

#include <string>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <dlfcn.h>
#endif

/**
 * \brief  Helper class for loading dynamic libraries representing architectures/instruction sets.
 *         Compatible for different host operating systems.
 */
class ArchitectureLibrary
{
public:
    bool load(const std::string& path);
    void* getFunction(const char* name);
    void unload();

    ~ArchitectureLibrary()
    {
        unload();
    }

private:
#ifdef _WIN32
    HMODULE handle = nullptr;
#else
    void* handle = nullptr;
#endif
};