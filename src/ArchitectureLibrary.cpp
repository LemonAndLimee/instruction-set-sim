#include "ArchitectureLibrary.h"

/**
 * \brief  Loads dynamic library representing specific architecture/instr set.
 */
bool ArchitectureLibrary::load(const std::string& path)
{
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