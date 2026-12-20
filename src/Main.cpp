#include <iostream>

#include "ArchitectureLibrary.h"
#include "ArchitectureAPI.h"

int main(int argc, char** argv)
{
    std::cout << "Hello world!\n";

    ArchitectureLibrary mcv2Lib;
    mcv2Lib.load("./build/Debug/MCV2.dll");
    auto getApiFn = (ArchitectureAPI*(*)())(mcv2Lib.getFunction("getArchitectureAPI"));
    if (!getApiFn) std::cout << "Error getting API fn.\n";
    else
    {
        ArchitectureAPI* api = getApiFn();
        std::cout << api->name;
    }
}