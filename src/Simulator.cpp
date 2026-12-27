#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>

#include "Simulator.h"

Simulator::Simulator(
    std::shared_ptr<ArchitectureLibrary> lib, std::vector<std::string>& programLines,
    std::vector<int>& lineAddrs, bool isQuiet
)
{
    m_archLib = lib;
    m_programLines = programLines;
    m_lineAddrs = lineAddrs;
    m_config = std::make_unique<SimulatorConfig>();

    m_isQuiet = isQuiet;

    m_currentLineNum = 1;
    m_isHalted = false;
    m_cycleCount = 0;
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
        // If false is returned, break the loop to exit the program.
        bool continueLoop = runCommand(commandStr);
        if (!continueLoop) break;
    }
}

/**
 * \brief  Executes command string. If string is not valid command, an error message is
 *         printed (nothing needs returning as the command loop will continue). Returns true
 *         to keep running command loop, or false to exit the program.
 */
bool Simulator::runCommand(std::string commandStr)
{
    if (commandStr == "exit") return false;
    if (commandStr == "help") executeHelp();
    else if (commandStr == "info") executeInfo();
    else if (commandStr == "reset") executeReset();
    else if (commandStr.starts_with("watch"))
    {
        if (commandStr.size() < 6)
        {
            std::cerr << "Watch command must be called with a variable. For usage, run 'help'\n";
            return true;
        }
        std::string varString = commandStr.substr(6);
        executeWatch(varString);
    }
    else if (commandStr.starts_with("breakpoint"))
    {
        if (commandStr.size() < 11)
        {
            std::cerr << "Breakpoint command must be called with a variable. For usage, run 'help'\n";
            return true;
        }
        std::string argStr = commandStr.substr(11);
        try
        {
            size_t lineNum = std::stoi(argStr);
            executeBreakpoint(lineNum);
        }
        catch(const std::exception& e)
        {
            executeBreakpoint(argStr);
        }
    }
    else if (commandStr == "step") executeStep();
    else if (commandStr == "run") executeRun();
    else if (commandStr.starts_with("script"))
    {
        if (commandStr.size() < 7)
        {
            std::cerr << "Script command must be called with a file path. For usage, run 'help'\n";
            return true;
        }
        std::string script = commandStr.substr(7);
        bool continueProgram = executeScript(script);
        return continueProgram;
    }
    else if (commandStr.starts_with("write"))
    {
        if (commandStr.size() < 6)
        {
            std::cerr << "Write command must be called with arguments. For usage, run 'help'\n";
            return true;
        }
        std::string argStr = commandStr.substr(6);
        size_t spaceIndex = argStr.find(" ");
        if (spaceIndex == std::string::npos)
        {
            std::cerr << "Must provide two arguments. For usage, run 'help'\n";
            return true;
        }

        std::string varString = argStr.substr(0, spaceIndex);
        std::string valueString = argStr.substr(spaceIndex+1);
        executeWrite(varString, std::stoi(valueString));
    }
    else if (commandStr.starts_with("read"))
    {
        if (commandStr.size() < 5)
        {
            std::cerr << "Read command must be called with arguments. For usage, run 'help'\n";
            return true;
        }
        std::string argStr = commandStr.substr(5);
        size_t spaceIndex = argStr.find(" ");
        if (spaceIndex == std::string::npos)
        {
            std::cerr << "Must provide two arguments. For usage, run 'help'\n";
            return true;
        }

        std::string varString = argStr.substr(0, spaceIndex);
        std::string filePath = argStr.substr(spaceIndex+1);
        executeRead(varString, filePath);
    }
    else
    {
        std::cerr << "Unknown command '" + commandStr + "'\n";
    }
    return true;
}

