#include <string>
#include <iostream>
#include <sstream>
#include <vector>

#include "ArchitectureAPI.h"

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
void assemble(const char* program, AssemblyResult* result)
{
    if (result == nullptr)
    {
        std::cerr << "Passed nullptr result struct to assemble function.\n";
        return;
    }
    else if (program == nullptr)
    {
        std::cerr << "Passed nullptr program string to assemble function.\n";
        result->result = false;
        return;
    }
    std::string line;
    std::istringstream stream(program);
    std::vector<std::string> lines;

    while (std::getline(stream, line))
    {
        lines.push_back(line);
    }

    std::cout << lines.size();
}