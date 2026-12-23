#include <iostream>

#include "Utility.h"

bool getIntFromString(std::string string, size_t bitLen, int* out)
{
    int value;
    try
    {
        value = std::stoi(string);
    }
    catch(const std::exception& e)
    {
        std::cerr << "Could not convert value " + string 
            << " to int.\n";
        return false;
    }
    if (value >= (1 << bitLen))
    {
        std::cerr << "Value " + std::to_string(value) 
            << " out of range for bit length.\n";
        return false;
    }
    *out = value;
    return true;
}