void Simulator::executeHelp()
{
    std::cout << "-----------------------------\n";
    std::cout << "User Commands:\n";
    std::cout << "  help                     Prints this message.\n";
    std::cout << "  info                     Prints specs about the loaded architecture, including variable "
        << "names available to watch.\n";
    std::cout << "  reset                    Resets CPU memory, registers, flags, etc. to default state. "
        << "This does not reset the loaded program or any watches/breakpoints.\n";
    std::cout << "  watch [var]              Watches a specific variable, to be displayed during pauses. "
        << "For variable names see the info command.\n";
    std::cout << "  breakpoint [line|label]  Adds/removes a breakpoint on the specific line number or branch label.\n";
    std::cout << "  step                     Runs the single next instruction.\n";
    std::cout << "  run                      Runs program until the end or the next breakpoint.\n";
    std::cout << "  script [file]            Runs script containing 1 or more of these commands.\n";
    std::cout << "  write [var] [value]      Writes to a given variable. Value must fit within the variable size.\n";
    std::cout << "  read [var] [file]        Reads a variable value, and appends it on a new line to a text file.\n";
    std::cout << "  exit                     Exit the simulation.\n";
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
    m_currentLineNum = 1;
    m_isHalted = false;
    m_cycleCount = 0;
    std::cout << "Reset CPU state.\n";
}

void Simulator::executeWatch(std::string variable)
{
    std::shared_ptr<VariableInfo> varInfo = std::make_shared<VariableInfo>();
    if (!m_archLib->m_getVarInfo(variable.c_str(), varInfo.get())) return;

    if (!m_config->watches.contains(variable))
    {
        m_config->watches[variable] = varInfo;
        m_config->watchOrder.push_back(variable);
    }
    std::cout << "Watching variable '" << variable << "'.\n";
}

void Simulator::executeBreakpoint(size_t lineNum)
{
    if (lineNum <= 0 || lineNum > m_lineAddrs.size())
    {
        std::cerr << "Out of range line num for breakpoint: " << lineNum << "\n";
        return;
    }
    int breakpointAddr = m_lineAddrs[lineNum-1];

    if (m_config->breakpointAddresses.contains(breakpointAddr))
    {
        m_config->breakpointAddresses.erase(breakpointAddr);
        std::cout << "Removed breakpoint on line " << lineNum << ".\n";
    }
    else
    {
        m_config->breakpointAddresses.insert(breakpointAddr);
        std::cout << "Breakpoint added on line " << lineNum << ".\n";
    }
}

void Simulator::executeBreakpoint(std::string label)
{
    int labelAddr = m_archLib->m_getLabelAddr(label.c_str());
    if (labelAddr < 0)
    {
        std::cerr << "Failed to add breakpoint: invalid label.\n";
        return;
    }

    if (m_config->breakpointAddresses.contains(labelAddr))
    {
        m_config->breakpointAddresses.erase(labelAddr);
        std::cout << "Removed breakpoint for label " << label << ".\n";
    }
    else
    {
        m_config->breakpointAddresses.insert(labelAddr);
        std::cout << "Breakpoint added for label " << label << ", addr " << labelAddr << ".\n";
    }
}

/**
 * \brief  Gets variable in string form, interpreting the pointer based on the
 *         stated bit length. Pads string with spaces until it reaches the stringLen
 *         argument (if arg is set to 0, no padding is added).
 *         If hex is true, formats as hex digits; else, as decimal.
 */
static std::string getVarString(
    std::shared_ptr<VariableInfo> info, size_t stringLen, bool inHex
)
{
    std::stringstream ss;
    // Currently the only supported bit lens are 8, 16, 32
    if (info->dataType == UINT8_T)
    {
        uint8_t* valuePtr = (uint8_t*)(info->pointer);
        uint8_t value = *valuePtr;
        if (inHex) ss << "0x" << std::hex << std::setw(2) << std::setfill('0') << (int)value;
        else ss << std::dec << (int)value;
    }
    else if (info->dataType== UINT16_T)
    {
        uint16_t* valuePtr = (uint16_t*)(info->pointer);
        uint16_t value = *valuePtr;
        if (inHex) ss << "0x" << std::hex << std::setw(4) << std::setfill('0') << (int)value;
        else ss << std::dec << (int)value;
    }
    else if (info->dataType == UINT32_T)
    {
        uint32_t* valuePtr = (uint32_t*)(info->pointer);
        uint32_t value = *valuePtr;
        if (inHex) ss << "0x" << std::hex << std::setw(8) << std::setfill('0') << (int)value;
        else ss << std::dec << (int)value;
    }
    else
    {
        std::cerr << "Unknown var data type: enum code = " << info->dataType << "\n";
    }

    std::string string = ss.str();
    while (string.size() < stringLen) string = string + " ";
    return string;
}

