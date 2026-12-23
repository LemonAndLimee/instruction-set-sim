#include <string>
#include <iostream>
#include <sstream>
#include <vector>
#include <stdio.h>

#include "ArchitectureAPI.h"
#include "Instructions.h"

using namespace Instructions;

// Currently loaded program
static Program assembledProgram;

static ArchitectureInfo archInfo = {
    0,      // Version
    "MCV2"  // Name
};

extern "C" ARCH_EXPORT
ArchitectureInfo* getArchitectureInfo()
{
    return &archInfo;
}

extern "C" ARCH_EXPORT
bool loadProgram(const char* programStr)
{
    if (programStr == nullptr)
    {
        std::cerr << "Passed nullptr program string to assemble function.\n";
        return false;
    }
    std::string line;
    std::istringstream stream(programStr);
    std::vector<std::string> lines;
    while (std::getline(stream, line))
    {
        lines.push_back(line);
    }

    if (!assembleProgram(lines, assembledProgram))
    {
        std::cerr << "Failed to assemble program.\n";
        return false;
    }

    return true;
}