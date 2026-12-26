#include <string>
#include <stdint.h>

#pragma once

/**
 * \brief  Attempts to convert string to int, and validates it fits within required bit
 *         length.
 */
bool getIntFromString(std::string string, size_t bitLen, int* out);