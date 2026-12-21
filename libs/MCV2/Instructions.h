#include <stdint.h>
#include <string>
#include <vector>
#include <unordered_map>

#pragma once

namespace Instructions
{

#define OPCODE_LEN 6
#define OPERAND_LEN 4

struct Instruction
{
    // Smallest data type to represent them is 8 bits
    uint8_t opcode;
    uint8_t op1;
    uint8_t op2;
    uint8_t op3;
};

#define INSTR_ADDR_LEN 12

// Represents a program written in permanent storage
// Addressing starts from 0, so we can just use the index within the instructions list
struct Program
{
    // List of instructions, where index = instr addr
    std::vector<Instruction> instructions;
    // List of addresses corresponding to each written line (including empty and comments)
    // Instr addr = item at index [line num - 1]
    // This is used for breakpoints
    std::vector<uint16_t> lineAddresses;
};


/**
 * \brief  Converts instruction string and populates output struct. This function should only be
 *         passed valid instruction strings, not comments or labels.
 */
bool decodeInstructionString(std::string string, Instruction& instruction);

}