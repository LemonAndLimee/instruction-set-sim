#include <unordered_set>
#include <string>

#pragma once

// Records configuration settings about the current simulation environment, such as watches and
// breakpoints
struct SimulatorConfig
{
    // Watched variables, in string form
    std::unordered_set<std::string> watches;
    // Breakpoint line numbers
    std::unordered_set<size_t> breakpoints;
};