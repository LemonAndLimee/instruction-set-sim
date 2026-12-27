#include <stdint.h>
#include <string>
#include <vector>
#include <memory>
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

    std::string getOpcodeString();
    std::string getPrettyString();
};
typedef std::shared_ptr<Instruction> InstructionPtr;


#define INSTR_ADDR_LEN 12

// Represents a program written in permanent storage
// Addressing starts from 0, so we can just use the index within the instructions list
struct Program
{
    // List of instructions, where index = instr addr
    std::vector<InstructionPtr> instructions;
    // List of addresses corresponding to each written line (including empty and comments)
    // Instr addr = item at index [line num - 1]
    // This is used for breakpoints
    // Store as ints because it is for returning to the main code, which doesn't know what
    // dtype we are using.
    std::vector<int> lineAddresses;
    // Map of labels to instruction addresses, resolved as the program is assembled.
    std::unordered_map<std::string, int> labelAddresses;
};

/**
 * \brief  Converts assembly text file into program representation.
 */
bool assembleProgram(std::vector<std::string> lineStrings, Program& program);

/**
 * \brief  Converts instruction struct into 18-bit compact form, as it would be stored in RAM.
 */
uint32_t instructionToCompact(InstructionPtr instruction);
/**
 * \brief  Converts compact 18-bit instruction to struct with easily accessible opcode, operands.
 */
InstructionPtr compactToInstruction(uint32_t compact);

}