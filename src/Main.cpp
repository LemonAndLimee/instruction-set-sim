#include <iostream>
#include <string>

#include "ArchitectureLibrary.h"
#include "ArchitectureAPI.h"

void printUsage()
{
    std::cout << "usage: simulator [-h | --help] [-a= | --arch=<architecture>] <assembly file>\n";
}

/**
 * \brief  Parses command line arguments and retrieve architecture lib name + assembly file path.
 *         Outputs the two as strings. Returns true if successful, false if args could not be
 *         parsed or if the help message was displayed.
 */
bool parseArgs(int argc, char** argv, std::string* libName, std::string* asmFilePath);

int main(int argc, char** argv)
{
    std::string archLibName;
    std::string assemblyFile;
    if (parseArgs(argc, argv, &archLibName, &assemblyFile) != true) return 1;

    ArchitectureLibrary archLib;
    archLib.load(archLibName);

    auto getArchInfo = (ArchitectureInfo*(*)())(archLib.getFunction("getArchitectureInfo"));
    if (!getArchInfo)
    {
        std::cerr << "Error getting architecture information.\n";
        return 1;
    }

    ArchitectureInfo* archInfo = getArchInfo();
    std::cout << "Loaded architecture name = " + std::string(archInfo->name);
    return 0;
}

bool parseArgs(int argc, char** argv, std::string* libName, std::string* asmFilePath)
{
    std::string arch;
    for (size_t index = 1; index < argc-1; index++) // Save last argument for asm file
    {
        std::string argStr = argv[index];
        if (argStr == "-h" || argStr == "--help")
        {
            printUsage();
            return false;
        }
        else if (argStr.starts_with("-a"))
        {
            if (argStr.length() <= 3)
            {
                std::cerr << "No value given for -a argument.\n";
                printUsage();
                return false;
            }
            arch = argStr.substr(3);
        }
        else if (argStr.starts_with("--arch"))
        {
            if (argStr.length() <= 7)
            {
                std::cerr << "No value given for --arch argument.\n";
                printUsage();
                return false;
            }
            arch = argStr.substr(7);
        }
        else
        {
            std::cerr << "Unrecognised argument '" + argStr + "'\n";
            printUsage();
            return false;
        }
    }
    if (arch.empty() || argc == 1)
    {
        std::cerr << "Invalid arguments / argument count.\n";
        printUsage();
        return false;
    }

    *libName = arch;
    *asmFilePath = argv[argc-1];

    return true;
}