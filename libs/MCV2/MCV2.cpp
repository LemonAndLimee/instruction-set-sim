#include "ArchitectureAPI.h"

ArchitectureInfo archInfo = {
    0,      // Version
    "MCV2"  // Name
};

extern "C" ARCH_EXPORT
ArchitectureInfo* getArchitectureInfo()
{
    return &archInfo;
}