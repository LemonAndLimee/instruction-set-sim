#include <unordered_map>
#include <iostream>
#include <sstream>

#include "Instructions.h"
#include "Utility.h"

using namespace Instructions;

// Map of labels to instruction addresses, resolved as the program is assembled.
static std::unordered_map<std::string, uint16_t> labelAddresses;
// Map of labels to instructions that use them. Used during the first pass, where
// a label may not be known yet.
static std::unordered_map<std::string, std::vector<InstructionPtr>> labelUses;

// Opcode strings to their numeric representations
static const std::unordered_map<std::string, uint8_t> opcodes = {
    {"HLT",  0},
    {"ADD",  1},
    {"ADDI", 2},
    {"SUB",  3},
    {"AND",  4},
    {"OR",   5},
    {"NAND", 6},
    {"NOR",  7},
    {"XOR",  8},
    {"NOT",  9},
    {"RS",   10},
    {"LS",   11},
    {"CMP",  12},
    {"LD",   13},
    {"LDI",  14},
    {"STR",  15},
    {"BRU",  16},
    {"BRE",  17},
    {"BRNE", 18},
    {"BRGE", 19},
    {"BRLT", 20},
    {"CALL", 21},
    {"RETN", 22},
    {"PTW",  23},
    {"PTR",  24},
};

std::string Instructions::Instruction::getOpcodeString()
{
    std::string string;
    // Find opcode string
    for (auto pair : opcodes)
    {
        if (pair.second == opcode)
        {
            string = pair.first;
            return string;
        }
    }
    std::cerr << "Unknown opcode " << (int)opcode << "\n";
    return string;
}

std::string Instructions::Instruction::getPrettyString()
{
    std::string string = getOpcodeString();
    string = (string + " " + std::to_string((int)op1) + " " + std::to_string((int)op2)
              + " " + std::to_string((int)op3));
    return string;
}

/**
 * \brief  Converts instruction string and populates output struct. This function should only be
 *         passed valid instruction strings, not comments or labels.
 *         Pass it the address it is being written to, so it can record itself using any labels.
 */
static bool decodeInstructionString(std::string string, uint16_t addr, InstructionPtr instruction);

bool Instructions::assembleProgram(std::vector<std::string> lineStrings, Program& program)
{
    uint16_t nextInstrAddr = 0;

    for (size_t lineIndex = 0; lineIndex < lineStrings.size(); lineIndex++)
    {
        std::string line = lineStrings[lineIndex];
        // Strip trailing newline if present
        size_t lastIdx = line.length()-1;
        line = line[lastIdx] == '\n' ? line.substr(0, lastIdx) : line;
        lastIdx = line.length()-1;
        // A line can either be an instruction, a comment, a label, or empty
        // Regardless of line, record the instruction addr mapping
        program.lineAddresses.push_back(nextInstrAddr);

        // Empty or comment: do nothing
        if (line.size() == 0 || line[0] == '#')
        {
            continue;
        }
        // Label
        else if (line[lastIdx] == ':')
        {
            std::string label = line.substr(0, line.size()-1);
            labelAddresses[label] = nextInstrAddr;
        }
        // Otherwise, it must be an instruction string
        else
        {
            // Quick check - must start with capital letter
            if (line[0] < 'A' || line[0] > 'Z')
            {
                std::cerr << "Unknown instruction: " + line + "\n";
                return false;
            }
            InstructionPtr instruction = std::make_shared<Instruction>();
            if (!decodeInstructionString(line, nextInstrAddr, instruction)) return false;
            program.instructions.emplace_back(instruction);
            nextInstrAddr++;
        }
    }

    // Now resolve any label uses
    for (auto labelUse : labelUses)
    {
        std::string label = labelUse.first;
        if (labelAddresses.find(label) == labelAddresses.end())
        {
            std::cerr << "Undefined label '" + label + "'\n";
            return false;
        }
        uint16_t labelAddr = labelAddresses.at(label);
        uint8_t part1 = (labelAddr & 0xF00) >> 8;
        uint8_t part2 = (labelAddr & 0x0F0) >> 4;
        uint8_t part3 = (labelAddr & 0x00F);

        for (InstructionPtr instruction : labelUse.second)
        {
            instruction->op1 = part1;
            instruction->op2 = part2;
            instruction->op3 = part3;
        }
    }

    return true;
}

