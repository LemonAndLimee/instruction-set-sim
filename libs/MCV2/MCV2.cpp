#include "ArchitectureAPI.h"

ArchitectureAPI api = {
    0,      // Version
    "MCV2"  // Name
};

extern "C" ARCH_EXPORT
ArchitectureAPI* getArchitectureAPI()
{
    return &api;
}