#include <iostream>

#include "ArchitectureLibrary.h"

#ifndef LIBS_PATH
#define LIBS_PATH "build/Debug/"
#endif

static std::string getLibExtension()
{
#ifdef _WIN32
    return ".dll";
#elif __APPLE__
    return ".dylib";
#else
    return ".so";
#endif 
}

/**
 * \brief  Loads dynamic library representing specific architecture/instr set. Pass the
 *         library name, and the function will create a path with the correct extension.
 */
bool ArchitectureLibrary::load(const std::string& name)
{
    std::string extension = getLibExtension();
    std::string path = LIBS_PATH + name + extension;
    std::cout << "Loading architecture library: " + path + "\n";

#ifdef _WIN32
    handle = LoadLibraryA(path.c_str());
#else
    handle = dlopen(path.c_str(), RTLD_NOW);
#endif

    return handle != nullptr;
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