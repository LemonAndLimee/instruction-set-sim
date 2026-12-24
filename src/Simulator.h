#include <memory>

#include "ArchitectureLibrary.h"
#include "SimulatorConfig.h"

#pragma once

// Responsible for main command loop and executing the simulation
class Simulator
{
public:
    Simulator(std::shared_ptr<ArchitectureLibrary> lib, std::vector<std::string>& programLines);

    void commandLoop();

private:
    void runCommand(std::string commandStr);

    // UI commands:
    void executeHelp();
    void executeInfo();
    void executeReset();
    void executeWatch(std::string variable);
    void executeBreakpoint(size_t lineNum);
    void executeStep();

    std::shared_ptr<ArchitectureLibrary> m_archLib;
    std::vector<std::string> m_programLines;
    std::unique_ptr<SimulatorConfig> m_config;
};