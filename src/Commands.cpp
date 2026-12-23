#include <iostream>

#include "Commands.h"

// Currently loaded architecture library
static std::shared_ptr<ArchitectureLibrary> archLib;

/**
 * \brief  Executes command string. If string is not valid command, an error message is
 *         printed (nothing needs returning as the command loop will continue).
 */
static void runCommand(std::string commandStr);

// UI commands:
static void executeHelp();
static void executeInfo();
static void executeReset();

void Commands::commandLoop(std::shared_ptr<ArchitectureLibrary> lib)
{
    archLib = lib;
    std::string commandStr;
    while (true)
    {
        std::cin >> commandStr;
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
    std::cout << "  reset              Resets CPU memory, registers, flags, etc. to default state.\n";
    std::cout << "  watch [var]        Watches a specific variable, to be displayed during pauses. "
        << "E.g. watch R1, watch stack[2]. For variable names see the info command.\n";
    std::cout << "  breakpoint [line]  Sets a breakpoint on the specific line number.\n";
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