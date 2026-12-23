#include <iostream>

#include "Simulator.h"

Simulator::Simulator(std::shared_ptr<ArchitectureLibrary> lib, std::vector<std::string>& programLines)
{
    m_archLib = lib;
    m_programLines = programLines;
    m_config = std::make_unique<SimulatorConfig>();
}

/**
 * \brief  Loops waiting for and executing user commands. This becomes the program event loop,
 *         so it is not exited until the program end.
 */
void Simulator::commandLoop()
{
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

/**
 * \brief  Executes command string. If string is not valid command, an error message is
 *         printed (nothing needs returning as the command loop will continue).
 */
void Simulator::runCommand(std::string commandStr)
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

void Simulator::executeHelp()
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

void Simulator::executeInfo()
{
    std::cout << "-----------------------------\n";
    // Call on the architecture library to print information
    m_archLib->m_getArchitectureInfo(true);
    std::cout << "-----------------------------\n";
}

void Simulator::executeReset()
{
    m_archLib->m_reset();
    std::cout << "Reset CPU state.\n";
}

void Simulator::executeWatch(std::string variable)
{
    std::shared_ptr<VariableInfo> varInfo = std::make_shared<VariableInfo>();
    if (!m_archLib->m_getVarInfo(variable.c_str(), varInfo.get())) return;

    if (!m_config->watches.contains(variable))
    {
        m_config->watches[variable] = varInfo;
    }
    std::cout << "Watching variable '" << variable << "'.\n";
    std::cout << "Bit len = " << varInfo->bitLen << "\n";
}

void Simulator::executeBreakpoint(size_t lineNum)
{
    if (m_config->breakpoints.contains(lineNum))
    {
        m_config->breakpoints.erase(lineNum);
        std::cout << "Removed breakpoint on line " << lineNum << ".\n";
    }
    else
    {
        // Line numbers start at 1
        if (lineNum <= 0 || lineNum > m_programLines.size())
        {
            std::cerr << "Line number out of range.\n";
            return;
        }
        m_config->breakpoints.insert(lineNum);
        std::cout << "Breakpoint added on line " << lineNum << ".\n";
    }
}