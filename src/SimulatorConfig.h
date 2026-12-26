#include <unordered_set>
#include <map>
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
    std::map<std::string, std::shared_ptr<VariableInfo>> watches;
    // Copy of watched variable names, in the order to print
    std::vector<std::string> watchOrder;
    // Breakpoint instruction addresses
    std::unordered_set<uint16_t> breakpointAddresses;
};