enum OperandType
{
    REGISTER,
    IMMEDIATE_BYTE,
    IMMEDIATE_LABEL
};
// Map from opcodes to expected operand formats. E.g. ADDI expects [REGISTER, IMMEDIATE].
// Kept in string form for human-readability.
static const std::unordered_map<std::string, std::vector<OperandType>> operandCriteria = {
    {"HLT",  {}},
    {"ADD",  {REGISTER, REGISTER, REGISTER}},
    {"ADDI", {REGISTER, IMMEDIATE_BYTE}},
    {"SUB",  {REGISTER, REGISTER, REGISTER}},
    {"AND",  {REGISTER, REGISTER, REGISTER}},
    {"OR",   {REGISTER, REGISTER, REGISTER}},
    {"NAND", {REGISTER, REGISTER, REGISTER}},
    {"NOR",  {REGISTER, REGISTER, REGISTER}},
    {"XOR",  {REGISTER, REGISTER, REGISTER}},
    {"NOT",  {REGISTER, REGISTER}},
    {"RS",   {REGISTER, REGISTER}},
    {"LS",   {REGISTER, REGISTER}},
    {"CMP",  {REGISTER, REGISTER}},
    {"LD",   {REGISTER, REGISTER}},
    {"LDI",  {REGISTER, IMMEDIATE_BYTE}},
    {"STR",  {REGISTER, REGISTER}},
    {"BRU",  {IMMEDIATE_LABEL}},
    {"BRE",  {IMMEDIATE_LABEL}},
    {"BRNE", {IMMEDIATE_LABEL}},
    {"BRGE", {IMMEDIATE_LABEL}},
    {"BRLT", {IMMEDIATE_LABEL}},
    {"CALL", {IMMEDIATE_LABEL}},
    {"RETN", {}},
    {"PTW",  {REGISTER, REGISTER}},
    {"PTR",  {REGISTER, REGISTER}},
};

static bool decodeInstructionString(std::string string, uint16_t addr, InstructionPtr instruction)
{
    if (instruction == nullptr)
    {
        std::cerr << "Passed nullptr to decode instruction method.\n";
        return false;
    }
    // Split into vector of sections
    std::vector<std::string> instructionParts;
    std::string s;
    std::stringstream ss(string);
    while (getline(ss, s, ' ')) instructionParts.push_back(s);

    if (instructionParts.size() < 1)
    {
        std::cerr << "Cannot decode empty instruction string.\n";
        return false;
    }

    std::string opcodeStr = instructionParts[0];
    if (opcodes.find(opcodeStr) == opcodes.end())
    {
        std::cerr << "Unrecognised opcode '" + opcodeStr + "'.\n";
        return false;
    }
    instruction->opcode = opcodes.at(opcodeStr);
    
    // Now we examine the operands
    // There can be 0, 1, 2, or 3, depending on the instruction
    // Retrieve expected format
    std::vector<OperandType> operandFormat = operandCriteria.at(opcodeStr);
    size_t numOperands = instructionParts.size() - 1;
    if (operandFormat.size() != numOperands)
    {
        std::cerr << "Invalid num operands for instruction '" + string + "'\n";
        return false;
    }
    for (size_t i = 0; i < numOperands; i++)
    {
        OperandType expectedType = operandFormat[i];
        std::string operandString = instructionParts[i+1];
        if (expectedType == REGISTER)
        {
            // If register, it must start with R, and the number must be
            // representable with 4 bits
            if (operandString[0] != 'R')
            {
                std::cerr << "Unexpected non-register operand for instruction '"
                    << string + "'\n";
                return false;
            }

            std::string numericString = operandString.substr(1);
            int numericValue;
            if (!getIntFromString(numericString, OPERAND_LEN, &numericValue)) return false;
            // If we've reached here, it is a valid operand number
            uint8_t operand = numericValue & 0xF;
            if (i == 0) instruction->op1 = operand;
            else if (i == 1) instruction->op2 = operand;
            else if (i == 2) instruction->op3 = operand;
        }
        else if (expectedType == IMMEDIATE_BYTE)
        {
            int numericValue;
            if (!getIntFromString(operandString, 8, &numericValue)) return false;

            // Split the number into 4-bit operands
            // Currently all immediate byte operands start at op2
            instruction->op2 = (numericValue & 0xF0) >> 4;
            instruction->op3 = (numericValue & 0x0F);
        }
        else if (expectedType == IMMEDIATE_LABEL)
        {
            // If label, we allow a 12-bit number, or a string label
            // to be resolved later
            // Labels must not start with numbers, so if it starts with
            // a number, it is intended as the actual immediate value
            // Numbers must be in base 10
            if (operandString[0] >= '0' && operandString[0] <= '9')
            {
                int numericValue;
                if (!getIntFromString(operandString, INSTR_ADDR_LEN, &numericValue)) return false;
                // Split into 4-bit operands
                instruction->op1 = (numericValue & 0xF00) >> 8;
                instruction->op2 = (numericValue & 0x0F0) >> 4;
                instruction->op3 = (numericValue & 0x00F);
            }
            else
            {
                // Otherwise, this is a label to be resolved later
                std::string label = operandString;
                if (labelUses.find(label) == labelUses.end())
                {
                    labelUses[label] = {};
                }
                labelUses.at(label).push_back(instruction);
            }
        }
    }

    return true;
}

uint32_t Instructions::instructionToCompact(InstructionPtr instruction)
{
    uint32_t compact = (
        ((instruction->opcode & 0b111111) << 12)
        | ((instruction->op1 & 0xF) << 8)
        | ((instruction->op2 & 0xF) << 4)
        | (instruction->op3 & 0xF)
    );
    return compact;
}

InstructionPtr Instructions::compactToInstruction(uint32_t compact)
{
    InstructionPtr instruction = std::make_shared<Instruction>();
    instruction->opcode = (compact >> 12) & 0b111111;
    instruction->op1 = (compact >> 8) & 0xF;
    instruction->op2 = (compact >> 4) & 0xF;
    instruction->op3 = compact & 0xF;
    return instruction;
}