#include <memory>

#include "ArchitectureLibrary.h"
#include "SimulatorConfig.h"

#pragma once

// Responsible for main command loop and executing the simulation
class Simulator
{
public:
    Simulator(std::shared_ptr<ArchitectureLibrary> lib,
              std::vector<std::string>& programLines,
              std::vector<int>& lineAddrs,
              bool isQuiet);

    void commandLoop();

private:
    bool runCommand(std::string commandStr);

    // UI commands:
    void executeHelp();
    void executeInfo();
    void executeReset();
    void executeWatch(std::string variable);
    void executeBreakpoint(size_t lineNum);
    void executeBreakpoint(std::string label);
    ExecutionResult executeStep();
    void executeRun();
    bool executeScript(std::string script);
    void executeWrite(std::string variable, int value);
    void executeRead(std::string variable, std::string outFile);

    void printWatchedVars();

    std::shared_ptr<ArchitectureLibrary> m_archLib;
    std::vector<std::string> m_programLines;
    std::vector<int> m_lineAddrs;
    std::unique_ptr<SimulatorConfig> m_config;

    // If true, doesn't print watched vars on each step
    bool m_isQuiet;

    size_t m_currentLineNum;
    bool m_isHalted; // Is the program in a halt state?
    size_t m_cycleCount;
};