void Simulator::printWatchedVars()
{
    for (std::string var : m_config->watchOrder)
    {
        std::string varPrint = var + ":";
        // Pad var name string to 15 chars
        while (varPrint.size() < 15) varPrint = varPrint + " ";
    
        std::shared_ptr<VariableInfo> info = m_config->watches[var];
        // Print as var name:    hex value    decimal value
        std::cout << varPrint << "    ";
        // Pad hex value strings to 10 chars
        std::cout << getVarString(info, 10, true);
        std::cout << "    ";
        // Don't need to pad decimal strings since there is nothing after
        std::cout << getVarString(info, 0, false);
        std::cout << "\n";
    }
}

// Returns true if there are more instructions to execute, or false if
// there was a halt operation or an error
ExecutionResult Simulator::executeStep()
{
    if (!m_isHalted) m_cycleCount++;
    std::cout << "-----------------------------\n";
    std::cout << "Line " << m_currentLineNum << ": " << m_cycleCount << " cycles\n";
    ExecutionResult result = m_archLib->m_step();
    if (!m_isQuiet)
    {
        // Print watched vars
        printWatchedVars();
        std::cout << "-----------------------------\n";
    }
    if (result.status == true) m_currentLineNum = result.nextLineNum;
    else m_isHalted = true;
    return result;
}

void Simulator::executeRun()
{
    while (true)
    {
        ExecutionResult result = executeStep();
        if (result.status == false) break;
        uint16_t nextAddr = m_lineAddrs[result.nextLineNum-1];
        if (m_config->breakpointAddresses.contains(nextAddr))
        {
            std::cout << "Breakpoint!\n";
            break;
        }
    }
}

// Returns false if any of the script's commands call to exit the program
bool Simulator::executeScript(std::string script)
{
    std::ifstream file(script);
    if (!file.is_open())
    {
        std::cerr << "Error opening file '" + script + "'.\n";
        return true;
    }

    std::vector<std::string> scriptLines;
    std::string line;
    while (std::getline(file, line))
    {
        if (line.size() > 0)
        {
            if (line[0] != '#') scriptLines.push_back(line);
        }
    }
    file.close();

    for (std::string command : scriptLines)
    {
        bool continueProgram = runCommand(command);
        if (!continueProgram) return false;
    }
    return true;
}

void Simulator::executeWrite(std::string variable, int value)
{
    VariableInfo varInfo;
    if (!m_archLib->m_getVarInfo(variable.c_str(), &varInfo))
    {
        std::cerr << "Could not find variable to write to.\n";
        return;
    }
    void* varPtr = varInfo.pointer;
    VarDType dataType = varInfo.dataType;

    if (dataType == UINT8_T)
    {
        uint8_t* ptr = (uint8_t*)varPtr;
        if (value < 0 || value > 0xFF)
        {
            std::cerr << "Write value out of range.\n";
            return;
        }
        *ptr = value;
    }
    else if (dataType == UINT16_T)
    {
        uint16_t* ptr = (uint16_t*)varPtr;
        if (value < 0 || value > 0xFFFF)
        {
            std::cerr << "Write value out of range.\n";
            return;
        }
        *ptr = value;
    }
    else if (dataType == UINT32_T)
    {
        uint32_t* ptr = (uint32_t*)varPtr;
        if (value < 0 || value > 0xFFFFFFFF)
        {
            std::cerr << "Write value out of range.\n";
            return;
        }
        *ptr = value;
    }
    else
    {
        std::cerr << "Unknown variable data type: enum code = " << dataType << "\n";
        return;
    }
}

void Simulator::executeRead(std::string variable, std::string outFile)
{
    std::shared_ptr<VariableInfo> varInfo = std::make_shared<VariableInfo>();
    if (!m_archLib->m_getVarInfo(variable.c_str(), varInfo.get()))
    {
        std::cerr << "Could not find variable to write to.\n";
        return;
    }
    // Get var string in hex
    std::string varString = getVarString(varInfo, 0, true);

    std::ofstream outStream;
    outStream.open(outFile, std::ios::app);
    if (!outStream)
    {
        // Could not find file, try creating it
        outStream.open(outFile);
        if (!outStream)
        {
            std::cerr << "Could not open/create file.\n";
            return;
        }
    }
    outStream << varString << "\n";
    outStream.close();
}