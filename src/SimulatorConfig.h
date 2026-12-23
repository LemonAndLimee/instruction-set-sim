#include <unordered_set>
#include <unordered_map>
#include <memory>
#include <string>

#include "ArchitectureAPI.h"

#pragma once

// Records configuration settings about the current simulation environment, such as watches and
// breakpoints
struct SimulatorConfig
{
    // Watched variables, in string form, mapped to info structs used to keep track of/display
    // their values.
    std::unordered_map<std::string, std::shared_ptr<VariableInfo>> watches;
    // Breakpoint line numbers
    std::unordered_set<size_t> breakpoints;
};