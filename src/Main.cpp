#include <iostream>
#include <string>
#include <fstream>

#include "ArchitectureLibrary.h"
#include "Simulator.h"

void printUsage()
{
    std::cout << "usage: simulator [-h | --help] [-q | --quiet] [-a= | --arch=<architecture>] <assembly file>\n";
}

/**
 * \brief  Parses command line arguments and retrieve architecture lib name + assembly file path.
 *         If provided, parses the "quiet" arg, meaning limited print outs on each step.
 *         Outputs them through ptrs. Returns true if successful, false if args could not be
 *         parsed or if the help message was displayed.
 */
bool parseArgs(int argc, char** argv, std::string* libName, std::string* asmFilePath, bool* quiet);

/**
 * \brief  Reads assembly file. Outputs in 2 forms: combined string and list of lines.
 */
bool getProgramString(const std::string& filePath,
                      std::string& programString,
                      std::vector<std::string>& lines);

int main(int argc, char** argv)
{
    std::string archLibName;
    std::string assemblyFile;
    bool isQuiet = false;
    if (parseArgs(argc, argv, &archLibName, &assemblyFile, &isQuiet) != true) return 1;

    std::shared_ptr<ArchitectureLibrary> archLib = std::make_shared<ArchitectureLibrary>();
    if (!archLib->load(archLibName))
    {
        std::cerr << "Failed to load architecture library.\n";
        return 1;
    }

    std::string programString;
    std::vector<std::string> lines;
    if (!getProgramString(assemblyFile, programString, lines)) return 1;

    AssemblyResult assemblyResult = archLib->m_loadProgram(programString.c_str());
    if (assemblyResult.status == false) return 1;
    archLib->m_reset();
    std::cout << "Assembled and loaded program.\n";
    std::cout << "Setup complete, awaiting user input...\n";
    std::cout << "-----------------------------\n";

    // Main program loop
    std::vector<uint16_t> lineAddrs;
    lineAddrs.assign(assemblyResult.lineNumAddrs, assemblyResult.lineNumAddrs + lines.size());
    std::unique_ptr<Simulator> simulator = std::make_unique<Simulator>(archLib, lines,
                                                                       lineAddrs, isQuiet);
    simulator->commandLoop();
    return 0;
}

bool parseArgs(int argc, char** argv, std::string* libName, std::string* asmFilePath, bool* quiet)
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
        else if (argStr == "-q" || argStr == "--quiet")
        {
            *quiet = true;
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

    if (argc == 2)
    {
        std::string argStr = argv[1];
        if (!(argStr == "-h" || argStr == "--help"))
        {
            std::cerr << "Invalid argument count.\n";
        }
        printUsage();
        return false;
    }
    else if (arch.empty() || argc < 2)
    {
        std::cerr << "Invalid arguments / argument count.\n";
        printUsage();
        return false;
    }

    *libName = arch;
    *asmFilePath = argv[argc-1];

    return true;
}

bool getProgramString(
    const std::string& filePath, std::string& programString, std::vector<std::string>& lines
)
{
    std::ifstream file(filePath);
    if (!file.is_open())
    {
        std::cerr << "Error opening file '" + filePath + "'.\n";
        return false;
    }
    programString.clear();
    std::string line;
    while (std::getline(file, line))
    {
        programString = programString + line + "\n";
        lines.push_back(line);
    }
    file.close();

    return true;
}