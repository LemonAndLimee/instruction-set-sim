#include <iostream>

#include "Commands.h"
#include "SimulatorConfig.h"

// Currently loaded architecture library
static std::shared_ptr<ArchitectureLibrary> archLib;
// Current simulator configuration/environment
static std::unique_ptr<SimulatorConfig> config;

/**
 * \brief  Executes command string. If string is not valid command, an error message is
 *         printed (nothing needs returning as the command loop will continue).
 */
static void runCommand(std::string commandStr);

// UI commands:
static void executeHelp();
static void executeInfo();
static void executeReset();
static void executeWatch(std::string variable);
static void executeBreakpoint(size_t lineNum);

void Commands::commandLoop(std::shared_ptr<ArchitectureLibrary> lib)
{
    // Setup simulator environment
    archLib = lib;
    config = std::make_unique<SimulatorConfig>();

    std::string commandStr;
    while (true)
    {
        std::getline(std::cin, commandStr);
        // Exit is a special case as it breaks the loop to exit the program
        if (commandStr == "exit") break;
        // Otherwise, process and run the command
        runCommand(commandStr);
    }
}

static void runCommand(std::string commandStr)
{
    if (commandStr == "help") executeHelp();
    else if (commandStr == "info") executeInfo();
    else if (commandStr == "reset") executeReset();
    else if (commandStr.starts_with("watch"))
    {
        if (commandStr.size() < 6)
        {
            std::cerr << "Watch command must be called with a variable. For usage, run 'help'\n";
            return;
        }
        std::string varString = commandStr.substr(6);
        executeWatch(varString);
    }
    else if (commandStr.starts_with("breakpoint"))
    {
        if (commandStr.size() < 11)
        {
            std::cerr << "Breakpoint command must be called with a variable. For usage, run 'help'\n";
            return;
        }
        std::string lineNumStr = commandStr.substr(11);
        size_t lineNum;
        try
        {
            lineNum = std::stoi(lineNumStr);
        }
        catch(const std::exception& e)
        {
            std::cerr << "Could not convert '" << lineNumStr << "' to int.\n";
            return;
        }
        executeBreakpoint(lineNum);
    }
    else
    {
        std::cerr << "Unknown command '" + commandStr + "'\n";
    }
}

static void executeHelp()
{
    std::cout << "-----------------------------\n";
    std::cout << "User Commands:\n";
    std::cout << "  help               Prints this message.\n";
    std::cout << "  info               Prints specs about the loaded architecture, including variable "
        << "names available to watch.\n";
    std::cout << "  reset              Resets CPU memory, registers, flags, etc. to default state. "
        << "This does not reset the loaded program or any watches/breakpoints.\n";
    std::cout << "  watch [var]        Watches a specific variable, to be displayed during pauses. "
        << "For variable names see the info command.\n";
    std::cout << "  breakpoint [line]  Adds/removes a breakpoint on the specific line number.\n";
    std::cout << "  step               Runs the single next instruction.\n";
    std::cout << "  run                Runs program until the end or the next breakpoint.\n";
    std::cout << "  script [file]      Runs script containing 1 or more of these commands.\n";
    std::cout << "  exit               Exit the simulation.\n";
    std::cout << "-----------------------------\n";
}

static void executeInfo()
{
    std::cout << "-----------------------------\n";
    // Call on the architecture library to print information
    archLib->getArchitectureInfo(true);
    std::cout << "-----------------------------\n";
}

static void executeReset()
{
    archLib->reset();
    std::cout << "Reset CPU state.\n";
}

static void executeWatch(std::string variable)
{
    if (!config->watches.contains(variable))
    {
        config->watches.insert(variable);
    }
    std::cout << "Watching variable '" << variable << "'.\n";
}

static void executeBreakpoint(size_t lineNum)
{
    if (config->breakpoints.contains(lineNum))
    {
        config->breakpoints.erase(lineNum);
        std::cout << "Removed breakpoint on line " << lineNum << ".\n";
    }
    else
    {
        config->breakpoints.insert(lineNum);
        std::cout << "Breakpoint added on line " << lineNum << ".\n";
    }
}