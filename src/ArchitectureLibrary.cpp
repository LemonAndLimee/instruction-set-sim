#include <iostream>

#include "ArchitectureLibrary.h"

#ifndef LIBS_PATH
#ifdef _WIN32
#define LIBS_PATH "build/Debug/"
#else
#define LIBS_PATH "build/"
#endif
#endif

/**
 * \brief  Calculates full file name of lib, including any file extensions and
 *         prefixes, e.g. libX.so, or X.dll
 */
static std::string getLibFileName(std::string name)
{
#ifdef _WIN32
    return name + ".dll";
#else
    return "lib" + name + ".so";
#endif 
}

/**
 * \brief  Loads dynamic library representing specific architecture/instr set. Pass the
 *         library name, and the function will create a path with the correct extension.
 */
bool ArchitectureLibrary::load(const std::string& name)
{
    std::string fileName = getLibFileName(name);
    std::string path = LIBS_PATH + fileName;
    std::cout << "Loading architecture library: " + path + "\n";

#ifdef _WIN32
    handle = LoadLibraryA(path.c_str());
#else
    handle = dlopen(path.c_str(), RTLD_NOW);
#endif

    if (handle == nullptr) return false;

    getArchitectureInfo = (getArchitectureInfoFn)(getFunction("getArchitectureInfo"));
    if (!getArchitectureInfo)
    {
        std::cerr << "Error getting architecture information function.\n";
        return false;
    }
    loadProgram = (loadProgramFn)(getFunction("loadProgram"));
    if (!loadProgram)
    {
        std::cerr << "Error getting load program function.\n";
        return false;
    }
    reset = (resetFn)(getFunction("reset"));
    if (!reset)
    {
        std::cerr << "Error getting reset function.\n";
        return false;
    }

    return true;
}

/**
 * \brief  Retrieves function from dynamic library.
 */
void* ArchitectureLibrary::getFunction(const char* name)
{
    if (!handle)
        return nullptr;

#ifdef _WIN32
    return reinterpret_cast<void*>(
        GetProcAddress(handle, name)
    );
#else
    return dlsym(handle, name);
#endif
}

/**
 * \brief  Unloads architecture/instr set library.
 */
void ArchitectureLibrary::unload()
{
    if (!handle)
        return;

#ifdef _WIN32
    FreeLibrary(handle);
#else
    dlclose(handle);
#endif

    handle = nullptr;
}